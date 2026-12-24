# pad.py IN OUT H R D: a 16/24/64 rows-only network inside a larger rows-only shape, all added weights 0, so it values every board the same
import sys,numpy as np
H,R,D=map(int,sys.argv[3:6]);h,r,d=16,24,64;w=np.fromfile(sys.argv[1],'<f4')
def lay(H,R,D):return [(13,H),(10*H+1,R),(18*R+16,D),(D+1,D),(D+1,1),(D+1,1)]
P=[];i=0
for a,b in lay(h,r,d):P.append(w[i:i+a*b].reshape(a,b));i+=a*b
assert i==len(w),(i,len(w));k,rows,den,res,out,win=P;Q=[np.zeros(s,'<f4') for s in lay(H,R,D)]
Q[0][:,:h]=k;Q[1][-1,:r]=rows[-1]
for x in range(10):Q[1][x*H:x*H+h,:r]=rows[x*h:x*h+h]
for y in range(18):Q[2][y*R:y*R+r,:d]=den[y*r:y*r+r]
Q[2][18*R:,:d]=den[18*r:];Q[4][:d]=out[:d];Q[4][D]=out[d]
np.concatenate([q.ravel() for q in Q]).tofile(sys.argv[2])
print(H,R,D,13*H+(10*H+1)*R+(18*R+16)*D+D+1,'weights')
