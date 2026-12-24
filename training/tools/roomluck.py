"""Luck as the handicap in the app's rooms: plays each kind of player at each level, then pairs them up by the app's rules for a match.
  python3 tools/roomluck.py play DIR FIRST GAMES CORES      build src/roomluck.c as ./roomluck first. env JUDGE=roll (Zen #38) or next (nes-value with the curve), DATA and NES as in src/appluck.c
  python3 tools/roomluck.py setting DIR OUT.csv [K]         the suggested levels, K x ln(pace ratio) / 2 either way in half steps held at 2 or at 3.5 for Zen, in whole steps held at 3 or 4 for nes-value, and how even matches come out
  python3 tools/roomluck.py follow DIR OUT.csv              the suggestion taken up match after match, by several rules, for JUDGE=next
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
def follow(D,out,K=8,M=4000,LONG=10):
    """the suggestion taken up after every match: 3 matches at 0, a first suggestion held at 3, then LONG more matches with a stop at 4, by several rules for matches that end at or below zero"""
    import collections;ln=lambda p:np.where(p>0,np.log(np.maximum(p,1e-9)),-99.);SP=[(2,2),(1.2,1.2),(3,3),(2,2.5),(1.5,2.5),(2,1.5),(1.2,3.6)];rows=[]
    RULES=['now','leave out','one step','out, step','loser','twice']
    for a,b in itertools.combinations_with_replacement(PLAYERS,2):
        for sa,sb in SP:
            if a==b and sa>sb:continue
            won,pa,pb=[],[],[]
            for x in range(-4,5):
                A,B=load(D,a,-x),load(D,b,x);G=len(A[0]);r=np.arange(G)
                if a==b:B=tuple(np.roll(z,7,0) for z in B)
                w,t=match(A,B,sa,sb);won.append(w);pa.append(ln(A[0][r,(t/sa+1e-9).astype(int)]/t));pb.append(ln(B[0][r,(t/sb+1e-9).astype(int)]/t))
            won,pa,pb=map(np.array,(won,pa,pb));weak=100*(1-won.mean(1));m=[weak[4+x] for x in range(-4,5)]
            true=np.argmin(np.abs(weak-50))-4 # the fairest level
            for rule in RULES:
                rng=np.random.default_rng(22);R=np.arange(M);T=3+LONG;QA,QB=np.full((M,T),np.nan),np.full((M,T),np.nan);LA=np.zeros((M,T),int);low=np.zeros((M,T,2),bool);x=np.zeros(M,int);path=[];streak=np.zeros(M,int)
                for t in range(T):
                    j=rng.integers(0,G,M);u,v=pa[x+4,j],pb[x+4,j];QA[:,t]=u+x/K;QB[:,t]=v-x/K;LA[:,t]=x;low[:,t,0]=u<-50;low[:,t,1]=v<-50;w=won[x+4,j]
                    if t<2:continue
                    if rule=='loser' and t>2:x=np.clip(x+np.where(w>.5,1,np.where(w<.5,-1,0)),-4,4) # b lost: kinder to b
                    elif rule=='twice' and t>2: # the same player won twice running since luck last moved
                        s=np.where(w>.5,1,np.where(w<.5,-1,0));move=(s==streak)&(s!=0);x=np.clip(x+np.where(move,s,0),-4,4);streak=np.where(move,0,s)
                    else:
                        qa,qb=QA[:,:t+1].copy(),QB[:,:t+1].copy()
                        if rule in('leave out','out, step'): # on cruel luck an end at or below zero says nothing about pace at even luck
                            qa[low[:,:t+1,0]&(LA[:,:t+1]>0)]=np.nan;qb[low[:,:t+1,1]&(LA[:,:t+1]<0)]=np.nan
                        ma,mb=np.nanmedian(qa,1),np.nanmedian(qb,1);d=np.where((ma<-50)&(mb<-50),0,ma-mb);y=np.clip(np.round(K*d/2),-(3 if t==2 else 4),3 if t==2 else 4).astype(int)
                        x=np.clip(y,x-1,x+1) if rule in('one step','out, step') and t>2 else y
                    path.append(x.copy())
                P=np.array(path);first=P[0]
                for n in(0,3,6,10):
                    W=weak[P[n]+4]
                    rows.append([a,b,sa,sb,rule,n,round(W.mean(),1),round(np.abs(W-50).mean(),1),*[round(float(v),1) for v in((100*(P[n]*true<0).mean(),100*((P[:n+1]*true<0).any(0)&(first*true>0)).sum()/max(1,(first*true>0).sum()))if abs(true)>1 else(np.nan,np.nan))],int(true),round(np.abs(weak-50).min(),1)])
    if out!='-':w=csv.writer(open(out,'w'),lineterminator='\n');w.writerow(['better','weaker','better: seconds a piece','weaker','rule','matches after the first suggestion','weaker wins %','distance from even, a room','kind luck to the wrong player now %','right at first and wrong since at some time %','fairest level','distance at the fairest level']);w.writerows(rows)
    for rule in RULES:
        for n in(0,3,6,10):
            q=[r for r in rows if r[4]==rule and r[5]==n];t=[r[9] for r in q if abs(r[10])>1];v=[r[8] for r in q if abs(r[10])>1]
            print(f'{rule:10}{n:3} distance: pairing {np.mean([abs(r[6]-50) for r in q]):.1f}, room {np.mean([r[7] for r in q]):.1f} (best {np.mean([r[11] for r in q]):.1f}) | 40-60 {sum(40<=r[6]<=60 for r in q)} | {len(v)} pairings: wrong now {np.mean(v):.1f}%, worst {max(v):.0f}% | turned {np.mean(t):.1f}%, worst {max(t):.0f}%, over 5% in {sum(x>5 for x in t)}')
if sys.argv[1]=='follow':follow(*sys.argv[2:4])
elif sys.argv[1]=='play':play(sys.argv[2],*sys.argv[3:5],int(sys.argv[5]))
else:setting(*sys.argv[2:4],float(sys.argv[4]) if len(sys.argv)>4 else 8)
