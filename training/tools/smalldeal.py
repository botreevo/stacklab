"""The best solve's small table in plain Python, to port it from and to check a port against: python3 tools/smalldeal.py EXAMPLES.csv makes the examples again. The same as src/smallbudget.h.
q: for each of the seven pieces, 12.25 x the chance of a ten after its best landing, at most 1. h: pieces still to come, the one being dealt included: 100 at the first dealt with luck, 4 at the last, then the third from last (h 3).
A hunt starts with 98 x (0.0425 x level)^2. deal() gives the xs and what they cost; a piece's odds go as e^x."""
import math,sys,os,csv,random
class Table:
    def __init__(s,file):
        a=[float(v) for v in open(file).read().split()];nh,nb,nz=map(int,a[:3]);s.H=a[3:3+nh];s.B=a[3+nh:3+nh+nb];s.Z=a[3+nh+nb:3+nh+nb+nz];v=a[3+nh+nb+nz:];s.L=[[[v[(i*nb+j)*nz+k]/100 for k in range(nz)] for j in range(nb)] for i in range(nh)]
def slopes(x,y): # at each knot, so that the curve never overshoots (Fritsch and Carlson)
    n=len(x);w=[x[i+1]-x[i] for i in range(n-1)];g=[(y[i+1]-y[i])/w[i] for i in range(n-1)];d=[g[0]]
    for i in range(1,n-1): d.append(0 if g[i-1]*g[i]<=0 else 3*(w[i-1]+w[i])/((2*w[i]+w[i-1])/g[i-1]+(w[i]+2*w[i-1])/g[i]))
    return d+[g[-1]]
def curve(x,y,d,a): # height and slope at a, kept within the knots
    a=min(max(a,x[0]),x[-1]);i=0
    while i<len(x)-2 and a>x[i+1]: i+=1
    w=x[i+1]-x[i];t=(a-x[i])/w;u=1-t
    return u*u*(1+2*t)*y[i]+t*t*(3-2*t)*y[i+1]+w*t*u*(u*d[i]-t*d[i+1]),6*t*u*(y[i+1]-y[i])/w+u*(1-3*t)*d[i]+t*(3*t-2)*d[i+1]
def curves(T,q,h): # for each piece, ln odds of a ten by root of the budget left
    i=0
    while i<len(T.H)-2 and h>T.H[i+1]: i+=1
    f=min(max((h-T.H[i])/(T.H[i+1]-T.H[i]),0),1);out=[[] for _ in q]
    for j in range(len(T.B)):
        y=[(1-f)*a+f*b for a,b in zip(T.L[i][j],T.L[i+1][j])];d=slopes(T.Z,y)
        for c,p in zip(out,q):
            if p>0: c.append(curve(T.Z,y,d,math.log(p))[0])
    return [(c,slopes(T.B,c)) if c else None for c in out]
def chance(T,c,q,h,b,sign): # the chance of a ten with b*b of push left after this deal, and how fast it moves with b
    if h==4:
        if q<.2: return 0,0 # not a quarter: a guess at a board with no hope
        if q>.99: return 1,0
        r=1/math.sqrt(q*(1-q));l=math.log(q/(1-q))+sign*b*r;s=sign*r
    elif not q>0: return 0,0
    else: l,s=curve(T.B,c[0],c[1],b)
    v=1/(1+math.exp(-l));return v,v/(1+math.exp(l))*s
def odds(x): m=max(x);e=[math.exp(v-m) for v in x];s=sum(e);return [v/s for v in e]
def deal(T,q,h,budget,sign): # sign 1 above level 0, -1 below. T the table for that side
    x=[0.]*7;m=0
    if not budget>1e-12: return x,0
    C=curves(T,q,h) if h>4 else [None]*7
    for n in range(50):
        b=math.sqrt(max(budget*1e-6,budget-m));p=odds(x);V=[chance(T,C[i],q[i],h,b,sign) for i in range(7)];e=sum(a*v[0] for a,v in zip(p,V));rate=sign*max(sign*sum(a*v[1]/(2*b) for a,v in zip(p,V)),1e-30)
        if sign>0: rate+=1e-5*e*e # push is always worth a little, so a hunt that's as good as won doesn't spend on next to nothing
        z=[min(max(7*a*(v[0]-e)/(2*rate),-12),12) for a,v in zip(p,V)];mean=sum(z)/7;k=.5 if n<30 else .25;x=[a+k*(c-mean-a) for a,c in zip(x,z)];m=sum(a*a for a in x)/7
        if m>budget: r=math.sqrt(budget/m);x=[a*r for a in x];m=budget
    return x,m
def last(works,budget,sign): # third from last: works of the four types that are left lead to a ten. The odds that one of those comes, spending all that's left
    if works in(0,4): return works/4
    y=sign*math.sqrt(budget/(works/4*(1-works/4)));return works/(works+(4-works)*math.exp(-y))
def main():
    D=os.path.join(os.path.dirname(__file__),'../results/luck/budget/small/');up,down=Table(D+'up.txt'),Table(D+'down.txt');rng=random.Random(5);w=csv.writer(open(sys.argv[1],'w'),lineterminator='\n')
    w.writerow(['level','h','budget_left']+[f'q{i}' for i in range(7)]+[f'x{i}' for i in range(7)]+[f'odds{i}' for i in range(7)]+['cost'])
    for level in(-10,-5,-2,-1,.5,1,2,5,7,10,15,20):
        for h in(100,77,45,23,11,8,6,5,4):
            full=98*(.0425*level)**2;B=float(f'{full*max(.02,min(1,(h-2)/98*rng.uniform(.6,1.4))):.6g}');top=rng.uniform(-6.5,-4) if h>12 else rng.uniform(-4,-.4)
            q=[rng.choice([0,.25,.5,.75,1]) for _ in range(7)] if h==4 else [float(f'{math.exp(top-(0 if i==2 else abs(rng.gauss(0,1.5)))):.6g}') for i in range(7)]
            if h in(6,11): q[5]=0.
            x,m=deal(up if level>0 else down,q,h,B,1 if level>0 else -1);w.writerow([level,h,B]+q+[f'{v:.6f}' for v in x]+[f'{v:.6f}' for v in odds(x)]+[f'{m:.6f}'])
if __name__=='__main__': main()
