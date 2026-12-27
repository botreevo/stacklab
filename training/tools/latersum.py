"""What v, the mean square of the worths less their average, adds up to over a hunt's later deals, for src/evenpush.h: python3 tools/latersum.py OUT.csv FOLDER...
Folders by tools/pushluck.sh with DUMPS=1. A row for each of evenH's pieces to come, a column for each of evenZ's ln chances. A least squares fit by the same straight lines between the knots, every file's level and player counting the same."""
import sys,glob,re
import numpy as np
T=np.dtype([('g','i4'),('h','i4'),('k','i4'),('p','f4',7)]);H=[3,4,6,8,11,15,20,35,60,100];Z=[-16,-11,-8,-6,-5,-4,-2.5,-1]
def deals(f):
    b=np.fromfile(f,T);q=b['p'].astype(float);top=q.max(1);w=np.log(np.maximum(q,np.maximum(top,1e-300)[:,None]*.001));v=((w-w.mean(1,keepdims=True))**2).mean(1);m=(q>0).sum(1);t=b['k']<0;v[t]=(m*(4-m)/16*np.log(.001)**2)[t]
    c=np.r_[0,np.cumsum(v)];end=np.r_[np.flatnonzero(np.diff(b['g']))+1,len(v)];last=end[np.searchsorted(end,np.arange(len(v)),'right')];return b['g'],b['h'],np.log(np.maximum(top,1e-17)),v,c[last]-c[1:]
def hat(x,K): x=np.clip(x,K[0],K[-1]);i=np.clip(np.searchsorted(K,x,'right')-1,0,len(K)-2);K=np.array(K,float);a=(x-K[i])/(K[i+1]-K[i]);M=np.zeros((len(x),len(K)));r=np.arange(len(x));M[r,i]=1-a;M[r,i+1]=a;return M
if __name__=='__main__':
    n=len(H)*len(Z);A=np.zeros((n,n));B=np.zeros(n)
    for D in sys.argv[2:]:
        for L in sorted({re.search(r'/(K[-\d.]+)_',f)[1] for f in glob.glob(D+'/K*.deals7')}):
            P=[deals(f) for f in glob.glob(f'{D}/{L}_*.deals7')];h,z,v,l=[np.concatenate([p[i] for p in P]) for i in(1,2,3,4)];k=h>3;M=(hat(h[k],H)[:,:,None]*hat(z[k],Z)[:,None,:]).reshape(k.sum(),n);A+=M.T@M/k.sum();B+=M.T@l[k]/k.sum()
    # knots little seen lean on their neighbours by chance
    R=np.zeros((n,n))
    for i in range(len(H)):
        for j in range(len(Z)-1): a,b=i*len(Z)+j,i*len(Z)+j+1;R[a,a]+=1;R[b,b]+=1;R[a,b]-=1;R[b,a]-=1
    for i in range(len(H)-1):
        for j in range(len(Z)): a,b=i*len(Z)+j,(i+1)*len(Z)+j;R[a,a]+=.3;R[b,b]+=.3;R[a,b]-=.3;R[b,a]-=.3
    t=np.linalg.solve(A+1e-3*R*np.trace(A)/n,B).reshape(len(H),len(Z)).clip(0);t[0]=0;np.savetxt(sys.argv[1],t,'%.2f',',')
