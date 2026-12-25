# Perfect tens under the approved luck design beside today's app rule, and the check of the strengths on fresh games: python3 tools/luckrates.py WORK OUT     from tools/pushluck.sh's games: newL (ten3), todayL (ten), chkhL, chkpL, morepL (points below 0 again, on other games)
# Writes OUT/rates.csv, OUT/check.csv, OUT/pieces-to-come.csv. The chance a game counts with: new, the chance once the third from last is dealt; today, 1 if some piece still works by then, as that rule never ends the hope there; level 0, works / 4.
import sys,glob,csv,math
import numpy as np
W,O=sys.argv[1:3];P=.0425
def load(n):
    f=sorted(glob.glob(f'{W}/{n}_[0-9]*.csv'));return np.vstack([np.loadtxt(x,delimiter=',',ndmin=2) for x in f]) if f else None
def mean(x):return x.mean(),x.std(ddof=1)/math.sqrt(len(x))
def push(n,m):r=m.sum()/n.sum();return math.sqrt(r),(math.sqrt(((m-r*n)**2).sum())/n.sum()/2/math.sqrt(r) if r else 0)
R=[]
for l in(-10,-5,0,1,2,5,10,20):
    a,b=load(f'new{l}'),load(f'today{l}');assert len(a)==10000 and len(set(a[:,0]))==10000
    t=a[:,12];luck=a[:,5]+a[:,13];p=push(a[:,3]+a[:,10],a[:,4]+a[:,11]);row=[l,len(a),*(100*x for x in mean(t)),100*(t>0).mean(),100*a[:,10].mean(),*p,push(a[:,3]+4/7*a[:,10],a[:,4]+4/7*a[:,11])[0],*mean(luck)]
    if b is None and l==0:u=a[:,2]/4;assert abs(u-t).max()<1e-6;b=a;row+=row[2:4]+[0,0,0,0]
    elif b is None:row+=['']*6
    else:
        assert (a[:,0]==b[:,0]).all();u=(b[:,2]>0)*1.;row+=[*(100*x for x in mean(u)),*(100*x for x in mean(t-u)),push(b[:,3],b[:,4])[0],b[:,5].mean()]
    R.append(row)
    th=a[a[:,10]>0];w=np.bincount(th[:,2].astype(int),minlength=5);print(l,'there',len(th),'by how many work',w[1:], 'third share of push',round(a[:,11].sum()/max(1e-9,(a[:,4]+a[:,11]).sum()),3), 'floor share',round(a[:,8].sum()/max(1e-9,a[:,4].sum()),3))
def out(n,h,rows):
    with open(f'{O}/{n}','w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(h);[w.writerow([f'{x:.6g}' if isinstance(x,float) else x for x in r]) for r in rows]
out('rates.csv','level,games,new_percent,new_err,new_games_not_0_percent,reach_third_from_last_percent,new_push,new_push_err,new_push_pooled,new_luck_dealt,new_luck_err,today_percent,today_err,new_less_today,diff_err,today_push,today_luck_dealt'.split(','),R)
C=[]
for kind,pre in(('hunt','chkh'),('points','chkp'),('points again','morep')):
    S={int(r['level']):float(r['strength']) for r in csv.DictReader(open(f'{W}/{kind.split()[0]}.csv'))}
    for l in range(-20,21):
        a=load(f'{pre}{l}');a=load(f'new{l}') if a is None and kind=='hunt' else a
        if a is None:continue
        p=push(a[:,3]+a[:,10],a[:,4]+a[:,11]) if kind=='hunt' else push(a[:,6],a[:,7]);want=P*abs(l);miss=100*(p[0]/want-1) if l else 0.
        ok=not l or abs(p[0]-want)<=max(.03*want,2*p[1]);C.append([kind,l,S[l],len(a),want,*p,miss,int(ok)]+([*mean(a[:,2]),*mean(a[:,1]),100*(a[:,5]==0).mean()] if kind!='hunt' else ['']*5))
    k=[c for c in C if c[0]==kind and c[1]];print(kind,'worst miss %',max(abs(c[7]) for c in k),'mean',np.mean([c[7] for c in k]),'largest in errors',max(abs(c[5]-c[4])/c[6] for c in k),'fail',[c[1] for c in k if not c[8]])
out('check.csv','mode,level,strength,games,push_wanted,push,push_err,miss_percent,passes,tetrises,tetrises_err,points,points_err,finished_percent'.split(','),C)
H=[]
for l in(-10,-5,1,2,5,10,20):
    s={}
    for f in glob.glob(f'{W}/new{l}_*.left'):
        for x in open(f):
            if x[0]!='s':v=x.split(',');k=s.setdefault(int(v[0]),[0,0]);k[0]+=float(v[1]);k[1]+=float(v[2])
    T=sum(v[1] for v in s.values());H+=[[l,h,int(s[h][0]),s[h][1]/s[h][0] if s[h][0] else 0.,100*s[h][1]/T] for h in sorted(s)]
    print(l,'% of the mean square by pieces to come',[(a,b,round(sum(100*s[h][1]/T for h in range(a,b+1)),1)) for a,b in((3,3),(4,6),(7,10),(11,40),(41,100))])
out('pieces-to-come.csv','level,pieces_to_come,choices,mean_square,percent_of_all'.split(','),H)
