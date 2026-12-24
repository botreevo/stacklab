# python3 tools/tenmirror.py TABLE: how many boards' chances differ from their mirror image's
import sys,numpy as np
R=np.dtype([('lo','<u8'),('hi','<u8'),('p','<f4'),('e','<f4')]);rev=np.array([int(f'{i:010b}'[::-1],2) for i in range(1024)],np.uint64)
f=open(sys.argv[1],'rb')
for k in range(1,10):
    c=np.fromfile(f,'<u8',1)[0];r=np.fromfile(f,R,int(c));r=r[r['p']>0];r=r[np.argsort(r['lo'])];a=r['lo'];v=r['p']
    m=sum(rev[(a>>np.uint64(10*y)&np.uint64(1023)).astype(int)]<<np.uint64(10*y) for y in range(4));i=np.minimum(np.searchsorted(a,m),len(a)-1);h=a[i]==m;w=v[i][h];x=v[h]
    print(k,len(a),'mirror dead %.4f'%(1-h.mean()),'differs %.3f'%(abs(w/x-1)>1e-4).mean(),'by >4%% %.3f'%(abs(np.log(w/x))>.04).mean())
