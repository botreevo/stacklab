# ten.py : pieces a perfect ten with restarts, for the make-ten player. The rule from 300,000 games without search, scored on 300,000 others and on 40,000 with search
import glob,numpy as np,subprocess,sys,csv,os
os.makedirs('ev/re/in',exist_ok=True)
def L(p): # from the board whose chance is known exactly the chance stays what it was there, as that is what's counted at the end
    out=[]
    for x in sorted(glob.glob(p),key=lambda s:int(s.rsplit('-',1)[1][:-4])):
        a=np.fromfile(x,'<f4').reshape(-1,102);R=list(csv.DictReader(open(x[:-4]+'.csv')));assert len(R)==len(a)
        for z,r in zip(a,R):
            left=int(r['left']);assert abs(z[101]-(float(r['chance']) if left>=0 else 0))<1e-6
            if left>=0 and z[101]>0:z[100-left:max(int(z[100]),101-left)]=z[101];z[100]=max(z[100],101-left)
        out.append(a)
    return np.concatenate(out)
X=L('ev/re/n-*.f32');S=L('ev/re/s-*.f32');print(X.shape,S.shape);k=len(X)//2;X[:k].tofile('ev/re/in/ten-fit.f32');X[k:].tofile('ev/re/in/ten-test.f32');S.tofile('ev/re/in/ten-s.f32')
for n,B,t in(('none',X[k:],'ten-test'),('four',S,'ten-s')):
    h=B[:,101];p=np.full(len(B),100.);v=h.mean()/100;e=h.std()/len(h)**.5/100;print(n,'share',h.mean(),h.std()/len(h)**.5,'every game out',1/v,'±',e/v/v,flush=True)
    r=(subprocess.run([sys.executable,os.path.join(os.path.dirname(os.path.abspath(__file__)),'newgame.py'),'paths','ev/re/in/ten-fit.f32',f'ev/re/in/{t}.f32',f'ev/re/in/{t}.csv'],capture_output=True,text=True));print(r.stdout.split('\n')[-2],r.stderr[-200:])
    for q in csv.DictReader(open(f'ev/re/in/{t}.csv')):print(n,q['rule'],q['pieces_a_hit'],q['error'],'quits',q['quit_pct'],'a game',q['pieces_a_game'],'over best',q['pieces_a_hit_over_best'],q['over_best_error'],flush=True)
