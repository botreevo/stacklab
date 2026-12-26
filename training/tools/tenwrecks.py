"""How true chances are on wrecked boards: scores the lines of src/tenrival.c's `wrecks`, as in app-luck/ten-both/README.md. Run from training/.
  python3 tools/tenwrecks.py boards PREFIX WRECKS...             writes PREFIX.claims and .boards, so that `tenrival says OLD NEW RIVAL PREFIX OUT` can ask any other pair of networks about the same boards
  python3 tools/tenwrecks.py score RIVAL SCALE WRECKS... -- NAME=CLAIMS:CURVES ...
CLAIMS: 0 to 5, a rival's claims in the lines themselves, or an OUT file of `says`. CURVES: a curves.json, or today for the present network's.
Each claim (x 12.25, after the cap) goes through its far curve. y = the mean of the two play-out chances times the scale, one for everybody, for players without search make less than the strong one that a shown chance is about.
SCALE: a number, or NAME,NAME: what those two show on the led boards (kind 1 to 3), averaged, over what the play-outs made there. The score of p over RIVAL's r, in hundredths of a point per ten:
100 sum(y ln(p/r) - (p - r)) / sum(y), with p and r (shares) no less than 1e-7. Its error: the spread of the terms over boards, x sqrt(boards), over sum(y). So 80 tries' noise is in it, and the noise of the scale isn't.
The README's numbers: score B A,B results/tens/app-new/wrecks.csv.gz -- now=0:today A=2:app-luck/ten-ending-4/curves.json B=3:today C=4:app-luck/ten-both/curves.json"""
import sys,os,json,gzip,struct;import numpy as np
def lines(files):
    for f in files:
        for l in (gzip.open(f,'rt') if f.endswith('.gz') else open(f)):
            if l[0]!='k':yield l.strip().split(',')
if sys.argv[1]=='boards':
    with open(sys.argv[2]+'.claims','wb') as c,open(sys.argv[2]+'.boards','wb') as b:
        for r in lines(sys.argv[3:]):c.write(struct.pack('<3f',float(r[1]),0,0));b.write(struct.pack('<20H',*[int(r[12][3*i:3*i+3],16) for i in range(20)]))
    sys.exit()
sys.path[:0]=['tools','app'];os.environ['RENET']='1';import tensearched as X
i=sys.argv.index('--');ref,scale=sys.argv[2:4];D=np.array([[float(v) for v in r[:12]] for r in lines(sys.argv[4:i])]);kind,n=D[:,0],D[:,1];S={}
for a in sys.argv[i+1:]:
    name,x=a.split('=',1);c,curve=x.rsplit(':',1);v=D[:,2+int(c)] if c in '012345' else np.fromfile(c,'f4').reshape(-1,5)[:,0].astype(float);assert len(v)==len(D)
    w=json.load(open('app-luck/ten-parts.json'))['shown'] if curve=='today' else json.load(open(curve));S[name]=X.says(np.stack([n,np.maximum(v,1e-12)],1),None,np.array(w['far']).ravel())*(v>0)
y=(D[:,8]+D[:,10])/2;led=kind>0
k=float(scale) if ',' not in scale and scale.replace('.','').isdigit() else np.mean([S[q][led].mean() for q in scale.split(',')])/y[led].mean()
y=y*k;print(f'{len(D)} boards, scale {k:.3f}\nboards,number,true,player,shows,over_{ref},error')
def score(p,r,s):p,r=np.maximum(p[s],1e-7),np.maximum(r[s],1e-7);x=y[s]*np.log(p/r)-(p-r);return 100*x.sum()/y[s].sum(),100*x.std()*len(x)**.5/y[s].sum()
for lab,s in(('careless',kind==0),('led by 1',kind==1),('led by 2',kind==2),('led by 3',kind==3),('all',kind>=0)):
    for q in S:print('%s,%d,%.3f,%s,%.3f,%+.2f,%.2f'%(lab,s.sum(),100*y[s].mean(),q,100*S[q][s].mean(),*score(S[q],S[ref],s)))
