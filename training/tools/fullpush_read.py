"""Reads the final count: python3 tools/fullpush_read.py WORK    WORK holds V (approved design) and U (full push) files made by tools/pushluck.sh"""
import csv,sys,glob
import numpy as np
D=sys.argv[1]+"/"
def load(n): return np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in sorted(glob.glob(D+n+'_[0-9]*.csv'))])
def row(a):
    t=100*a[:,12];l=a[:,5]+a[:,13];kl=a[:,6]+a[:,13];there=a[:,10]
    push=((a[:,4]+a[:,11]).sum()/(a[:,3]+there).sum())**.5
    return t,l,kl,push
rng=np.random.default_rng(1);out=[]
for L in(-5,-2,-1,1,2,5,10,20):
    A=load(f'V{L}');B=load(f'U{L}');assert len(A)==len(B) and (A[:,0]==B[:,0]).all();S=.0425*abs(L);med={}
    n=len(A);i=rng.integers(0,n,(2000,n))
    for nm,a in(('approved design',A),('full push',B)):
        t,l,kl,u=row(a);x2=a[:,4]+a[:,11];d=a[:,3]+a[:,10];r=(x2-u*u*d);use=r.std()/n**.5/d.mean()/(2*u);m=np.exp(np.median(l));mb=np.exp(np.median(l[i],1));med[nm]=mb;dt=t-100*A[:,12]
        q=dict(rule=nm,level=L,hunts=n,push=f'{u:.4f}',push_se=f'{use:.4f}',push_of_set=f'{u/S:.3f}',one_in_median=f'{m:.4g}',one_in_median_se=f'{mb.std():.2g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',mean_ln_one_in=f'{l.mean():.3f}',mean_ln_se=f'{l.std()/n**.5:.3f}',tens_percent=f'{t.mean():.2f}',se=f'{t.std()/n**.5:.2f}',less_approved=f'{dt.mean():.2f}' if a is B else '',less_approved_se=f'{dt.std()/n**.5:.2f}' if a is B else '',best_piece_odds_median=f'{np.median(a[:,14]):.3f}');out.append(q);print(*[f'{v}' for v in q.values()],sep=' | ')
    d=med['full push']-med['approved design'];print('   median difference',f"{np.median(np.exp(0)) and d.mean():.3g} ± {d.std():.2g}")
w=csv.DictWriter(open(D+'final.csv','w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
