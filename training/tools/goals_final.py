"""judge.py DIR OUTPREFIX : the finish line of PLAN.md ("Finished means") for goals 1 to 9"""
import numpy as np,csv,glob,sys,math
d,out=sys.argv[1:3];O={}
for f in glob.glob(d+'/ord-*.csv'):
    for r in csv.DictReader(open(f)):O[int(r['game'])]=int(r['tetrises'])
def mean(x,game): # error by game
    u,i=np.unique(game,return_inverse=True);m=x.mean();t=np.bincount(i,x-m);return m,math.sqrt((t*t).sum())/len(x)
S=[];C=[];F=[];miss=0
for g in range(1,10):
    fs=glob.glob(f'{d}/{g}-*.csv')
    if not fs:continue
    won={int(r['game']):int(r['won']) for f in fs for r in csv.DictReader(open(f))};k=sorted(won);w=np.array([won[x] for x in k]);o=np.array([O[x]>=g for x in k])*1.;e=(w-o);m=e.mean();s=e.std()/len(e)**.5
    ok=m>=-2*s and s<=.003;miss+=not ok;S.append([g,len(k),100*w.mean(),100*w.std()/len(w)**.5,100*o.mean(),100*m,100*s,ok]);print(f'goal {g}: {len(k)} games, makes it {100*w.mean():.2f}%, ordinary {100*o.mean():.2f}%, difference {100*m:+.2f} ± {100*s:.2f}','' if ok else 'MISS')
    cut=min(k)+(len(k) if g>2 else max(1,len(k)//4));z=np.concatenate([np.load(f[:-4]+'.npy') for f in fs]);a=z[(z['over']==0)&(z['made']<g)];y=(a['final']>=g)*1.;p=a['says'][:,g-1]
    for lo in range(100,0,-10):
        q=(a['left']>lo-10)&(a['left']<=lo)
        if q.sum()<2:continue
        m,s=mean(p[q]-y[q],a['game'][q]);m0=mean(a['own'][q]-y[q],a['game'][q])[0];ok=abs(m)<=.02+2*s;miss+=not ok;C.append([g,f'{lo-9}-{lo}','all',int(q.sum()),100*p[q].mean(),100*y[q].mean(),100*m,100*s,100*m0,ok])
        if not ok:print(f'  goal {g} left {lo-9}-{lo}: says {100*p[q].mean():.1f} happens {100*y[q].mean():.1f}, {100*m:+.1f} ± {100*s:.1f} MISS')
        for b in range(10):
            j=q&(p>=b/10)&(p<(b+1)/10+(b==9))
            if j.sum()<1000:continue
            m,s=mean(p[j]-y[j],a['game'][j]);ok=abs(m)<=.03+2*s;miss+=not ok;C.append([g,f'{lo-9}-{lo}',f'{b/10:.1f}-{b/10+.1:.1f}',int(j.sum()),100*p[j].mean(),100*y[j].mean(),100*m,100*s,'',ok])
            if not ok:print(f'  goal {g} left {lo-9}-{lo} band {b/10:.1f}: says {100*p[j].mean():.1f} happens {100*y[j].mean():.1f}, {100*m:+.1f} ± {100*s:.1f} MISS')
        # every final count, settled boards too
        q=(z['game']%5==0)&(z['game']<cut)&(z['left']>lo-10)&(z['left']<=lo)
        for f in range(1,10):
            m,s=mean(z['says'][q,f-1]-(z['final'][q]>=f),z['game'][q]);F.append([g,f'{lo-9}-{lo}',f,int(q.sum()),100*z['says'][q,f-1].mean(),100*(z['final'][q]>=f).mean(),100*m,100*s])
print('worst final count, points:',*max(F,key=lambda r:abs(r[6])));print('misses',miss)
for n,h,R in(('strength','goal,games,rate,rate_error,ordinary,difference,error,passes',S),('chances','goal,left,band,boards,says,happens,off,error,network_alone_off,passes',C),('counts','goal,left,count_or_more,boards,says,happens,off,error',F)):
    w=csv.writer(open(f'{out}-{n}.csv','w'),lineterminator='\n');w.writerow(h.split(','));w.writerows([[f'{x:.4g}' if isinstance(x,float) else x for x in r] for r in R])
