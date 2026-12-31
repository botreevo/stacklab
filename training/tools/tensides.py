"""Does a player that knows both sides dither? (PLAN.md, "Know both sides")   python3 tools/tensides.py SIDES.csv...     from src/tensides.c. Games by the side taken first and by how often it changed: how many, and the tens they make, exact at the end, ± one standard error. Not the luck out: which games change sides depends on their pieces, so this describes them and doesn't show what changing costs."""
import csv,sys,numpy as np
R=[r for f in sys.argv[1:] for r in csv.DictReader(open(f))];c=np.array([1225*float(r['chance']) for r in R]);g=lambda k:np.array([int(r[k]) for r in R])
side,last,ch,fl,ok=map(g,('side','last','changes','flips','followed'));print(len(R),'games,',(ok==0).sum(),'lost their way')
def p(n,q):print(f'{n:44}{q.sum():7} games {100*q.mean():5.1f}%  tens {c[q].mean():.3f} ± {c[q].std()/max(q.sum(),1)**.5:.3f}%')if q.any() else None
p('all',side>=0);p('never took a side',side==0)
for s,n in((1,'left'),(2,'right')):p(f'first {n}',side==s);p(f'  and ended {n}',(side==s)&(last==s));p('  and ended on the other',(side==s)&(last!=s))
for k in(0,1):p(f'changed {k} times',(side>0)&(ch==k))
p('changed twice or more',ch>1)
for a,b in((0,0),(1,1),(2,3),(4,99)):p(f"the network's word changed {a} to {b} times",(side>0)&(fl>=a)&(fl<=b))
