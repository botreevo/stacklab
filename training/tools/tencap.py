"""The cap on wild claims for a network's live % (PLAN.md, "honest enough for the app"): python3 tools/tencap.py FOLDER, with the games, samples, averages, curves and weights under the names below."""
import json,sys,glob,os,re
os.environ['RENET']='1';sys.path[:0]=['tools','app'];import numpy as np,tensearched as X
T=X.T;D=sys.argv[1]+'/';J=json.load(open(D+'curves.json'));W={'old':D+'b/v2.weights','four':D+'v4.weights'};F={k:np.array(J[k]['far']).ravel() for k in W};Nr={k:np.array(J[k]['near']).ravel() for k in W}
far=lambda k,n,c:X.says(np.stack([n,np.maximum(c,1e-12)],1),None,F[k]);near=lambda k,n,c:X.says(np.stack([n,np.maximum(c,1e-12)],1),None,Nr[k])
def traces(p,first,games):
    N,C,G=[],[],[]
    for f in range(first,first+games,250):
        t=np.fromfile(f'{D}{p}-{f}.trace','<f4').reshape(-1,4);e=np.flatnonzero(t[:,0]==0);g=np.searchsorted(e,np.arange(len(t)));k=t[:,0]>20;N.append(t[k,0]);C.append(12.25*t[k,1]);G.append(f+g[k])
    return map(np.concatenate,(N,C,G))

n,c,g=traces('s1/pick57',57000000,60000);p=far('four',n.astype(float),c.astype(float));w=g==57034281
top=np.array([p[(n==i)&~w].max() if i>20 else 0 for i in range(101)])
z=np.load(D+'b/near/fit.npz');d=z['d'];a=np.empty(len(d));f=np.zeros(len(d))
for j in range(4):t=np.loadtxt(f'{D}b/near/fit-four-{j}.txt',ndmin=2);a[j::4]=t[:,0];f[j::4]=t[:,1]
pn=near('four',d[:,0].astype(float),a);k=(f==0)&(a>0)&(d[:,0]<=20)
for i in range(9,21):top[i]=pn[k&(d[:,0]==i)].max()
cap=np.minimum(1,2*np.maximum.accumulate(top[::-1])[::-1]);cap[:9]=1
print('cap, %:',{i:round(100*float(cap[i]),1) for i in(100,95,90,85,80,70,60,50,40,30,21,20,15,12,10,9)})
def tell(name,n,p):o=p>cap[n.astype(int)];print(name,len(p),'shown, over the cap',o.sum(),'= 1 in %.0f'%(len(p)/max(1,o.sum())));return o
n2,c2,g2=traces('s2/pick61',61000000,40000);o=tell('61m, above 20',n2,far('four',n2.astype(float),c2.astype(float)));print('  games',np.unique(g2[o]))
S={}
for nm,pre,sam in(('tidy',D+'a/claim/deeptest/t',D+'b/near/test'),('untidy',D+'u/u',D+'untidy')):
    for k_ in('old','four'):
        X.BOARDS.clear();X.GAMES.clear();e,H,G=X.load(W[k_],pre);k=e[:,0]>20;q=far(k_,e[k,0],e[k,1]);S[nm,k_]=(e[k,0],q,e[k,2],G[k])
    B=np.concatenate(X.BOARDS)[k];n_,q,y,G=S[nm,'four'];o=tell(nm+', above 20',n_,q);
    for i in np.flatnonzero(o)[:12]:print('  ',n_[i],'four %.3f old %.4f happened %.4f'%(q[i],S[nm,'old'][1][i],y[i]))
    r=np.maximum(S[nm,'old'][1],1e-7);y=y*1
    def score(p):v=np.bincount(G.astype(int) if G.max()<100 else np.unique(G,return_inverse=True)[1],(y*np.log(np.maximum(p,1e-7)/r)-(p-r)),100);t=y.sum();return 100*v.sum()/t,100*np.sqrt(((v-v.mean())**2).sum()*100/99)/t
    print('  score above 20 less old: as is %.4f ± %.4f, capped %.4f ± %.4f'%(*score(q),*score(np.minimum(q,cap[n_.astype(int)]))))
    z=np.load(sam+'.npz');d=z['d'];a=np.empty(len(d));f=np.zeros(len(d))
    for j in range(4):t=np.loadtxt(f'{sam}-four-{j}.txt',ndmin=2);a[j::4]=t[:,0];f[j::4]=t[:,1]
    k=(f==0)&(a>0)&(d[:,0]<=20);tell(nm+', 9 to 20',d[k,0],near('four',d[k,0].astype(float),a[k]))
# the wild game
L=open('results/tens/wild-claim-board.txt').read().strip().split('\n');A=[];cur=None
for l in L:
    m=re.match(r'(\d+) to come, piece (\d), claim (\S+), tetrises (\d)',l)
    if m:cur=[int(m[1]),float(m[3]),int(m[4]),[]];A.append(cur)
    elif re.fullmatch('[#.]{10}',l):cur[3].append(int(l.replace('#','1').replace('.','0'),2))
import export as E
w={k:E.read(W[k]) for k in W}
def bare(k,rows,n):
    b=np.ones((21,12));r=[0]*(20-len(rows))+rows
    for y in range(20):b[y,1:11]=[r[y]>>9-j&1 for j in range(10)]
    return 12.25*np.exp(np.clip(float(np.ravel(E.forward(w[k],b,E.clock(n),.05))[0]),-8,10)-10)
print('left, four bare, four shown, capped, present shown, %')
for n_,cl,t,rows in A:
    if 60<=n_<=90 or n_==100:
        v=[bare(k,rows,n_) for k in('four','old')];s=[float(far(k,np.array([float(n_)]),np.array([x/1.0]))[0]) for k,x in zip(('four','old'),v)]
        print(n_,'%.2f %.3f %.3f %.4f'%(100*v[0],100*s[0],100*min(s[0],cap[n_]),100*s[1]))
np.savetxt(D+'cap.csv',np.c_[np.arange(9,101),100*top[9:],100*cap[9:]],fmt='%.5g',delimiter=',',header='pieces_to_come,largest_shown_percent,cap_percent',comments='')
