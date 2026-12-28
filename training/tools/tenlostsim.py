"""Are the readings of tools/tenlost.py and tools/tenlost2.py right? Made-up errors of a known size with the real noise: python3 tools/tenlostsim.py FILE..."""
import sys,glob,copy,numpy as np
import tenlost as t,tenlost2 as u
P=t.load(sys.argv[1:]);rng=np.random.default_rng(5)
print('kind of truth | stretch: truth, fixed model, lopsided model, shown  (mean of 6 trials, % of all tens)')
G=[(s,S) for s,S in t.prepare(P)]
for name in('none','normal 3%','normal 6%','down only: 5% of landings -100%'):
    for (lo,hi),S in G:
        m=hi-lo+1;J=[p for p in S if p['n']>1];cal=t.calibrate(J);W=sum(p['w'] for p in S);A=[]
        for _ in range(6):
            Q=[]
            for p in S:
                q=dict(p)
                if p['n']>1:
                    e=np.zeros(p['n'])
                    if '3' in name:e=rng.normal(0,.03,p['n'])
                    if '6' in name:e=rng.normal(0,.06,p['n'])
                    if 'down' in name:e=-1.*(rng.random(p['n'])<.05)
                    e[p['now']]=0;T=cal*p['gap']+e;T[p['now']]=0
                    sg=rng.choice([-1,1],8);r=(p['d']-p['d'].mean(1,keepdims=True))*(8/7)**.5
                    o=r[:,rng.integers(0,8,8)]*sg;q['d']=o+T[:,None];q['T']=max(T.max(),0)
                    q['z']=rng.standard_normal((200,p['n']))
                Q.append(q)
            j=[q for q in Q if q['n']>1];truth=100*m*sum(q['w']*q['T'] for q in j)/W;fx=t.figures(Q,m)['model'];c=t.calibrate(j);R=u.rows(j,c);f=u.shape(R)
            lp=100*m*sum(q['w']*x for q,x in zip(j,u.gains(j,R,f,c)))/W
            sh=0
            for h in(0,1):
                jj=[q for q in j if q['k']//5%2!=h];c2=t.calibrate(jj);f2=u.shape(u.rows(jj,c2));H=[q for q in j if q['k']//5%2==h];sh+=100*m*sum(q['w']*x for q,x in zip(H,u.shown(H,f2,c2)))/W
            A.append((truth,fx,lp,sh))
        print(f'{name:32s} {lo:3d}-{hi:3d}',np.round(np.mean(A,0),1),'spread',np.round(np.std(A,0),1),flush=True)
