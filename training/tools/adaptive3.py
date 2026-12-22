"""Add a third level to a two-level search table: how far a look three pieces ahead moves the values from two ahead.

  python3 tools/adaptive3.py TWO-LEVEL.txt OUT.txt RECORDS.csv ...

RECORDS come from src/searchrecord.c built with THIRD=1. COST=8.53,1.58 are the microseconds of a pruner pass and of a value, as
in tools/adaptive.py: use the same for both levels. A band of heights and pieces left with under 30 positions borrows from its neighbours."""
import os,sys,numpy as np
PASS,EVAL=map(float,os.environ.get('COST','8.53,1.58').split(','))
P=[]
for f in sys.argv[3:]:
    rows=[l.strip().split(',') for l in open(f)];a=np.array([[float(x) for x in r] for r in rows if len(r)==17]);s=np.r_[np.flatnonzero(a[:,5]==0),len(a)]
    P+=[a[i:j] for i,j in zip(s[:-2],s[1:-1])]
print(len(P),'positions')
band=[];D=[];C=[];moves=0;reg2=reg3=0;n=0
for p in P:
    q=p[~np.isnan(p[:,14])]
    if len(q)<2:continue
    g=int(p[0,2]>=4)+int(p[0,2]>=8)+int(p[0,2]>=11);g=g*3+int(p[0,1]>=12)+int(p[0,1]>=60)
    band.append(g);D.append(q[:,14]-q[:,11]);C.append(PASS*q[:,16]+EVAL*q[:,15])
    b=q[:,14].max();n+=1;reg2+=b-q[q[:,11].argmax(),14];r=p[:,8].argmax();x=p[r,14];reg3+=0 if np.isnan(x) else b-x
print('points a move a full three-ahead look finds beyond the two-ahead choice: %.2f; beyond the one-ahead choice: at least %.2f'%(reg2/n,reg3/n))
band=np.array(band);sig=np.zeros(12);sh=np.zeros(12);co=np.zeros(12);Z=[];within=[];means=[]
for g in range(12):
    I=np.flatnonzero(band==g)
    if len(I)<30:I=np.flatnonzero(band%3==g%3)
    if len(I)<30:I=np.arange(len(band))
    r=np.concatenate([D[i]-D[i].mean() for i in I]);dof=sum(len(D[i])-1 for i in I);sig[g]=np.sqrt((r**2).sum()/dof);sh[g]=np.mean([D[i].mean() for i in I]);co[g]=np.concatenate([C[i] for i in I]).mean();print(g,len(I),sig[g].round(1),sh[g].round(1),co[g].round())
    if (band==g).any():Z.append(r/sig[g])
w=np.mean([((d-d.mean())**2).sum()/(len(d)-1) for d in D]);m=np.mean([(D[i].mean()-sh[band[i]])**2 for i in range(len(D))]);k=np.mean([len(d) for d in D]);prior=w/max(m-w/k,1e-9)
z=np.concatenate(Z);gain=[np.maximum(z-t,0).mean() for t in np.arange(121)/10]
L=open(sys.argv[1]).read().split('\n');L[0]='3'
for x in (sig,sh,co,[prior],gain):L.insert(len(L)-1,' '.join(f'{y:.6g}' for y in x))
open(sys.argv[2],'w').write('\n'.join(L));print('prior',prior,len(L))
