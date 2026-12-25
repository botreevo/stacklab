# Two rules for luck in hunts at equal push, from tools/pushluck.sh's games (ten3): python3 tools/tiltluck.py WORK fit PRE | compare OUT
#   fit PRE      reads WORK/PREk_*.csv, k the strength or K: push and tens at each, and the k for +1, +2, +5, +10 and +20 by a smooth curve of ln k against ln push
#   show NAME... push, tens, luck dealt and where the push falls
#   compare OUT  WORK/newL (odds of 1 + K x chance) against WORK/oldL (the design), the same games. new's rate is moved to old's push along its own curve, WORK/t*_*.csv. Writes OUT
# PLAN.md, "Luck in hunts by the chance itself"
import sys,glob,re,csv,math
import numpy as np
W,step,*rest=sys.argv[1:];P=.0425;Levels=[1,2,5,10,20]
def load(n):
    f=[x for x in glob.glob(f'{W}/{n}_*.csv') if re.fullmatch(re.escape(n)+r'_\d+\.csv',x.split('/')[-1])]
    if not f:return None
    a=np.vstack([np.loadtxt(x,delimiter=',',ndmin=2) for x in f]);return a[np.argsort(a[:,0])]
def mean(x):return x.mean(),x.std(ddof=1)/math.sqrt(len(x))
def sums(a):return a[:,3]+a[:,10],a[:,4]+a[:,11]
def push(a):n,m=sums(a);r=m.sum()/n.sum();return math.sqrt(r),(math.sqrt(((m-r*n)**2).sum())/n.sum()/2/math.sqrt(r) if r else 0)
def grid(pre):
    names={m[1] for f in glob.glob(f'{W}/{pre}*_*.csv') if (m:=re.fullmatch(pre+r'([\d.]+)_\d+\.csv',f.split('/')[-1]))}
    k=sorted(names,key=float);return np.array([float(x) for x in k]),[load(pre+x) for x in k]
def fell(n):
    s={}
    for f in glob.glob(f'{W}/{n}_[0-9]*.left'):
        for x in open(f):
            if x[0]!='s':v=x.split(',');k=s.setdefault(int(v[0]),[0,0]);k[0]+=float(v[1]);k[1]+=float(v[2])
    T=sum(v[1] for v in s.values());return [100*sum(s[h][1] for h in s if a<=h<=b)/T for a,b in((3,3),(4,6),(7,10),(11,40),(41,100))]
def show(n):
    a=load(n);t=mean(100*a[:,12]);p=push(a);l=mean(a[:,5]+a[:,13]);d=mean(a[:,6]+a[:,13])
    print(f'{n:8s} {len(a):6d} push {p[0]:.4f} ± {p[1]:.4f} tens {t[0]:6.2f} ± {t[1]:.2f}% luck {l[0]:.3f} (due {d[0]:.3f}, 1 in {math.exp(l[0]):.1f}) choices {sums(a)[0].mean():.1f}  % of push at 3 | 4-6 | 7-10 | 11-40 | 41-100 to come: '+' '.join(f'{x:.0f}' for x in fell(n)));return t,p,l,a
def curve(k,push,deg):return np.polyfit(np.log(push),np.log(k),min(deg,len(k)-2))
if step=='show':[show(n) for n in rest]
elif step=='fit':
    k,A=grid(rest[0]);G=len(A[0]);assert all((a[:,0]==A[0][:,0]).all() for a in A)
    for x in k:show(rest[0]+f'{x:g}')
    rng=np.random.default_rng(1);D=np.stack([np.ones(G)]+[np.bincount(rng.integers(0,G,G),minlength=G) for _ in range(400)])
    T=np.stack([D@np.stack(sums(a)).T for a in A]);p=np.sqrt(T[:,:,1]/T[:,:,0]);want=np.log(P*np.array(Levels))
    for deg in(3,4,6):
        r=np.array([np.exp(np.polyval(curve(k,p[:,d],deg),want)) for d in range(401)]);c=curve(k,p[:,0],deg);miss=np.abs(np.polyval(c,np.log(p[:,0]))-np.log(k)).max()
        print('degree',deg,'largest miss in ln k',round(miss,4),*(f'+{l}: {x:.5g} ± {e:.2g}' for l,x,e in zip(Levels,r[0],r[1:].std(0,ddof=1))))
elif step=='compare':
    k,A=grid('t');gp=np.array([push(a)[0] for a in A]);gt=np.array([100*a[:,12].mean() for a in A]);o=np.argsort(gp);R=[]
    for l in Levels:
        if load(f'new{l}') is None:continue
        (tn,en),pn,ln,a=show(f'new{l}');(to,eo),po,lo,b=show(f'old{l}');assert (a[:,0]==b[:,0]).all();d,e=mean(100*(a[:,12]-b[:,12]))
        move=np.interp(po[0],gp[o],gt[o])-np.interp(pn[0],gp[o],gt[o]);n0,m0=sums(a);n1,m1=sums(b)
        print(f'  +{l}: new less old {d:+.2f} ± {e:.2f}, at equal push {d+move:+.2f} ({(d+move)/e:+.1f} errors)')
        R.append([l,len(a),tn,en,to,eo,d,e,d+move,pn[0],pn[1],po[0],po[1],ln[0],ln[1],lo[0],lo[1],n0.mean(),n1.mean(),*fell(f'new{l}'),*fell(f'old{l}')])
    with open(rest[0],'w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow('level,games,new_percent,new_err,old_percent,old_err,new_less_old,diff_err,new_less_old_at_equal_push,new_push,new_push_err,old_push,old_push_err,new_luck,new_luck_err,old_luck,old_luck_err,new_choices,old_choices'.split(',')+[f'{w}_push_percent_{x}_to_come' for w in('new','old') for x in('3','4_to_6','7_to_10','11_to_40','41_to_100')])
        for r in R:w.writerow([f'{x:.6g}' if isinstance(x,float) else x for x in r])
