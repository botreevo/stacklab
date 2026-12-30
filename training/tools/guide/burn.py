"""When to burn, as programs on boards from strong play only. python3 burn.py TAG     writes TAG/pairs-RULE.npy, prints agreement
Rules 1, 2a and 3 are rules.py's as they were. The three about burning are new. No trick is on offer in any of them."""
from rules import *
trick=np.bincount(idx,ln==4,n)>0
up9=(f.h[:,8]>b0.h[idx,8])&(b0.h[idx,8]>=b0.h[idx,9]);newslot=p3>own['pits 3+ deep'][idx]
wait=~fin&(ln==0)&(X['column 10']==0)
cleanwait=wait&(ng<=0)&~newslot&~up9                    # covers nothing new, leaves no new slot three deep, stays off the column beside the open one
burn=~fin&(ln>0)&(ln<4)&(ng<=0)&~newslot                # the same for a burn, which may raise that column
mess=8*np.maximum(ng,0)+6*(p3-own['pits 3+ deep'][idx])+3*up9+rough
def pick(G,B,W,cw,least):
    P=[]
    for i in G:
        r=each(i);x=r[B[r]];y=r[W[r]]
        if len(x)and len(y):
            x=x[rough[x].argmin()];y=y[cw[y].argmin()]
            if rough[y]-rough[x]>=least:P.append((i,x,y))
    return P
has=np.bincount(idx,cleanwait,n)>0
for k in ('gap: clear above it',):del out[k]
P=pick(np.where((b0.gaps>0)&~trick)[0],burn&(ng<0)&~up9,wait&(ng<=0),rough,0);add('burn: opens a gap',P,beats(P))
P=pick(np.where(~has&~trick)[0],burn,wait,mess,-99);add('burn: no clean place',P,beats(P))
P=pick(np.where((b0.gaps==0)&~trick&(b0.top>=11))[0],burn&~up9,cleanwait,rough,4);add('burn: high and bumpy',P,beats(P))
if __name__=='__main__':
    print(tag,n,'boards')
    for k,(P,w) in out.items():
        i,x,y=P.T;np.save(f'{tag}/pairs-{k.replace(" ","-").replace(":","")}.npy',P);d=np.median(v[:,x]-v[:,y],0);e=(w.mean(1)*(1-w.mean(1))/len(P))**.5
        hold=(w.mean(1)>=.75).all()and(w.sum(0)>=5).mean()>=.7
        print(f'{k:22s} pairs {len(P):5d} = {100*len(P)/n:4.1f}%  by network',np.round(100*w.mean(1),1),f'(± up to {100*e.max():.1f}) all six {100*w.all(0).mean():.1f} five+ {100*(w.sum(0)>=5).mean():.1f} none {100*(~w).all(0).mean():.1f} worth {np.median(d):.2f}  its pick is best of all {100*(best[:,i]==x).mean():.0f}%, the other {100*(best[:,i]==y).mean():.0f}%  ','HOLDS' if hold else 'FAILS')
