"""Two pairs' favourite landings played on, from tools/tenpairquarrels.sh: python3 tools/tenpairquarrels.py OUT RESULT.csv KIND...      ERRORS=1: only the errors, without who leads
Perfect tens in percent (the exact chance x 12.25), with the luck of the pieces taken out as in tools/tensturdy.py, times a slope from the other half of the hunts.
b_less_a: how much more B's landing makes than A's, over quarrels, the players averaged. per_hunt: the same times quarrels a hunt, so what B's landings add to a hunt's tens; its error is by hunt (hunts with no quarrel count as none).
'together' has the same number of hunts of each kind. share: b_less_a over the mean of the two landings."""
import sys,glob,csv,os,numpy as np
O,out,kinds=sys.argv[1],sys.argv[2],sys.argv[3:];only=os.environ.get('ERRORS');rows=[];H={}
def side(o,x,n):
    R=list(csv.DictReader(open(f'{o}-{x}.csv')));t=np.fromfile(f'{o}-{x}.trace','<f4').reshape(-1,4);ends=np.flatnonzero(t[:,0]==0);assert len(ends)==len(R)==2*n;a=0;c=[];l=[]
    for r,e in zip(R,ends):
        m=t[a:e];a=e+1;s=np.flatnonzero((m[:,0]>12)&((m[:,1]<1e-5)|(m[:,1]>.02)));c.append(float(r['chance'])*1225);l.append(m[:s[0] if len(s) else None,2].sum(dtype=float)*1225)
    return np.array(c).reshape(n,2),np.array(l).reshape(n,2)
for kind in kinds:
    Q=[];C={};L={};hunts=0;seen=0
    for d in sorted(glob.glob(f'{O}/{kind}-*.done')):
        o=d[:-5];q=list(csv.DictReader(open(o+'.csv')));count=dict(l.split(',')[:2] for l in open(o+'.count') if l[0]!='g');hunts+=int(count['hunts']);seen+=int(count['quarrels']);Q+=q
        if not q:continue
        for f in glob.glob(o+'-*.trace'):
            x=f[len(o)+1:-6];c,l=side(o,x,len(q));C.setdefault(x,[]).append(c);L.setdefault(x,[]).append(l)
    hunt=np.array([int(q['pos'])//100 for q in Q]);half=hunt//2%2==0;left=np.array([int(q['left']) for q in Q]);led=np.array([q['led'] for q in Q]);v=np.array([[float(q[k]) for k in('a_by_a','a_by_b','b_by_a','b_by_b')] for q in Q]);gap=np.log(v[:,0]/np.maximum(v[:,2],1e-9))+np.log(v[:,3]/np.maximum(v[:,1],1e-9));V={}
    for x in C:
        c,l=np.concatenate(C[x]),np.concatenate(L[x]);k={h:np.polyfit(l[half==h].ravel(),c[half==h].ravel(),1)[0] for h in(True,False)};V[x]=c-np.where(half,k[False],k[True])[:,None]*l
    both=sum(V.values())/len(V)
    def row(name,z,on):
        d=(z[on,1]-z[on,0]);_,i=np.unique(hunt[on],return_inverse=True);n=len(d);m=d.mean();s=(np.bincount(i,d-m)**2).sum()**.5/n;w=np.bincount(i,d);a=z[on].mean();p=d.sum()/hunts;ps=((w**2).sum()-hunts*p*p)**.5/hunts
        rows.append([kind,name,hunts,n]+([] if only else ['%.4f'%z[on,0].mean(),'%.4f'%z[on,1].mean(),'%.5f'%m])+['%.5f'%s]+([] if only else ['%.2f'%(m/s),'%.2f'%(100*m/a)])+['%.2f'%(100*s/a)]+([] if only else ['%.6f'%p])+['%.6f'%ps]);return p,ps,a
    all_=np.ones(len(Q),bool);H[kind]=row('all',both,all_)
    for x in V:row(x+' plays on',V[x],all_)
    for n,on in(('led by A',led=='a'),('led by B',led=='b'),('gap to .05',gap<.05),('gap .05 to .2',(gap>=.05)&(gap<.2)),('gap over .2',gap>=.2),('over 60 to come',left>60),('21 to 60',(left>20)&(left<=60)),('9 to 20',left<=20)):
        if on.sum()>50:row(n,both,on)
    print(kind,'hunts',hunts,'quarrels',seen,'of them kept',len(Q))
p=np.mean([h[0] for h in H.values()]);s=sum(h[1]**2 for h in H.values())**.5/len(H);rows.append(['together','all',sum(1 for _ in H),'']+([] if only else ['']*3)+['']+([] if only else ['%.2f'%(p/s),''])+['']+([] if only else ['%.6f'%p])+['%.6f'%s])
h=['kind','part','hunts','quarrels']+([] if only else ['a_landing','b_landing','b_less_a'])+['se']+([] if only else ['errors','share_percent'])+['share_se']+([] if only else ['per_hunt'])+['per_hunt_se'];csv.writer(open(out,'w'),lineterminator='\n').writerows([h]+rows);print(*h)
for r in rows:print(*r)
