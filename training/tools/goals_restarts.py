# goals_restarts.py, in the same folder as goals_fresh.py : pieces per n-or-better with restarts. The rule is found on the first half of the games and scored on the second.
import glob,os,subprocess,sys,csv,math
import numpy as np
T=os.path.join(os.path.dirname(os.path.abspath(__file__)),'newgame.py');out=[]
os.makedirs('ev/re/in',exist_ok=True)
def load(p):
    f=sorted(glob.glob(p),key=lambda s:int(s.rsplit('-',1)[1][:-4]));return np.concatenate([np.fromfile(x,'<f4').reshape(-1,102) for x in f]) if f else None
def job(game,n,search,A,B):
    a,b=f'ev/re/in/{game}-{n}-{search}-fit.f32',f'ev/re/in/{game}-{n}-{search}-test.f32';A.tofile(a);B.tofile(b);o=f'ev/re/in/{game}-{n}-{search}.csv'
    if A[:,101].sum()<40:return
    r=subprocess.run([sys.executable,T,'paths',a,b,o],capture_output=True,text=True)
    if r.returncode:print(game,n,r.stderr[-300:]);return
    end=np.where(B[:,101]>0,B[:,100],100);p=end if n<10 else np.full(len(B),100.);h=B[:,101];v=h.sum()/p.sum();e=np.std(h-v*p)*len(p)**.5/p.sum()
    print(f'{game} {n}+ {search}: play every game out {1/v:.1f} ± {e/v/v:.1f}',end='')
    for q in csv.DictReader(open(o)):
        q.update(game=game,goal=n,search=search);out.append(q)
        if q['rule'] in('quit when hopeless','best rule','chance / start < pieces left / 100'):print(f" | {q['rule']} {float(q['pieces_a_hit']):.1f} ± {float(q['error']):.1f}, quits {q['quit_pct']}%, {q['pieces_a_game']} a game",end='')
    out.append(dict(game=game,goal=n,search=search,rule='play every game to 100 pieces',pieces_a_hit=f'{1/v:.1f}',error=f'{e/v/v:.1f}'));print(flush=True)
for game in ('known','even','kind'):
    for n in range(1,11):
        X=load(f'ev/fresh/{game}-0-{n}-*.f32')
        if X is None:continue
        if n==10 and game!='kind': # the exact chance in place of the count
            f=sorted(glob.glob(f'ev/fresh/{game}-0-10-*.csv'),key=lambda s:int(s.rsplit('-',1)[1][:-4]));X[:,101]=[float(r['exact']) for x in f for r in csv.DictReader(open(x))]
        k=len(X)//2;job(game,n,'none',X[:k],X[k:])
        S=load(f'ev/fresh/{game}-4-{n}-*.f32')
        if S is not None and n<10:job(game,n,'four',X[:k],S)
X=load('ev/re/n-*.f32')
if X is not None:
    k=len(X)//2;job('make-ten player',10,'none',X[:k],X[k:]);S=load('ev/re/s-*.f32')
    if S is not None:job('make-ten player',10,'four',X,S)
f=list(dict.fromkeys(k for r in out for k in r));w=csv.DictWriter(open('ev/restarts.csv','w'),['game','goal','search']+[k for k in f if k not in('game','goal','search','target')],extrasaction='ignore',lineterminator='\n');w.writeheader();w.writerows(out)
