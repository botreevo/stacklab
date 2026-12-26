from rules import *
trick=np.bincount(idx,ln==4,n)>0
def say(l,P,m):
    i,x,y=P.T;w=(v[:,x]>v[:,y])[:,m];print(f'{l:60s}{m.sum():5d} by network',np.round(100*w.mean(1)).astype(int),'four+ for rule',round(100*(w.sum(0)>=4).mean()),'two- for rule',round(100*(w.sum(0)<=2).mean()),'worth',round(float(np.median(np.median(v[:,x]-v[:,y],0)[m])),2))
P,w=out['no deep slot'];i=P[:,0];on=(f.h[P[:,1],8]>b0.h[i,8])&~trick[i]
for lo,hi in((0,5),(5,8),(8,11),(11,16)):say(f'slot v col 9, top {lo}-{hi-1}',P,on&(b0.top[i]>=lo)&(b0.top[i]<hi))
for r in range(5):say(f'slot v col 9, ready {r}',P,on&(np.minimum(b0.run[i],4)==r))
P,w=out['gap: clear above it'];i=P[:,0]
for g in(0,1):
  for r in range(3):say(f'gap: raises column 9 {g}, ready {r}',P,~trick[i]&((f.h[P[:,1],8]>b0.h[i,8])==g)&(b0.run[i]==r))
Q=kinds(np.where((b0.gaps>0)&(b0.run>=3))[0],clear&((X['cells over gaps']<over)|(ng<0)),calm,lambda d:d>=0);i=Q[:,0]
for r in(3,4):say(f'gap, ready {r}{"+" if r==4 else ""}',Q,~trick[i]&(np.minimum(b0.run[i],4)==r))
# how low is the ninth column in tidy boards
t=(b0.gaps==0)&(kind==0)&(b0.top>=4);print('tidy boards',t.sum(),'mean heights',np.round(b0.h[t].mean(0),1),'col 8 less col 9',np.round((b0.h[t,7]-b0.h[t,8]).mean(),2))
