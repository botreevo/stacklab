import json
from tradeoff import *;from draw import spots,board,CSS
a,off,land=allof('tt','t-all.bin','t-land.bin');P=np.load('tt/t-pairs.npy');x=off[:-1]+P[:,1];y=off[:-1]+P[:,2];head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True
D={};B={}
for k in 'ABCDE':
    for r in (30,40,50):
        q=np.fromfile(f'tt/t-{k}-{r}.bin','f4')[~head].reshape(-1,3)[:,1];D[k,r]=q[x]-q[y];B[k,r]=np.array([q[s:e].argmax() for s,e in zip(off[:-1],off[1:])])
b=F(a['rows']);ln=land['lines'][x];s={r:np.stack([D[k,r]>0 for k in 'ABCDE']).sum(0) for r in(30,40,50)};pk={r:sum((B[k,r]==P[:,1]) | (B[k,r]==P[:,2]) for k in 'ABCDE') for r in (30,40,50)}
r0=np.abs(np.diff(b.h[:,:9],axis=1)).sum(1)
PAT={10:(5,0,0),12:(5,5,0),14:(5,5,5)}
h=['<style>:root{--c1:#257de0;--c2:#f47230;--c3:#00b894;--axis:#a8a8a8}body{font:13px sans-serif;display:grid;grid-template-columns:repeat(6,1fr);gap:14px}',CSS,'</style>'];out={}
for piece in range(7):
    c=[]
    for t,(p,q,u) in PAT.items():
        near=(b.top==t)
        m=near&(a['piece']==piece)&(abs(s[30]-p)<=0)&(abs(s[40]-q)<=(1))&(abs(s[50]-u)<=0)&(pk[40]>=4)&(r0<=15);c.append(np.where(m)[0])
    print(N[piece],[len(z) for z in c],[np.bincount(ln[z],minlength=4)[2:].tolist() for z in c])
    if all(len(z) for z in c):
        for z in c:
            for j in z[:6]:h.append(f'<div>{j} {N[piece]} top{b.top[j]} lines{ln[j]} {s[30][j]}{s[40][j]}{s[50][j]}<div class="pair">'+''.join(board(a['rows'][j],spots(land[q[j]]),show=17) for q in(x,y))+'</div></div>')
open('ex-trade.html','w').write(''.join(h))
json.dump([dict(board=int(j),piece=N[a['piece'][j]],rows=a['rows'][j].tolist(),good=[list(map(int,c)) for c in spots(land[x[j]])],bad=[list(map(int,c)) for c in spots(land[y[j]])],votes={str(r):int(s[r][j]) for r in s}) for j in (1099,1074,333)],open('trade.json','w'))
