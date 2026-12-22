"""Summarise playouts written by src/headroom.c: python3 tools/headroom.py playouts.csv [...]"""
import csv,sys,numpy as np
rng=np.random.default_rng(1);D={}
for f in sys.argv[1:]:
    for r in csv.reader(open(f)):
        q=D.setdefault((f,int(r[0])),dict(race=(f,int(r[1])),h=int(r[2]),hi=int(r[3]),holes=int(r[4]),piece=int(r[5]),k=int(r[6]),x={},own={}));i=int(r[7]);q['own'][i]=float(r[8])
        if q['k']>1:q['x'].setdefault(i,[]).append([float(v) for v in r[10:]])
Q=list(D.values());N=len(Q);P=[q for q in Q if q['k']>1]
print(N,'positions',len(P),'with rivals',len(set(q['race'] for q in Q)),'races; rivals',sum(q['k']-1 for q in P))
for m,t in enumerate([0,1,3,10,30]):
    A=[];B=[];G=[];W=[];ix=[];se=[]
    for n,q in enumerate(P):
        x=np.array([q['x'][i] for i in range(q['k'])])[:,:,m];y=x[1:]-x[:1]
        for i in range(len(y)):A.append(y[i,::2].mean());B.append(y[i,1::2].mean());G.append(q['own'][i+1]-q['own'][0]);ix.append(n);se.append(y[i].std(ddof=1)/y.shape[1]**.5)
    A,B,G,ix,se=map(np.array,(A,B,G,ix,se));M=(A+B)/2
    b,c=np.polyfit(G,M,1);res=lambda z:z-(b*G+c)
    cl=lambda z:np.array([z[ix==n].sum() for n in range(len(P))])
    p=cl(res(A)*res(B));tau2=p.sum()/len(A);tse=p.std(ddof=1)*len(P)**.5/len(A);tau=max(tau2,0)**.5
    # selection: shrink playouts toward the search's own gap, choose on one half, score on the other
    v=2*se**2;out=[]
    for a,o in ((A,B),(B,A)):
        s=(tau2/(tau2+v)*a+v/(tau2+v)*(b*G+c)) if tau2>0 else b*G+c;z=np.zeros(N)
        for n in range(len(P)):
            j=np.flatnonzero(ix==n);k=j[s[j].argmax()]
            if s[k]>0:z[n]=o[k]
        out.append(z)
    z=(out[0]+out[1])/2
    # ceiling: true gaps drawn from their posterior given all playouts
    vv=se**2;pm=(tau2*M+vv*(b*G+c))/(tau2+vv) if tau2>0 else b*G+c;ps=np.sqrt(tau2*vv/(tau2+vv)) if tau2>0 else 0*vv
    pr=b*G+c;top=0;R=400
    for _ in range(R):
        e=pr+tau*rng.normal(size=len(G));mx=np.zeros(len(P));np.maximum.at(mx,ix,e);top+=mx.sum()/N/R
    f=340/408
    print(f'{t:3} pieces: gap = {c:+.1f} + {b:.2f} x search gap; playout noise {np.mean(se):.0f}; errors of the search tau2 {tau2:.0f}±{tse:.0f} (sd {tau:.1f}); selected gain {z.mean():+.2f}±{z.std(ddof=1)/N**.5:.2f} a move = {z.mean()*f:+.2f}±{z.std(ddof=1)/N**.5*f:.2f}% of max; perfect choice {top:.2f} a move = {top*f:.2f}%')
