"""How far ten-candidate-1 is off by a board's balance of colours, from src/tenscreen.c's files in ./out: lots 0 to 51 learn a table, 52 to 55 judge it (RESULTS.md)"""
import numpy as np
D='out';N=[l.strip().split(',')[1] for l in open(D+'/0.names')];print(N[:18]);ch=N.index('chess');hm=N.index('chess_half_mod');idx={k:N.index(k) for k in('chess','across','up')}
def load(a,b,k):
    A=[];base=0
    for n in range(a,b):
        g=np.fromfile(f'{D}/{n}.gap','<f4').reshape(-1,5);v=np.fromfile(f'{D}/{n}.own','<f4').reshape(-1,49);f=np.memmap(f'{D}/{n}.leaf','i1','r').reshape(-1,49,len(N));c=np.array(f[:,:,k]).astype(int)//2;c[f[:,:,0]<=0]=-1
        A.append((g[:,0].astype(int)+base,g[:,1],g[:,2:4],g[:,4].astype(int),v,c));base+=int(g[-1,0])+1
    return [np.concatenate(x) for x in zip(*A)]
def cen(x,p):
    k=np.bincount(p);return x-(np.bincount(p,x)/k)[p]
def feats(d,Q):
    p,w,y,m,v,c=d;b=np.digitize(m,[12,16,20,28,40,56]);X=np.zeros((len(p),7*(Q+1)))
    for q in range(Q+1):
        t=(v*((np.minimum(c,Q)==q))).sum(1)
        for g in range(7):X[:,g*(Q+1)+q]=np.where(b==g,t,0)
    return np.stack([cen(X[:,i],p) for i in range(X.shape[1])],1)
for name,k in idx.items():
    L=load(0,52,k);C=load(52,56,k);Q=6;XL,XC=feats(L,Q),feats(C,Q)
    r=cen(L[2].mean(1)-L[4].sum(1),L[0]);w=L[1];A=(XL*w[:,None]).T@XL;b=(XL*w[:,None]).T@r;t=np.linalg.solve(A+np.trace(A)/len(b)*1e-3*np.eye(len(b)),b)
    r=cen(C[2].mean(1)-C[4].sum(1),C[0]);h=cen((C[2][:,0]-C[2][:,1])/2,C[0]);w=C[1];z=(w*(r*r-h*h)).sum();e=w*(r*r-(r-XC@t)**2);q=np.bincount(C[0],e);print(name,'a table alone learns %.2f +- %.2f on the choosing lots'%(100*e.sum()/z,100*(q**2).sum()**.5/z))
    print(np.round(t.reshape(7,Q+1),3));
    c,m,v=L[5],L[3],L[4];print('share of value by count',np.round([(v*(np.minimum(c,Q)==q)).sum()/(v*(c>=0)).sum() for q in range(Q+1)],3))
