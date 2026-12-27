"""The level's push for every hunt (PLAN.md): python3 tools/evenread.py OUT.csv PLAYER=FOLDER...
Folders by tools/pushluck.sh with FEELS=1 DUMPS=1, files <rule>K<level>_<first>. Rule V is the approved design. A hunt's push is the root of what it spent a deal, against its level's.
Marks: no hunt over 110%; hunts that end within 50 deals 95 to 110% together, where there are 20; all together 95 to 105%; 19 in 20 at least 90%.
middle_push: hunts that end after 51 to 90 deals. budget: the mean square a hunt spent, as a share of 98 deals' worth.
unspent: the share of 98 deals' push that's left when a hunt ends. hollow: push in deals where one piece held back is over 80% of it. idle: in deals where the worst piece's chance is within 5% of the best one's."""
import csv,sys,glob,re
import numpy as np
T=np.dtype([('g','i4'),('h','i4'),('k','i4'),('p','f4',7)]);rng=np.random.default_rng(4);out=[]
RULE={'V':'approved design','E':'the same push on each move','BA':'strength, K 5','BB':'strength, K 10','BC':'strength, K 20','BD':'strength, K 40','BE':'strength, C 10%','BF':'strength, C 20%','PA':'purse','PB':'purse, K 10','PC':'purse, K 20','PE':'purse, C 10%','PF':'purse, C 20%'}
def read(F):
    a=np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in F]);A=np.concatenate([np.fromfile(f[:-3]+'feel',T) for f in F]);B=np.concatenate([np.fromfile(f[:-3]+'deals7',T) for f in F]);B=B[B['k']>=0];assert len(A)==len(B)==a[:,3].sum() and (A['k']==B['k']).all()
    p=np.log(np.maximum(A['p'].astype(float),1e-30));y=p-p.mean(1,keepdims=True);z=(y*y).sum(1);b=y[np.arange(len(y)),np.abs(y).argmax(1)];q=B['p'];return a,z/7,(b*b>.8*z)&(b<0),q.min(1)>.95*q.max(1),B['h']
def main():
  for arg in sys.argv[2:]:
    who,D=arg.split('=');names=sorted({re.search(r'/([A-Z]+)K(-?\d+)_',f).groups() for f in glob.glob(D+'/*K*_*.csv')},key=lambda n:(int(n[1]),list(RULE).index(n[0])))
    for r,L in names:
        a,z,hold,idle,h=read(sorted(glob.glob(f'{D}/{r}K{L}_*.csv')));S=.0425*abs(int(L));x=a[:,4]+a[:,11];d=a[:,3]+a[:,10];n=len(a);u=np.sqrt(x/d)/S;e=d<50;l=a[:,5]+a[:,13];t=100*a[:,12]
        ends=np.r_[0,np.cumsum(a[:,3].astype(int))[:-1]];big=np.sqrt(np.maximum(np.maximum.reduceat(z,ends),a[:,11]));i=rng.integers(0,n,(500,n));tot=lambda m:np.sqrt(x[m].sum()/d[m].sum())/S if m.any() else np.nan;left=1-x/(98*S*S)
        m1=u.max()<=1.1;m2=e.sum()<20 or .95<=tot(e)<=1.1;m3=.95<=tot(d>0)<=1.05 and np.percentile(u,5)>=.9;f=lambda v,k=3:'' if v!=v else f'{v:.{k}f}'
        out.append(dict(player=who,rule=RULE[r],level=L,hunts=n,no_hunt_over=int(m1),short_hunts=int(m2),together=int(m3),passes=int(m1 and m2 and m3),push=f(tot(d>0)),push_se=f((np.sqrt(x[i].sum(1)/d[i].sum(1))/S).std()),own_least=f(u.min()),own_5th=f(np.percentile(u,5)),own_median=f(np.median(u)),own_95th=f(np.percentile(u,95)),own_most=f(u.max()),short_n=int(e.sum()),short_push=f(tot(e)),middle_n=int(((d>50)&(d<=90)).sum()),middle_push=f(tot((d>50)&(d<=90))),budget_5th=f(np.percentile(1-left,5)),budget_median=f(np.median(1-left)),budget_95th=f(np.percentile(1-left,95)),one_in_median=f'{np.exp(np.median(l)):.4g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',mean_ln=f(l.mean()),mean_ln_se=f(l.std()/n**.5),tens_percent=f(t.mean(),2),tens_se=f(t.std()/n**.5,2),biggest_median=f(np.median(big),2),biggest_95th=f(np.percentile(big,95),2),biggest=f(big.max(),2),hollow=f(z[hold].sum()/z.sum()),idle=f(z[idle].sum()/z.sum()),last_ten=f(z[h<=13].sum()/z.sum()),deals=f(d.mean(),1),
            **{f'unspent_{lo}_{hi}':f(left[(d>=lo)&(d<=hi)].mean() if ((d>=lo)&(d<=hi)).any() else np.nan) for lo,hi in((1,24),(25,49),(50,74),(75,97),(98,98))}))
  w=csv.DictWriter(open(sys.argv[1],'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
  base={(o['player'],o['level']):float(o['mean_ln']) for o in out if o['rule']==RULE['V']}
  for r in RULE.values():
    R=[o for o in out if o['rule']==r]
    if not R: continue
    fails=[f"{o['player']} {o['level']}:{''.join('123'[i] for i,k in enumerate(('no_hunt_over','short_hunts','together')) if not o[k])}" for o in R if not o['passes']]
    ratio=np.mean([float(o['mean_ln'])/base[o['player'],o['level']] for o in R if (o['player'],o['level']) in base]) if base else np.nan
    print(f"{r:28} cells {len(R)} most {max(float(o['own_most']) for o in R):.3f} mean ln against approved {ratio:.2f} fails {len(fails)}: {', '.join(fails)}")
if __name__=='__main__': main()
