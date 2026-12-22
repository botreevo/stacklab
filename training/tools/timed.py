"""Train from random weights by the clock, then finish decayed copies from each time mark.

usage: SEEDS=n COMPUTE_OUTPUT=runs python3 tools/timed.py COUNT TRAIN DECAYTRAIN DECAY SECONDS [SECONDS ...]
  e.g. python3 tools/timed.py 4 build/train build-decay/train 1000 3600 7200 14400

TRAIN runs at a constant rate in chunks (CHUNK updates, default 200) by resuming its own state, which
is exact. When a run's own training seconds reach a mark, its state is copied to run-*/at-SECONDS.
Afterwards DECAYTRAIN, built with DECAY=n, adds DECAY updates to every copy. Its model is decayed.bin
and the model before decay is constant.bin; times.json holds the updates and seconds of both.

FALL=r instead lowers the rate from TRAIN's to r on a cosine over the last mark's seconds, one step a
chunk, with no separate decay (pass TRAIN again as DECAYTRAIN and DECAY 0). Every mark keeps falling.bin;
only the last one is a finished network. rates.csv holds the schedule as it was run.

The same command again continues an interrupted pool from its last finished chunk, with the same result.

WORKERS=n (default 4) trains n at once. Machines change speed, so run pools to be compared at equal time side by side.

BY=updates counts marks and the schedule in updates instead of seconds, to match a run from another machine.
"""
import json,math,os,random,shutil,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
count=int(sys.argv[1]);train,finish=(str(Path(p).resolve()) for p in sys.argv[2:4])
decay=int(sys.argv[4]);marks=sorted(map(int,sys.argv[5:]));chunk=int(os.environ.get('CHUNK',200))
fall=float(os.environ.get('FALL',0));final='falling.bin' if fall else 'constant.bin'
byupdates=os.environ.get('BY')=='updates'
root=Path(os.environ['COMPUTE_OUTPUT']).resolve();root.mkdir(parents=True,exist_ok=True)
config=lambda b:json.loads(subprocess.check_output([b,'--config']))
a,b=config(train),config(finish)
assert (decay==0)==bool(fall) and fall<a['rate']
assert a['decay']==0 and b['decay']==decay and {**a,'decay':0}=={**b,'decay':0},'builds differ in more than decay'
seeds=random.Random(int(os.environ['SEEDS'])).sample(range(1,2**32),count*16)
text=json.dumps(dict(train=a,finish=b,marks=marks,by='updates' if byupdates else 'seconds',fall=fall,seeds=seeds),indent=2)
if (root/'config.json').exists():assert (root/'config.json').read_text()==text,'COMPUTE_OUTPUT holds a different pool'
else:(root/'config.json').write_text(text)
def keep(target,files): # a directory of copies that is either complete or absent
    tmp=target.with_name(target.name+'.tmp');shutil.rmtree(tmp,ignore_errors=True);tmp.mkdir()
    for name,f in files.items():shutil.copyfile(f,tmp/name)
    tmp.rename(target)
def last(d):
    u,s=(d/'training.csv').read_text().splitlines()[-1].split(',')[:2];return int(u),float(s)
def main(i,attempt=0):
    out=root/f'run-{i:03}'
    while (out/f'work-{attempt+1}').exists():attempt+=1
    seed=seeds[i+attempt*count];d=out/f'work-{attempt}';d.mkdir(parents=True,exist_ok=True)
    done=0;s=0.
    saved=sorted((int(p.name[5:]) for p in d.glob('save-*') if p.suffix!='.tmp'))
    if saved:
        done=saved[-1]
        for f in (d/f'save-{done}').iterdir():shutil.copyfile(f,d/f.name)
        u,s=last(d);assert u==done;print(out.name,'continues from',done,s,flush=True)
    for mark in marks:
        if (out/f'at-{mark}').exists():continue
        while not done or (done if byupdates else s)<mark:
            args=['--resume','state.bin'] if done else [str(seed)]
            env=dict(os.environ)
            if fall:
                rate=fall+(a['rate']-fall)*(1+math.cos(math.pi*min(1,(done if byupdates else s)/marks[-1])))/2
                env['TRAIN_RATE']=repr(rate)
                with open(d/'rates.csv','a') as f:f.write(f'{done},{s},{rate}\n')
            code=subprocess.run([train,*args,str(done+chunk)],cwd=d,env=env,stdout=subprocess.DEVNULL).returncode
            if code==42:
                print(out.name,'collapsed',seed,last(d),flush=True)
                assert attempt<15 and mark==marks[0],'collapsed after the first mark';return main(i,attempt+1)
            assert code==0,code
            done+=chunk;u,s=last(d);assert u==done
            for m in d.glob('model-*.bin'):
                if m.name!=f'model-{done}.bin':m.unlink()
            keep(d/f'save-{done}',{f:d/f for f in ['state.bin','training.csv',f'model-{done}.bin']+['rates.csv']*bool(fall)})
            for p in d.glob('save-*'):
                if p.name!=f'save-{done}':shutil.rmtree(p)
        if fall:(d/'times.json').write_text(json.dumps(dict(falling=[done,s])))
        files={'state.bin':'state.bin','training.csv':'training.csv',final:f'model-{done}.bin'}
        if fall:files.update({'times.json':'times.json','rates.csv':'rates.csv'})
        keep(out/f'at-{mark}',{k:d/f for k,f in files.items()})
        print(out.name,seed,mark,done,s,flush=True)
def branch(at):
    if (at/'times.json').exists():return
    parts=sorted(int(p.name[5:]) for p in at.glob('part-*') if p.suffix!='.tmp')
    if parts:
        for f in (at/f'part-{parts[-1]}').iterdir():shutil.copyfile(f,at/f.name)
    else:
        (at/'start.json').write_text(json.dumps(last(at)))
        keep(at/f'part-{last(at)[0]}',{f:at/f for f in ('state.bin','training.csv','start.json')})
    u,s=json.loads((at/'start.json').read_text());done=parts[-1] if parts else u;end=u+decay
    while done<end:
        done=min(done+chunk,end)
        subprocess.run([finish,'--resume','state.bin',str(end)],cwd=at,env={**os.environ,'TRAIN_STOP':str(done)},stdout=subprocess.DEVNULL,check=True)
        keep(at/f'part-{done}',{f:at/f for f in ('state.bin','training.csv','start.json',f'model-{done}.bin')})
        for p in at.glob('part-*'):
            if p.name!=f'part-{done}':shutil.rmtree(p)
    (at/f'model-{end}.bin').replace(at/'decayed.bin')
    for m in at.glob('model-*.bin'):m.unlink()
    u2,s2=last(at);assert u2==end
    (at/'times.tmp').write_text(json.dumps(dict(constant=[u,s],decayed=[u2,s2])));(at/'times.tmp').rename(at/'times.json')
    shutil.rmtree(at/f'part-{end}');(at/'start.json').unlink()
    print(at.parent.name,at.name,'decayed',u2,s2,flush=True)
with ThreadPoolExecutor(int(os.environ.get('WORKERS',4))) as pool:
    list(pool.map(main,range(count)))
    if decay:list(pool.map(branch,[root/f'run-{i:03}'/f'at-{m}' for m in marks for i in range(count)]))
print('complete',flush=True)
