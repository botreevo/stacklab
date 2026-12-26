# How often the app's cap on a claim would touch a deal of luck in hunts, from tools/luckswap.sh with DUMPS=1: python3 tools/luckcap.py WORK OUT.csv
# The cap (Turbo2's, app-luck/ten-ending-4): with 12 or more to come after the piece, a claim x 12.25 over .15 at 12, .09 at 17, .055 at 25, .035 at 38, .0235 at 55, .0155 at 75, .0085 at 100 counts as next to nothing; straight lines of the logarithm between.
# highest: the largest claim as a share of the cap among those that don't pass it. in_tens: capped deals in hunts that had over an even chance of the ten in the end.
import sys,glob,re,csv
import numpy as np
W,O=sys.argv[1:3];N=[12,17,25,38,55,75,100];C=np.log([.15,.09,.055,.035,.0235,.0155,.0085]);R=[]
for who in('new','old'):
    for l in range(-20,21):
        fs=glob.glob(f'{W}/{who}{l}_[0-9]*.csv')
        if not fs:continue
        end={int(x[0]):x[12] for f in fs for x in np.loadtxt(f,delimiter=',',ndmin=2)};d=np.vstack([np.fromfile(f[:-3]+'deals7',np.int32).reshape(-1,10) for f in fs])
        d=d[d[:,1]>=13];n=d[:,1]-1;q=d[:,3:].view(np.float32);share=q/np.exp(np.interp(n,N,C))[:,None];top=share.max(1);over=top>1;h=sorted(set(d[over,0]));t=[end[i] for i in h]
        R.append([who,l,len(end),len(d),over.sum(),(top>1).mean()*100,len(h),sum(t),(top[~over].max() if (~over).any() else 0),(q.max(1)>=.9999).sum(),sum(over&np.array([end[i]>.5 for i in d[:,0]]))]);print(R[-1])
w=csv.writer(open(O,'w'),lineterminator='\n');w.writerow('dealer,level,hunts,deals_with_12_or_more_to_come_after,deals_over_the_cap,percent,hunts_with_one,their_tens,highest,deals_with_a_claim_of_1,in_tens'.split(','));w.writerows([[f'{x:.6g}' if isinstance(x,float) else x for x in r] for r in R])
