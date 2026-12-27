"""How the dealers share a level's push (PLAN.md, "How the two-network dealer shares its push"): python3 tools/dealershare.py STORED PLAYED WEAK OUT.csv
STORED holds counted/ and weak/ with the approved design (V) and the single network (O), as in the private store. PLAYED and WEAK hold the two-network dealer (U), strong and weaker player, by tools/pushluck.sh on the same hunts.
A hunt's own push is the root of what it spent a deal. All errors by hunt, 1,000 redraws, the same ones for the three dealers."""
import csv,sys,glob
import numpy as np
ST,PL,WK,OUT=sys.argv[1:]
def load(d,n,a): return np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in sorted(glob.glob(f'{d}/{n}_{a}*.csv'))])
def parts(a): return a[:,4]+a[:,11],a[:,3]+a[:,10],a[:,5]+a[:,13],100*a[:,12] # push spent, deals, ln(1 in N), tens
def stats(x,d,i=None):
    if i is not None: x,d=x[i],d[i]
    n=x.shape[-1];u=np.sqrt(x/d);s=np.sort(x,-1)[...,::-1]
    return np.sqrt(x.sum(-1)/d.sum(-1)),np.median(u,-1),s[...,:n//10].sum(-1)/x.sum(-1),np.percentile(u,10,-1)
rng=np.random.default_rng(1);out=[]
for L in(-10,-5,-3,-2,-1,1,2,3,5,10,20):
    S=.0425*abs(L);A=(('approved design',ST+'/counted',ST+'/weak','V'),('single network',ST+'/counted',ST+'/weak','O'),('two networks',PL,WK,'U'));ids=wids=None
    for nm,p,w,t in A:
        a=load(p,f'{t}{L}','127[0-4]');b=load(w,f'{t}{L}','1275')
        if ids is None: ids,wids=a[:,0],b[:,0];i=rng.integers(0,len(a),(1000,len(a)));j=rng.integers(0,len(b),(1000,len(b)))
        assert (a[:,0]==ids).all() and (b[:,0]==wids).all()
        x,d,l,t10=parts(a);wx,wd,wl,_=parts(b);m=stats(x,d);e=[v.std() for v in stats(x,d,i)];wm=stats(wx,wd);we=[v.std() for v in stats(wx,wd,j)]
        out.append(dict(dealer=nm,level=L,hunts=len(a),push_of_level=f'{m[0]/S:.3f}',push_se=f'{e[0]/S:.3f}',middle_hunt_of_level=f'{m[1]/S:.3f}',middle_se=f'{e[1]/S:.3f}',tenth_percentile_hunt_of_level=f'{m[3]/S:.3f}',top_tenth_share=f'{m[2]:.3f}',top_tenth_se=f'{e[2]:.3f}',one_in_median=f'{np.exp(np.median(l)):.4g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',tens_percent=f'{t10.mean():.2f}',deals_mean=f'{d.mean():.1f}',
            weaker_hunts=len(b),weaker_push_of_level=f'{wm[0]/S:.3f}',weaker_push_se=f'{we[0]/S:.3f}',weaker_middle_of_level=f'{wm[1]/S:.3f}',weaker_top_tenth_share=f'{wm[2]:.3f}',weaker_deals_mean=f'{wd.mean():.1f}'))
        r=out[-1];print(f"{L:4} {nm:16} push {r['push_of_level']}±{r['push_se']} middle {r['middle_hunt_of_level']}±{r['middle_se']} p10 {r['tenth_percentile_hunt_of_level']} top {r['top_tenth_share']}±{r['top_tenth_se']} 1in {r['one_in_median']} tail {r['one_in_95th']} tens {r['tens_percent']} | weak push {r['weaker_push_of_level']}±{r['weaker_push_se']} middle {r['weaker_middle_of_level']} top {r['weaker_top_tenth_share']} deals {r['weaker_deals_mean']}")
w=csv.DictWriter(open(OUT,'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
