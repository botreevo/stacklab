"""Time to think, second try: what each way of looking and playing out is worth on stored close calls (src/thinkbank.c). PLAN.md. Run where deep31 to deep34 are."""
import struct,sys,numpy as np
D='./' # the folder of turbo3/think-positions.tar.xz, unpacked
def load(f,N,J):
    d=open(f,'rb').read(); o=0; out=[]
    while o+20<=len(d):
        race,left,piece,holes,k=struct.unpack_from('5i',d,o); need=20+k*16+k*4*(4*N+2*J)
        if o+need>len(d): break
        o+=20; h=np.array([struct.unpack_from('ifff',d,o+16*i) for i in range(k)]); o+=16*k; x=np.frombuffer(d,'f4',k*N*4,o).reshape(k,N,4)[:,:,:3].astype(float); o+=16*k*N; j=np.frombuffer(d,'f4',k*J*2,o).reshape(k,J,2).astype(float); o+=8*k*J
        out.append(dict(key=(f,race),left=left,holes=holes,h=h[:,0],L=h[:,1:]-h[:1,1:],x=x-x[:1],j=(j-j[:1]).mean(1)))
    return out
T=sum((load(f'deep{s}',128,64) for s in (31,32,33,34)),[]); keys=sorted({t['key'] for t in T}); at=np.array([keys.index(t['key']) for t in T]); n=len(keys)
full=0
for s in (31,32,33,34):
    q=[t for t in T if t['key'][0]==f'deep{s}']; last=q[-1]['key'][1]; full+=last+(340-q[-1]['left'])/340
rate=8*len(T)/full; RATE=rate/1200; print(len(T),'close positions,',n,'races with one,',f'{full:.1f} races played, {rate:.0f} close calls a race (old figure 142.8); mean landings {np.mean([len(t["L"]) for t in T]):.2f}')
def fit(T,cols):
    A=np.concatenate([np.c_[t['L'][1:,cols],np.ones(len(t['L'])-1)] for t in T]); X=np.concatenate([t['x'][1:] for t in T]); j=np.concatenate([t['j'][1:] for t in T]).mean(1); Y=np.c_[X.mean(1),j]
    B=np.linalg.lstsq(A,Y,rcond=None)[0]; R=Y-A@B; V=np.mean([np.cov(x.T) for x in X],0); S=R.T@R/len(R); S[:3,:3]-=V/X.shape[1]; return B,S,V
def post(t,F,cols,m):
    B,S,V=F; p=np.c_[t['L'][1:,cols],np.ones(len(t['L'])-1)]@B; 
    if not m: return np.r_[0,p[:,3]]
    K=np.linalg.solve(S[:3,:3]+V/m,S[:3,3]); return np.r_[0,p[:,3]+(t['x'][1:,:m].mean(1)-p[:,:3])@K]
fold=(np.random.default_rng(1).permutation(n)%5)[at]; W=np.random.default_rng(2).multinomial(n,[1/n]*n,4000); N=np.bincount(at,minlength=n)
def judge(name,rule,cols=None,ref=None):
    Fs=[fit([t for t,f in zip(T,fold) if f!=g],cols) if cols else None for g in range(5)]; v=np.array([t['j'][int(np.argmax(rule(t,Fs[f])))] for t,f in zip(T,fold)])*RATE; v=np.c_[v,v.mean(1)]; e=[((W@np.bincount(at,v[:,a],n))/(W@N)).std() for a in range(3)]
    ch=np.mean([np.argmax(rule(t,Fs[f]))>0 for t,f in zip(T,fold)]); s=f'{name:46}'+'  '.join(f'{v[:,a].mean():+.3f} +/- {e[a]:.3f}' for a in range(3))+f'  changes {ch*rate:.1f} a race'
    if ref is not None: d=(v-ref)[:,2]; s+=f'   less the judged one {d.mean():+.3f} +/- {((W@np.bincount(at,d,n))/(W@N)).std():.3f}'
    print(s); return v
def old(m):
    def r(t,F): w=27**2/(27**2+195**2/m); y=w*t['x'][:,:m,2].mean(1)+(1-w)*np.minimum(t['L'][:,0],0); y[t['L'][:,0]<-35]=-1e9; return y
    return r
print('Tetrises a race over the record player, judged after 10 pieces, 30 pieces, and the mean of the two')
ref=judge('JUDGED: four-ahead look, 128 playouts',lambda t,F:post(t,F,[0,1,2],128),[0,1,2])
if __name__=='__main__':
    for name,c in (('three-ahead look alone',[0,1]),('four-ahead look alone',[0,1,2])): judge(name,lambda t,F:post(t,F,c,0),c,ref)
    judge('raw four-ahead choice',lambda t,F:t['L'][:,2],None,ref)
    for m in (16,32,64): judge(f'four-ahead look, {m} playouts',lambda t,F:post(t,F,[0,1,2],m),[0,1,2],ref)
    judge('three-ahead look, 128 playouts',lambda t,F:post(t,F,[0,1],128),[0,1],ref); judge('old way, 128 playouts, margin 35',old(128),None,ref)
    B,S_,V=fit(T,[0,1,2]); print('line',B[:,3].round(2),'signal sd left',np.sqrt(np.abs(np.diag(S_)[:3])).round(1),'shared with judge',S_[:3,3].round(),'noise',np.sqrt(np.diag(V)).round())
