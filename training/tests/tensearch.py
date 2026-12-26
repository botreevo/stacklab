# tests/tensearch.sh: which games of src/tentime.c's TRACE files the training search plays otherwise
import sys,numpy as np
A={}
for l in open(sys.argv[1]):g,h,v=l.split();A.setdefault(int(g),[]).append((int(h),float(v)))
B={};first=int(sys.argv[3]);n=int(sys.argv[4]);bad=0;moves=0;games=0;worst=0
for f in range(first,first+n,250):
    t=np.fromfile(f'{sys.argv[2]}-{f}.trace','<f4').reshape(-1,4);g=f
    cur=[]
    for x in t:
        if x[0]==0:
            c=[(int(a[0]),a[1]) for a in cur if a[0]>12];mine=A.get(g,[]);games+=1;k=0
            for (h,v),(h2,v2) in zip(c,mine):
                if h!=h2 or abs(v-v2)>1e-4*abs(v)+1e-12:break
                k+=1
            moves+=k;same=k==len(c)==len(mine);bad+=not same
            if not same and bad<4:print('game',g,'same for',k,'of',len(c),len(mine),c[k:k+1],mine[k:k+1])
            g+=1;cur=[]
        else:cur.append(x)
print(games,'games,',bad,'differ,',moves,'moves the same')
assert not bad
