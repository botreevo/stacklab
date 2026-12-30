"""The guide's rules as programs. python3 rules.py TAG     writes TAG/pairs-RULE.npy (rows: board, landing the rule prefers, the other) and prints how often each network agrees
Boards and landings are numpy views of src/guideask.c's files; see lib.py and feats.py. Nothing here asks a network anything until the pairs are made."""
import sys
from feats import *
tag=sys.argv[1]
a,off,land,V=load(tag);n=len(a);v=V[:,:,1].astype(float);med=np.median(v,0);idx=np.repeat(np.arange(n),np.diff(off));per=n//24;kind=np.arange(n)//per%4;maker=np.arange(n)//per//4
b0=F(a['rows']);f=F(land['rows']);X=feats(f,b0,idx,land);fin=land['fin']>0;ln=land['lines'].astype(int);ng=f.gaps-b0.gaps[idx]
own=feats(b0,b0,np.arange(n),dict(lines=np.zeros(n,int)))
p3=X['pits 3+ deep'];rough=np.abs(np.diff(f.h[:,:9],axis=1)).sum(1)
clean=~fin&(ng<=0);calm=~fin&(ng==0)&(ln==0)&(X['column 10']==0);clear=clean&(ln>0)&(ln<4)
out={};extra={}
def each(i): return np.arange(off[i],off[i+1])
def add(name,P,win,x=None): out[name]=(np.array(P,int),win);extra[name]=x
def beats(P): P=np.array(P,int).reshape(-1,3);return v[:,P[:,1]]>v[:,P[:,2]]
# 1. Leave the column beside the open one alone
P=[]
for i in np.where(b0.h[:,8]>=b0.h[:,9])[0]:
    r=each(i);r=r[calm[r]];on=f.h[r,8]>b0.h[i,8];A=r[~on];B=r[on]
    if len(A)and len(B):
        x=A[np.lexsort((p3[A],rough[A]))[0]];y=B[np.lexsort((p3[B],rough[B]))[0]]
        if rough[x]<=rough[y]+2:P.append((i,x,y))
add('low beside',P,beats(P))
# 2. Wait, or clear one to three lines. The smoothest landing of each kind, a deep slot counting as six more; then the higher-worth kind has to be at least about as smooth
even=rough+6*p3
def kinds(G,B,W,least): # least: how much smoother the clear's board has to be for the pair to count, negative if it may be rougher
    P=[]
    for i in G:
        r=each(i);x=r[B[r]];y=r[W[r]]
        if len(x)and len(y):
            x=x[even[x].argmin()];y=y[even[y].argmin()]
            if least(even[y]-even[x]):P.append((i,x,y))
    return np.array(P,int).reshape(-1,3)
good=calm&~((f.h[:,8]>b0.h[idx,8])&(b0.h[idx,8]>=b0.h[idx,9])) # a good place to wait isn't on the column beside the open one
P=kinds(np.where((b0.gaps==0)&(b0.top<=10))[0],clear,good,lambda d:d<=1)[:,[0,2,1]];add('tidy: wait',P,beats(P)) # d: waiting leaves it so much rougher
over=own['cells over gaps'][idx]
P=kinds(np.where((b0.gaps>0)&(b0.run<3))[0],clear&((X['cells over gaps']<over)|(ng<0)),calm,lambda d:d>=0);add('gap: clear above it',P,beats(P))
# 3. No slot three deep
cost=8*f.gaps+np.abs(np.diff(f.h[:,:9],axis=1)).sum(1)+.2*f.h.sum(1)
P=[]
for i in range(n):
    r=each(i);r=r[calm[r]];A=r[p3[r]<=own['pits 3+ deep'][i]];B=r[p3[r]>own['pits 3+ deep'][i]]
    if len(A)and len(B):P.append((i,A[cost[A].argmin()],B[cost[B].argmin()]))
add('no deep slot',P,beats(P))
best=np.stack([[off[i]+v[k,off[i]:off[i+1]].argmax() for i in range(n)] for k in range(6)])
if __name__=='__main__':
    print(tag,n,'boards')
    for k,(P,w) in out.items():
        i=P[:,0];np.save(f'{tag}/pairs-{k.replace(" ","-").replace(":","")}.npy',P);loss=np.median(v[:,P[:,1]]-v[:,P[:,2]],0)
        al=w.all(0).mean();se=(al*(1-al)/len(P))**.5
        print(f'{k:22s} pairs {len(P):6d} = {100*len(P)/n:4.1f}% of boards. agree by network',np.round(100*w.mean(1),1),f'all six {100*al:.1f} ± {100*se:.1f}  five or more {100*(w.sum(0)>=5).mean():.1f}  none {100*(~w).all(0).mean():.1f}  worth, median {np.median(loss):.2f}')
        print(' '*24,'all six, by board kind (tidy, 3% slips, 10% slips, 30% simple):',[round(100*w[:,kind[i]==s].all(0).mean()) for s in range(4)],' share of boards',[round(100*(kind[i]==s).mean()*4*len(P)/n) for s in range(4)],' by maker',[round(100*w[:,maker[i]==s].all(0).mean()) for s in range(6)])
