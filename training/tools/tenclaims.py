"""Turns the perfect-ten network's chance into one to show a player, and tests it: for `chance` in app-luck/ten-luck.js.
ln(happens / says), both x 12.25 for the game's ending, on straight lines in pieces to come and ln(says) between the points of a grid; quasi-Poisson with a penalty on bends.
Games: claim/NAME-0 to -3 and .csv, 100,000 each: KIND=1 DEPTH=3 LATENET=late.bin H1=192 H2=64 (DEPTH=4 alone for ten-luck.js without the small network) CLAIMS=claim/NAME-0 tenplay 33000000 100000 0 models/hundred/ten-18000-avg1000.bin > claim/NAME-0.csv
FIT=NAME TEST=NAME GRID=grid.json python3 tools/tenclaims.py [PENALTY]     tries penalties on halves of the fitting games, then fits with PENALTY (10)
FIT=NAME TEST=NAME GRID=grid.json python3 tools/tenclaims.py test          claims-corrected.csv, from the other games"""
import sys,json,warnings
import numpy as np
def table(d,m,game=None): # game: each board's, so that the errors go by game: its boards share an outcome
    n=d[:,0];p=d[:,1]*12.25;q=m*12.25;h=d[:,2]*12.25;out=[]
    for lo,hi in ((86,100),(66,85),(46,65),(31,45),(21,30),(14,20),(10,13),(7,9),(5,6),(4,4)):
        for a,b in ((0,9),(0,.0003),(.0003,.001),(.001,.003),(.003,.01),(.01,.03),(.03,.1),(.1,9)):
            k=(n>=lo)&(n<=hi)&(q>=a)&(q<b)
            if k.sum()<500 or h[k].sum()==0:continue
            r=h[k].mean()/q[k].mean();e=h[k]-r*q[k];e=(np.bincount(np.unique(game[k],return_inverse=True)[1],e)**2).sum()**.5/k.sum() if game is not None else e.std()/k.sum()**.5;out.append((lo,hi,a,b,k.sum(),p[k].mean(),q[k].mean(),h[k].mean(),r,e/q[k].mean()))
    return out
import os
FIT,TEST=os.environ['FIT'],os.environ['TEST'];GRID=os.environ.get('GRID','grid.json')
def load(s): # the curve is for the big network alone: not for the small one's boards, marked by a half, nor from four pieces to come
    d=np.concatenate([np.fromfile(f'claim/{ {31:FIT,32:TEST}[s]}-{i}','f4').reshape(-1,3).astype(float) for i in range(4)]);return d if s==32 else d[d[:,0]%1==0]
N=np.array([5,6,7,8,9,10,12,17,25,38,55,75,100.]);L=np.array([-15.5,-13,-11,-9,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1])
def basis(n,x):
    l=np.clip(np.log(x),L[0],L[-1]);n=np.clip(n,N[0],N[-1]);i=np.clip(np.searchsorted(N,n,'right')-1,0,len(N)-2);j=np.clip(np.searchsorted(L,l,'right')-1,0,len(L)-2)
    a=(n-N[i])/(N[i+1]-N[i]);b=(l-L[j])/(L[j+1]-L[j]);W=len(L);return np.stack([i*W+j,i*W+j+1,(i+1)*W+j,(i+1)*W+j+1]),np.stack([(1-a)*(1-b),(1-a)*b,a*(1-b),a*b])
def apply(w,n,x):k,v=basis(n,x);return np.minimum(1,x*np.exp((w[k]*v).sum(0)))
def penalty(lam):
    n,m=len(N),len(L);R=[];ix=lambda i,j:i*m+j
    def bend(pts,pos,s):
        a,b,c=pts;h1,h2=pos[1]-pos[0],pos[2]-pos[1];r=np.zeros(n*m);r[a]=1/h1;r[b]=-1/h1-1/h2;r[c]=1/h2;R.append(r*s)
    for i in range(n):
        for j in range(m-2):bend([ix(i,j+u) for u in range(3)],L[j:j+3],1 if N[i]>7 else .3)
    for j in range(m):
        for i in range(n-2):bend([ix(i+u,j) for u in range(3)],np.log(N[i:i+3])*4,1 if N[i]>7 else .1)
    R=np.array(R);return lam*R.T@R+1e-6*np.eye(n*m)
def fit(d,lam):
    # squeeze to cells of the same n and nearly the same claim
    n,x,y=d.T;key=n.astype(int)*4000+np.round(np.log(x)*100).astype(int)+2000;u,inv=np.unique(key,return_inverse=True);c=np.bincount(inv);n,x,y=(np.bincount(inv,v)/c for v in(n,x,y))
    k,v=basis(n,x);F=np.zeros((len(n),len(N)*len(L)));np.add.at(F,(np.arange(len(n))[None].repeat(4,0),k),v)
    # each length of game left counts by its own mean, so late boards aren't drowned out nor early ones
    s=.05;P=penalty(lam);w=np.full(F.shape[1],.27)
    def loss(w):
        m=x*np.exp(np.minimum(F@w,50));return (c*(m-y*np.log(m))).sum()/s+w@P@w/2-.0
    for _ in range(200):
        m=x*np.exp(F@w);g=F.T@(c*(m-y))/s+P@w;H=(F*(c*m/s)[:,None]).T@F+P;step=np.linalg.solve(H,-g);t=min(1.,3/abs(step).max());l0=loss(w)
        while not loss(w+t*step)<=l0 and t>1e-9:t/=2
        w=w+t*step
        if abs(t*step).max()<1e-7:break
    return w
if __name__=='__main__':
    def games(s):d=load(s);d=d[d[:,0]>=5];d[:,1:]*=12.25;return d
    if sys.argv[1:]==['test']:
        w=np.array(json.load(open(GRID))['w']).ravel();d=load(32);d=d[d[:,0]>=4];d[:,1:]*=12.25;m=np.where((d[:,0]%1>0)|(d[:,0]<5),np.minimum(1,d[:,1]),apply(w,d[:,0],d[:,1]));d[:,0]//=1;e=d.copy();e[:,1:]/=12.25
        import csv;o=csv.writer(open('claims-corrected.csv','w'),lineterminator='\n');o.writerow('pieces_from pieces_to shown_from shown_to boards raw_percent shown_percent happens_percent happens_over_shown se'.split())
        for lo,hi,a,b,c,p,q,h,r,s in table(e,m/12.25):
            o.writerow([lo,hi,a,b if b<9 else 1,c]+['%.4g'%(100*v) for v in(p,q,h)]+['%.3f'%r,'%.3f'%s]);print(lo,hi,a,b,c,'raw %.4f shows %.4f happens %.4f'%(100*p,100*q,100*h),'%.2f +- %.2f'%(r,s),'<-- off' if abs(r-1)>3*s else '')
    else:
        d=load(31);cut=len(d)//2;A,B=d[:cut],d[cut:]
        A,B=(z[z[:,0]>=5]*[1,12.25,12.25] for z in(A,B))
        for lam in(.1,1,10,100,1000):
            w=fit(A,lam);m=apply(w,B[:,0],B[:,1]);print(lam,'held-out %.3f'%((B[:,2]*np.log(m/B[:,1])-(m-B[:,1])).sum()/.05),'late',' %.2f'%((B[:,2]*np.log(m/B[:,1])-(m-B[:,1]))[B[:,0]<14].sum()/.05))
        lam=float(sys.argv[1]) if len(sys.argv)>1 else 10
        w=fit(games(31),lam).reshape(len(N),len(L));json.dump(dict(left=N.tolist(),ln=L.tolist(),w=np.round(w,3).tolist()),open(GRID,'w'));print(np.round(w,2))
