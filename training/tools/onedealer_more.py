"""The one dealer's other tables: python3 tools/onedealer_more.py WORK OUTDIR
per hunt (how a level's push is shared out between hunts), the weaker player (WORK/weak) and the prices tried (WORK/n7p*, t*; made by tools/pushluck.sh)"""
import csv,sys,glob,re
import numpy as np
D,OUT=sys.argv[1]+'/',sys.argv[2]+'/one-dealer-'
def load(p): return np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in sorted(glob.glob(D+p))])
def parts(a): return 100*a[:,12],a[:,5]+a[:,13],a[:,4]+a[:,11],a[:,3]+a[:,10] # tens, ln(1 in N), push spent, deals
def save(n,R):
    w=csv.DictWriter(open(OUT+n+'.csv','w'),R[0],lineterminator='\n');w.writeheader();w.writerows(R)
def summary(a,L):
    t,l,x,d=parts(a);n=len(x);S=.0425*abs(L);u=(x.sum()/d.sum())**.5
    return dict(hunts=n,push_of_set=f'{u/S:.3f}',push_of_set_se=f'{(x-u*u*d).std()/n**.5/d.mean()/(2*u)/S:.3f}',one_in_median=f'{np.exp(np.median(l)):.4g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',tens_percent=f'{t.mean():.2f}',tens_se=f'{t.std()/n**.5:.2f}',deals_mean=f'{d.mean():.1f}')
RULE={'V':'approved design','O':'one dealer'};R=[]
for L in(-10,-7,-5,-3,-2,-1,-.5,.5,1,2,3,5,7,10,20):
    for r in 'VO':
        t,l,x,d=parts(load(f'{r}{L:g}_127[0-4]*.csv'));u=np.sqrt(x/d);s=np.sort(x)[::-1];n=len(x)
        R.append(dict(rule=RULE[r],level=L,hunts=n,set_push=f'{.0425*abs(L):.4f}',**{f'own_push_{p}':f'{v:.4f}' for p,v in zip(('5th','25th','median','75th','95th','99th'),np.percentile(u,[5,25,50,75,95,99]))},push_in_top_hundredth=f'{s[:n//100].sum()/s.sum():.3f}',push_in_top_tenth=f'{s[:n//10].sum()/s.sum():.3f}'))
save('per-hunt',R)
save('weaker-player',[dict(rule=RULE[r],level=L,**summary(load(f'weak/{r}{L}_1275*.csv'),L)) for L in(-10,-5,-3,-2,-1,1,2,3,5,10,20) for r in 'VO'])
R=[]
for f in sorted({re.sub(r'_\d+\.csv$','',f[len(D):]) for f in glob.glob(D+'n7p*_*.csv')+glob.glob(D+'t[0-9]*_*.csv')}):
    m=re.fullmatch(r'(?:n7p|t)([\d.]+)(?:,([\d.]+))?m([\d.]+)L(-?[\d.]+)',f)
    if m and float(m[4])>0: L=float(m[4]);R.append(dict(level=f'{L:g}',price=m[1],share_of_price_by_chance=m[2] or 0,purse_root_times_own=m[3],**summary(load(f+'_61*.csv'),L)))
R.sort(key=lambda r:(float(r['level']),float(r['share_of_price_by_chance']),float(r['price'])));save('prices',R)
