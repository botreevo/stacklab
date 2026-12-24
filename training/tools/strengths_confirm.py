"""PLAN.md, "One network, many strengths": does the trained network make its goal more often than the untrained one at the same share of the say, and does the top hold?
Run where s3 (src/strengths.c), early.bin and t/sh/all.spots are.   python3 strengths_confirm.py UNTRAINED.bin OUT.csv NAME=DIR ..."""
import os,subprocess,sys,numpy as np
from concurrent.futures import ThreadPoolExecutor as Pool
G,out=sys.argv[1:3];runs=dict(a.split('=') for a in sys.argv[3:]);O='early.bin';L=(32,40,64,100);GOALS=(1,3,5);N,TOP,PART=2000,int(os.environ.get('TOP',16000)),2000;FIRST=int(os.environ.get('FIRST',5500000));TOPFIRST=int(os.environ.get('TOPFIRST',5600000))
def play(first,n,goal,w,m):
    r=subprocess.run(['./s3','play',str(first),str(n),str(goal),repr(float(w)),m,O],capture_output=True,text=True,check=True).stdout
    a=np.array([l.split(',') for l in r.split()],int);assert len(a)==n;return a
def spread(m):return float(subprocess.run(['./s3','spread','t/sh/all.spots',m,O],capture_output=True,text=True,check=True).stdout.split(',')[0])
P=Pool(4);s0=spread(G);cells=[(r,l,g) for r in runs for l in L for g in GOALS];w={(r,l):l*s0/spread(f'{runs[r]}/{l}.bin') for r in runs for l in L}
A={c:P.submit(play,FIRST,N,c[2],c[1],f'{runs[c[0]]}/{c[1]}.bin') for c in cells};B={c:P.submit(play,FIRST,N,c[2],w[c[:2]],G) for c in cells}
tops={(r,i):P.submit(play,TOPFIRST+i*PART,PART,5,0,f'{runs[r]}/0.bin' if r else G) for r in ['',*runs] for i in range(TOP//PART)}
f=open(out,'w');print('run,weight,matching_weight,goal,made_trained_percent,made_untrained_percent,difference_points,se,tetrises_trained,tetrises_untrained',file=f)
D={r:[] for r in runs};se=lambda d:d.std(ddof=1)/len(d)**.5
for c in cells:
    a,b=A[c].result(),B[c].result();d=100.*(a[:,3]-b[:,3]);D[c[0]].append(d)
    print(c[0],c[1],'%.2f'%w[c[:2]],c[2],*['%.2f'%x for x in (100*a[:,3].mean(),100*b[:,3].mean(),d.mean(),se(d),a[:,4].mean(),b[:,4].mean())],sep=',',file=f,flush=True)
for r in runs:m=np.mean(D[r],0);print(f'{r}: mean of the 12: {m.mean():+.2f} +- {se(m):.2f} points')
m=np.mean([np.mean(D[r],0) for r in runs],0);print(f'both: {m.mean():+.2f} +- {se(m):.2f} points')
E=os.environ.get('EARLIER','').split() # runs whose mean gain the others' is compared with, game by game
if E:
    n=[r for r in runs if r not in E];d=np.mean([np.mean(D[r],0) for r in n],0)-np.mean([np.mean(D[r],0) for r in E],0);print(f"{'+'.join(n)}: {np.mean([np.mean(D[r]) for r in n]):+.2f}, {'+'.join(E)}: {np.mean([np.mean(D[r]) for r in E]):+.2f}, difference {d.mean():+.2f} +- {se(d):.2f} points")
if not TOP:sys.exit()
t={r:np.concatenate([tops[r,i].result() for i in range(TOP//PART)]) for r in ['',*runs]}
for r in runs:
    d=100.*(t[r][:,3]-t[''][:,3]);print(f"top {r}: makes 5 {100*t[r][:,3].mean():.2f}% against {100*t[''][:,3].mean():.2f}%: {d.mean():+.2f} +- {se(d):.2f} points")
    print(r,0,0,5,*['%.2f'%x for x in (100*t[r][:,3].mean(),100*t[''][:,3].mean(),d.mean(),se(d),t[r][:,4].mean(),t[''][:,4].mean())],sep=',',file=f)
