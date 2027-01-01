"""readluck.py DIR TODAYDIR: pieces to ten Tetrises (or Tetrises per 100 pieces at -10, -20), plain averages, ± one standard error over networks and races"""
import glob,os,sys,numpy as np,collections
D,T=sys.argv[1:3];lev=[-20,-10,-5,-2,-1,0,1,2,5,10,20]
def load(pat):
    R=collections.defaultdict(lambda:collections.defaultdict(list))
    for f in glob.glob(pat+'/*'):
        b=os.path.basename(f)
        if b.count(',')!=4 or b.endswith(('.says','.part')):continue
        n,l,p,d,i=b.split(',');R[(p,d,int(l))][n]+=[[float(x) for x in z.split(',')] for z in open(f)]
    return R
t=load(T);r=load(D)
val=lambda a,l:100*a[:,2]/a[:,1] if l<=-10 else a[:,1]
base={}
for l in lev:
    a=np.array(t['today','today',l]['today']);a=a[a[:,0].argsort()];base[l]=(a,val(a,l))
print('level  today            '+'  '.join(f'{x:>34}' for x in('today plays, new deals','new plays, new deals','new plays at once')))
pool=[]
for l in lev:
    a,v=base[l];s=f'{l:4}  {v.mean():7.2f}±{v.std(ddof=1)/len(v)**.5:5.2f} '
    for p in('today','aware','aware0'):
        k=(p,'aware',l)
        if k not in r:s+=f'{"":>36}';continue
        m=[];d=[]
        for n in sorted(r[k]):
            b=np.array(r[k][n]);b=b[b[:,0].argsort()];w=val(b,l);m.append(w.mean());d.append(w-v[:len(w)])
        d=np.array(d);g=d.mean(0);se=np.hypot(g.std(ddof=1)/len(g)**.5,d.mean(1).std(ddof=1)/len(d)**.5);s+=f'  {np.mean(m):7.2f} ({g.mean():+6.2f}±{se:5.2f}) '+'/'.join(f'{x:.1f}' for x in d.mean(1))
        if p=='today' and l in(1,2,5,10,20):pool.append((g.mean(),se))
    print(s)
if pool:print('above 0 together: %+.2f ± %.2f pieces'%(np.mean([x for x,_ in pool]),sum(y*y for _,y in pool)**.5/len(pool)))
if 'x' in sys.argv[3:]:
    for l in lev:
        def c(a):a=np.array(a);return ' '.join(f'{100*a[:,8+2*j+1].sum()/max(1,a[:,8+2*j].sum()):5.1f}% of {int(a[:,8+2*j].sum())}' for j in(0,1)) if a.shape[1]>8 else ''
        print(l,'decides, tops out | today',c(base[l][0]),'| new',c(sum(r['today','aware',l].values(),[])) if l else '')
    S=collections.defaultdict(list)
    for f in glob.glob(D+'/*.says'):
        b=os.path.basename(f).split(',');l=int(b[1])
        for z in open(f):g,n,k,c,a,y=map(float,z.split(','));S[b[2],l,'go '+('1-3' if k<4 else '4-7' if k<8 else '8-10')].append((a,y));S[b[2],l,'coins '+('<50' if c<50 else '<200' if c<200 else '<600' if c<600 else '600+')].append((a,y))
    for p in('today','aware'):
        for l in lev:
            o=[f'{k[2]} {np.mean([x for x,_ in v]):.0f}/{np.mean([y for _,y in v]):.0f}' for k,v in sorted(S.items()) if k[0]==p and k[1]==l and len(v)>=500]
            if o:print('says/came',p,l,'; '.join(o))
