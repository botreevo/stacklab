"""quit_worth.py: what a board is worth when a new game can be started at any time, fitted to games of a player that plays by chance alone.
usage: python3 tools/quit_worth.py GOAL MODEL OUT.f32 NAME...     each NAME.f32 from TRACK and NAME.h from HIDDEN of src/goals.c, played with STOP=1, or both and NAME.v from FIT of src/quitplay.c
The best restart rule and its price a piece come from tools/newgame.py. A board's outcome is 1 for a hit less the price for every piece until the game is
decided or given up by that rule. For a player that plays by worth already, its own rule and price take their place. Its difference from the network's chance is fitted, for each number still wanted, on the last hidden sums, the chance, its square root and 1."""
import sys,os,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));import newgame as N
from ending_head import T
goal=int(sys.argv[1]);model,out=sys.argv[2:4];names=sys.argv[4:]
P=[N.paths(n+'.f32') for n in names];paths=[np.concatenate(x) for x in zip(*P)];z=[];base=0
for n,p in zip(names,P):h=np.fromfile(n+'.h',T);h['game']=h['game']-(first:=int(open(n+'.csv').read(200).split('\n')[1].split(',')[0]))+base;z.append(h);base+=len(p[0])
z=np.concatenate(z);P,stop,hit,_=paths;n=len(stop);never=N.rate(*N.play(paths,lambda i,q,h:q>0))
if all(os.path.exists(x+'.v') for x in names): # played by worth already: its own rule and its own price
    V=np.concatenate([np.fromfile(x+'.v','<f4').reshape(-1,100) for x in names]);up=V<=0;up[:,0]=False;how='its own rule'
else:
    r,keep=N.solve(paths);rule=N.byKeep(keep,False);up=np.zeros((n,100),bool);how='best rule'
    for i in range(1,100):up[:,i]=~rule(i,P[:,i],None)
until=np.zeros((n,101),int);until[:,100]=stop # until[:,i]: the pieces played when a game going on from board i is next given up, or is decided
for i in range(99,-1,-1):until[:,i]=np.where(up[:,i+1]&(i+1<stop),i+1,until[:,i+1]) if i<99 else stop
end=until[:,0];got=hit*(end==stop);best=N.rate(got,end)
if how=='its own rule':r=best[0]/1000
print(f'goal {goal}: {n} games, price {r:.6f}, new game once lost {1000/never[0]:.1f} pieces a hit, {how} {1000/best[0]:.1f}')
i=100-z['left'].astype(int);g=z['game'].astype(int);s=(z['made']<goal)&(z['over']==0)&(i<stop[g]);z,i,g=z[s],i[s],g[s];k=goal-z['made'].astype(int);p=P[g,i];s=(z['open']>=k)&(p>0);z,i,g,k,p=z[s],i[s],g[s],k[s],p[s]
e=until[g,i];y=hit[g]*(e==stop[g])-r*(e-i)-p;W=np.zeros((11,67),'f4');new=np.zeros(len(y))
for j in range(1,goal+1):
    s=k==j
    if s.sum()<2000:print('few boards for',j);continue
    x=np.concatenate([z['h'][s],p[s,None],np.sqrt(p[s,None]),np.ones((s.sum(),1))],1).astype('f8');mu=x[:,:66].mean(0);sd=x[:,:66].std(0)+1e-6;q=x.copy();q[:,:66]=(q[:,:66]-mu)/sd
    w=np.linalg.solve(q.T@q+np.diag([30.]*66+[1e-3]),q.T@y[s]);new[s]=q@w;W[j,:66]=w[:66]/sd;W[j,66]=w[66]-(w[:66]/sd*mu).sum()
print(f'boards {len(y)}, error of the outcome {y.std():.4f}, with the fit {(y-new).std():.4f}, spread of the fit {new.std():.4f}');open(out,'wb').write(np.float32(r).tobytes()+W.tobytes())
