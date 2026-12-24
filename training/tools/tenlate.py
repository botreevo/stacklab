"""A tiny network for the last Tetris of a perfect ten: the exact chance with 4 to 9 pieces to come, from the table of tools/finishall.cpp.
python3 tools/tenlate.py OUT.bin LATE_FILE...   The one in app-luck: H1=192 H2=64 STEPS=60000, four files of 100,000 games (LATE, from 35,000,000, 35,200,000, 35,400,000 and 35,500,000), the last held out   LATE files from src/tenplay.c. env H1=96 H2=48 STEPS=60000 SEED=1
OUT: float32 weights, W1 (H1 x 46), b1, W2 (H2 x H1), b2, W3 (H2), b3. In: the four lowest rows, bottom first, each left to right, then one of six for 4 to 9 to come. Leaky .05. Chance = .08 / (1 + exp(-out))"""
import numpy as np,sys,os,time
H1,H2,S,seed=(int(os.environ.get(k,d)) for k,d in(('H1',96),('H2',48),('STEPS',60000),('SEED',1)));rng=np.random.default_rng(seed)
T={}
with open(os.environ['TEN_TABLE'],'rb') as f:
    k=0
    while(h:=f.read(8)):
        k+=1;n=int(np.frombuffer(h,'u8')[0]);t=np.frombuffer(f.read(24*n),np.dtype([('lo','u8'),('hi','u8'),('p','f4'),('e','f4')]))
        if 4<=k<=9:o=np.argsort(t['lo']);T[k]=(t['lo'][o].copy(),t['p'][o].copy())
def bits(b):return ((b[:,None]>>np.arange(40,dtype='u8'))&np.uint64(1)).astype('u1') # x from the left, y from the floor
def pack(B):return (B.astype('u8')<<np.arange(40,dtype='u8')).sum(1,dtype='u8')
def look(b,n):
    y=np.zeros(len(b),'f4')
    for k in T:
        i=n==k;K,V=T[k];a=np.minimum(np.searchsorted(K,b[i]),len(K)-1);y[i]=np.where(K[a]==b[i],V[a],0)
    return y
def games(fs):
    r=np.concatenate([np.fromfile(f,np.dtype([('k','u8'),('v','f4')])) for f in fs]);n=(r['k']>>np.uint64(40)).astype(int);B=bits(r['k']&np.uint64((1<<40)-1)).reshape(-1,4,10)[:,:,::-1].reshape(-1,40);b=pack(B);y=look(b,n);assert np.allclose(y,r['v'],atol=1e-6),abs(y-r['v']).max();return b,n,y
if __name__=='__main__':
    fs=sys.argv[2:];b,n,y=games(fs[:-1]);vb,vn,vy=games(fs[-1:]);m=pack(bits(b).reshape(-1,4,10)[:,:,::-1].reshape(-1,40)) # and mirrored
    b,n=np.r_[b,m],np.r_[n,n];y=np.r_[y,look(m,n[len(m):])]
    # live boards and boards one cell off, to know dead from alive
    xb,xn=[],[]
    for k in T:
        c=min(len(T[k][0]),400000);z=rng.choice(T[k][0],c,replace=False);B=bits(z);full,empty=(np.where(B==v,rng.random(B.shape),-1).argmax(1) for v in(1,0));w=z&~(np.uint64(1)<<full.astype('u8'))|(np.uint64(1)<<empty.astype('u8'));xb+=[z,w];xn+=[np.full(2*c,k)]
    xb,xn=np.concatenate(xb),np.concatenate(xn);xy=look(xb,xn);print(len(b),'from games',len(xb),'others',flush=True)
    X=lambda b,n:np.concatenate([bits(b),np.eye(10,dtype='u1')[n][:,4:]],1).astype('f4')
    P=[(rng.standard_normal((H1,46))*(2/20)**.5).astype('f4'),np.zeros(H1,'f4'),(rng.standard_normal((H2,H1))*(2/H1)**.5).astype('f4'),np.zeros(H2,'f4'),(rng.standard_normal(H2)*.1/H2**.5).astype('f4'),np.full(1,-3,'f4')]
    M=[np.zeros_like(p) for p in P];V=[np.zeros_like(p) for p in P];A=[p.copy() for p in P]
    act=lambda z:np.where(z>0,z,.05*z)
    def out(P,x):return act(act(x@P[0].T+P[1])@P[2].T+P[3])@P[4]+P[5][0]
    vx=X(vb,vn);t0=time.time()
    for s in range(1,S+1):
        i=rng.integers(len(b),size=1536);j=rng.integers(len(xb),size=512);x=X(np.r_[b[i],xb[j]],np.r_[n[i],xn[j]]);t=np.r_[y[i],xy[j]]/.08
        z1=x@P[0].T+P[1];h1=act(z1);z2=h1@P[2].T+P[3];h2=act(z2);q=1/(1+np.exp(-(h2@P[4]+P[5][0])));e=(q-t)/len(t)*10
        d2=e[:,None]*P[4]*np.where(z2>0,1,.05).astype('f4');d1=(d2@P[2])*np.where(z1>0,1,.05).astype('f4');G=[d1.T@x,d1.sum(0),d2.T@h1,d2.sum(0),e@h2,e.sum(keepdims=True)]
        r=.002*(1 if s<S*.5 else 10**(-2*(s-S*.5)/(S*.5)))
        for p,g,mm,vv,a in zip(P,G,M,V,A):
            mm+=.1*(g-mm);vv+=.001*(g*g-vv);p-=(r*mm/(1-.9**s)/(np.sqrt(vv/(1-.999**s))+1e-8)).astype('f4');a+=.002*(p-a)
        if s%(S//10)==0:
            q=1/(1+np.exp(-out(A,vx)));t=vy/.08;kl=np.where(t>0,t*np.log(np.maximum(t,1e-9)/q),0)+(1-t)*np.log((1-t)/(1-q));al=vy>1e-3
            print(s,'%.0f s'%(time.time()-t0),'held-out excess %.5f'%kl.mean(),'constant %.5f'%(lambda c:(np.where(t>0,t*np.log(np.maximum(t,1e-9)/c),0)+(1-t)*np.log((1-t)/(1-c))).mean())(t.mean()),'live: spread of ln %.3f'%np.std(np.log(.08*q[al]/vy[al])),flush=True)
            np.concatenate([p.ravel() for p in A]).astype('<f4').tofile(sys.argv[1])
