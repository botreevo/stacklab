"""Looked at after tools/changes.py: what the changes for the worse cost, and whether 10 pieces of playing on say what 30 do.
usage: python3 tools/changesworse.py DIR OUT.csv     1,500 races a pair. Spread of the true gains from the two halves of the playouts,
taken as normal within each band of how far apart the old search puts the two landings. Errors: 200 redraws of the races."""
import csv,glob,sys,numpy as np
from math import erf,exp,pi,sqrt
rng=np.random.default_rng(1);D,OUT=sys.argv[1:];W=csv.writer(open(OUT,'w',newline=''),lineterminator='\n');W.writerow('pair,cost_of_worse_a_race,error,share_worse_pct,error,correlation_10_30,noise_points_10,noise_points_30'.split(','))
def good(m,s): z=m/s; return s*exp(-z*z/2)/sqrt(2*pi)+m*(1+erf(z/sqrt(2)))/2
G={}
for p in 'FO NO NF BO BN'.split():
    R=[r for f in glob.glob(f'{D}/{p}-*.csv') for r in csv.reader(open(f))]
    race=np.array([int(r[1]) for r in R]);P=np.array([[float(v) for v in r[9:17]] for r in R]).reshape(-1,4,2);V=np.array([[float(v) for v in r[19:23]] for r in R]);old=np.abs(V[:,0]-V[:,1])
    m=P.mean(2);G[p]=np.bincount(race,m[:,3],1500)/1200
    c=lambda i,j,k:np.mean([np.mean((P[k,i,a]-P[k,i,a].mean())*(P[k,j,1-a]-P[k,j,1-a].mean())) for a in(0,1)])
    al=np.ones(len(R),bool)
    # 30-piece gain predicted by true 10-piece gain; and cost of bad changes by normal model per gap band
    bands=[old<10,(old>=10)&(old<30),old>=30]
    def bad(w):
        o=0;t=0
        for b in bands:
            q=np.repeat(np.where(b)[0],w[race][b]);x=P[q,3]
            s=sqrt(max(np.mean((x[:,0]-x[:,0].mean())*(x[:,1]-x[:,1].mean())),1e-6));mu=x.mean();o+=(good(mu,s)-mu)*len(q);t+=len(q)*(1+erf(-mu/s/sqrt(2)))/2
        return o/1500/1200,t/len(R)
    w1=np.ones(1500,int);e=np.array([bad(np.bincount(rng.integers(0,1500,1500),minlength=1500)) for _ in range(200)])
    v10,v30,cv=c(2,2,al),c(3,3,al),c(2,3,al)
    noise=[np.mean((P[:,j,0]-P[:,j,1])**2)/4 for j in(2,3)] # variance of 16-playout mean
    W.writerow([p,*(f'{x:.3f}' for x in(bad(w1)[0],e[:,0].std())),*(f'{100*x:.0f}' for x in(bad(w1)[1],e[:,1].std())),f'{cv/sqrt(v10*v30):.2f}',*(f'{x**.5:.0f}' for x in noise)])
for n,d in(('FO+NF-NO',G['FO']+G['NF']-G['NO']),('NO+BN-BO',G['NO']+G['BN']-G['BO']),('BO-FO',G['BO']-G['FO'])):print(n,'%.4f±%.4f'%(d.mean(),d.std()/1500**.5))
