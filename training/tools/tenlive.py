"""The live % by one network against another, for the same player's games (PLAN.md, "The app's perfect-ten network, swapped for the new best"): fits both curves for each and tests them once.
python3 tools/tenlive.py fit GAMES/d SAMPLE OUT.json NAME=WEIGHTS ...     GAMES by src/tenplay.c, SAMPLE by tools/tensearched.py sample, SAMPLE-NAME-0.txt to -3.txt by tools/tenavg.js
python3 tools/tenlive.py test GAMES/t SAMPLE OUT.json BANDS.csv PRESENT.json NAME=WEIGHTS ...   PRESENT: ten-parts.json, the curves in use now, for the first NAME.
The app: counted at 8 or fewer to come. One Tetris to make and 9 or 10 to come: the network's own word x 12.25, no curve. Else the average one piece ahead from 9 to 20 to come, its own word above, each with its curve. Errors go by file, 1,000 games each."""
import json,os,sys
os.environ['RENET']='1';sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import numpy as np,tensearched as X
T=X.T;what,games,sample,out=sys.argv[1:5];nets=[a.split('=') for a in sys.argv[5 if what=='fit' else 7:]]
def near(name):
    z=np.load(sample+'.npz');d=z['d'].copy();a=np.empty(len(d));f=np.zeros(len(d),int)
    for j in range(4):t=np.loadtxt(f'{sample}-{name}-{j}.txt',ndmin=2);a[j::4]=t[:,0];f[j::4]=t[:,1]
    return d,z['wt'],z['G'],a,f
def pick(x,y,g,wt,ls):
    h=g%2==0;s={}
    for lam in ls:
        s[lam]=sum(X.gain(np.stack([x[~k,0],x[~k,1],y[~k]],1),X.says(x[~k],None,X.fit(np.stack([x[k,0],x[k,1],y[k]],1),None,lam,None,wt[k])),wt[~k]) for k in(h,~h))
    lam=max(s,key=s.get);print({k:round(float(v),1) for k,v in s.items()},'->',lam,flush=True);return X.fit(np.stack([x[:,0],x[:,1],y],1),None,lam,None,wt).reshape(len(T.N),-1).round(3)
def clear():X.BOARDS.clear();X.GAMES.clear()
if what=='fit':
    J=dict(left=T.N.tolist(),ln=T.L.tolist())
    for name,w in nets:
        clear();d,H,G=X.load(w,games);print(name,len(d),'boards');far=pick(d[:,:2],d[:,2],G,np.ones(len(d)),(1,10,100))
        e,wt,g,a,f=near(name);k=(a>0)&(f==0);n=pick(np.stack([e[k,0],a[k]],1),e[k,2],g[k],wt[k],(1,10,100,1000));J[name]=dict(far=far.tolist(),near=n.tolist())
        json.dump(J,open(out,'w'))
    sys.exit()
J=json.load(open(out));P=json.load(open(sys.argv[6]))['shown'];first=nets[0][0];curves=[('present',first,P)]+[(n,n,J[n]) for n,_ in nets];W=dict(nets);rows=[];keep={}
def ratio(p,y,wt,g):
    A,B=np.bincount(g,p*wt,100),np.bincount(g,y*wt,100);r=B.sum()/A.sum();return r,np.sqrt(((B-r*A)**2).sum()*100/99)/A.sum()
def table(label,part,ranges,n,p,y,wt,g):
    for lo,hi in ranges:
        for a,b in((0,9),(0,.0003),(.0003,.001),(.001,.003),(.003,.01),(.01,.03),(.03,.1),(.1,.3),(.3,9)):
            k=(n>=lo)&(n<=hi)&(p>=a)&(p<b)&(p>0)
            if k.sum()<(100 if part=='average' else 500) or (y[k]*wt[k]).sum()==0:continue
            r,s=ratio(p[k],y[k],wt[k],g[k]);whole=b-a>8.9;rows.append([label,part,lo,hi,a,min(b,1),int(k.sum())]+['%.5g'%(100*(v[k]*wt[k]).sum()/wt[k].sum()) for v in(p,y)]+['%.4f'%r,'%.4f'%s]);bad=abs(r-1)>3*s
            if whole or bad:print(label,part,lo,hi,a,b,*rows[-1][6:],'' if whole else '<-- off')
for label,net,c in curves:
    wf,wn=np.array(c['far']).ravel(),np.array(c['near']).ravel();clear();d,H,G=X.load(W[net],games);k=d[:,0]>20;p=X.says(d[k],None,wf);keep[label,'own word']=(p,d[k,2],np.ones(k.sum()),G[k]);table(label,'own word',((86,100),(66,85),(46,65),(31,45),(21,30)),d[k,0],*keep[label,'own word'])
    e,wt,g,a,f=near(net);x=np.stack([e[:,0],np.maximum(a,1e-12)],1);p=X.says(x,None,wn)*(a>0)
    c=np.concatenate(X.BOARDS);c=np.array([bin(i).count('1') for i in range(1024)])[c].sum(1);k=(d[:,0]>=9)&(d[:,0]<=10)&(c+4*d[:,0]==40);keep[label,'one to make']=(np.minimum(.999,d[k,1]),d[k,2],np.ones(k.sum()),G[k]);table(label,'one to make',((9,10),),d[k,0],*keep[label,'one to make'])
    for part,k,R in(('average',(f==0)&(e[:,0]<=20),((17,20),(12,16),(9,11))),):keep[label,part]=(p[k],e[k,2],wt[k],g[k]);table(label,part,R,e[k,0],*keep[label,part])
def score(a,b): # how much likelier the outcomes are by a than by b, % of the tens
    p,y,w,g=a;q=b[0];assert (abs(y-b[1])<1e-6).all();p,q=np.maximum(p,1e-7),np.maximum(q,1e-7);v=np.bincount(g,(y*np.log(p/q)-(p-q))*w,100);t=(y*w).sum();return 100*v.sum()/t,100*np.sqrt(((v-v.mean())**2).sum()*100/99)/t
for part in('own word','average','one to make'):
    for a,b in((nets[-1][0],first),(first,'present'),(nets[-1][0],'present')):print('score',part,a,'less',b,'%.3f +- %.3f'%score(keep[a,part],keep[b,part]))
for label,_,_ in curves:r=[x for x in rows if x[0]==label and not(x[4]==0 and x[5]==1)];print(label,'bands off by over three errors',sum(abs(float(x[9])-1)>3*float(x[10]) for x in r),'of',len(r))
o=open(sys.argv[5],'w');o.write('curves,part,pieces_from,pieces_to,shown_from,shown_to,boards,shown_percent,happens_percent,ratio,se\n'+''.join(','.join(map(str,r))+'\n' for r in rows))
