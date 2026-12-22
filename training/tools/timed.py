"""Train from random weights by the clock, then finish decayed copies from each time mark.

usage: SEEDS=n COMPUTE_OUTPUT=runs python3 tools/timed.py COUNT TRAIN DECAYTRAIN DECAY SECONDS [SECONDS ...]
  e.g. python3 tools/timed.py 4 build/train build-decay/train 1000 3600 7200 14400

TRAIN runs at a constant rate in chunks (CHUNK updates, default 200) by resuming its own state, which
is exact. When a run's own training seconds reach a mark, its state is copied to run-*/at-SECONDS.
Afterwards DECAYTRAIN, built with DECAY=n, adds DECAY updates to every copy. Its model is decayed.bin
and the model before decay is constant.bin; times.json holds the updates and seconds of both.
"""
import json,os,random,shutil,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
count=int(sys.argv[1]);train,finish=(str(Path(p).resolve()) for p in sys.argv[2:4])
decay=int(sys.argv[4]);marks=sorted(map(int,sys.argv[5:]));chunk=int(os.environ.get('CHUNK',200))
root=Path(os.environ['COMPUTE_OUTPUT']).resolve();root.mkdir(parents=True)
config=lambda b:json.loads(subprocess.check_output([b,'--config']))
a,b=config(train),config(finish)
assert a['decay']==0 and b['decay']==decay and {**a,'decay':0}=={**b,'decay':0},'builds differ in more than decay'
seeds=random.Random(int(os.environ['SEEDS'])).sample(range(1,2**32),count*16)
(root/'config.json').write_text(json.dumps(dict(train=a,finish=b,marks=marks,seeds=seeds),indent=2))
def last(d):
    u,s=(d/'training.csv').read_text().splitlines()[-1].split(',')[:2];return int(u),float(s)
def main(i,attempt=0):
    seed=seeds[i+attempt*count];out=root/f'run-{i:03}';d=out/f'work-{attempt}';d.mkdir(parents=True)
    done=0
    for mark in marks:
        while True:
            args=['--resume','state.bin'] if done else [str(seed)]
            code=subprocess.run([train,*args,str(done+chunk)],cwd=d,stdout=subprocess.DEVNULL).returncode
            if code==42:
                print(out.name,'collapsed',seed,last(d),flush=True)
                assert attempt<15 and mark==marks[0],'collapsed after the first mark';return main(i,attempt+1)
            assert code==0,code
            done+=chunk;u,s=last(d);assert u==done
            for m in d.glob('model-*.bin'):
                if m.name!=f'model-{done}.bin':m.unlink()
            if s>=mark:break
        at=out/f'at-{mark}';at.mkdir()
        for f in ('state.bin','training.csv'):shutil.copyfile(d/f,at/f)
        shutil.copyfile(d/f'model-{done}.bin',at/'constant.bin')
        print(out.name,seed,mark,done,s,flush=True)
def branch(at):
    u,s=last(at)
    subprocess.run([finish,'--resume','state.bin',str(u+decay)],cwd=at,stdout=subprocess.DEVNULL,check=True)
    (at/f'model-{u+decay}.bin').replace(at/'decayed.bin')
    for m in at.glob('model-*.bin'):m.unlink()
    u2,s2=last(at);assert u2==u+decay
    (at/'times.json').write_text(json.dumps(dict(constant=[u,s],decayed=[u2,s2])))
    print(at.parent.name,at.name,'decayed',u2,s2,flush=True)
with ThreadPoolExecutor(4) as pool:
    list(pool.map(main,range(count)))
    list(pool.map(branch,[root/f'run-{i:03}'/f'at-{m}' for m in marks for i in range(count)]))
print('complete',flush=True)
