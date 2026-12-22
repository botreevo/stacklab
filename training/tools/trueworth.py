# Is a network wrong about the boards a searching player meets? Reads samples from src/trueworth.c.
# usage: trueworth.py samples.csv [...]. SEs are clustered by game. Values predict greedy play, so the searching player
# beats them everywhere; what could change a choice is error that varies between boards with the same pieces left.
import csv,sys,numpy as np
R=[]
for k,f in enumerate(sys.argv[1:]):
    a=np.genfromtxt(f,delimiter=',',skip_header=1,invalid_raise=False,usecols=range(19));a=a[~np.isnan(a).any(1)];a[:,1]+=k*1e6;R.append(a)
R=np.concatenate(R);kind,game,left,H,O,V=R[:,0].astype(int),R[:,1],R[:,3],R[:,4],R[:,5],R[:,6]
s=R[:,[7,9]]-V[:,None];g=R[:,[11,13,15,17]]-V[:,None];names=['greedy path','search path','best replies','any valued']
G=np.unique(game,return_inverse=True)[1]
def cl(x,m): # mean and SE clustered by game
    y=x[m];e=np.bincount(G[m],y-y.mean(),G.max()+1);return y.mean(),np.sqrt((e**2).sum())/len(y)
sm,gm=s.mean(1),g.mean(1)
print(len(R),'boards',G.max()+1,'games')
for who,y in(('SEARCH result - value',sm),('GREEDY result - value',gm)):
    print(who);print('left:            ',*['%-14s'%x for x in('all','<20','20-59','60-159','160+')])
    for k in range(4):
        out=[]
        for lo,hi in((0,999),(0,20),(20,60),(60,160),(160,999)):
            m=(kind==k)&(left>=lo)&(left<hi);a,b=cl(y,m);out.append('%5.0f +- %-4.0f '%(a,b))
        print('%-13s'%names[k],*out)
# trend with pieces left removed, separately for each player: smooth function of left fitted on all boards
X=np.stack([np.ones_like(left),left,np.sqrt(left),left**2/340],1)
def resid(y):b=np.linalg.lstsq(X,y,rcond=None)[0];return X@b
ts,tg=resid(sm),resid(gm)
print('\nafter removing the trend with pieces left, by height (left>=20)')
for who,y in(('search',sm-ts),('greedy',gm-tg)):
    for k in range(4):
        out=[]
        for lo,hi in((0,5),(5,8),(8,11),(11,14),(14,21)):
            m=(kind==k)&(left>=20)&(H>=lo)&(H<hi)
            out.append('%5.0f +- %-4.0f(%d)'%(*cl(y,m),m.sum()) if m.sum()>9 else '-')
        print(who,'%-13s'%names[k],*out)
print('\nroom left for error that varies between boards (root mean square), and its upper 95% limit')
for who,z,t in(('search',s,ts),('greedy',g,tg)):
    z=z-t[:,None];n=z.shape[1];c=(z.sum(1)**2-(z**2).sum(1))/(n*(n-1))
    for lab,m in(('all kinds, <20',left<20),('all kinds, 20-59',(left>=20)&(left<60)),('all kinds, 60-159',(left>=60)&(left<160)),('all kinds, 160+',left>=160),('search boards, all',kind>0),('best replies, all',kind==2)):
        a,b=cl(c,m);print(who,lab,'estimate %d^2'%(np.sign(a)*abs(a)**.5),'upper limit %d'%max(0,a+1.64*b)**.5)
print('\nsearch boards against the greedy path, same pieces left')
for who,y in(('search',sm-ts),('greedy',gm-tg)):
    for k in(1,2,3):
        for lo,hi in((0,20),(20,340)):
            q=(left>=lo)&(left<hi);a,b=cl(y,q&(kind==k));c,d=cl(y,q&(kind==0));print(who,names[k],lo,hi,'%.0f +- %.0f'%(a-c,(b*b+d*d)**.5))
