"""Where the pieces of hunts for a perfect ten go, and what a better rule for giving up could save: python3 tools/tenrules.py DIR NAME FIRST GAMES    DIR/NAME-FIRST.csv and .trace of 250 hunts each, by tools/tentime.sh
Today's rule is CUT of tools/tentime.py. The best rule by the chance and the pieces left is worked out backwards on each half of the hunts and scored on the other. Luck is taken out as there."""
import csv,sys
import numpy as np
D,N,first,games=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]);P=[];L=[];pay=[];known=[]
for f in range(first,first+games,250):
    R=list(csv.DictReader(open(f'{D}/{N}-{f}.csv')));t=np.fromfile(f'{D}/{N}-{f}.trace','<f4').reshape(-1,4);a=0
    for r,e in zip(R,np.flatnonzero(t[:,0]==0)):
        m=t[a:e];a=e+1;q=np.zeros(101);l=np.zeros(101);h=m[:,0].astype(int);q[h]=m[:,1];l[h]=m[:,2];P.append(q);L.append(l);pay.append(float(r['chance'])*12.25);known.append(100-int(r['left']))
P,L,pay,known=map(np.array,(P,L,pay,known));n=len(pay);half=np.arange(n)%2
CUT=np.exp(np.interp(np.arange(101),[30,70,80,90,100],np.log([1/20,1/8,1/4,1/2,1/2])))
left=100-known; ex=pay>0 # exactly known with `left` to come
later=np.zeros((n,102)) # luck of the moves with h or fewer to come
for h in range(1,101): later[:,h]=later[:,h-1]+L[:,h]*12.25
b=[np.polyfit(later[half!=k,100],pay[half!=k],1)[0] for k in(0,1)];beta=np.where(half==0,b[0],b[1])
def basis(q,h,kn): x=np.log(q+1e-9);return np.stack([np.ones_like(x),x,q*1e4]+[np.maximum(x-k,0) for k in kn],1)
def solve(r,tr,stop_known): # backwards; returns coefficients a piece count
    y=np.where(ex,np.maximum(pay-r*left,0) if stop_known else pay-r*left,0.);yc=np.zeros(n);keep={}
    val=y.copy();lk=np.zeros(n)
    for h in range(1,101):
        on=(P[:,h]>0)&(h>left)
        val=np.where(on,val-r,val);lk=np.where(on,lk+L[:,h]*12.25,lk)
        s=on&tr
        if h<100 and s.sum()>300:
            x=np.log(P[s,h]+1e-9);kn=np.quantile(x,[.1,.3,.5,.7,.9]);X=basis(P[s,h],h,kn);yy=val[s]-beta[s]*lk[s];w=1/(P[s,h]+1e-5);c=np.linalg.lstsq(X*w[:,None],yy*w,rcond=1e-8)[0]
            keep[h]=(c,kn);g=basis(P[on,h],h,kn)@c<=0;i=np.flatnonzero(on)[g];val[i]=0;lk[i]=0
    return keep,(val-beta*lk)[tr].mean()
def play(rule,r,stop_known,sel=slice(None)):
    out=np.zeros(n,bool);pc=np.where(ex,100,known).astype(float);got=np.where(ex,pay,0.);lk=np.zeros(n);
    if stop_known: k=ex&(pay<r*left);pc[k]=known[k];got[k]=0
    for h in range(100,0,-1):
        on=(P[:,h]>0)&(h>left)&~out
        if h<100: q=on&~rule(h,P[:,h],P[:,100]);out|=q;pc[q]=100-h;got[q]=0;on&=~q
        lk[on]+=L[on,h]*12.25
    return pc,got-beta*lk,out
def rep(name,pc,g,ref=None):
    r=pc.mean()/g.mean();e=r*np.std(pc/pc.mean()-g/g.mean())/n**.5;s=f"{name}: {r:.0f} ± {e:.0f} pieces a ten, {pc.mean():.1f} pieces a hunt, {100*g.mean():.3f}%"
    if ref: a=ref[0]/ref[0].mean()-ref[1]/ref[1].mean();d=pc/pc.mean()-g/g.mean();r0=ref[0].mean()/ref[1].mean();s+=f"; {100*(r/r0-1):+.2f} ± {100*np.std(d-a)/n**.5:.2f}% against today's rule"
    print(s);return pc,g
cut=lambda h,q,q0:q>=CUT[h]*q0
r=1/5737;t=play(cut,r,False);ref=rep("today's rule",t[0],t[1]);print('given up',t[2].mean())
rep('every hunt to 100',np.full(n,100.),pay-beta*later[:,100],ref);rep('until it cannot be made',np.where(ex,100,known).astype(float),pay-beta*later[:,100],ref)
u=play(cut,r,True);rep("today's rule, and stop when the counted chance isn't worth the pieces",u[0],u[1],ref)
K=[]
for k in(0,1):
    lo,hi=1/9000,1/3000
    for _ in range(12):
        m=(lo+hi)/2;kp,v=solve(m,half!=k,True)
        if v>0: lo=m
        else: hi=m
    K.append((kp,m));print('fold',k,'price',1/m)
pc=np.zeros(n);g=np.zeros(n);o=np.zeros(n,bool)
for k in(0,1):
    kp,m=K[k];rule=lambda h,q,q0:(basis(q,h,kp[h][1])@kp[h][0]>0) if h in kp else q>0
    a=play(rule,m,True);s=half==k;pc[s],g[s],o[s]=a[0][s],a[1][s],a[2][s]
rep('best rule by chance and pieces left, each half by the other',pc,g,ref);print('given up',o.mean())
# where the pieces go under today's rule
pc,g,o=t;tot=pc.sum();e=np.where(o|(pay==0),100-pc,0)
print('pieces in hunts that make no ten: %.1f%%'%(100*(1-(100*g).sum()/tot)))
gx=np.where(o,0,pay);print('hunts: given up %.1f%% of them, %.1f%% of pieces; lost before that %.1f%%, %.1f%%; reached a counted end %.1f%%, %.1f%%'%tuple(100*x for a in(o,~o&(pay==0),~o&(pay>0)) for x in(a.mean(),pc[a].sum()/tot)))
for lo,hi in((90,100),(80,90),(70,80),(60,70),(50,60),(40,50),(30,40),(20,30),(10,20),(0,10)):
    pl=np.clip(np.minimum(100-lo,pc)-(100-hi),0,None).sum()/tot;f=(~(~o&(pay>0)))&(100-pc>=lo)&(100-pc<hi);print(f'{hi} to {lo} to come: {100*pl:.1f}% of all pieces played here; hunts ending here {100*f.mean():.1f}%, holding {100*pc[f].sum()/tot:.1f}% of pieces')
