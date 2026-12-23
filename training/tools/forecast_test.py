"""forecast_test.py: how well tools/forecast.py finds a known skill, and how true its chances for the next game are.
usage: python3 tools/forecast_test.py TABLE.csv PLAYERS.csv OUT.csv
Simulated players draw their games from PLAYERS.csv, a second table from other games than TABLE.csv, so the tool never sees the players' own chances.
For each skill, way of playing and number of games: 400 players. All of a game's pieces are charged at that goal's mean length."""
import sys,csv,os,numpy as np,multiprocessing as mp
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));import forecast as F
T,P=F.Table.read(sys.argv[1]),F.Table.read(sys.argv[2]);SKILLS=(.1,.2,.3,.4,.5,.6,.7,.8,.9,1.)
def player(rng,i,games,how,quits):
    b=m=0;n=0.;goal=F.goals(how);C=np.cumsum(P.c[i],1)
    for u in rng.random(games):
        g=goal[b];c=min(F.K,int(np.searchsorted(C[g]/C[g,-1],u,'right')));n+=(P.until if quits else P.whole)[i,g]
        if c>b:b,m=c,1
        elif c==b and b:m+=1
    return b,m,round(n)
def one(a):
    t,n,how,quits,read=a;rng=np.random.default_rng([round(t*1000),n,how=='beat',quits]);i=int(np.argmin(abs(P.t-t)));seen={};R=[]
    for _ in range(400):
        r=player(rng,i,n,how,quits)
        if r not in seen:
            l=F.level(T,*r,read);s,w=F.weights(T,*r,read);b=r[0];g=F.goals(how)[b]
            seen[r]=[*l,*F.live(T.at(l[0])[0][0,g],b),*F.live(w@T.at(s)[0][:,g],b),*F.live(P.c[i,g],b)]
        R.append(seen[r])
    R=np.array(R);q=np.quantile(R[:,0],(.5,.1,.9));m=100*R[:,3:].mean(0)
    return [how,'when lost' if quits else 'never',read,t,n,*q,100*((R[:,1]<=t+.0026)&(R[:,2]>=t-.0026)).mean(),*m]
if __name__=='__main__':
    J=[(t,n,h,q,r) for h,q,r in(('match',False,'match'),('beat',False,'beat'),('beat',False,'match'),('match',False,'beat'),('match',True,'match')) for n in(1,5,20,100) for t in SKILLS]
    with mp.Pool() as p:R=p.map(one,J)
    with open(sys.argv[3],'w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow('goes_for,gives_up,read_as,skill,games,level,level_10,level_90,in_range,match_level,beat_level,match_weighted,beat_weighted,match_true,beat_true'.split(','));w.writerows([[f'{x:.4g}' if isinstance(x,float) else x for x in r] for r in R])
    for k in dict.fromkeys((r[0],r[1],r[2]) for r in R):
        print('goes for',k[0],'gives up',k[1],'read as',k[2])
        for n in(1,5,20,100):
            z=[r for r in R if tuple(r[:3])==k and r[4]==n];m=np.mean([r[8:] for r in z if r[3]>=.2],0)
            print(f'  {n} games: level at skill',' '.join(f'{r[3]}: {r[5]:.2f} ({r[6]:.2f}-{r[7]:.2f})' for r in z if r[3] in(.2,.4,.6,.8,1.)),f'| true skill in the range {m[0]:.0f}% | match: true {m[5]:.1f} level {m[1]:.1f} weighted {m[3]:.1f} | beat: true {m[6]:.1f} level {m[2]:.1f} weighted {m[4]:.1f}')
