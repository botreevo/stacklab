#!/usr/bin/env python3
"""Reads what closepairs play wrote (src/closepairs.c): each pair's difference, with the luck of the pieces out.

closepairs.py PAIRS.txt PLAYS.bin...    SKIP=250 leaves the first plays of each pair out. BY=pairs.csv writes a line a pair

The luck is taken out with one weight for each of four stretches of moves, the same for every pair of a kind, fitted within pairs."""
import os,sys
import numpy as np
T=np.dtype([('pair','<u4'),('play','<u4'),('made','u1',2),('died','u1',2),('peak','u1',2),('height','u1',2),('covered','u1',2),('met','u1'),('none','u1'),('soon','<f4',2),('luck','<f4',(2,4))])
assert T.itemsize==60
names=[l.strip().split(',') for l in open(sys.argv[1])]
x=np.concatenate([np.fromfile(f,T) for f in sys.argv[2:]]);x=x[x['play']>=int(os.environ.get('SKIP',0))]
kind=np.array([names[i][0] for i in x['pair']]);out=open(os.environ['BY'],'w') if os.environ.get('BY') else None
if out:print('kind,name,gap_search,plays,diff,raw_error,error,soon,soon_error,died0,died1,died_diff_error,met,height,covered',file=out)
def within(v,g,n):  # v less its pair's mean
    c=np.bincount(g,minlength=n).astype(float);return v-(np.bincount(g,v,n)/np.maximum(c,1))[g]
print('kind   pairs plays  one play varies  luck out  error of a pair  met by 100  middle  true gaps spread')
for k in ('plain','high','rare'):
    y=x[kind==k]
    if not len(y):continue
    ids,g=np.unique(y['pair'],return_inverse=True);n=len(ids);c=np.bincount(g).astype(float)
    L=(y['luck'][:,0]-y['luck'][:,1]).astype(float);W=np.column_stack([within(L[:,j],g,n) for j in range(4)]);res={}
    for what in ('made','soon'):
        d=y[what][:,0].astype(float)-y[what][:,1];w=within(d,g,n);b=np.linalg.lstsq(W,w,rcond=None)[0];e=d-L@b
        mean=np.bincount(g,e)/c;dof=np.maximum(c-1,1);se=np.sqrt(np.bincount(g,within(e,g,n)**2)/dof/c);raw=np.sqrt(np.bincount(g,w**2)/dof/c);res[what]=(mean,se,raw,b)
    mean,se,raw,b=res['made'];met=np.bincount(g,y['met']>0)/c;D=[np.bincount(g,y['died'][:,i]>0)/c for i in(0,1)]
    true=max(0,mean.var(ddof=1)-(se**2).mean())**.5 if n>1 else float('nan')
    print(f"{k:6} {n:5} {c.mean():5.0f}  {np.sqrt((raw**2*c).mean()):15.3f}  {np.sqrt((se**2*c).mean()):8.3f}  {np.sqrt((se**2).mean()):15.4f}  {met.mean():10.2f}  {np.median(y['met'][y['met']>0]) if met.any() else -1:6.0f}  {true:.4f}")
    print('       weights',np.round(b,2),' deaths a side %.4f %.4f'%(D[0].mean(),D[1].mean()),' clear by 3 errors: %d, sides %d and %d'%((abs(mean)>3*se).sum(),(mean>3*se).sum(),(mean<-3*se).sum()))
    un=y['met']==0
    if un.any():print('       not met: height %+.2f, covered %+.2f, first less second'%((y['height'][un][:,0].astype(int)-y['height'][un][:,1]).mean(),(y['covered'][un][:,0].astype(int)-y['covered'][un][:,1]).mean()))
    if out:
        dd=(y['died'][:,0]>0).astype(float)-(y['died'][:,1]>0);dse=np.sqrt(np.bincount(g,within(dd,g,n)**2)/np.maximum(c-1,1)/c)
        h=np.bincount(g,y['height'][:,0].astype(int)-y['height'][:,1].astype(int))/c;v=np.bincount(g,y['covered'][:,0].astype(int)-y['covered'][:,1].astype(int))/c
        for i,p in enumerate(ids):print(k,names[p][1],names[p][8],int(c[i]),*(f'{q:.5g}' for q in(mean[i],raw[i],se[i],res['soon'][0][i],res['soon'][1][i],D[0][i],D[1][i],dse[i],met[i],h[i],v[i])),sep=',',file=out)
