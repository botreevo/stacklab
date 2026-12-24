"""level_test.py: how close tools/level.py comes to a known share, and whether the chances it leads to come true.
usage: python3 tools/level_test.py TABLE.csv OUT.csv NAME=GAMES.csv,GAMES.csv ...      a player each; NAME is the share, or any name if there's none
GAMES are lines as in level.py. Simulated players draw whole games of the goal they'd have, and look at their level when the game that passes 300, 1,000, 3,000 or
10,000 pieces ends. A file whose goal is 0 serves every goal (players that have none). GIVEUP=1: a game ends when its goal is lost. PLAYERS=2000"""
import csv,os,sys,numpy as np,multiprocessing as mp
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));import level as L
T=L.Table.read(sys.argv[1]);STOPS=(300,1000,3000,10000);GIVEUP=os.environ.get('GIVEUP')=='1';N=int(os.environ.get('PLAYERS',2000))
def read(files):
    G=np.concatenate([np.loadtxt(f,delimiter=',',ndmin=2) for f in files]);A={}
    for g in range(1,L.K+1):
        x=G[(G[:,2]==g)|(G[:,2]==0)];assert len(x),g;n=x[:,7].copy()
        if GIVEUP:lost=(x[:,4]==0)&(x[:,8]>0);n[lost]=100-x[lost,8]
        A[g]=x[:,5].astype(int),n.astype(int)
    return A
def one(job):
    name,files=job;A=read(files);rng=np.random.default_rng([24,*name.encode()]);seen={};R=[]
    for _ in range(N):
        b=m=n=0
        for stop in STOPS:
            while n<stop:
                f,p=A[max(b,1)];i=rng.integers(len(f));n+=int(p[i]);c=int(f[i])
                if c>b:b,m=c,1
                elif c==b and b:m+=1
            k=b,m,n
            if k not in seen:
                l=L.level(T,*k);f=A[max(b,1)][0];seen[k]=[*l[:3],*L.matches(T.chances(l[0],b),b),*L.matches(l[3]@T.c[:,max(b,1)],b),(f>=max(b,1)).mean(),(f>b).mean()]
            R.append((stop,b,m,n,*seen[k]))
    return name,np.array(R)
if __name__=='__main__':
    J=[(a.split('=')[0],a.split('=')[1].split(',')) for a in sys.argv[3:]]
    with mp.Pool(4) as p:R=p.map(one,J,1)
    with open(sys.argv[2],'w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow('player,pieces,best_mean,level,level_10,level_90,range_strong,range_weak,range_holds,match_true,match_level,match_weighted,beat_true,beat_level,beat_weighted,match_level_miss,match_weighted_miss,beat_level_miss,beat_weighted_miss'.split(','))
        for name,r in R:
            try:t=float(name)
            except ValueError:t=np.nan
            for s in STOPS:
                x=r[r[:,0]==s];q=np.quantile(x[:,4],(.5,.1,.9));ok=((x[:,5]<=t+1e-9)&(x[:,6]>=t-1e-9)).mean() if t==t else np.nan;m=100*x[:,7:].mean(0);d=100*np.abs(x[:,[7,9,8,10]]-x[:,[11,11,12,12]]).mean(0)
                row=[name,s,x[:,1].mean(),*q,x[:,5].mean(),x[:,6].mean(),100*ok,m[4],m[0],m[2],m[5],m[1],m[3],*d];w.writerow([f'{v:.4g}' if isinstance(v,float) else v for v in row])
                print(f'{name:>6} {s:6} pieces: best {row[2]:.2f} level {q[0]:.3f} ({q[1]:.3f} to {q[2]:.3f}) range holds {100*ok:.0f}% | match: true {m[4]:.1f} level {m[0]:.1f} weighted {m[2]:.1f} | beat: true {m[5]:.2f} level {m[1]:.2f} weighted {m[3]:.2f} | miss {d[0]:.1f} {d[1]:.1f} {d[2]:.1f} {d[3]:.1f}')
