"""How kind is a deal, for n or more Tetrises (PLAN.md, item 35).
kindgoals.py games NETWORK FIRST COUNT OUT [CORES]   goals 1 to 9 on the same deals: OUT.u8 (pieces), OUT.f32 (own chances, ten a goal) and OUT.won
kindgoals.py honest OUT                              the player's own chance after 97 pieces against what happened
kindgoals.py results OUT                             OUT-won.f32: what happened in place of the last chance
kindgoals.py join NEW OUT...                         several OUTs into one
kindgoals.py one OUT NEW GOAL [won]                  one goal's chances, or whether it was made, for kind.py's fit and test
kindgoals.py report NETWORK TEST CSV                 the test for all nine: honest, tenths, chances out of order
kindgoals.py pieces TEST CSV                         how often each goal is made, by the number of I pieces"""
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
def join(new,*outs):
    for x in ('.u8','.f32','.won'):
        with open(new+x,'wb') as f:
            for o in outs:f.write(open(o+x,'rb').read())
def one(out,new,goal,won=''):
    y,w=both(out);g=int(goal)-1;a=np.repeat(w[:,g:g+1],10,1).astype(np.float32) if won else y[:,g];np.ascontiguousarray(a).tofile(new+'.f32');open(new+'.u8','wb').write(open(out+'.u8','rb').read())
def pieces(name,out):
    I=(deals(name)==0).sum(1);w=both(name)[1];f=open(out,'w');print('i_pieces,deals,'+','.join(f'made{g+1}_pct,error{g+1}' for g in range(G)),file=f)
    for a in range(I.min(),I.max()+1):
        i=I==a;n=i.sum()
        if n>1:print(a,n,*(f'{100*m:.3f},{100*(m*(1-m)/n)**.5:.3f}' for m in w[i].mean(0)),sep=',',file=f)
def report(net,name,out):
    p=deals(name);w=both(name)[1].astype(float);q=np.frombuffer(subprocess.run([f'{B}/kind','ask',net,str(G)],input=p.tobytes(),stdout=subprocess.PIPE,check=True).stdout,np.float32).reshape(-1,G).astype(float);n=len(p)
    c=np.stack([(p==k).sum(1) for k in range(7)],1);f=open(out,'w');print('goal,group,deals,says_pct,happens_pct,error',file=f)
    for g in range(G):
        a,y=q[:,g],w[:,g];m=y.mean();l=nll(a,y);l0=nll(np.full(n,m),y);d=l0-l;r=groups(a,y,20);z=[(b-s)/max(e,1e-12) for s,b,e,*_ in r];t=groups(a,y,10)
        for i,(s,b,e,k,_) in enumerate(r):print(g+1,i+1,k,f'{100*s:.3f}',f'{100*b:.3f}',f'{100*e:.3f}',sep=',',file=f)
        print(f'{g+1}: made {100*m:.2f} ± {100*(m*(1-m)/n)**.5:.2f}%, says {100*a.mean():.2f}; removes {100*d.mean()/l0.mean():.2f} ± {100*d.std()/n**.5/l0.mean():.2f}%; honest {sum(abs(v)<=2 for v in z)} of 20, worst {max(z,key=abs):.1f}; tenths',' '.join(f'{100*b[1]:.1f}' for b in t),'| says',f'{100*a.min():.2f} to {100*a.max():.2f}')
    f.close();u=q[:,1:]-q[:,:-1];print('out of order, pairs of neighbours:',*(f'{g+2}>{g+1}: {(u[:,g]>0).sum()} (furthest {100*max(u[:,g].max(),0):.3f} points)' for g in range(G-1)),sep='\n  ')
    print(f'deals with any out of order: {100*(u>0).any(1).mean():.2f}%, by more than a tenth of a point {100*(u>.001).any(1).mean():.2f}%, by more than one {100*(u>.01).any(1).mean():.2f}%')
if __name__=='__main__':
    if len(sys.argv)<3:sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
