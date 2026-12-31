#!/usr/bin/env python3
"""Turns played-out close pairs into lessons for src/pairlesson.h: closelessons.py OUT.csv FOLDER [FOLDER ...]   each FOLDER has pairs.txt and play-*.bin (tools/makepairs.sh)

A line a pair: both landings' rows, Tetrises at once, how many more soon Tetrises came from the first and its error, and for high stacks how much likelier the first was to die (the log of the ratio) and its error.
The luck of the pieces is taken out with one weight for each of four stretches of moves and each kind, fitted within pairs. KINDS=plain,rare keeps only those. PART=.25 keeps the first quarter of each kind.
Risk: a death at move t counts .99^t, as the network's does. It's given for high stacks where both sides died in at least 1% of plays; elsewhere 0,0, and nothing is taught about it."""
import os,sys,glob,numpy as np
T=np.dtype([('pair','<u4'),('play','<u4'),('made','u1',2),('died','u1',2),('peak','u1',2),('height','u1',2),('covered','u1',2),('met','u1'),('none','u1'),('soon','<f4',2),('luck','<f4',(2,4))])
P=[];X=[]
for d in sys.argv[2:]:
    p=[l.strip().split(',') for l in open(d+'/pairs.txt')];x=np.concatenate([np.fromfile(f,T) for f in sorted(glob.glob(d+'/play-*.bin'))]);x['pair']+=len(P);P+=p;X.append(x)
x=np.concatenate(X);x=x[np.argsort(x['pair'],kind='stable')];n=len(P);kind=np.array([p[0] for p in P]);g=x['pair'].astype(int);c=np.bincount(g,minlength=n).astype(float);assert (c>1).all()
mean=lambda v:np.bincount(g,v,n)/c
gap=np.zeros(n);err=np.zeros(n);L=(x['luck'][:,0]-x['luck'][:,1]).astype(float);d=x['soon'][:,0].astype(float)-x['soon'][:,1]
for k in np.unique(kind):
    i=kind[g]==k;W=np.column_stack([(L[:,j]-mean(L[:,j])[g])[i] for j in range(4)]);b=np.linalg.lstsq(W,(d-mean(d)[g])[i],rcond=None)[0];e=np.where(i,d-L@b,0);m=mean(e);s=np.sqrt(mean(np.where(i,(e-m[g])**2,0))/(c-1));at=kind==k;gap[at]=m[at];err[at]=s[at]
D=[np.where(x['died'][:,k]>0,.99**x['died'][:,k].astype(float),0) for k in(0,1)];R=[mean(v) for v in D];share=[mean((x['died'][:,k]>0).astype(float)) for k in(0,1)]
ok=(kind=='high')&(share[0]>=.01)&(share[1]>=.01);A,B=(np.maximum(r,1e-9) for r in R);risk=np.where(ok,np.log(A/B),0);v=D[0]/A[g]-D[1]/B[g];rerr=np.where(ok,np.sqrt(mean((v-mean(v)[g])**2)/(c-1)),0)
kinds=os.environ.get('KINDS','plain,high,rare').split(',');part=float(os.environ.get('PART',1));seen={k:0 for k in kinds}
with open(sys.argv[1],'w') as f:
    for j,p in enumerate(P):
        if p[0] not in seen or seen[p[0]]>=part*(kind==p[0]).sum():continue
        seen[p[0]]+=1;print(p[5],p[7],p[4],p[6],*(f'{q:.5g}' for q in(gap[j],err[j],risk[j],rerr[j])),sep=',',file=f)
print(seen,'error of a gap %.4f, of a risk %.3f'%(np.sqrt((err**2).mean()),np.sqrt((rerr[ok]**2).mean()) if ok.any() else 0))
