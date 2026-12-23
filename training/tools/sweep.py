"""Work through a list of training runs, one core each, and race every finished network.

usage: python3 tools/sweep.py ROOT [WORKERS]

ROOT/jobs.txt holds one run a line: ARM SEED UPDATES. It is read again whenever a worker is free, so
lines can be added while it runs. ROOT/bin/ARM/{train,finish,race} are its programs: finish is train
built with DECAY=n, and adds n updates to a copy of the state at UPDATES. Without a finish, the model
that train saves at UPDATES is raced as it is, which suits AVERAGE=n builds. The same arm and seed with
more UPDATES continues the longest finished one. The same command again resumes after an interruption,
exactly, losing at most a chunk (CHUNK updates, default 200). Races are blocks 0-31, in races.csv.
STEER=2400 puts every run's well on the right: at that update a run that has settled on the left is mirrored, and one
that has settled on neither side is asked again every 400 updates (mirror_state.py --if-left, for the usual shape of
16 filters, 24, 16 and 64; SHAPE='4 8 4 16' says another row-and-column shape, and a file ROOT/bin/ARM/shape says it for one arm). steer.txt in the run's folder says what was done. Runs already past it are left alone.
"""
import fcntl,json,os,shutil,subprocess,sys,threading,time
from pathlib import Path
root=Path(sys.argv[1]).resolve();workers=int(sys.argv[2]) if len(sys.argv)>2 else os.cpu_count()
chunk=int(os.environ.get('CHUNK',200));steering=int(os.environ.get('STEER',0));shape=os.environ.get('SHAPE','16 24 16 64').split();lock=threading.Lock();taken=set()
guard=open(root/'lock','w');fcntl.flock(guard,fcntl.LOCK_EX|fcntl.LOCK_NB) # one driver at a time
def say(*a):print(time.strftime('%H:%M:%S',time.gmtime()),*a,flush=True)
def last(d):
    u,s=(d/'training.csv').read_text().splitlines()[-1].split(',')[:2];return int(u),float(s)
def keep(d,name): # a complete copy of the state, or none
    tmp=d/(name+'.tmp');shutil.rmtree(tmp,ignore_errors=True);tmp.mkdir()
    model=f"model-{name[5:]}.bin"
    for f in ('state.bin','training.csv',model,'steer.txt'):
        if f!='steer.txt' or (d/f).exists():shutil.copyfile(d/f,tmp/f)
    os.sync();tmp.rename(d/name)
def steer(d,done): # called before the save, so that a save holds either both the state and its note or neither
    note=d/'steer.txt'
    if not steering or done<steering or (done-steering)%400 or (done>steering and not note.exists()):return
    if note.exists() and note.read_text().split()[1]!='waiting':return
    own=root/'bin'/d.parent.parent.name/'shape' # d is ROOT/runs/ARM/SEED/work
    p=subprocess.run([sys.executable,Path(__file__).parent/'mirror_state.py',d/'state.bin',d/'state.new',*(own.read_text().split() if own.exists() else shape),'--if-left'],capture_output=True,text=True)
    if p.returncode==3:did='waiting'
    elif p.returncode:raise RuntimeError(p.stdout+p.stderr)
    else:(d/'state.new').rename(d/'state.bin');did=p.stdout.split('\n')[1]
    note.write_text(f'{done} {did}\n');say(d,'steered at',done,p.stdout.replace('\n','; '))
def advance(d,program,seed,end,stop): # train the run in d to update stop, of end in total
    saves=sorted(int(p.name[5:]) for p in d.glob('save-*') if p.suffix!='.tmp');done=0
    if saves:
        done=saves[-1]
        (d/'steer.txt').unlink(missing_ok=True)
        for f in (d/f'save-{done}').iterdir():shutil.copyfile(f,d/f.name)
    while done<stop:
        to=min(done+chunk,stop)
        args=['--resume','state.bin'] if done else [seed]
        subprocess.run([program,*args,str(end)],cwd=d,env={**os.environ,'TRAIN_STOP':str(to)},stdout=subprocess.DEVNULL,check=True)
        steer(d,to);keep(d,f'save-{to}')
        if done:shutil.rmtree(d/f'save-{done}')
        done=to
def run(arm,seed,updates):
    updates=int(updates);b=root/'bin'/arm;d=root/'runs'/arm/seed;d.mkdir(parents=True,exist_ok=True)
    finish=(b/'finish').exists();decay=json.loads(subprocess.check_output([b/'finish','--config']))['decay'] if finish else 0;out=d/f'at-{updates}'
    if not (out/'start').exists():
        work=d/'work';work.mkdir(exist_ok=True);advance(work,b/'train',seed,updates,updates)
        assert last(work)[0]==updates,'already past this mark'
        shutil.rmtree(out,ignore_errors=True);out.mkdir()
        shutil.copytree(work/f'save-{updates}',out/f'save-{updates}');shutil.copyfile(work/'training.csv',out/'constant.csv')
        os.sync();(out/'start').touch();say(arm,seed,*last(work),'constant rate done')
    end=updates+decay
    if not (out/'decayed.bin').exists():
        if finish:advance(out,b/'finish',seed,end,end)
        else:shutil.copyfile(out/f'save-{end}'/f'model-{end}.bin',out/f'model-{end}.bin');shutil.copyfile(out/f'save-{end}'/'training.csv',out/'training.csv')
        shutil.copyfile(out/f'model-{end}.bin',out/'d.tmp');(out/'d.tmp').rename(out/'decayed.bin')
    with open(out/'races.tmp','w') as f:subprocess.run([b/'race','0','31','decayed.bin'],cwd=out,stdout=f,check=True)
    (out/'races.tmp').rename(out/'races.csv');say(arm,seed,*last(out),'finished and raced')
def worker():
    while True:
        with lock:
            jobs=[tuple(l.split()) for l in (root/'jobs.txt').read_text().splitlines() if l.strip()]
            busy={j[:2] for j in taken}
            left=[j for j in jobs if j not in taken and not (root/'runs'/j[0]/j[1]/f'at-{j[2]}'/'races.csv').exists()]
            job=next((j for j in left if j[:2] not in busy),None)
            if job:taken.add(job)
        if not job:
            if not left:return
            time.sleep(20);continue
        try:run(*job);
        except Exception as e:say('FAILED',*job,repr(e));continue # stays taken, so its pair is not retried
        with lock:taken.discard(job)
threads=[threading.Thread(target=worker) for _ in range(workers)]
for t in threads:t.start()
for t in threads:t.join()
say('queue empty')
