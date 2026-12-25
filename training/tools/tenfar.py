# far.py TRACES_DIR PREFIX GRID.json|parts OUT.csv: the live % for more than 20 to come against what happened, from tentime's traces
import sys,glob,json,numpy as np
d,pre,grid,out=sys.argv[1:5];sys.path.insert(0,sys.argv[5]) # tools
import os;os.environ.setdefault('FIT','');os.environ.setdefault('TEST','')
import tenclaims as T
J=json.load(open(grid));J=J.get('shown',J);T.N=np.array(J['left'],float);T.L=np.array(J['ln'],float);W=np.array(J.get('far') or J['curve']).ravel()
R=[]
for f in sorted(glob.glob(f'{d}/{pre}-*.trace')):
    x=np.fromfile(f,'f4').reshape(-1,4).astype(float);end=np.flatnonzero(x[:,0]==0);assert len(end)==250;g=np.searchsorted(end,np.arange(len(x)));fut=np.cumsum(x[::-1,2])[::-1];after=np.append(fut,0)[end[g]] # luck from this move on
    k=x[:,0]>=21;R.append(np.stack([x[k,0],x[k,1],x[end[g[k]],1],(fut-after)[k],g[k]+250*len(R)],1))
R=np.concatenate(R);n,q,c,l,g=R.T;q=q*12.25;c=np.minimum(1,c*12.25) if 0 else c*12.25;l=l*12.25;G=int(g.max())+1;alive=q>0;print(G,'games',len(n),'boards; mean chance %.4f%%'%(100*np.bincount(g.astype(int),c*(n==n[0])).mean() if 0 else 0))
s=T.apply(W,n,np.where(alive,q,1e-300))*alive;half=g%2
def one(k):
    S=np.bincount(g[k].astype(int),s[k],G);H=np.bincount(g[k].astype(int),c[k],G);L=np.bincount(g[k].astype(int),l[k],G);h=np.arange(G)%2;adj=np.zeros(G)
    for a in(0,1):o=h!=a;m=h==a;slope=np.cov(H[o],L[o])[0,1]/max(L[o].var(ddof=1),1e-30);adj[m]=H[m]-slope*L[m]
    r=[]
    for Y in(adj,H):t=Y.sum()/S.sum();r+=[t,np.sqrt(((Y-t*S)**2).sum())/S.sum()]
    return [int(k.sum()),100*s[k].mean(),100*q[k].mean(),100*H.sum()/k.sum(),100*adj.sum()/k.sum()]+r
o=open(out,'w');o.write('pieces_from,pieces_to,shown_from,shown_to,boards,shown_percent,network_percent,happens_percent,happens_luck_out_percent,ratio_luck_out,se,ratio_plain,plain_se\n')
for lo,hi in((86,100),(66,85),(46,65),(31,45),(21,30)):
    for a,b in((0,9),(0,.0003),(.0003,.001),(.001,.003),(.003,.01),(.01,.03),(.03,.1),(.1,9)):
        k=(n>=lo)&(n<=hi)&(s>=a)&(s<b)&alive
        if k.sum()<500 or c[k].sum()==0:continue
        v=one(k);o.write(','.join(map(str,[lo,hi,a,min(b,1)]))+','+','.join('%.5g'%x for x in v)+'\n')
        if b-a>8 or abs(v[5]-1)>3*v[6]:print(lo,hi,a,b,'boards',v[0],'shows %.4f network %.4f plain %.4f luckout %.4f'%tuple(v[1:5]),'ratio %.3f +- %.3f plain %.3f +- %.3f'%tuple(v[5:]),'' if b-a>8 else '<-- off')
