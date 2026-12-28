"""The final check of the small table (PLAN.md): python3 tools/smallfinal.py FOLDER OUT.csv     FOLDER by tools/pushluck.sh: ZK<level>, Z0K0, ZFK<level> with the full table, ZSK<level> by the searching player"""
import sys,glob,csv,numpy as np
D=sys.argv[1]
def r(n,L):
    f=glob.glob(f'{D}/{n}K{L}_*.csv')
    if not f: return None
    a=np.vstack([np.loadtxt(x,delimiter=',') for x in f]);return a[np.argsort(a[:,0])]
out=[];T={}
for n,who in(('Z','small table'),('Z0','small table'),('ZF','full table'),('ZS','small table, searching player')):
    for L in(-10,-5,-2,-1,0,1,2,5,7,10,15,20):
        a=r(n,L)
        if a is None: continue
        x=a[:,4]+a[:,11];B=98*(.0425*L)**2;u=x/B if B else x;d=a[:,3]+a[:,10];e=d>=98;t=100*a[:,12];T[n[:2] if n!='Z0' else 'Z',L]=t
        out.append(dict(who=who,level=L,hunts=len(a),tens_percent=f'{t.mean():.2f}',tens_se=f'{t.std()/len(t)**.5:.2f}',deals=f'{d.mean():.1f}',most_used=f'{u.max():.6f}',used=f'{u.mean():.3f}',reach_end=int(e.sum()),used_at_end=f'{u[e].mean():.3f}' if e.any() else '',one_in_median=f'{np.exp(np.median(a[:,5]+a[:,13])):.4g}'))
w=csv.DictWriter(open(sys.argv[2],'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
for o in out: print(*o.values())
s={o['level']:o for o in out if o['who']=='small table'};up=[L for L in sorted(s) if L>=0]
print('1 over budget:',[L for L in up if L and float(s[L]['most_used'])>1.00001])
bad=[]
for i,a in enumerate(up):
    for b in up[i+1:]:
        x=T['Z',b]-T['Z',a];
        if x.mean()<-2*x.std()/len(x)**.5: bad.append((a,b,round(x.mean(),2)))
print('2 falls:',bad)
for L in up[1:]:
    x=T['Z',L]-T['ZF',L];m,se=x.mean(),x.std()/len(x)**.5;print(f'3 at {L}: small less full {m:+.2f} +- {se:.2f}','MISS' if m<-2*se and m<-2 else '')
for L in up[1:]: print(f"4 at {L}: used at the end {s[L]['used_at_end']}",('MISS' if float(s[L]['used_at_end'])<.9 else '') if L<=10 else 'MISS' if float(s[L]['tens_percent'])<98 else '')
print('6 at 0 spent',s[0]['most_used'])
