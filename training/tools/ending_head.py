"""ending_head.py: the chance of each final count while going for goal n, fitted to how games ended.
usage: python3 tools/ending_head.py DIR TRAINPARTS TESTPARTS MODEL OUT.f32 [TENMODEL]
For each policy (0: the goal is lost, else k more are still wanted, or 1 once it's made) and each m from 1 to 10, one logistic output on the network's last
hidden sums: does the game end with at least m more Tetrises than now? Outputs for more than the board can still give aren't fitted: they're 0.
With TENMODEL the games of goal 10 were played by the separate ten player (TENPLAYER in src/goals.c) until ten was lost: its boards are ten more policies,
11 to 20 for 1 to 10 more wanted, on that network's sums."""
import numpy as np,sys,csv,os
T=np.dtype([('game','<u4'),('left','u1'),('made','u1'),('goal','u1'),('over','u1'),('final','u1'),('open','u1'),('spare','u1',2),('h','<f4',64)])
def load(d,parts):return np.concatenate([np.fromfile(f'{d}/{g}-{i}.h',T) for g in range(1,11) for i in parts if os.path.exists(f'{d}/{g}-{i}.h')])
def policy(z,two=False):
    k=np.where(z['over']==1,0,np.maximum(1,z['goal'].astype(int)-z['made']))
    return np.where(two&(z['over']==0)&(z['goal']==10),10+k,k)
def fit(x,y,l2=3.,steps=12):
    w=np.zeros(x.shape[1]);p0=np.clip(y.mean(),1e-5,1-1e-5);w[-1]=np.log(p0/(1-p0));reg=np.full(len(w),l2);reg[-1]=1e-3
    def loss(w):q=x@w;return np.logaddexp(0,q).sum()-(y*q).sum()+.5*(reg*w*w).sum()
    l=loss(w)
    for _ in range(steps):
        q=1/(1+np.exp(-np.clip(x@w,-30,30)));g=x.T@(q-y)+reg*w;v=q*(1-q);H=(x*v[:,None]).T@x+np.diag(reg);d=np.linalg.solve(H,g);t=1.
        while loss(w-t*d)>l and t>1e-3:t/=2
        w=w-t*d;n=loss(w)
        if l-n<1e-3*len(y)**.5*.01:break
        l=n
    return w
if __name__=='__main__':
    d,tr,te,model,out=sys.argv[1:6];two=len(sys.argv)>6;P=21 if two else 11;A=load(d,list(map(int,tr.split(','))));B=load(d,list(map(int,te.split(','))));
    if two:A=A[(A['goal']<10)|(A['over']==0)|(A['game']%4==0)] # ten needs many games, and most of their boards are after it's lost
    pa=policy(A,two);pb=policy(B,two);mu=np.zeros((P,64));sd=np.ones((P,64))
    for G in([*range(11)],[*range(11,P)]):
        if G:q=A['h'][np.isin(pa,G)];mu[G]=q.mean(0);sd[G]=q.std(0)+1e-6
    X=lambda z,k:np.concatenate([(z['h']-mu[k])/sd[k],np.ones((len(z),1))],1).astype('f8')
    W=np.zeros((P,10,65))
    for k in range(P):
        for m in range(1,11):
            s=(pa==k)&(A['open']>=m)
            if s.sum()<500:W[k,m-1,-1]=-20;continue
            y=(A['final'][s].astype(int)-A['made'][s]>=m)*1.
            if y.sum()<20 or (1-y).sum()<20:W[k,m-1,-1]=np.log((y.sum()+.02)/(len(y)-y.sum()+.02));continue
            W[k,m-1]=fit(X(A[s],k),y)
    # back to plain hidden sums
    w=W[:,:,:64]/sd[:,None];b=W[:,:,64]-(w*mu[:,None]).sum(-1);np.concatenate([w,b[:,:,None]],2).astype('<f4').tofile(out)
    net=np.fromfile(model,'<f4')[-650:].reshape(65,10);H=np.concatenate([B['h'],np.ones((len(B),1),'f4')],1)
    own=1/(1+np.exp(-np.clip(H@net,-30,30)));E=np.zeros((len(B),10))
    for k in range(P):
        s=pb==k;E[s]=1/(1+np.exp(-np.clip(X(B[s],k)@W[k].T,-30,30)))
    for m in range(1,11):E[B['open']<m,m-1]=0;own[B['open']<m,m-1]=0
    print('claim less what happened, points, for the goal itself: the network then the fitted head, by pieces to come')
    for g in range(1,10):
        r=[]
        for lo in range(90,0,-10):
            s=(B['goal']==g)&(B['over']==0)&(B['made']<g)&(B['left']>lo)&(B['left']<=lo+10);k=pb[s]-1;y=(B['final'][s]>=g)*1.;i=np.where(s)[0];a=own[i,k]-y;c=E[i,k]-y
            r.append(f'{lo+1}-{lo+10}: {100*a.mean():+.1f} {100*c.mean():+.1f}')
        print(g,' | '.join(r))
    s=(B['over']==0)&(B['made']<B['goal'])&(B['goal']<10);i=np.where(s)[0];k=pb[s]-1;y=(B['final'][s]>=B['goal'][s])*1.
    for name,Q in(('network',own),('head',E)):
        q=np.clip(Q[i,k],1e-6,1-1e-6);print(name,'log loss %.5f'%-(y*np.log(q)+(1-y)*np.log(1-q)).mean(),*[f'{e:.2f}: {100*(q[j].mean()-y[j].mean()):+.1f}' for e in np.arange(0,1,.1) for j in[(q>=e)&(q<e+.1)] if j.sum()>500])
    # every final count, all boards: mean claim against share, going for 8
    for g in(5,8,10):
        for lo in(90,60,30):
            s=(B['goal']==g)&(B['left']>lo)&(B['left']<=lo+10);r=[]
            for f in range(1,10):
                q=np.where(B['made'][s]>=f,1,np.take_along_axis(E[s],np.clip(f-B['made'][s].astype(int)-1,0,9)[:,None],1)[:,0]);r.append(f'{f}+ {100*q.mean():.1f}/{100*(B["final"][s]>=f).mean():.1f}')
            print('goal',g,'left',lo+1,'to',lo+10,'said/happened',' '.join(r))
    if two: # ten itself: what the ten player says, the fitted chance, what happened
        net=np.fromfile(sys.argv[6],'<f4')[-130:-65];z=B['h']@net[:64]+net[64];own10=np.exp(np.clip(z,-8,10)-10)
        for lo in range(90,-1,-10):
            s=(pb>10)&(B['left']>lo)&(B['left']<=lo+10)
            if not s.any():continue
            i=np.where(s)[0];y=B['final'][s]==10;c=E[i,pb[s]-11];gs,j=np.unique(B['game'][s],return_inverse=True);e=np.sqrt((np.bincount(j,y-c)**2).sum())/len(y)
            print(f'ten, left {lo+1}-{lo+10}: {len(y)} boards, ten player {100*own10[s].mean():.3f} fitted {100*c.mean():.3f} happened {100*y.mean():.3f} +- {100*e:.3f}')
