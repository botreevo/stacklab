import gzip,os,sys,random,secrets,subprocess,shutil,json,hashlib,traceback,time
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
source=Path(os.environ.get('COMPUTE_INPUT','build')).resolve()
root=Path(os.environ.get("COMPUTE_OUTPUT","runs")).resolve()
if root.exists() and any(root.iterdir()): raise SystemExit('Choose an empty COMPUTE_OUTPUT directory')
stage=root/'.staging'
stage.mkdir(parents=True,exist_ok=True)
count,rounds=map(int,sys.argv[1:])
if count < 1 or rounds < 1 or rounds % 4:
    raise SystemExit('Expected positive workers and updates (multiple of 4)')
# SEEDS=n draws the same seeds every time, so pools of equal size can be paired run by run.
draw=random.Random(int(os.environ['SEEDS'])) if 'SEEDS' in os.environ else secrets.SystemRandom()
seeds=draw.sample(range(1,2**32),count*16)
def save(path,data):
    p=stage/(path.parent.name+'-'+path.name+'.tmp')
    p.write_text(json.dumps(data,indent=2));p.replace(path)
save(root/'seeds.json',seeds)
binary=stage/'train'
shutil.copyfile(source/'train',binary)
binary.chmod(0o700)
config=json.loads(subprocess.check_output([str(binary),'--config']))
config['trainer_sha256']=hashlib.sha256(binary.read_bytes()).hexdigest()
save(root/'config.json',config)
start=time.monotonic()
def run(i,attempt=0,failed=()):
    name=f'run-{i:03}'
    work=stage/name;out=root/name
    for d in [work,out]:d.mkdir(exist_ok=True)
    seed=seeds[i+attempt*count]
    result=dict(id=i,seed=seed,collapsed_attempts=list(failed),updates=rounds,curve=[],status='running')
    def publish():save(out/'metadata.json',result)
    try:
        publish()
        print(name,'started',seed,flush=True)
        with subprocess.Popen([str(binary),str(seed),str(rounds)],cwd=work,stdout=subprocess.PIPE,text=True) as p:
            for line in p.stdout:
                cols=line.strip().split(',')
                if cols[0]=='collapsed':
                    assert p.wait()==42
                    failures=failed+((seed,int(cols[1])),)
                    save(out/'collapses.json',failures)
                    print(name,'collapsed',seed,cols[1],flush=True)
                    for old in out.glob('model-*.bin'):old.unlink()
                    if (out/'training.csv.gz').exists():(out/'training.csv.gz').rename(out/f'collapsed-{attempt}.csv.gz')
                    if attempt>=15:raise RuntimeError('16 consecutive collapses')
                    return run(i,attempt+1,failures)
                else:
                    step=int(cols[0]);model='model-'+str(step)+'.bin'
                    artifact=work/model
                    assert artifact.stat().st_size==config['model_bytes']
                    result['curve'].append(list(map(float,cols)))
                    (work/model).replace(out/model)
                    with open(work/'training.csv','rb') as src:
                        raw=b''.join(src.readline() for _ in range(step+1))
                    assert int(raw.splitlines()[-1].split(b',')[0])==step
                    tmp=work/'train.tmp'
                    tmp.write_bytes(gzip.compress(raw,compresslevel=1))
                    tmp.replace(out/'training.csv.gz')
                    if step==rounds:result['sha256']=hashlib.sha256((out/model).read_bytes()).hexdigest()
                publish()
                print(name,line.strip(),flush=True)
            if p.wait()!=0:raise RuntimeError('worker failed')
        assert result['curve'][-1][0]==rounds and 'sha256' in result
        for file in ['state.bin']:
            if (work/file).exists():(work/file).replace(out/file)
        result['status']='complete'
    except Exception as exc:
        result['status']='failed';result['error']=repr(exc);traceback.print_exc()
    result['end_seconds']=round(time.monotonic()-start,1)
    publish()
    return result
results=[]
with ThreadPoolExecutor(int(os.environ.get('WORKERS',4))) as pool:
    for r in pool.map(run,range(count)):
        results.append(r)
        save(root/'index.json',results)
assert all(r['status']=='complete' for r in results)
assert len(set(r['sha256'] for r in results))==count
print('complete',len(results),'unique networks',flush=True)
