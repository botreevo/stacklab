"""The level's push for every hunt (PLAN.md): python3 tools/evenread.py OUT.csv PLAYER=FOLDER...
Folders by tools/pushluck.sh with FEELS=1 DUMPS=1, files <rule>K<level>_<first>. Rule V is the approved design. A hunt's push is the root of what it spent a deal, against its level's.
Marks, as fixed 27 December (new_*): 1, no hunt spends over 110% (as a root) of 98 deals' worth; 2, hunts that reach the end, all 98 deals, 95 to 105% together and 19 in 20 at least 90%, where there are 20.
The first marks (no_hunt_over, short_hunts, together), by the deal, are still read: no hunt over 110%; hunts that end within 50 deals 95 to 110% together, where there are 20; all together 95 to 105%; 19 in 20 at least 90%.
middle_push: hunts that end after 51 to 90 deals. budget: the mean square a hunt spent, as a share of 98 deals' worth.
unspent: the share of 98 deals' push that's left when a hunt ends. hollow: push in deals where one piece held back is over 80% of it. idle: in deals where the worst piece's chance is within 5% of the best one's.
The pick: score, a rule's log odds of a ten, ln((tens + .5) / (hunts - tens + .5)), less that of the same push on each move, turned round below 0, averaged over levels, the strong player only. Mark 2 counts for the strong player only too. Error by drawing the hunts again, the same ones for every rule."""
import csv,sys,glob,re
import numpy as np
T=np.dtype([('g','i4'),('h','i4'),('k','i4'),('p','f4',7)]);rng=np.random.default_rng(4);out=[];TENS={}
RULE={'V':'approved design','E':'the same push on each move','BA':'strength, K 5','BB':'strength, K 10','BC':'strength, K 20','BD':'strength, K 40','BE':'strength, C 10%','BF':'strength, C 20%','PA':'purse','PB':'purse, K 10','PC':'purse, K 20','PE':'purse, C 10%','PF':'purse, C 20%','T':'the best solve'}
def read(F):
    a=np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in F]);A=np.concatenate([np.fromfile(f[:-3]+'feel',T) for f in F]);B=np.concatenate([np.fromfile(f[:-3]+'deals7',T) for f in F]);B=B[B['k']>=0];assert len(A)==len(B)==a[:,3].sum() and (A['k']==B['k']).all()
    p=np.log(np.maximum(A['p'].astype(float),1e-30));y=p-p.mean(1,keepdims=True);z=(y*y).sum(1);b=y[np.arange(len(y)),np.abs(y).argmax(1)];q=B['p'];return a,z/7,(b*b>.8*z)&(b<0),q.min(1)>.95*q.max(1),B['h']
def main():
  for arg in sys.argv[2:]:
    who,D=arg.split('=');names=sorted({re.search(r'/([A-Z]+)K(-?\d+)_',f).groups() for f in glob.glob(D+'/*K*_*.csv')},key=lambda n:(int(n[1]),list(RULE).index(n[0])))
    for r,L in names:
        a,z,hold,idle,h=read(sorted(glob.glob(f'{D}/{r}K{L}_*.csv')));S=.0425*abs(int(L));x=a[:,4]+a[:,11];d=a[:,3]+a[:,10];n=len(a);u=np.sqrt(x/d)/S;e=d<50;l=a[:,5]+a[:,13];t=100*a[:,12];TENS[who,int(L),r]=a[np.argsort(a[:,0]),12]
        ends=np.r_[0,np.cumsum(a[:,3].astype(int))[:-1]];big=np.sqrt(np.maximum(np.maximum.reduceat(z,ends),a[:,11]));i=rng.integers(0,n,(500,n));tot=lambda m:np.sqrt(x[m].sum()/d[m].sum())/S if m.any() else np.nan;left=1-x/(98*S*S)
        full=u*np.sqrt(d/98);w=d>=98;n1=full.max()<=1.1;n2=w.sum()<20 or (.95<=tot(w)<=1.05 and np.percentile(u[w],5)>=.9);pc=lambda m,q,k=u:np.percentile(k[m],q) if m.any() else np.nan;m1=u.max()<=1.1;m2=e.sum()<20 or .95<=tot(e)<=1.1;m3=.95<=tot(d>0)<=1.05 and np.percentile(u,5)>=.9;f=lambda v,k=3:'' if v!=v else f'{v:.{k}f}'
        out.append(dict(player=who,rule=RULE[r],level=L,hunts=n,new_budget=int(n1),new_end=int(n2),new_passes=int(n1 and (n2 or who!='strong')),full_most=f(full.max()),end_n=int(w.sum()),end_push=f(tot(w)),end_5th=f(pc(w,5)),end_median=f(pc(w,50)),end_95th=f(pc(w,95)),end_ln_median=f(np.median(l[w]) if w.any() else np.nan,2),end_tens=f(t[w].mean() if w.any() else np.nan,1),early_push=f(tot(~w)),early_5th=f(pc(~w,5)),early_median=f(pc(~w,50)),early_95th=f(pc(~w,95)),early_budget_median=f(pc(~w,50,1-left)),early_ln_median=f(np.median(l[~w]) if (~w).any() else np.nan,2),no_hunt_over=int(m1),short_hunts=int(m2),together=int(m3),passes=int(m1 and m2 and m3),push=f(tot(d>0)),push_se=f((np.sqrt(x[i].sum(1)/d[i].sum(1))/S).std()),own_least=f(u.min()),own_5th=f(np.percentile(u,5)),own_median=f(np.median(u)),own_95th=f(np.percentile(u,95)),own_most=f(u.max()),short_n=int(e.sum()),short_push=f(tot(e)),middle_n=int(((d>50)&(d<=90)).sum()),middle_push=f(tot((d>50)&(d<=90))),budget_5th=f(np.percentile(1-left,5)),budget_median=f(np.median(1-left)),budget_95th=f(np.percentile(1-left,95)),one_in_median=f'{np.exp(np.median(l)):.4g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',mean_ln=f(l.mean()),mean_ln_se=f(l.std()/n**.5),tens_percent=f(t.mean(),2),tens_se=f(t.std()/n**.5,2),biggest_median=f(np.median(big),2),biggest_95th=f(np.percentile(big,95),2),biggest=f(big.max(),2),hollow=f(z[hold].sum()/z.sum()),idle=f(z[idle].sum()/z.sum()),last_ten=f(z[h<=13].sum()/z.sum()),deals=f(d.mean(),1),
            **{f'unspent_{lo}_{hi}':f(left[(d>=lo)&(d<=hi)].mean() if ((d>=lo)&(d<=hi)).any() else np.nan) for lo,hi in((1,24),(25,49),(50,74),(75,97),(98,98))}))
  w=csv.DictWriter(open(sys.argv[1],'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
  base={(o['player'],o['level']):float(o['mean_ln']) for o in out if o['rule']==RULE['V']}
  for r in RULE.values():
    R=[o for o in out if o['rule']==r]
    if not R: continue
    new=[f"{o['player']} {o['level']}:{''.join('12'[i] for i,k in enumerate(('new_budget','new_end')) if not o[k] and (i==0 or o['player']=='strong'))}" for o in R if not o['new_passes']]
    fails=[f"{o['player']} {o['level']}:{''.join('123'[i] for i,k in enumerate(('no_hunt_over','short_hunts','together')) if not o[k])}" for o in R if not o['passes']]
    ratio=np.mean([float(o['mean_ln'])/base[o['player'],o['level']] for o in R if (o['player'],o['level']) in base]) if base else np.nan
    print(f"{r:28} cells {len(R)} most, by the deal {max(float(o['own_most']) for o in R):.3f}, of the budget {max(float(o['full_most']) for o in R):.3f} mean ln against approved {ratio:.2f}\n    new marks, fails {len(new)}: {', '.join(new)}\n    first marks, fails {len(fails)}: {', '.join(fails)}")
  pick({r for r in RULE if any(o['rule']==RULE[r] for o in out) and all(o['new_passes'] for o in out if o['rule']==RULE[r])})
def pick(good,B=2000):
  cells=sorted({k[:2] for k in TENS if k[0]=='strong'});rules=[r for r in RULE if all((*c,r) in TENS for c in cells)]
  if 'E' not in rules: return
  s={r:np.zeros(B+1) for r in rules}
  for c in cells:
    n=min(len(TENS[(*c,r)]) for r in rules);w=np.vstack([np.ones(n),rng.multinomial(n,np.full(n,1/n),B)]);lo={}
    for r in rules: k=w@TENS[(*c,r)][:n];lo[r]=np.log((k+.5)/(n-k+.5))
    for r in rules: s[r]+=(lo[r]-lo['E'])*np.sign(c[1])/len(cells)
  print(f'score over {len(cells)} levels, strong player, less the same push on each move')
  for r in rules: print(f"  {RULE[r]:28}{s[r][0]:+.3f} +- {s[r][1:].std():.3f}{'  meets the marks' if r in good else ''}")
  for f in 'BP':
    R=[r for r in rules if r[0]==f and r in good]
    if not R: print(f'family {f}: none meets the marks');continue
    b=max(R,key=lambda r:s[r][0]);near=[r for r in R if r==b or s[b][0]-s[r][0]<(s[b]-s[r])[1:].std()];simple=lambda r:(0 if r=='PA' else 1 if RULE[r].find(' C ')>0 else 2,-s[r][0]);print(f"family {f}: most {RULE[b]}; within its error {[RULE[r] for r in near]}; pick {RULE[min(near,key=simple)]}")
if __name__=='__main__': main()
