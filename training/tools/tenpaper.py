# What choosing landings by playouts could gain, on paper: made-up errors of a known size on the positions of src/tenmore.c (more/) and its GAPS=1 lines (gaps/), in the current directory. PLAN.md, "Where the rest of the perfect tens are lost"
import numpy as np
rng=np.random.default_rng(1);tens=.01049
C={12:(40,40000),25:(25,25000),50:(15,15000)};tot={}
for a,(n,N) in C.items():
    D=[];V=[];Wt=[];P=[]
    for i in range(n):
        A={l.split(',')[1]:l.strip().split(',') for l in open(f'more/{a}-{i}.csv')}
        for l in open(f'gaps/{a}-{i}.csv'):
            l=l.strip().split(',');m=A[l[1]]
            if m[5]=='-1':continue
            take=float(l[3]);c=np.array(l[5:],float).reshape(-1,4);v=float(m[4]);P.append((take,c[:,2],c[0,0],v))
            if m[7]!='0':
                x=[float(t) for t in m[11:]];b=max(x[0],1e-9);j=c[:,2]
                D.append((x[4]-x[0])/b);V.append((x[1]**2+x[5]**2)/b**2);Wt.append(x[0]/take)
    D,V,Wt=map(np.array,(D,V,Wt));ok=(np.abs(D)<1);W=Wt*ok;hi=(W*D*D).sum()/W.sum();lo=hi-(W*V).sum()/W.sum()
    k=np.argsort(np.abs(D));boot=[ (lambda q:((Wt[q]*ok[q]*(D[q]**2-V[q])).sum()/(Wt[q]*ok[q]).sum()))(rng.integers(0,len(D),len(D))) for _ in range(400)]
    print(a,'pairs',len(D),'mean diff %.4f'%((W*D).sum()/W.sum()),'pair var raw %.5f minus noise %.5f +- %.5f'%(hi,lo,np.std(boot)),'landing error %.3f to %.3f'%(np.sqrt(max(lo,0)/2),np.sqrt(hi/2)),'dropped',(~ok).sum())
    for s in(.03,.04,.045,.05,.06,.09):
        for e in(0,.01,.02,.04,.07,.1,.14):
            g=0
            for take,c,z,v in P:
                if len(c)<2:continue
                u=np.maximum(c,1e-6)/c.max();b=int(np.argmax(u));T=u*np.exp(rng.normal(0,s,(40,len(u)))-s*s/2);O=np.log(T)+rng.normal(0,e,T.shape)if e else np.log(T)
                pr=np.log(u);post=(pr/s**2+O/e**2)/(1/s**2+1/e**2) if e else O
                pick=post.argmax(1);g+=(T[np.arange(40),pick]-T[:,b]).mean()*(12.25*c.max()/1e5 )/take
            tot[s,e]=tot.get((s,e),{});tot[s,e][a]=500*g/N/tens
print('gain % of tens: landing error s, playout noise e: 12-24, 25-49, 50-100, all')
for k,v in tot.items():print(k,*['%.1f'%x for x in v.values()],'%.1f'%sum(v.values()))
