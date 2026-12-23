"""round_compare.py DIR OUTPREFIX : games with rounded weights against the same games unrounded, and whether their chances come true.
DIR has BITS-GOAL-PART.csv and .npy from tools/goals_final_part.py. Writes OUTPREFIX.csv and OUTPREFIX-chances.csv"""
import numpy as np,csv,glob,sys
d,out=sys.argv[1:];K=['32','16','8','mixed'];S=[];C=[];se=lambda x:x.std(ddof=1)/len(x)**.5
def read(b,g,col):return {int(r['game']):float(r[col]) for f in glob.glob(f'{d}/{b}-{g}-*.csv') for r in csv.DictReader(open(f))}
def mean(x,game):
    u,i=np.unique(game,return_inverse=True);m=x.mean();t=np.bincount(i,x-m);return m,(t*t).sum()**.5/len(x)
D={b:[] for b in K}
for g in range(5,11):
    base={c:read('32',g,c) for c in ('won','exact','made')};k=sorted(base['won'])
    for b in K:
        for c in (('won',) if g<10 else ('won','exact')):
            r=read(b,g,c);assert sorted(r)==k;x=100*np.array([r[i] for i in k]);y=100*np.array([base[c][i] for i in k]);e=x-y
            if c=='won' and g<10:D[b].append(e)
            S.append([b,g if c=='won' else '10, by exact chance',len(k),x.mean(),se(x),e.mean(),se(e),int((e!=0).sum())])
        if g==10:continue
        z=np.concatenate([np.load(f) for f in sorted(glob.glob(f'{d}/{b}-{g}-*.npy'))]);a=z[(z['over']==0)&(z['made']<g)];y=(a['final']>=g)*1.;p=a['says'][:,g-1]
        for lo in range(100,0,-10):
            q=(a['left']>lo-10)&(a['left']<=lo)
            for n in range(-1,10):
                j=q if n<0 else q&(p>=n/10)&(p<(n+1)/10+(n==9))
                if j.sum()<(2 if n<0 else 1000):continue
                m,s=mean(p[j]-y[j],a['game'][j]);ok=abs(m)<=(.02 if n<0 else .03)+2*s
                C.append([b,g,f'{lo-9}-{lo}','all' if n<0 else f'{n/10:.1f}-{n/10+.1:.1f}',int(j.sum()),100*p[j].mean(),100*y[j].mean(),100*m,100*s,ok])
for b in K:e=np.mean(D[b],0);S.append([b,'5 to 9',len(e),'','',e.mean(),se(e),''])
for r in S:print(*[f'{x:.4f}' if isinstance(x,float) else x for x in r])
for b in K:
    c=[r for r in C if r[0]==b];a=[r for r in c if r[3]=='all'];w=max(a,key=lambda r:abs(r[7]));v=max(c,key=lambda r:abs(r[7]))
    print(b,len(c),'checks,',sum(not r[9] for r in c),'miss; mean size over the whole tens',f'{np.mean([abs(r[7]) for r in a]):.3f}','worst ten',w,'worst band',v)
    for r in c:
        if not r[9]:print('  MISS',r)
for h,R,n in(('weights,goal,games,rate,rate_error,difference,error,games_that_differ',S,''),('weights,goal,left,band,boards,says,happens,off,error,passes',C,'-chances')):
    f=csv.writer(open(out+n+'.csv','w'),lineterminator='\n');f.writerow(h.split(','));f.writerows([[f'{x:.4g}' if isinstance(x,float) else x for x in r] for r in R])
