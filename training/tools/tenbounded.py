"""A second judge's reading with each board measured by the larger of two means, the network's own and the judge's (PLAN.md, "A second round of played-out lessons").
   fitted/tenleaffit.c gives gaps as shares of the board's mean by the network. Where the network thinks a board nearly lost and the judge doesn't, that has no ceiling, and one board can be the whole reading. The rule doesn't look at the networks being compared.
   python3 tools/tenbounded.py LESSONS PLAYS DUMPS LOTS BASE NAME...     LOTS like 14-17; PLAYS/LOT.les.plays are the judge's playouts
   With BASE alone it only says how much the boards with the largest gaps carry. WILD=.05 as in tools/tenlearned.py, after the measuring."""
import os,sys,numpy as np
les,plays,dumps,lots,*names=sys.argv[1:]
a,b=map(int,lots.split('-'));own=[];mean=[];mark=[]
R=np.dtype([('position','<i4'),('many','<i2'),('come','<i2'),('weight','<f4'),('leaf',[('rows','<u2',20),('left','<i2'),('unused','<u2'),('own','<f4'),('label','<f4')],49)])
for l in range(a,b+1):
    r=np.memmap(f'{les}/{l}.les',R,'r');n=len(r);many=np.array(r['many']);v=np.array(r['leaf']['own']).mean(1);u=np.array(r['leaf']['unused'][:,0])!=0
    y=np.fromfile(f'{plays}/{l}.les.plays','<f4').reshape(-1,2).mean(1);s=[];i=0
    while i<n:s.append(i);i+=int(many[i])
    k=many[s];own.append(np.add.reduceat(v,s)/k);mean.append(np.add.reduceat(y,s)/k);mark.append(np.add.reduceat(u.astype(int),s)>0)
own,mean,mark=map(np.concatenate,(own,mean,mark));f=(own/np.maximum(own,mean))**2
f=f[~mark]
def D(n): # the dump holds the ordinary boards first, then the others
    d=np.fromfile(f'{dumps}/{n}.dump').reshape(-1,4);assert len(d)==len(mark) and (d[:len(f),3]==0).all() and (d[len(f):,3]!=0).all()
    return d[:len(f),:3]*f[:,None]
o=D(names[0]);keep=np.ones(len(o),bool)
if os.environ.get('WILD'):keep=o[:,2]<=float(os.environ['WILD'])/22
o=o[keep];den=(o[:,1]-o[:,2]).sum();g=np.sort(o[:,1])[::-1];print(f'{(~keep).sum()} of {len(keep)} boards left out; the largest 1, 10, 100 gaps carry',*(f'{100*g[:k].sum()/g.sum():.1f}%' for k in(1,10,100)),f'; noise {100*o[:,2].sum()/o[:,1].sum():.0f}% of all')
if len(names)>1:
    print(f'network,learned_percent,over_{names[1]},ci95');base=D(names[1])[keep]
    for n in names[1:]:
        x=D(n)[keep];d=base[:,0]-x[:,0];print(f'{n},{100*(o[:,1]-x[:,0]).sum()/den:.2f},{100*d.sum()/den:.2f},{196*np.sqrt(((d-d.mean())**2).sum())/den:.2f}')
if os.environ.get('PAIRS'): # PAIRS=old-1:new-1,old-2:new-2: the second less the first, and the mean over the pairs, board by board
    d=[D(q)[keep][:,0]-D(p)[keep][:,0] for p,q in(x.split(':') for x in os.environ['PAIRS'].split(','))];d=-np.mean(d,0);print(f'pairs together {100*d.sum()/den:+.2f} +- {196*np.sqrt(((d-d.mean())**2).sum())/den:.2f} (95%)')
