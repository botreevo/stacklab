#!/usr/bin/env python3
"""Do two judges name the same side of the close pairs? usage: closeagree.py FIRST.csv SECOND.csv   both by tools/closepairs.py with BY=, on the same pairs
The mark (PLAN.md, "Step 0 is done"): of the pairs clear by three errors for the first, the second prefers the same side in at least 80%."""
import csv,sys,math,numpy as np
A,B=({r['name']:r for r in csv.DictReader(open(f))} for f in sys.argv[1:3]);N=[n for n in A if n in B];g=lambda D,c:np.array([float(D[n][c]) for n in N])
kind=np.array([A[n]['kind'] for n in N]);a,ae,b,be=g(A,'diff'),g(A,'error'),g(B,'diff'),g(B,'error')
print(len(N),'pairs with both judges')
def share(i):
    n=i.sum()
    if not n:return 'none'
    k=((a>0)==(b>0))[i].sum();p=k/n;z=1.96;m=(p+z*z/2/n)/(1+z*z/n);w=z*math.sqrt(p*(1-p)/n+z*z/4/n/n)/(1+z*z/n)
    # if both judges had the same true gaps, how often would the second's own luck still turn its sign
    e=np.mean([.5*(1+math.erf(abs(x)/s/2**.5)) for x,s in zip(a[i],be[i])]);return f'{k} of {n}, {100*p:.0f}% ({100*(m-w):.0f} to {100*(m+w):.0f}); were they to agree wholly, luck would leave {100*e:.0f}%'
clear=abs(a)>3*ae
for nm,i in [('all kinds, THE MARK',kind!='')]+[(k,kind==k) for k in ('plain','high','rare')]:
    print(f'{nm}: clear by three errors for the first: {share(i&clear)}');print(f'   clear for both: {share(i&clear&(abs(b)>3*be))}')
    t=lambda x,s:max(1e-9,x[i].var(ddof=1)-(s[i]**2).mean())
    print(f'   gaps: correlation {np.corrcoef(a[i],b[i])[0,1]:.2f}, with the luck out {np.cov(a[i],b[i])[0,1]/math.sqrt(t(a,ae)*t(b,be)):.2f}; second on first {np.cov(a[i],b[i])[0,1]/t(a,ae):.2f}')
print('clear for both, the other side: ',*(f'{n} {a[j]:+.3f} ({ae[j]:.3f}) against {b[j]:+.3f} ({be[j]:.3f});' for j,n in enumerate(N) if clear[j] and abs(b[j])>3*be[j] and a[j]*b[j]<0))
