"""Is a network's word for a board too high alike for every kind of board? Its word for 20,000 held-out boards (results/tens/app-new/held-out-boards.csv) against what deep90 made from them, luck out (PLAN.md, "Perfect tens: training games that search").
  WORK=dir python3 tools/tenexcess.py      from training/, after building src/tensays.c for these networks as WORK/says. WORK holds nets/ and run10/ as in tools/tenseek.sh; the networks are the list N"""
import csv,subprocess,numpy as np,os,sys
R=list(csv.DictReader(open('results/tens/app-new/held-out-boards.csv')))
def line(r):
    g=[int(r['rows'][i:i+3],16) for i in range(0,60,3)];h=lambda b:max([20-y for y in range(20) if g[y]>>b&1],default=0)
    if h(9)<h(0):g=[int(f'{x:010b}'[::-1],2) for x in g];line.n+=1
    return r['to_come']+' '+' '.join(map(str,g))+'\n'
line.n=0;q=''.join(map(line,R));print('turned',line.n)
W=os.environ['WORK']+'/';S=W;N={'start':S+'nets/start.bin','plain1':S+'nets/plain-901.bin','plain2':S+'nets/plain-902.bin','hamp1':S+'nets/seek-901.bin','hamp2':S+'nets/seek-902.bin','new1':S+'run10/seek-901/model-10000.bin','new2':S+'run10/seek-902/model-10000.bin'}
D={k:np.array(subprocess.run([S+'says','x',f],input=q,capture_output=True,text=True,check=True,env=dict(os.environ)|{'OWN':'1','TEN_TABLE':os.path.abspath('build/table10.bin')}).stdout.split(),float) for k,f in N.items()}
np.savez(S+'words.npz',**D)
K=np.array([r['kind'] for r in R]);L=np.array([int(r['to_come']) for r in R]);y=np.array([float(r['made'])-1.25*float(r['luck']) for r in R]);ov=np.array([float(r['overhang']) for r in R])
G=np.array([[int(r['rows'][i:i+3],16) for i in range(0,60,3)] for r in R]);B=(G[:,:,None]>>np.arange(9,-1,-1))&1;H=20-np.where(B.any(1),B.argmax(1),20);cov=(np.cumsum(B,1)*(1-B)>0).sum((1,2));rough=abs(np.diff(H[:,:9],axis=1)).sum(1);top=H.max(1)
print({k:(round(v.mean()*100,3)) for k,v in D.items()},'made',y.mean()*100, 'well col height R/L',H[:,9].mean(),H[:,0].mean())
print('share said/made: '+' '.join(D))
def row(n,m):
    if m.sum()<200:return
    e=y[m].std()/m.sum()**.5/y[m].mean();print(f'{n:22s}{m.sum():6d} made {100*y[m].mean():.2f}% +-{100*e:.0f}% ',*[f'{v[m].mean()/y[m].mean():.2f}' for v in D.values()],' new/plain %.2f'%((D['new1']+D['new2'])[m].mean()/(D['plain1']+D['plain2'])[m].mean()))
s=K=='strong';row('strong',s);row('untidy',~s)
for a,b in((9,30),(30,50),(50,70),(70,101)):row(f'{a}-{b-1} to come',(L>=a)&(L<b))
for a,b in((0,1),(1,2),(2,4),(4,99)):row(f'covered {a}-{b-1}',(cov>=a)&(cov<b))
for a,b in((0,6),(6,9),(9,13),(13,99)):row(f'rough {a}-{b-1}',(rough>=a)&(rough<b))
for a,b in((0,5),(5,8),(8,11),(11,21)):row(f'height {a}-{b-1}',(top>=a)&(top<b))
row('overhang flag',ov>0)
# does what the new says beyond the ordinary hold information? thirds of the log ratio, plain-sized claims alike
p=(D['plain1']+D['plain2'])/2
for name,(a,b) in {'new':('new1','new2'),'hamp':('hamp1','hamp2')}.items():
    n=(D[a]+D[b])/2;ok=(p>1e-4);r=np.log(np.maximum(n,1e-7)/np.maximum(p,1e-7));o=np.argsort(np.where(ok,r,9))[:ok.sum()]
    for i,q in enumerate(np.array_split(o,4)):print(name,'quarter',i+1,'said new/plain %.2f'%(n[q].mean()/p[q].mean()),'made/plain %.2f +- %.2f'%(y[q].mean()/p[q].mean(),y[q].std()/len(q)**.5/p[q].mean()),'made/new %.2f'%(y[q].mean()/n[q].mean()))
# error of each after the best single scale and power, in log-ish loss: var explained
for k,v in D.items():
    x=np.log(np.maximum(v,1e-7));A=np.c_[v,v*x, v*0+1];c=np.linalg.lstsq(A,y,rcond=None)[0];res=y-A@c;print(k,'corr with made %.4f'%np.corrcoef(v,y)[0,1],'resid mse x1e6 %.3f'%(1e6*(res**2).mean()))
rng=np.random.default_rng(1)
# scale each network's word to what was made, by pieces to come (smooth quadratic of log ratio in bins), then compare
bins=np.digitize(L,[15,20,25,30,40,50,60,70,80,90])
gm=np.array([y[bins==b].mean() for b in range(11)])[bins]
def norm(v):s=np.array([v[bins==b].mean() for b in range(11)])[bins];return v/s*gm
P={k:norm(v) for k,v in D.items()};P['plain']=(P['plain1']+P['plain2'])/2;P['new']=(P['new1']+P['new2'])/2;P['hamp']=(P['hamp1']+P['hamp2'])/2
games=np.array([int(r['game'])+(10**8 if r['kind']!='strong' else 0) for r in R]);u,g=np.unique(games,return_inverse=True);print(len(u),'games')
def test(a,b):
    # squared error weighted by 1/typical chance at that pieces to come
    d=((y-P[a])**2-(y-P[b])**2)/gm;e=np.bincount(g,d);print(f'error of {a} less {b}: {e.sum()/len(d):.3e} +- {e.std()*len(e)**.5/len(d):.1e} ({e.sum()/(e.std()*len(e)**.5):.1f} errors)')
for a,b in(('new1','plain1'),('new2','plain2'),('hamp1','plain1'),('hamp2','plain2'),('new1','start'),('new2','start'),('plain1','start'),('plain2','start')):test(a,b)
def sl(m,n):  # made against said within same pieces to come, quartiles by ratio new/plain
    r=np.log(np.maximum(P[n][m],1e-7)/np.maximum(P['plain'][m],1e-7));idx=np.flatnonzero(m)[np.argsort(r)]
    for i,q in enumerate(np.array_split(idx,4)):print(n,i+1,'said new/plain %.2f'%(P[n][q].mean()/P['plain'][q].mean()),'made/plain %.2f+-%.2f'%(y[q].mean()/P['plain'][q].mean(),y[q].std()/len(q)**.5/P['plain'][q].mean()),'made/%s %.2f'%(n,y[q].mean()/P[n][q].mean()))
for n in('new','hamp'):sl(P['plain']>.002,n)
print('by level of the word, same pieces to come: made/said');
for k in('plain','new','hamp','start'):
    r=P[k]/gm;print(k,*['%.2f'%(y[(r>=a)&(r<b)].mean()/P[k][(r>=a)&(r<b)].mean()) for a,b in((.0,.1),(.1,.3),(.3,.7),(.7,1.2),(1.2,2),(2,3),(3,99))])
