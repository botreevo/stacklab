"""How low a hunt's chance ever fell by the player's own network (12 or more to come), and what such hunts still made."""
import numpy as np,csv,sys
O=sys.argv[1];C={}
for n in ('lesson-903','net-918','net-928','net-912','net-922'):
    low=[];end=[];when=[];base=[]
    for f in range(50000000,50020000,250):
        t=np.fromfile(f'{O}/{n}-{f}.trace','<f4').reshape(-1,4);e=np.flatnonzero(t[:,0]==0);R=list(csv.DictReader(open(f'{O}/{n}-{f}.csv')));a=0
        for r,z in zip(R,e):
            m=t[a:z];a=z+1;m=m[m[:,0]>12];end.append(float(r['chance'])*1225);low.append(m[:,1].min() if len(m) else 1);when.append(m[m[:,1].argmin(),0] if len(m) else 0)
    C[n]=np.array(end);low=np.array(low);end=np.array(end);when=np.array(when);print(n,'%.4f'%end.mean(),t[0],R[0])
    edges=[0,1e-9,1e-7,1e-6,1e-5,3e-5,1e-4,3e-4,5e-4,1e-3,1]
    for a,b in zip(edges,edges[1:]):
        k=(low>=a)&(low<b);print(f'   lowest {a:g}-{b:g}: {100*k.mean():6.2f}% of hunts, {100*end[k].sum()/end.sum():6.3f}% of the tens, {end[k].mean() if k.any() else 0:.4f}% each')
b=C['lesson-903']
for n,c in C.items():print(n,'same score as today on',(c==b).mean(),'both nought',((c==0)&(b==0)).mean())
