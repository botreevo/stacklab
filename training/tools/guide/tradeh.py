"""By how high the stack is, how often the burn is preferred at each rate. python3 tradeh.py"""
from tradeoff import *
a,off,land=allof('tt','t-all.bin','t-land.bin');P=np.load('tt/t-pairs.npy');x=off[:-1]+P[:,1];y=off[:-1]+P[:,2];head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True
D={(k,r):(lambda v:v[x]-v[y])(np.fromfile(f'tt/t-{k}-{r}.bin','f4')[~head].reshape(-1,3)[:,1]) for k in 'ABCDE' for r in(30,40,50)}
b=F(a['rows']);f=F(land['rows']);ln=land['lines'][x];mean=np.rint(b.h[:,:9].mean(1)).astype(int);ev=np.abs(np.diff(f.h[:,:9],axis=1)).sum(1);df=ev[y]-ev[x]
for nm,z in(('highest column',b.top),('mean height, columns 1-9',mean),('lines burned',ln),('rows ready',np.minimum(b.run,9)),('how much rougher the wait',np.minimum(df,10)),('highest after the wait',f.top[y])):
    print(nm)
    for u in np.unique(z):
        m=z==u
        if m.sum()>=30:print('  ',u,m.sum(),*[f"{r}: {100*np.mean([D[k,r][m]>0 for k in 'ABCDE']):.0f}%" for r in(30,40,50)],'  each 30',[round(100*(D[k,30][m]>0).mean()) for k in 'ABCDE'],'50',[round(100*(D[k,50][m]>0).mean()) for k in 'ABCDE'])
