"""Luck from a budget that grows with the game, in plain Python, to port it from and to check a port against. The same as src/luckpurse.h (a game with no end) and src/luckrace.h (one that ends).
usage: python3 tools/pursedeal.py endless|race EXAMPLES.csv     makes the examples again
Each piece adds c = (.0425 x level)^2 to what's saved, from nothing. deal() gives the seven x and what they cost, the mean of their squares; a piece's odds go as e^x. What it costs comes off what's saved.
worths: a piece's best landing, more is better for the player. Endless: Tetrises it makes and those expected in the next 100 pieces. A race: less the pieces still needed after it, 0 if it ends the race, else at least 1."""
import math,sys,os,csv,random
PUSH=.0425
def slopes(x,y): # at each knot, so that the curve never overshoots (Fritsch and Carlson)
    n=len(x);w=[x[i+1]-x[i] for i in range(n-1)];g=[(y[i+1]-y[i])/w[i] for i in range(n-1)];d=[g[0]]
    for i in range(1,n-1): d.append(0. if g[i-1]*g[i]<=0 else 3*(w[i-1]+w[i])/((2*w[i]+w[i-1])/g[i-1]+(w[i]+2*w[i-1])/g[i]))
    return d+[g[-1]]
def curve(x,y,d,a): # height and slope at a, going on straight past the last knot
    if a>=x[-1]: return y[-1]+d[-1]*(a-x[-1]),d[-1]
    i=0
    while i<len(x)-2 and a>x[i+1]: i+=1
    w=x[i+1]-x[i];t=(a-x[i])/w;u=1-t
    return u*u*(1+2*t)*y[i]+t*t*(3-2*t)*y[i+1]+w*t*u*(u*d[i]-t*d[i+1]),6*t*u*(y[i+1]-y[i])/w+u*(1-3*t)*d[i]+t*(3*t-2)*d[i+1]
def odds(x): m=max(x);e=[math.exp(v-m) for v in x];s=sum(e);return [v/s for v in e]
def between(levels,level): # the two rows a level is between, and how far along
    a=0
    while a<len(levels)-2 and level>levels[a+1]: a+=1
    return a,min(max((level-levels[a])/(levels[a+1]-levels[a]),0.),1.)
class Endless: # g[level][saved], in Tetrises
    def __init__(s,file):
        a=[float(v) for v in open(file).read().split()];n,m=int(a[0]),int(a[1]);s.L=a[2:2+n];s.S=a[2+n:2+n+m];v=a[2+n+m:];s.g=[[v[i*m+j]/1e6 for j in range(m)] for i in range(n)]
    def curves(s,worths,level): # for each piece: its worth turned the level's way, and a curve over what's saved
        a,f=between(s.L,level);y=[abs(level)*((1-f)*p+f*q) for p,q in zip(s.g[a],s.g[a+1])];d=slopes(s.S,y);way=1 if level>0 else -1
        return [(way*w,y,d) for w in worths]
class Race: # u[level][needed] and g[level][needed][saved], in pieces
    def __init__(s,file):
        a=[float(v) for v in open(file).read().split()];n,k,m=int(a[0]),int(a[1]),int(a[2]);s.L=a[3:3+n];s.W=a[3+n:3+n+k];s.S=a[3+n+k:3+n+k+m];v=iter(a[3+n+k+m:]);s.u=[];s.g=[]
        for i in range(n): s.u.append([next(v)/1e3 for _ in range(k)]);s.g.append([[next(v)/1e3 for _ in range(m)] for _ in range(k)])
    def curves(s,worths,level):
        a,f=between(s.L,level);way=1 if level>0 else -1;need=[max(1.,-w) for w in worths];over=[-w<.5 for w in worths];mix=lambda p,q:[(1-f)*x+f*y for x,y in zip(p,q)]
        y=mix(s.u[a],s.u[a+1]);d=slopes(s.W,y);u=[0. if z else -way*curve(s.W,y,d,w)[0] for w,z in zip(need,over)];out=[[] for _ in need]
        for j in range(len(s.S)):
            y=mix([r[j] for r in s.g[a]],[r[j] for r in s.g[a+1]]);d=slopes(s.W,y)
            for o,w,z in zip(out,need,over): o.append(0. if z else abs(level)*curve(s.W,y,d,w)[0])
        return [(b,o,slopes(s.S,o)) for b,o in zip(u,out)]
def deal(table,worths,saved,level): # saved: with this piece's c added already
    x=[0.]*7;m=0.;c=(PUSH*level)**2
    if not level or not saved>1e-15: return x,0.
    C=table.curves(worths,level)
    for n in range(60):
        p=odds(x);got=[curve(table.S,y,d,(saved-m)/c) for _,y,d in C];V=[b+g[0] for (b,_,_),g in zip(C,got)];e=sum(a*v for a,v in zip(p,V));rate=max(sum(a*g[1]/c for a,g in zip(p,got)),1e-12)
        z=[min(max(7*a*(v-e)/(2*rate),-12.),12.) for a,v in zip(p,V)];mean=sum(z)/7;k=4/(8+n);x=[a+k*(b-mean-a) for a,b in zip(x,z)];m=sum(a*a for a in x)/7
        if m>saved: r=math.sqrt(saved/m);x=[a*r for a in x];m=saved
    return x,m
def main():
    kind,file=sys.argv[1:3];D=os.path.join(os.path.dirname(__file__),'../results/luck/budget',kind,'table.txt');T=(Endless if kind=='endless' else Race)(D);rng=random.Random(5);w=csv.writer(open(file,'w'),lineterminator='\n')
    w.writerow(['level','saved']+[f'worth{i}' for i in range(7)]+[f'x{i}' for i in range(7)]+[f'odds{i}' for i in range(7)]+['cost'])
    for level in (-20,-10,-5,-2,-1,-.5,.5,1,2,5,7,10,15,20):
        for n in (1,1.3,3,10,40,150,400):
            saved=float(f'{n*(PUSH*level)**2:.9g}')
            if kind=='endless': top=rng.uniform(.5,9);worths=[round(max(0,top-(0 if i==2 else abs(rng.gauss(0,.15)))),4) for i in range(7)]
            else: top=math.exp(rng.uniform(1.5,5));top=min(top,8) if n==10 else top;worths=[-round(top+(0 if i==2 else abs(rng.gauss(0,2.5))),3) for i in range(7)]
            if n in(3,40): worths[5]=0. if kind=='endless' else -145.
            if n==10 and kind=='race': worths[1]=0. # it ends the race
            x,m=deal(T,worths,saved,level);w.writerow([level,saved]+worths+[f'{v:.6f}' for v in x]+[f'{v:.6f}' for v in odds(x)]+[f'{m:.6f}'])
if __name__=='__main__': main()
