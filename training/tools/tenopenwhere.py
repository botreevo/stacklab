"""Which boards with a hole does a network make its tens from? For RESULTS.md, "Every run learns to open holes". python3 tools/tenopenwhere.py DIR: DIR/mainjudged/holeK-RUN.csv from tools/tenopens.sh, DIR/says/holeK-RUN from src/tenrival.c's says, DIR/main/holeK.holes from src/tenholes.c"""
import sys,numpy as np
O=sys.argv[1]+'/'
C={}
for a in('921','922','923'):
    c=[];y=[];n=[];h=[];g=[]
    for k in'567':
        x=np.loadtxt(O+f'mainjudged/hole{k}-{a}.csv',delimiter=',',skiprows=1);i=x[:,0].astype(int)
        v=np.fromfile(O+f'says/hole{k}-{a}','<f4').reshape(-1,5);hh=np.fromfile(O+f'main/hole{k}.holes','u1').reshape(-1,4)
        q=np.where(x[:,1]<=20,v[i,2],v[i,0]);c.append(q);y.append(100*x[:,2]);n.append(x[:,1]);h.append(hh[i,0]);g.append(hh[i,1])
    c,y,n,h,g=map(np.concatenate,(c,y,n,h,g));C[a]=(c,y,n,h,g);print(a,len(c),'claims median',np.median(c),'mean',c.mean(),'mean made',y.mean())
    r=np.argsort(-c)
    for f in(.01,.05,.1,.25,.5):
        m=r[:int(f*len(r))];print('  top %4.0f%% holds %.0f%% of the tens, chance %.3f ± .%s; claims at least %.5f, mean %.4f'%(100*f,100*y[m].sum()/y.sum(),y[m].mean(),'%.3f'%(y[m].std()/len(m)**.5),c[m[-1]],c[m].mean()))
    b=r[len(r)//2:];print('  lower half',y[b].mean())
    for lo,hi in((1,1),(2,2),(3,4)):m=(h>=lo)&(h<=hi);print('  holes',lo,hi,m.sum(),'%.4f ± %.4f'%(y[m].mean(),y[m].std()/m.sum()**.5))
    for lo,hi in((1,1),(2,2),(3,3),(4,9),(10,99)):m=(g>=lo)&(g<=hi);print('  blocks over',lo,hi,m.sum(),'%.4f ± %.4f'%(y[m].mean(),y[m].std()/max(1,m.sum())**.5))
c=np.array([C[a][0]/C[a][0].std() for a in C]);print(np.corrcoef(np.log(c+1e-6)))
# ranked by the other two
for a in C:
    o=sum(np.log(C[b][0]+1e-6) for b in C if b!=a);r=np.argsort(-o)[:len(o)//10];y=C[a][1];print(a,'ranked by the others: top tenth holds %.0f%%, %.3f'%(100*y[r].sum()/y.sum(),y[r].mean()))
