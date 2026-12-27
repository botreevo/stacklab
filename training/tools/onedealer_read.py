"""Reads the one dealer's count: python3 tools/onedealer_read.py WORK OUT.csv    WORK holds V (approved design) and O (one dealer) files made by tools/pushluck.sh on the same hunts, 1,270,000 to 1,274,999; older files there are left out"""
import csv,sys,glob
import numpy as np
D=sys.argv[1]+"/"
def load(n): return np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in sorted(glob.glob(D+n+'_127[0-4]*.csv'))])
def parts(a): return 100*a[:,12],a[:,5]+a[:,13],a[:,4]+a[:,11],a[:,3]+a[:,10] # tens, ln(1 in N), push spent, deals
rng=np.random.default_rng(1);out=[]
for L in(-10,-7,-5,-3,-2,-1,-.5,.5,1,2,3,5,7,10,20):
    A=load(f'V{L:g}');B=load(f'O{L:g}');n=len(A);assert n==len(B) and (A[:,0]==B[:,0]).all();i=rng.integers(0,n,(2000,n));S=.0425*abs(L);boot={};q={}
    for nm,a in(('approved design',A),('one dealer',B)):
        t,l,x,d=parts(a);u=(x.sum()/d.sum())**.5;mb=np.exp(np.median(l[i],1));tb=np.exp(np.percentile(l[i],95,axis=1));boot[nm]=mb,tb;m=np.exp(np.median(l));p=np.exp(np.percentile(l,95));q[nm]=m,p,u/S;dt=t-100*A[:,12];s=np.sort(x)[::-1]
        out.append(dict(rule=nm,level=L,hunts=n,push=f'{u:.4f}',push_of_set=f'{u/S:.4f}',push_of_set_se=f'{(x-u*u*d).std()/n**.5/d.mean()/(2*u)/S:.4f}',one_in_median=f'{m:.4g}',one_in_median_se=f'{mb.std():.2g}',one_in_95th=f'{p:.4g}',one_in_95th_se=f'{tb.std():.2g}',mean_ln_one_in=f'{l.mean():.3f}',tens_percent=f'{t.mean():.2f}',tens_se=f'{t.std()/n**.5:.2f}',less_approved=f'{dt.mean():.2f}' if a is B else '',less_approved_se=f'{dt.std()/n**.5:.2f}' if a is B else '',best_piece_odds_median=f'{np.median(a[:,14]):.3f}',deals_mean=f'{d.mean():.1f}',push_in_top_tenth_of_hunts=f'{s[:n//10].sum()/s.sum():.3f}'))
    (m0,p0,_),(m1,p1,r)=q['approved design'],q['one dealer'];b0,b1=boot['approved design'],boot['one dealer'];se=(b1[0]-b0[0]).std();rt=(b1[1]/b0[1]).std();e=float(out[-1]['push_of_set_se'])
    push=abs(r-1)<=.03 or (abs(L)==.5 and abs(r-1)<=2*e)
    print(f"{L:5g} n {n} push {r:.4f}±{e:.4f} {'ok  ' if push else 'MISS'} | typical {m0:.4g} > {m1:.4g} (diff {m1-m0:.3g}±{se:.2g}) {'ok  ' if m1-m0<=se else 'MISS'} | tail {p0:.4g} > {p1:.4g} = x{p1/p0:.2f}±{rt:.2f} {'ok  ' if p1<=1.25*p0 else 'MISS'} | tens {out[-2]['tens_percent']} > {out[-1]['tens_percent']} ({out[-1]['less_approved']}±{out[-1]['less_approved_se']}) | deals {out[-2]['deals_mean']} > {out[-1]['deals_mean']} | best {out[-2]['best_piece_odds_median']} > {out[-1]['best_piece_odds_median']} | push in top tenth {out[-2]['push_in_top_tenth_of_hunts']} > {out[-1]['push_in_top_tenth_of_hunts']}")
w=csv.DictWriter(open(sys.argv[2],'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
