#!/usr/bin/env python3
"""Checks 2 and 4 of a player of any skill (PLAN.md, "Players of any skill, going for n").

usage: skillcheck.py play PROGRAM MODEL DIR FIRST GAMES [CORES]   plays every skill and goal on the same deals; run again to go on
       skillcheck.py read DIR [OUT.csv]                           the checks
PROGRAM is src/skill.c, built. 2: do the stated chances of each final count come true? 4: is going for n the best way to make n, and does
skill help at every goal? Goals are 2, 4, 6, 8 and 9.
SKILLS in the environment plays other skills, as in SKILLS=".3 .5". A miss is how far a mean is off beyond the allowance and twice its error.
"""
import concurrent.futures as cf,os,subprocess,sys
import numpy as np
T=[float(x) for x in os.environ.get('SKILLS','.05 .1 .2 .4 .6 .8 1').split()];G=(2,4,6,8,9);PART=250
def play(program,model,out,first,games,cores=1):
    os.makedirs(out,exist_ok=True);jobs=[]
    for t in T:
        for g in G:
            for at in range(first,first+games,PART):
                f=f'{out}/{t}-{g}-{at}.csv'
                if not os.path.exists(f):jobs.append((f,[program,'play',str(at),str(min(PART,first+games-at)),str(t),str(g),model]))
    def one(job):
        f,a=job
        with open(f+'.tmp','w') as h:subprocess.run(['nice','-n','19']+a,stdout=h,check=True)
        os.replace(f+'.tmp',f)
    with cf.ThreadPoolExecutor(cores) as p:list(p.map(one,jobs))
def read(out,csv=None):
    files={}
    for f in os.listdir(out):
        if f.endswith('.csv'):t,g,at=f[:-4].split('-');files.setdefault((float(t),int(g)),[]).append((int(at),f))
    made={};rows=[];missed={}
    for (t,g),fs in sorted(files.items()):
        d=np.concatenate([np.genfromtxt(f'{out}/{f}',delimiter=',',skip_header=1,ndmin=2) for _,f in sorted(fs)])
        final=d[:,3];made[t,g]=np.stack([final>=n for n in range(1,11)],1).astype(float);says=d[:,5:].reshape(len(d),10,10)
        for i in range(10): # with 100, 90, ... 10 to come
            on=~np.isnan(says[:,i,0]);m=on.sum()
            if m<2:continue
            p=says[on,i];chance=np.concatenate([1-p[:,:1],p[:,:-1]-p[:,1:],p[:,-1:]],1);was=(final[on,None]==np.arange(11)).astype(float)
            gap=chance-was;off=gap.mean(0);err=gap.std(0,ddof=1)/np.sqrt(m)
            for c in range(11):rows.append((t,g,100-10*i,c,m,100*chance[:,c].mean(),100*was[:,c].mean(),100*off[c],100*err[c]))
            missed.setdefault(t,[]).append((100*np.abs(off).max(),g,100-10*i,int(np.abs(off).argmax()),100*off[np.abs(off).argmax()],100*err[np.abs(off).argmax()]))
    if csv:
        with open(csv,'w') as h:
            h.write('t,goal,left,count,boards,says,happens,off,error\n');h.writelines('%g,%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f\n'%r for r in rows)
    bad=[r for r in rows if abs(r[7])>2+2*r[8]]
    print(f'chances: {len(bad)} of {len(rows)} means miss by more than 2 points and twice the error; mean size of a miss {np.mean([abs(r[7]) for r in rows]):.2f} points')
    for t in sorted(missed):w=max(missed[t]);print(f'  t={t:<4} largest: {w[4]:+.1f} ± {w[5]:.1f} points, going for {w[1]}, {w[2]} to come, final count {w[3]}')
    print('makes n or more, in %:   t  '+''.join(f'{"for "+str(g):>9}' for g in G))
    for t in sorted({t for t,_ in made}):
        for n in G:
            if (t,n) not in made:continue
            s=''
            for g in G:
                if (t,g) not in made:continue
                a,b=made[t,g][:,n-1],made[t,n][:,n-1];k=min(len(a),len(b));e=(a[:k]-b[:k]).std(ddof=1)/np.sqrt(k)
                s+=f'{100*a.mean():8.1f}'+('*' if g!=n and a[:k].mean()-b[:k].mean()>2*e and e>0 else ' ')
            print(f'  {n} or more           {t:<5}{s}')
    print('  * makes n more often than going for n does, by over twice the error')
    ts=sorted({t for t,_ in made})
    for g in G:
        for lo,hi in zip(ts,ts[1:]):
            if (lo,g) in made and (hi,g) in made:
                a,b=made[lo,g][:,g-1],made[hi,g][:,g-1];k=min(len(a),len(b));e=(a[:k]-b[:k]).std(ddof=1)/np.sqrt(k)
                if a[:k].mean()-b[:k].mean()>2*e and e>0:print(f'  more skill, less often: {g} at t={hi} against {lo}')
if __name__=='__main__':
    a=sys.argv[1:]
    if a[:1]==['play'] and len(a) in(6,7):play(a[1],a[2],a[3],int(a[4]),int(a[5]),int(a[6]) if len(a)>6 else 1)
    elif a[:1]==['read'] and len(a) in(2,3):read(*a[1:])
    else:sys.exit(__doc__)
