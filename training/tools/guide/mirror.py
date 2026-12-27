"""Does a mirrored board give the mirrored landings, with J and L, S and Z swapped?"""
import subprocess;from lib import *
a=np.fromfile('te/all.bin',A)[::6];m=a.copy()
m['rows']=np.packbits(np.pad(cells(a['rows'])[...,::-1],((0,0),(0,0),(6,0))),axis=-1).astype('u2')@np.array([256,1],'u2')
sw=np.array([0,1,3,2,5,4,6],'u1');m['piece']=sw[a['piece']]
def run(q):
    q.tofile('m-in.bin');subprocess.run(['./ask-A','list','m-in.bin','m-out.bin'],check=True);raw=np.fromfile('m-out.bin','u1');p=0;o=[]
    for i in range(len(q)):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;o.append(raw[p:p+n*L.itemsize].view(L));p+=n*L.itemsize
    return o
flip=lambda r:np.packbits(np.pad(cells(r)[...,::-1],((0,0),(0,0),(6,0))),axis=-1).astype('u2')@np.array([256,1],'u2')
x,y=run(a),run(m);bad=np.zeros(7,int);tot=np.zeros(7,int);lost=0;al=0
for i in range(len(a)):
    s={r.tobytes() for r in x[i]['rows']};t={r.tobytes() for r in flip(y[i]['rows'])};tot[a['piece'][i]]+=1;al+=len(s)
    if s!=t:bad[a['piece'][i]]+=1;lost+=len(s^t)
print('boards',len(a));[print(N[k],tot[k],'differ',bad[k]) for k in range(7)];print('landings',al,'on one side only',lost)
