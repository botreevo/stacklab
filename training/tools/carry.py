"""Continue saved trainer states for a long time, keeping slow-moving averages of the weights.

usage: carry.py ROOT          ROOT/runs.json lists the runs; the same command restarts whatever is missing.

Each run: {"name","train" (program),"state","log" (training.csv or .csv.gz),"updates" (to add),"chunk",
"size" (its batch in units of 1,000 decisions),"rate","final","env" (optional settings for its program)}. With final, the rate falls from rate to
final on a cosine over the whole run, one step a chunk; without it the rate is constant.
After every chunk the playing network is averaged into avg-T.bin for each T in AVERAGES, an exponential
average with a time constant of T thousand decisions, and the network itself is kept in models/.
The averages are only watched: play and training never use them. Four times a run, everything is copied to mark-N.
"""
import fcntl,gzip,json,math,os,shutil,struct,subprocess,sys,time
from pathlib import Path
import numpy as np
AVERAGES=[300,1000,3000]
def read(p):return np.fromfile(p,'<f4')
def done_in(state):return struct.unpack('<i',Path(state).read_bytes()[-4:])[0] # no SYM=4, SYM=5 or MIRROR states
def snapshot(src,dst):
    tmp=dst.with_name(dst.name+'.tmp');shutil.rmtree(tmp,ignore_errors=True);tmp.mkdir()
    for f in src.iterdir():
        if f.is_file() and not f.name.startswith('model-'):shutil.copyfile(f,tmp/f.name)
    os.sync();shutil.rmtree(dst,ignore_errors=True);tmp.rename(dst)
def saves(d):return sorted((int(p.name[5:]) for p in d.glob('save-*') if p.suffix!='.tmp'))
def one(root,r):
    d=root/r['name'];work=d/'work';(d/'models').mkdir(parents=True,exist_ok=True)
    guard=open(d/'lock','w');fcntl.flock(guard,fcntl.LOCK_EX|fcntl.LOCK_NB)
    first=done_in(r['state']);total=r['updates'];chunk=r['chunk'];assert total%chunk==0 and chunk%4==0
    if not saves(d):
        shutil.rmtree(work,ignore_errors=True);work.mkdir();shutil.copyfile(r['state'],work/'state.bin')
        raw=Path(r['log']).read_bytes();(work/'training.csv').write_bytes(gzip.decompress(raw) if r['log'].endswith('.gz') else raw)
        size=(Path(r['state']).stat().st_size,os.path.getsize(r['model']))
        net=np.frombuffer(Path(r['state']).read_bytes()[size[1]:2*size[1]],'<f4') # the state starts with learner, then playing network
        for t in AVERAGES:net.astype('<f8').tofile(work/f'avg-{t}.f8')
        (work/'rates.csv').write_text('update,rate\n');snapshot(work,d/f'save-{first}')
    at=saves(d)[-1];shutil.rmtree(work,ignore_errors=True);shutil.copytree(d/f'save-{at}',work)
    while at<first+total:
        k=(at-first)/total;rate=r['rate']
        if r.get('final'):rate=r['final']+(rate-r['final'])*(1+math.cos(math.pi*k))/2
        to=at+chunk
        subprocess.run([r['train'],'--resume','state.bin',str(to)],cwd=work,env={**os.environ,**r.get('env',{}),'TRAIN_RATE':repr(rate)},stdout=subprocess.DEVNULL,check=True)
        assert done_in(work/'state.bin')==to
        net=read(work/f'model-{to}.bin')
        for t in AVERAGES:
            a=np.fromfile(work/f'avg-{t}.f8','<f8');a+=(1-math.exp(-chunk*r['size']/t))*(net-a);a.tofile(work/f'avg-{t}.f8');a.astype('<f4').tofile(work/f'avg-{t}.bin')
        with open(work/'rates.csv','a') as f:f.write(f'{at},{rate}\n')
        for m in work.glob('model-*.bin'):
            if m.name==f'model-{to}.bin':shutil.copyfile(m,work/'last.bin');m.replace(d/'models'/f'{to}.bin')
            else:m.unlink()
        snapshot(work,d/f'save-{to}')
        for n in saves(d)[:-1]:shutil.rmtree(d/f'save-{n}')
        at=to
        if (at-first)%(total//4)==0:snapshot(work,d/f'mark-{at}')
    (d/'complete').touch()
if __name__=='__main__':
    root=Path(sys.argv[1]).resolve();runs=json.loads((root/'runs.json').read_text())
    if len(sys.argv)>2:one(root,next(r for r in runs if r['name']==sys.argv[2]));sys.exit()
    left=[r for r in runs if not (root/r['name']/'complete').exists()]
    ps={r['name']:subprocess.Popen([sys.executable,__file__,str(root),r['name']]) for r in left}
    bad=[n for n,p in ps.items() if p.wait()]
    print(time.strftime('%H:%M:%S',time.gmtime()),'failed '+' '.join(bad) if bad else 'all complete',flush=True);sys.exit(bool(bad))
