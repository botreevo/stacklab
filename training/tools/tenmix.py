"""The error left by networks and their averages on the judged landings: python3 tools/tenmix.py WORK/p VALUES_DIR [OUT.csv] [--without a,b]     PLAN.md, "Averaging several networks' values for perfect tens".
VALUES_DIR has NAME.f32 from src/tenmix.c, three float32 a landing. A mix is the mean of the logs. Slope and error as in tools/tenloss.py (looks), over the good landings, those today's player looks at that are within 10% of its best two ahead (ALL=1: over all judged). Errors: files resampled, the same for all, and paired against BASE (d1)."""
import csv,glob,itertools,os,sys
import numpy as np
argv=sys.argv;V=argv[2];OUT=argv[3] if len(argv)>3 else None;sys.argv=[argv[0],argv[1]]
exec(open(__file__.replace('tenmix','tenloss')).read().split("for S in P.values():\n    for p in S:\n        if p['k']>1:p['z']")[0])
BASE=os.environ.get('BASE','d1');names=sorted(os.path.basename(f)[:-4] for f in glob.glob(V+'/*.f32'));X={n:np.fromfile(f'{V}/{n}.f32','<f4').reshape(-1,3) for n in names}
# landings are in the order of positions.csv, which is that of the sorted part names
J=[];at=0
for f in sorted(glob.glob(argv[1]+'/*-*.csv')):
    a,i=map(int,re.findall(r'(\d+)-(\d+)\.csv',f)[0])
    for p in P[a]:
        if p['file']==i and p['k']>1:p['at']=at;p['a']=a;at+=p['k'];p['good']=(p['three']>0)&(p['five']>0) if not os.environ.get('ALL') else p['k']*[True];p['good']=np.array(p['good']);J.append(p)
assert all(len(x)==at for x in X.values()),(at,{n:len(x) for n,x in X.items()})
for n in names:
    x=X[n];g=np.concatenate([[i==p['pick'] for i in range(p['k'])] for p in J]);print(n,'well: chosen boards worth more than their mirror image in %.1f%%; mean ln %.2f'%(100*np.mean(x[g,0]>x[g,1]),np.log(np.maximum(x[g,0],1e-12)/np.maximum(x[g,1],1e-12)).mean()))
J=[p for p in J if p['good'].sum()>1]
def prepare(which,col): # per position: numbers whose sums over files give slope and error
    v=np.exp(np.mean([np.log(np.maximum(X[n][:,col],1e-12)) for n in which],0));T={}
    for q in 'SF':
        rows=[]
        for p in J:
            ok=p['good'];u=v[p['at']:p['at']+p['k']][ok];u=u/u.mean();y=p[q][ok];w=p['s']/p['take'];g=y.shape[1];r=y-y.mean(0);t=r.sum(1);c=u-1;j=int(np.argmax(u));m=y.mean(1)
            rows.append((p['a'],p['file'],w*(c@y.mean(1)),w*(c@c),w*((t@t)-(r*r).sum())/(g*(g-1)),w*(len(u)-1),w*(m[j]-p[q][p['pick']].mean())))
        T[q]=np.array(rows)
    return T
keys=sorted({(p['a'],p['file']) for p in J});ix={k:i for i,k in enumerate(keys)};W={a:A[a][1]/sum(p['v']/p['take'] for p in P[a]) for a in P}
def table(T): # by file: error's parts, and what the picks gain in % of all tens
    o=np.zeros((len(keys),5))
    for r in T:i=ix[int(r[0]),int(r[1])];o[i]+=(*r[2:6],100*W[int(r[0])]*r[6])
    return o
def answer(o):c=o[:,0].sum()/o[:,1].sum();e=(o[:,2].sum()-2*c*o[:,0].sum()+c*c*o[:,1].sum())/o[:,3].sum();return c,100*np.sign(e)*abs(e)**.5,o[:,4].sum()
R=np.random.default_rng(1);draws=[np.concatenate([[i for i in range(len(keys)) if keys[i][0]==a] for a in [a]])for a in P];B=[np.concatenate([R.choice(d,len(d)) for d in draws]) for _ in range(200)]
mixes=[c for k in range(1,len(names)+1) for c in itertools.combinations(names,k)] if len(names)<8 else [c for k in(1,2,3,4,len(names)) for c in itertools.combinations(names,k)]
rows=[]
for col,what in((0,'its value'),(2,'one piece further on')):
    base={q:(lambda o:(answer(o),[answer(o[b]) for b in B]))(table(t)) for q,t in prepare((BASE,),col).items()}
    for c in mixes:
        z=[what,'+'.join(c),len(c)]
        for q,t in prepare(c,col).items():
            o=table(t);r=answer(o);b=[answer(o[i]) for i in B];b0=base[q]
            z+=['%.3f'%r[0],'%.3f'%r[1],'%.3f'%(r[1]-b0[0][1]),'%.3f'%np.std([x[1]-y[1] for x,y in zip(b,b0[1])]),'%.2f'%(r[2]-b0[0][2]),'%.2f'%np.std([x[2]-y[2] for x,y in zip(b,b0[1])])]
        rows.append(z)
head=['looks','networks','how many']+[f'{h} ({j})' for j in('short','full') for h in('slope','error %','less '+BASE,'+-','picks gain over '+BASE,'+-')]
rows.sort(key=lambda z:(z[0],float(z[4])))
if OUT:csv.writer(open(OUT,'w'),lineterminator='\n').writerows([head]+rows)
print(*head,sep=' | ')
for w in('its value','one piece further on'):
    r=[z for z in rows if z[0]==w]
    for z in r[:12]+[z for z in r[12:] if z[2]==1]:print(*z,sep=' | ')
