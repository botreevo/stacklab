"""What a fitted ten player changes on boards with playouts, and what that is worth (src/tenspick.c writes pick-NAME.csv; check.csv is src/tenheadroom.c's with ROWS=1)."""
import numpy as np
lab={};seen={};left={};chosen={}
for l in open('check.csv'):
    q=l.strip().split(',');i=int(q[0]);y=(float(q[9])+float(q[10]))/2-.96*(float(q[11])+float(q[12]))/2;lab.setdefault(i,{})[q[16]]=y;left[i]=int(q[2])
    if q[5]=='1':seen[i]=float(q[6]);chosen[i]=q[16]
P={n:dict(l.strip().split(',') for l in open(f'pick-{n}.csv')) for n in ('now','best','next','first')};I=sorted(seen)
same=[P['now'][str(i)]==chosen[i] for i in I];print('today\'s pick is the labels\' chosen one: %.1f%% of %d'%(100*np.mean(same),len(I)))
for n in ('best','next','first'):
    o=np.array([P[n][str(i)] not in lab[i] for i in I]);d=np.array([P[n][str(i)]!=chosen[i] for i in I]);g=np.array([(lab[i][P[n][str(i)]]-lab[i][chosen[i]])/seen[i] if P[n][str(i)] in lab[i] else 0 for i in I]);y=np.array([lab[i][chosen[i]]/seen[i] for i in I])
    print(n,'lands elsewhere on %.1f%%, on a landing without a label on %.1f%%; where labelled, a change is worth %+.1f%% ± %.1f of the chance; over all boards %+.2f%% ± %.2f a move'%(100*d.mean(),100*o.mean(),100*g[d&~o].mean()/y.mean(),100*g[d&~o].std()/(d&~o).sum()**.5/y.mean(),100*g.mean()/y.mean(),100*g.std()/len(I)**.5/y.mean()))
    for lo in range(0,100,20):
        m=np.array([lo<left[i]<=lo+20 for i in I]);print('   left %d-%d: elsewhere %.0f%%, unlabelled %.1f%%, labelled gain %+.2f%%'%(lo,lo+20,100*d[m].mean(),100*o[m].mean(),100*g[m].mean()/y.mean()))
