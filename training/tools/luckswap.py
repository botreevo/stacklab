# Two dealers beside each other in hunts, from tools/luckswap.sh with DUMPS=1: python3 tools/luckswap.py WORK OUT     newL_*.csv and oldL_*.csv, the same hunts at level L
# OUT/levels.csv: push and tens of each, and the difference paired by hunt. OUT/wild.csv: deals whose best chance is over what can be true, by level and pieces to come, and how those hunts ended.
import sys,glob,re,csv,math
import numpy as np
W,O=sys.argv[1:3];P=.0425
def load(n):
    f=sorted(glob.glob(f'{W}/{n}_[0-9]*.csv'),key=lambda x:int(re.search(r'_(\d+)\.csv',x)[1]));return np.vstack([np.loadtxt(x,delimiter=',',ndmin=2) for x in f]) if f else None
def push(a):n=a[:,3]+a[:,10];m=a[:,4]+a[:,11];r=m.sum()/n.sum();return math.sqrt(r),(math.sqrt(((m-r*n)**2).sum())/n.sum()/2/math.sqrt(r) if r else 0)
def mean(x):return 100*x.mean(),100*x.std(ddof=1)/math.sqrt(len(x))
R=[]
for l in range(-20,21):
    a,b=load(f'new{l}'),load(f'old{l}')
    if a is None:continue
    want=P*abs(l);p=push(a);r=dict(level=l,push_wanted=want,hunts=len(a),new_push=p[0],new_push_err=p[1],new_off_percent=100*(p[0]/want-1) if l else 0,new_tens=mean(a[:,12])[0],new_tens_err=mean(a[:,12])[1])
    r['new_passes']=int(not l or abs(p[0]-want)<=max(.03*want,2*p[1]))
    if b is not None:
        n=min(len(a),len(b));k,b=a[:n],b[:n];assert (k[:,0]==b[:,0]).all();q=push(b);d=mean(k[:,12]-b[:,12])
        r|=dict(old_hunts=n,old_push=q[0],old_push_err=q[1],old_off_percent=100*(q[0]/want-1) if l else 0,old_tens=mean(b[:,12])[0],old_tens_err=mean(b[:,12])[1],new_less_old=d[0],diff_err=d[1])
    R.append(r);print({k:round(v,4) for k,v in r.items()})
names=list(max(R,key=len));w=csv.DictWriter(open(f'{O}/levels.csv','w'),names,lineterminator='\n');w.writeheader();[w.writerow({k:f'{v:.6g}' for k,v in r.items()}) for r in R]
out=[]
for who in('new','old'):
    for l in range(-20,21):
        fs=glob.glob(f'{W}/{who}{l}_[0-9]*.deals7')
        if not fs:continue
        g={int(x[0]):x[12] for x in load(f'{who}{l}')};d=np.vstack([np.fromfile(f,np.int32).reshape(-1,10) for f in fs]);d=d[d[:,1]>3];q=d[:,3:].view(np.float32).max(1)
        for lo,hi in((12,100),(9,11),(4,8)):
            on=(d[:,1]-1>=lo)&(d[:,1]-1<=hi);bad=on&(q>=.9999);hunts=sorted(set(d[bad,0]));e=[g[i] for i in hunts];out.append([who,l,lo,hi,on.sum(),bad.sum(),len(g),len(hunts),sum(e)])
w=csv.writer(open(f'{O}/wild.csv','w'),lineterminator='\n');w.writerow('dealer,level,to_come_from,to_come_to,deals,deals_with_a_claim_of_1_or_more,hunts,hunts_with_one,their_tens'.split(','));w.writerows([[f'{x:.6g}' if isinstance(x,float) else x for x in r] for r in out])
for r in out:
    if r[5]:print(r)
