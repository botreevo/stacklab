# our own boards: 40,000 with 11 or more to come (a piece each) and a larger set with 12 to 40 to match by; written as Spots for tenback
import numpy as np,sys
import os;B=os.environ['BK'].rstrip('/')+'/'
b=np.fromfile(B+'own.boards','<u2').reshape(-1,20);c=np.fromfile(B+'own.claims','<f4').reshape(-1,3);m=np.fromfile(B+'own.more','<f4').reshape(-1,2);n=c[:,0].astype(int)
S=np.dtype([('pos','<i4'),('landing','<i4'),('n','<i4'),('cols','<u4',10),('rows','<u2',20),('lines','<i4'),('horizon','<i4'),('fin','<i4'),('score','<i4'),('tet','<i4')]);assert S.itemsize==112
def spots(i,f):
    r=b[i];x=np.zeros(len(i),S);x['pos']=np.arange(len(i));x['landing']=1000;x['n']=n[i];x['rows']=r;bits=(r[:,:,None]>>(9-np.arange(10)))&1
    x['cols']=(bits.astype(np.uint32)*(1<<(19-np.arange(20,dtype=np.uint32)))[None,:,None]).sum(1);x['tet']=10-(bits.sum((1,2))+4*n[i])//40;x.tofile(f);np.save(f+'.idx',i)
g=np.random.default_rng(7);ok=np.flatnonzero((n>=11)&(c[:,1]>0));print(len(n),'boards',len(ok),'with 11 or more')
# each game counts by its live boards: drawn in proportion to the chance at stake, as for the search settings
print('live share',(c[ok,1]>1e-6).mean());i=g.choice(ok,40000,replace=False);spots(i,B+'ownnext')
q=np.flatnonzero((n>=12)&(n<=40));i=g.choice(q,min(len(q),400000),replace=False);spots(i,B+'ownmatch')
q=np.flatnonzero((n==10));i=g.choice(q,min(len(q),6000),replace=False);spots(i,B+'own10')
