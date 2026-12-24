"""Luck as the handicap in the app's rooms: plays each kind of player at each level, then pairs them up by the app's rules for a match.
  python3 tools/roomluck.py play DIR FIRST GAMES CORES      build src/roomluck.c as ./roomluck first. env JUDGE=roll (Zen #38) or next (nes-value with the curve), DATA and NES as in src/appluck.c
  python3 tools/roomluck.py setting DIR OUT.csv [K]         the suggested levels, K x ln(pace ratio) / 2 either way in half steps held at 2 or at 3.5 for Zen, in whole steps held at 3 or 4 for nes-value, and how even matches come out
A match (the app's server/match.wac): each player's pace is points a second by the race score. The lead in seconds is t x (a - b) / (max + 1,200), and 20 of them held for 10 seconds wins. With both out, more points wins."""
import numpy as np,os,sys,csv,itertools,subprocess
from concurrent.futures import ThreadPoolExecutor
JUDGE=os.environ.get('JUDGE','roll');N=200;STEP,STOPS=(.5,(2,3.5)) if JUDGE=='roll' else (1,(3,4));L=[x*STEP for x in range(-int(STOPS[1]/STEP),int(STOPS[1]/STEP)+1)] # whole levels since the app went over to them
TABLE={'roll':([-2.3,-1.5,-1,-.5,0,.5,1,1.65,2.4],.8,.75),'next':([-2.3,-1.5,-1,-.5,0,.5,1,1.65,2.4],.8,.75)}[JUDGE] # pulls from -2 to 2, and what a half step adds past them
PLAYERS={'roll':{'zen':('roll','0'),'strong':('dist5','0'),'slip2':('dist5','.02'),'slip5':('dist5','.05'),'slip10':('dist5','.1')},'next':{'strong':('nes','0'),'dist5':('dist5','0'),'slip2':('nes','.02'),'slip5':('nes','.05'),'slip10':('nes','.1')}}[JUDGE]
def pull(l):t,d,u=TABLE;return t[int(2*l)+4] if abs(l)<=2 else t[8]+u*2*(l-2) if l>2 else t[0]+d*2*(l+2)
def play(D,first,games,cores):
    os.makedirs(D,exist_ok=True)
    def one(a):
        p,l=a;f=f'{D}/{p}_{l:g}.bin'
        if os.path.exists(f):return
        with open(f+'.part','wb') as o:subprocess.run(['nice','./roomluck',*PLAYERS[p],f'{pull(l):g}',first,games,str(N)],stdout=o,check=True)
        os.rename(f+'.part',f)
    with ThreadPoolExecutor(cores) as x:list(x.map(one,[(p,l) for l in sorted(L,key=abs) for p in PLAYERS]))
_c={}
def load(D,p,l):
    if (p,l) not in _c:x=np.fromfile(f'{D}/{p}_{l:g}.bin',np.uint8).reshape(-1,4*N+4+N);o=x[:,:4*N+4].copy().view(np.int32);s=o.copy();s[:,0]=0;G=min(os.path.getsize(f'{D}/{f}') for f in os.listdir(D) if f.endswith('.bin'))//(4*N+4+N);_c[p,l]=(s[:G],o[:G,0].copy()) # race score after n pieces; pieces landed, N+1 if still going
    return _c[p,l]
def match(A,B,sa,sb,step=.5):
    """who comes first: 1 a, 0 b, .5 level; and when. sa, sb: seconds a piece"""
    (a,la),(b,lb)=A,B;end=min(N*sa,N*sb);t=np.arange(step,end+1e-9,step);na,nb=(t/sa+1e-9).astype(int),(t/sb+1e-9).astype(int);fa,fb=a[:,na],b[:,nb];x,y=np.maximum(fa,0.),np.maximum(fb,0.)
    lead=t*(x-y)/(np.maximum(x,y)+1200);sign=np.where(lead>=20,1,np.where(lead<=-20,-1,0));w=int(10/step);G=len(a);run=np.zeros(G,int);last=np.zeros(G,int);won=np.full(G,.5);when=np.full(G,float(end));going=np.ones(G,bool)
    for i in range(len(t)):
        s=sign[:,i];run=np.where((s==last)&(s!=0),run+1,0);last=s;out=going&(la<=na[i])&(lb<=nb[i]);win=going&(run>=w)&~out;won[win]=s[win]>0;when[win]=t[i];won[out]=(np.sign(fa[out,i]-fb[out,i])+1)/2;when[out]=t[i];going&=~(win|out)
        if not going.any():break
    won[going]=(np.sign(fa[going,-1]-fb[going,-1])+1)/2;return won,when
def setting(D,out,K):
    M=4000;rng=np.random.default_rng(21);ln=lambda p:np.where(p>0,np.log(np.maximum(p,1e-9)),-99.);SP=[(2,2),(1.2,1.2),(3,3),(2,2.5),(1.5,2.5),(2,1.5),(1.2,3.6)];rows=[]
    level=lambda u,v,c:np.clip(np.round(K*np.where((u<-50)&(v<-50),0,u-v)/2/STEP)*STEP,-c,c)
    for a,b in itertools.combinations_with_replacement(PLAYERS,2):
        for sa,sb in SP:
            if a==b and sa>sb:continue
            W={}
            def game(x,y):
                if (x,y) not in W:
                    A,B=load(D,a,x),load(D,b,y);G=len(A[0]);r=np.arange(G)
                    if a==b:B=tuple(np.roll(z,7,0) for z in B)
                    w,t=match(A,B,sa,sb);W[x,y]=(1-w.mean(),A[0][r,(t/sa+1e-9).astype(int)]/t,B[0][r,(t/sb+1e-9).astype(int)]/t,np.mean(A[1]<=t/sa+1e-9),np.mean(B[1]<=t/sb+1e-9))
                return W[x,y]
            z=game(0,0);G=len(z[1]);i,j=rng.integers(0,G,(M,3)),rng.integers(0,G,(M,3));qa,qb=ln(z[1][i]),ln(z[2][i]);got=[]
            for c in STOPS:
                h=level(np.median(qa,1),np.median(qb,1),c);first=np.array([game(-x,x)[0] for x in h]);na,nb=np.empty((M,3)),np.empty((M,3))
                for x in set(h):s=h==x;p=game(-x,x);na[s]=ln(p[1][j[s]])+x/K;nb[s]=ln(p[2][j[s]])-x/K
                k=level(np.median(np.c_[qa,na],1),np.median(np.c_[qb,nb],1),c);got+=[np.median(h),100*first.mean(),100*np.mean([game(-x,x)[0] for x in k])]
            m,n=np.median(z[1]),np.median(z[2]);rows.append([a,b,sa,sb,round(m/n,2) if min(m,n)>0 else 'inf' if m>0 else 'none',round(100*z[0],1),*[round(float(v),1) for v in got]])
    if out!='-':w=csv.writer(open(out,'w'),lineterminator='\n');w.writerow(['better','weaker','better: seconds a piece','weaker','pace ratio','weaker wins % at 0',f'level, stop at {STOPS[0]}','weaker wins %','after 3 more matches',f'level, stop at {STOPS[1]}','weaker wins %','after 3 more matches']);w.writerows(rows)
    far=lambda r:r[4]=='inf' or r[4]!='none' and max(r[4],1/max(r[4],1e-9))>1.65
    for name,q in(('all',rows),('over 1.65 apart',[r for r in rows if far(r)]),('nearer',[r for r in rows if not far(r)])):print(f'K {K:g}',name,len(q),*('%s %.1f'%(t,np.mean([abs(r[c]-50) for r in q])) for t,c in(('at 0',5),(f'stop {STOPS[0]}',7),('then',8),(f'stop {STOPS[1]}',10),('then',11))),'| 40 to 60%%: at 0 %d, '%sum(40<=r[5]<=60 for r in q)+f'stop {STOPS[0]} %d, stop {STOPS[1]} %d'%tuple(sum(40<=r[c]<=60 for r in q) for c in(7,10)))
if sys.argv[1]=='play':play(sys.argv[2],*sys.argv[3:5],int(sys.argv[5]))
else:setting(*sys.argv[2:4],float(sys.argv[4]) if len(sys.argv)>4 else 8)
