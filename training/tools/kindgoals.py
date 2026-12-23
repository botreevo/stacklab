"""How kind is a deal, for n or more Tetrises (PLAN.md, item 35).
kindgoals.py games NETWORK FIRST COUNT OUT [CORES]   goals 1 to 9 on the same deals: OUT.u8 (pieces), OUT.f32 (own chances, ten a goal) and OUT.won
kindgoals.py honest OUT                              the player's own chance after 97 pieces against what happened
kindgoals.py results OUT                             OUT-won.f32: what happened in place of the last chance"""
import sys,os,subprocess,concurrent.futures as cf
import numpy as np
from kind import *
G=9;AT=[10,20,30,40,50,60,70,80,90,97]
def games(net,first,count,out,cores=4):
    first,count,cores=int(first),int(count),int(cores);step=min(10000,-(-count//cores))
    def one(a):
        a,g=a;n=f'{out}.{a}.{g}.part';subprocess.run([f'{B}/goals-known','play',str(a),str(min(step,first+count-a)),'0',str(g),net],env=dict(os.environ,TRACK=n),stdout=subprocess.DEVNULL,check=True)
        x=np.fromfile(n,np.float32).reshape(-1,102);os.remove(n);y=x[:,AT];w=x[:,101:102];return np.where(y<0,w,y).astype(np.float32),w[:,0].astype(np.uint8)
    J=[(a,g) for a in range(first,first+count,step) for g in range(1,G+1)]
    with cf.ThreadPoolExecutor(cores) as e:r=list(e.map(one,J))
    k=range(0,len(J),G);y=np.concatenate([np.stack([r[i+g][0] for g in range(G)],1) for i in k]);w=np.concatenate([np.stack([r[i+g][1] for g in range(G)],1) for i in k])
    w.tofile(out+'.won');y.tofile(out+'.f32');subprocess.run([f'{B}/kind','deal',str(first),str(count)],stdout=open(out+'.u8','wb'),check=True);print(len(w),'deals, made:',' '.join(f'{100*v:.2f}%' for v in w.mean(0)))
def both(out):return np.fromfile(out+'.f32',np.float32).reshape(-1,G,10),np.fromfile(out+'.won',np.uint8).reshape(-1,G)
def honest(out):
    y,w=both(out)
    for g in range(G):
        q=y[:,g,9].astype(float);z=[];o=np.argsort(q,kind='stable');s=[]
        for i in np.array_split(o,10):p,h=q[i].mean(),w[i,g].mean();e=max(p*(1-p),1e-9)**.5/len(i)**.5;z.append((h-p)/e);s.append(f'{100*p:.1f}/{100*h:.1f}')
        print(g+1,sum(abs(v)<=2 for v in z),'of 10',' '.join(s))
def results(out):
    y,w=both(out);y[:,:,9]=w;y.tofile(out+'-won.f32')
if __name__=='__main__':
    if len(sys.argv)<3:sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
