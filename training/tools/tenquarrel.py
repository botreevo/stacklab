# Two networks' early favourites played on, from tools/tenquarrel.sh: python3 tools/tenquarrel.py OUT      ERRORS=1: only the errors, for choosing how many without seeing who leads
# Perfect tens in percent (the exact chance x 12.25), with the luck of the pieces taken out as in tools/tensturdy.py: not counted from the first move with over 12 to come whose board has a chance under 1e-5 or over .02, and times a slope from the other half of the hunts.
# A less B is over quarrels, with the standard error by hunt, as a hunt can have several. share: the difference over the mean of the two.
import sys,glob,csv,os,re,numpy as np
O=sys.argv[1];only=os.environ.get('ERRORS');Q=[];V={x:[] for x in'AB'};L={x:[] for x in'AB'}
for d in sorted(glob.glob(O+'/*.done')):
    o=d[:-5];q=list(csv.DictReader(open(o+'.csv')));Q+=q
    for x in'AB':
        R=list(csv.DictReader(open(f'{o}-{x}.csv')));t=np.fromfile(f'{o}-{x}.trace','<f4').reshape(-1,4);ends=np.flatnonzero(t[:,0]==0);assert len(ends)==len(R);a=0;c=[];l=[]
        for r,e in zip(R,ends):
            m=t[a:e];a=e+1;s=np.flatnonzero((m[:,0]>12)&((m[:,1]<1e-5)|(m[:,1]>.02)));c.append(float(r['chance'])*1225);l.append(m[:s[0] if len(s) else None,2].sum(dtype=float)*1225)
        V[x].append(np.array(c).reshape(len(q),2,-1));L[x].append(np.array(l).reshape(len(q),2,-1))
hunt=np.array([int(q['pos'])//100 for q in Q]);led=np.array([q['led'] for q in Q]);left=np.array([int(q['left']) for q in Q]);half=hunt//2%2==0;out={}
for x in'AB':
    c,l=np.concatenate(V[x]),np.concatenate(L[x]);k={h:np.polyfit(l[half==h].ravel(),c[half==h].ravel(),1)[0] for h in(True,False)};out[x]=(c-np.where(half,k[False],k[True])[:,None,None]*l).mean(2)
if not only:print('what,quarrels,hunts,A_landing,B_landing,A_less_B,se,errors,share_percent,share_se')
def row(name,v,on):
    v=v[on];_,i=np.unique(hunt[on],return_inverse=True);d=v[:,0]-v[:,1];n=len(d);m=d.mean();g=np.bincount(i,d-m);s=(g@g)**.5/n;a=v.mean()
    print(f'{name}: {n} quarrels, mean {a:.4f}, se {s:.5f}, {100*s/a:.2f}% of it' if only else f'{name},{n},{i.max()+1},{v[:,0].mean():.4f},{v[:,1].mean():.4f},{m:.5f},{s:.5f},{m/s:.2f},{100*m/a:.2f},{100*s/a:.2f}')
all_=np.ones(len(Q),bool);both=(out['A']+out['B'])/2;row('all, both playing on',both,all_)
row("A plays on",out['A'],all_);row("B plays on",out['B'],all_)
for n,on in(('hunts led by A',led=='a'),('hunts led by B',led=='b'),('pieces 1 to 15',left>=85),('pieces 16 to 30',(left<85)&(left>=70)),('pieces 31 to 45',left<70)):row(n,both,on)
