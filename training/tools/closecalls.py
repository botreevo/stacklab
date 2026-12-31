#!/usr/bin/env python3
"""How well networks call close pairs they were never taught (marks: PLAN.md, "Step 0 is done, and the marks are fixed").

closecalls.py PROGRAM LESSONS.csv PAIRS.txt NAME=MODEL@PRICE [...]      PROGRAM is src/closesay.c built, LESSONS from tools/closelessons.py for the same pairs, in the same order.
The first network is what the others are less. With OUT=file.csv, a line a pair with what each says. Names that end in a digit are also averaged with their fellows: taught1, taught2 give taught."""
import os,sys,re,subprocess,numpy as np
prog,les,pairs=sys.argv[1:4];nets=[a.split('=',1) for a in sys.argv[4:]]
P=[l.strip().split(',') for l in open(pairs)];L=np.loadtxt(les,delimiter=',',usecols=range(2,8));kind=np.array([p[0] for p in P]);assert len(L)==len(P)
first=[l.split(',')[:2] for l in open(les)];assert all(a==[p[5],p[7]] for a,p in zip(first,P))
gap,err,risk,rerr=L[:,2:].T;calm=kind!='high';clear=abs(gap)>3*err;S={}
for n,m in nets:
    m,price=m.rsplit('@',1);o=subprocess.run([prog,m],stdin=open(pairs),env=dict(os.environ,PRICE=price),capture_output=True,text=True,check=True).stdout.split();o=[l.split(',') for l in o];assert [r[1] for r in o]==[p[1] for p in P];S[n]=np.array([[float(v) for v in r[2:]] for r in o])
def line(t,v):print(f'  {t:46} {v.mean():+.5f} +- {v.std(ddof=1)/len(v)**.5:.5f}')
G={}
for n in S:G.setdefault(re.sub(r'\d+$','',n) if re.search(r'\d$',n) else n,[]).append(n)
print(f'{len(P)} pairs, {calm.sum()} calm, {(calm&clear).sum()} of them clear by 3 errors. If every calm pair were called right: {abs(gap[calm]).mean()/2:.4f} (a little too high, by the noise)')
for n,a in S.items():
    print(n);k=calm;line('Tetrises won by its calls, calm (the mark)',np.sign(a[k,0])*gap[k]/2);line('  the same before search',np.sign(a[k,1])*gap[k]/2);line('  by its whole judgement',np.sign(a[k,3])*gap[k]/2)
    for t,k in(('ordinary',kind=='plain'),('unfamiliar',kind=='rare')):line('  '+t,np.sign(a[k,0])*gap[k]/2)
    k=calm&clear;print(f'  right among clear calm pairs: {(np.sign(a[k,0])==np.sign(gap[k])).mean()*100:.1f}%')
    for t,k in(('calm',calm),('ordinary',kind=='plain'),('unfamiliar',kind=='rare'),('high',~calm)):
        e=(a[k,0]-gap[k])**2-err[k]**2;print(f'  its gap is off by, {t}: {max(0,e.mean())**.5:.4f}   (variance {e.mean():.6f} +- {e.std(ddof=1)/len(e)**.5:.6f})')
    k=~calm&(rerr>0)
    if k.sum()>1:line('high: likelier to live by its call (log), risk',np.sign(a[k,2])*risk[k]/2);line('high: the same by its whole judgement',-np.sign(a[k,3])*risk[k]/2)
base=list(G)[0]
for g in list(G)[1:]:
    print(g,'less',base)
    f=lambda q:np.mean([q(S[n]) for n in G[g]],0)-np.mean([q(S[n]) for n in G[base]],0)
    line('Tetrises won, calm (the mark)',f(lambda a:np.sign(a[calm,0])*gap[calm]/2));line('error variance of its gap, calm',f(lambda a:(a[calm,0]-gap[calm])**2));k=~calm&(rerr>0)
    if k.sum()>1:line('high: likelier to live, by risk',f(lambda a:np.sign(a[k,2])*risk[k]/2))
if os.environ.get('OUT'):
    with open(os.environ['OUT'],'w') as f:
        print('kind,name,gap,error,risk,risk_error,'+','.join(f'{n}_{w}' for n in S for w in('said','before','risk','whole')),file=f)
        for i,p in enumerate(P):print(p[0],p[1],*(f'{v:.5g}' for v in L[i,2:]),*(f'{v:.5g}' for n in S for v in S[n][i]),sep=',',file=f)
