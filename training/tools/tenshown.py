"""The app's perfect-ten chance: curves for a network asked both ways round, and how close what's shown is to what happens, for today's network and the new one. Run from training/.
  python3 tools/tenshown.py fit CURVES.json NEW:GAMES...          fits far and near. Every board counts the same, smoothing 100
  python3 tools/tenshown.py test CURVES.json OUT.csv KIND=OLD:NEW:GAMES,... ...
GAMES: the first part of the names of tools/tenhonest.sh's files (GAMES-0.claims and .boards, ...). NEW and OLD: the same for what src/tenboth.c makes of them, one network a file, with CAP=1 for the new one"""
import sys,os,json,csv;import numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tensearched as X
bits=np.array([bin(i).count('1') for i in range(1024)])
one=lambda d,b:(bits[b].sum(1)+4*d[:,0]==40)&(d[:,0]<=10)
def score(p,r,y,g): # how much likelier p makes what happened than r, hundredths of a point per ten, and its error over files
    p,r=np.maximum(p,1e-7),np.maximum(r,1e-7);u=np.unique(g,return_inverse=True)[1];x=np.bincount(u,y*np.log(p/r)-(p-r));t=y.sum();m=len(x);return 100*x.sum()/t,100*np.sqrt(((x-x.mean())**2).sum()*m/(m-1))/t
def load(arg,least):
    *said,games=arg.split(':');D=[];V=[];G=[];B=[]
    for i in range(100):
        if not all(os.path.exists(f'{s}-{i}') for s in said):continue
        c=np.fromfile(f'{games}-{i}.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(f'{games}-{i}.boards','u2').reshape(-1,20);v=np.stack([np.fromfile(f'{s}-{i}','f4').reshape(-1,5).astype(float) for s in said],1);assert len(v)==len(c)==len(b)
        four=bits[b].sum(1)+4*c[:,0]>40;ok=(c[:,0]%1==0)&(c[:,0]>=least)&(four|(c[:,0]>8));D.append(c[ok]);V.append(v[ok]);G.append(np.full(ok.sum(),i));B.append(b[ok])
    d=np.concatenate(D);d[:,2]*=12.25;return d,np.concatenate(V),np.concatenate(G),np.concatenate(B)
def fit():
    P=[load(a,3) for a in sys.argv[3:]];d,v,b=(np.concatenate([x[j] for x in P]) for j in(0,1,3));v=v[:,0];own=v[:,:2].max(1)
    k=(own>0)&~one(d,b);far=X.fit(np.stack([d[k,0],own[k],d[k,2]],1),None,100,None);k=(v[:,4]>0)&(d[:,0]>=9)&(d[:,0]<=20)&~one(d,b);near=X.fit(np.stack([d[k,0],v[k,4],d[k,2]],1),None,100,None)
    json.dump(dict(far=far.reshape(15,11).round(3).tolist(),near=near.reshape(15,11).round(3).tolist()),open(sys.argv[2],'w'))
def show(n,own,av,o,c):
    p=X.says(np.stack([n,np.maximum(own,1e-12)],1),None,c[0])*(own>0);a=n<=20;p[a]=(X.says(np.stack([n,np.maximum(np.minimum(av,1),1e-12)],1),None,c[1])*(av>0))[a];p[o]=own[o];return np.minimum(p,.999)
if sys.argv[1]=='fit':fit();sys.exit()
J=json.load(open('app-luck/ten-parts.json'))['shown'];A=[np.array(J[k]).ravel() for k in('far','near')];C=json.load(open(sys.argv[2]));N=[np.array(C[k]).ravel() for k in('far','near')]
bands=((81,99),(61,80),(41,60),(31,40),(21,30),(16,20),(12,15),(9,11));out=[]
for arg in sys.argv[4:]:
    kind,names=arg.split('=');P=[load(x,9) for x in names.split(',')];g=np.concatenate([x[2]+1000*i for i,x in enumerate(P)]);d,v,b=(np.concatenate([x[j] for x in P]) for j in(0,1,3));n=d[:,0];y=d[:,2];o=one(d,b)
    a=show(n,v[:,0,0],v[:,0,2],o,A);m=show(n,v[:,0,1],v[:,0,3],o,A);e=show(n,v[:,1,:2].max(1),v[:,1,4],o,N)
    print(f'\n== {kind}: {len(np.unique(g))},000 games, {len(d)} boards, {y.sum():.0f} tens\nto come   boards  happened   now  now,mirrored   new')
    err=lambda k:(lambda s,c:100*np.sqrt(((s-y[k].mean()*c)**2).sum())/k.sum())(np.bincount(np.unique(g[k],return_inverse=True)[1],y[k]),np.bincount(np.unique(g[k],return_inverse=True)[1]))
    for lo,hi in bands:
        k=(n>=lo)&(n<=hi);r=[100*x[k].mean() for x in(y,a,m,e)];print(f'{lo:3d}-{hi:<3d} {k.sum():8d}  {r[0]:.2f}±{err(k):.2f}  {r[1]:.2f}  {r[2]:.2f}  {r[3]:.2f}');out.append([kind,lo,hi,int(k.sum())]+['%.4g'%z for z in(r[0],err(k),*r[1:])])
    for part,k in(('all',n>0),('over 20',n>20),('9 to 20',(n<=20)&~o),('one to make, 9-10',o)):
        two=np.concatenate([a[k],m[k]]),np.concatenate([e[k]]*2),np.concatenate([y[k]]*2)/2,np.concatenate([g[k]]*2)
        x,z,t,h=two;s2=score(np.concatenate([e[k],e[k]]),x,t*1,h) if y[k].sum()>0 else (0,0)
        sc=lambda q:score(e[k],q,y[k],g[k]);print(f'score, {part}: new over now, boards as they are %+.2f±%.2f, mirrored %+.2f±%.2f'%(*sc(a[k]),*sc(m[k])))
    print('by what the new one shows: shows, happened, now shows, now mirrored')
    for part,q in(('over 20',n>20),('9-20',(n<=20))):
        for lo,hi in((0,.001),(.001,.003),(.003,.01),(.01,.02),(.02,.04),(.04,.08),(.08,.16),(.16,.4),(.4,1)):
            k=q&(e>=lo)&(e<hi)
            if k.sum()>=300:print(f'  {part:8s}{100*lo:5.1f}-{100*hi:<5.1f} {k.sum():8d}  {100*e[k].mean():.3f}  {100*y[k].mean():.3f}±{err(k):.3f}  {100*a[k].mean():.3f}  {100*m[k].mean():.3f}')
    for x,l in((a,'now'),(m,'now, mirrored'),(e,'new')):
        for lo,hi in((.01,.03),(.03,1)):
            k=(x>=lo)&(x<hi);print(f'  where {l} shows {100*lo:.0f} to {100*hi:.0f}%: shows {100*x[k].mean():.2f}, happened {100*y[k].mean():.2f}')
import csv;w=csv.writer(open(sys.argv[3],'w'));w.writerow('games,pieces_from,pieces_to,boards,happened,error,now,now_mirrored,new'.split(','));w.writerows(out)
