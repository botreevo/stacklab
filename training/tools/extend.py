"""Continue every complete run of a pool to a larger number of updates.

usage: COMPUTE_INPUT=build EXTEND_FROM=runs COMPUTE_OUTPUT=runs-long python3 tools/extend.py UPDATES

The trainer resumes each run from its saved state.bin, so the continuation is exactly the
run that training straight to UPDATES would have produced. The output holds each run's full
training.csv.gz, the new checkpoints and its final state; earlier checkpoints stay in EXTEND_FROM.
A run that collapses while extended is reported as failed: its seed cannot be retried.
"""
import gzip,os,sys,subprocess,shutil,json,hashlib,traceback,time
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
source=Path(os.environ.get('COMPUTE_INPUT','build')).resolve()
origin=Path(os.environ['EXTEND_FROM']).resolve()
root=Path(os.environ['COMPUTE_OUTPUT']).resolve()
if root.exists() and any(root.iterdir()): raise SystemExit('Choose an empty COMPUTE_OUTPUT directory')
rounds=int(sys.argv[1])
if rounds < 1 or rounds % 4: raise SystemExit('Expected positive updates (multiple of 4)')
stage=root/'.staging';stage.mkdir(parents=True,exist_ok=True)
def save(path,data):
    p=stage/(path.parent.name+'-'+path.name+'.tmp')
    p.write_text(json.dumps(data,indent=2));p.replace(path)
binary=stage/'train';shutil.copyfile(source/'train',binary);binary.chmod(0o700)
config=json.loads(subprocess.check_output([str(binary),'--config']))
config['trainer_sha256']=hashlib.sha256(binary.read_bytes()).hexdigest()
old=json.loads((origin/'config.json').read_text())
assert all(old[k]==config[k] for k in ('width','cap','rolling','sliding','model_bytes')),'trainer settings differ'
assert old.get('sym',0)==config['sym'],'trainer symmetry differs'
assert old.get('spatial',0)==config['spatial'] and old.get('bandrows',0 if old['sliding'] else 5)==config['bandrows'],'network shape differs'
config['extended_from']=old;save(root/'config.json',config)
names=sorted(p.name for p in origin.glob('run-*') if json.loads((p/'metadata.json').read_text())['status']=='complete')
def run(name):
    src=origin/name;work=stage/name;out=root/name
    for d in [work,out]:d.mkdir(exist_ok=True)
    result=json.loads((src/'metadata.json').read_text())
    result.update(extended_from=result['updates'],updates=rounds,status='running')
    result.pop('sha256',None);result.pop('end_seconds',None)
    def publish():save(out/'metadata.json',result)
    try:
        publish()
        shutil.copyfile(src/'state.bin',work/'state.bin')
        (work/'training.csv').write_bytes(gzip.decompress((src/'training.csv.gz').read_bytes()))
        with subprocess.Popen([str(binary),'--resume','state.bin',str(rounds)],cwd=work,stdout=subprocess.PIPE,text=True) as p:
            for line in p.stdout:
                cols=line.strip().split(',')
                if cols[0]=='collapsed':raise RuntimeError('collapsed at update '+cols[1])
                step=int(cols[0]);model=work/f'model-{step}.bin'
                assert model.stat().st_size==config['model_bytes']
                result['curve'].append(list(map(float,cols)))
                model.replace(out/model.name)
                with open(work/'training.csv','rb') as f:raw=b''.join(f.readline() for _ in range(step+1))
                assert int(raw.splitlines()[-1].split(b',')[0])==step
                tmp=work/'train.tmp';tmp.write_bytes(gzip.compress(raw,compresslevel=1));tmp.replace(out/'training.csv.gz')
                if step==rounds:result['sha256']=hashlib.sha256((out/model.name).read_bytes()).hexdigest()
                publish();print(name,line.strip(),flush=True)
            if p.wait()!=0:raise RuntimeError('worker failed')
        (work/'state.bin').replace(out/'state.bin')
        result['status']='complete'
    except Exception as exc:
        result['status']='failed';result['error']=repr(exc);traceback.print_exc()
    publish();return result
with ThreadPoolExecutor(int(os.environ.get('WORKERS',4))) as pool:results=list(pool.map(run,names))
save(root/'index.json',results)
print('complete',sum(r['status']=='complete' for r in results),'of',len(results),flush=True)
