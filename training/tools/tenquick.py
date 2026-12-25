"""python3 tools/tenquick.py OUT.csv     in a directory with more/, gaps/ (src/tenmore.c) and quick/j* (src/tenquick.c, JUDGED). Do cheap playouts foresee the judge beyond the third-piece search? PLAN.md, "Could cheap playouts choose better still?"
For each kind: the weight a playout difference gets beside the search's, its error by resampling positions, the spread it adds to a landing's value, and what that would gain by tools/tenpaper.py's reckoning"""
import numpy as np,csv,sys
rng=np.random.default_rng(1);tens=.01049;C={12:(40,40000),25:(25,25000),50:(15,15000)};KINDS=['6 pieces x 24','12 pieces x 12','to the end x 4','12 pieces x 200','to the end x 200']
pairs=[];P=[];pos=0
for a,(n,N) in C.items():
    for i in range(n):
        A={l.split(',')[1]:l.strip().split(',') for l in open(f'more/{a}-{i}.csv')}
        for l in open(f'gaps/{a}-{i}.csv'):
            l=l.strip().split(',')
            if A[l[1]][5]!='-1':c=np.array(l[5:],float).reshape(-1,4);P.append((a,float(l[3]),c[:,2],N))
        for l in open(f'quick/j{a}-{i}.csv'):
            l=l.strip().split(',');m=A[l[1]];same=[int(v) for v in m[5:8]];M=np.array(m[11::2],float);Q=[q for q in range(3) if same[q]==q];x=np.array(l[5:],float).reshape(-1,8);assert len(x)==len(Q)
            for r in range(len(Q)):
                for s in range(r):
                    u,v=M[Q[r]],M[Q[s]];mid=(u+v)/2
                    if mid<=0:continue
                    lg=lambda k:np.clip(np.log(max(x[r,k],1e-9)/max(x[s,k],1e-9)),-.5,.5)
                    lp=lambda k:np.clip((x[r,k]-x[s,k])/max((x[r,k]+x[s,k])/2,1e-9),-.5,.5)
                    pairs.append([pos,mid/float(l[3])/N/(len(Q)-1),(u-v)/mid,lg(2),*[lp(k) for k in range(3,8)]])
            pos+=1
D=np.array(pairs);w=D[:,1]/D[:,1].sum();y=D[:,2];z=D[:,3];print(pos,'positions',len(D),'pairs; effective',round(1/(w**2).sum()))
def paper(s):
    g=0;q=np.random.default_rng(2)
    for a,take,c,N in P:
        if len(c)<2 or c.max()<=0:continue
        u=np.maximum(c,1e-6)/c.max();b=int(np.argmax(u));T=u*np.exp(q.normal(0,s,(40,len(u)))-s*s/2);g+=500/N/tens*(T.max(1)-T[:,b]).mean()*12.25*c.max()/1e5/take
    return g
def fit(X,y,w):W=X*w[:,None];return np.linalg.solve(W.T@X+1e-12*np.eye(X.shape[1]),W.T@y)
ids=D[:,0].astype(int);by=[np.flatnonzero(ids==k) for k in range(pos)]
o=csv.writer(open(sys.argv[1],'w'),lineterminator='\n');o.writerow('playouts pairs weight weight_se spread_added_to_a_landing spread_low spread_high gain_on_paper_percent_of_tens gain_low gain_high'.split())
alone=fit(z[:,None],y,w);print('search alone: weight %.2f'%alone[0])
for k,name in enumerate(KINDS):
    x=D[:,4+k];X=np.stack([x,z],1)
    def add(ix):
        W=D[ix,1]/D[ix,1].sum();b=fit(X[ix],y[ix],W);r=x[ix]-z[ix]*((W*x[ix]*z[ix]).sum()/max((W*z[ix]**2).sum(),1e-12));return b[0],b[0]*np.sqrt((W*r*r).sum()/2)
    b,s=add(np.arange(len(D)));B=np.array([add(np.concatenate([by[j] for j in rng.integers(0,pos,pos) if len(by[j])])) for _ in range(1000)]);lo,hi=np.percentile(B[:,1],[2.5,97.5]);g=[paper(max(v,0)) if v>0 else 0 for v in(s,lo,hi)]
    row=[name,len(D),'%.3f'%b,'%.3f'%B[:,0].std(),'%.4f'%s,'%.4f'%lo,'%.4f'%hi]+['%.1f'%v for v in g];o.writerow(row);print(*row)
