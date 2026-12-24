"""The check of the short trial of src/strengths.c in PLAN.md: is the trained network weaker because the opinion got a larger share? Run where s2 (that program), early.bin, t/mini and t/sh are."""
import subprocess,os,sys,numpy as np
from concurrent.futures import ThreadPoolExecutor as Pool
os.environ['TEN_TABLE']='/home/user/work/w/ten/table10.bin'
G='models/hundred/goals-known-evenly-48000-avg3000.bin'
def play(name,first,n,w,m,spots=None):
    r=subprocess.run(['./s2','play',str(first),str(n),'5',repr(float(w)),m,O],capture_output=True,text=True,check=True,env={**os.environ,**({'SPOTS':spots} if spots else {})}).stdout
    return np.array([l.split(',') for l in r.split()],int)
P=Pool(3);L=(24,52,80,130)
# fixed boards: strong and weak play of the untrained network, 60 games each
list(P.map(lambda w:play('',5390000,60,w,G,f't/sh/{w}.spots'),(0,24,52,80,130)));open('t/sh/all.spots','wb').write(b''.join(open(f't/sh/{w}.spots','rb').read() for w in (0,24,52,80,130)))
def spr(m,f='t/sh/all.spots'):return [float(x) for x in subprocess.run(['./s2','spread',f,m,O],capture_output=True,text=True,check=True).stdout.split(',')]
s0=spr(G);out=open('t/sh/share.csv','w');print('weight,own_spread_before,own_spread_after,opinion_spread,share_before,share_after,matching_weight,before,after,before_at_same_share,made5_before,made5_after,made5_same_share,after_less_before,se,after_less_same_share,se2',file=out)
def one(l):
    s=spr(f't/mini/{l}.bin');w=l*s0[0]/s[0];N=2000;return l,s,w,[play('',5400000,N,x,m) for x,m in ((l,G),(l,f't/mini/{l}.bin'),(w,G))]
for l,s,w,(a,b,c) in P.map(one,L):
    f=lambda x,y:(lambda d:(d.mean(),d.std()/len(d)**.5))(x[:,4]-y[:,4]);sh=lambda own:l*s0[1]/(l*s0[1]+own)
    print(l,*['%.4f'%x for x in (s0[0],s[0],s0[1],sh(s0[0]),sh(s[0]),w,a[:,4].mean(),b[:,4].mean(),c[:,4].mean(),a[:,3].mean(),b[:,3].mean(),c[:,3].mean(),*f(b,a),*f(b,c))],sep=',',file=out,flush=True)
