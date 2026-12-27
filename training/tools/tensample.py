"""A sample of boards from held-out games, to check a port of the app's chances against what happened: python3 tools/tensample.py OUT.csv N KIND=GAMES...      GAMES as in tools/tenrefit.py
One board a game at most from each tenth of the game, 9 to 99 to come. rows: twenty times three hex digits from the top, bit 9 the leftmost. made: the exact chance at the game's end, x 12.25. luck: how much of that the pieces since the board brought, by the player's own network: made less 1.1 x luck has the same mean and less noise"""
import sys,glob,csv,numpy as np
import tenrefit as T
r=np.random.default_rng(84);kinds=[a.split('=') for a in sys.argv[3:]];each=int(sys.argv[2])//len(kinds);out=[]
for k,p in kinds:
    P=[];at=0
    for f in sorted(glob.glob(p+'*.claims')):
        o=f[:-7];c=np.fromfile(f,'f4').reshape(-1,3).astype(float);b=np.fromfile(o+'.boards','u2').reshape(-1,20);m=np.fromfile(o+'.more','f4').reshape(-1,2);P.append((c,b,m[:,0],m[:,1].astype(int)+at));at+=int(m[:,1].max())+1
    c,b,l,g=(np.concatenate(x) for x in zip(*P));q=np.flatnonzero((c[:,0]>=9)&(c[:,0]<=99));r.shuffle(q);_,i=np.unique(g[q]*10+(c[q,0]//10).astype(int),return_index=True);q=q[i];q=np.sort(r.choice(q,each,replace=False));h=T.overhang(b[q])
    for i,o in zip(q,h):
        n=int(c[i,0]);cells=int(T.bits[b[i]].sum());t=400-cells-4*n;assert t%40==0;out.append([k,int(g[i]),n,t//40,''.join('%03x'%v for v in b[i]),'%.6g'%(12.25*c[i,2]),'%.6g'%(12.25*l[i]),int(o)])
w=csv.writer(open(sys.argv[1],'w'),lineterminator='\n');w.writerow('kind,game,to_come,tetrises,rows,made,luck,overhang'.split(','));w.writerows(out);print(len(out))
