"""Which pair of networks tells landings apart best, by what the app would show (PLAN.md, "Should a lessons network take ten-ending-4's place in the app's pair?"). From training/.
  python3 tools/tenpairs.py OUT.csv BANK KINDS NAME=CLAIMS:CURVES... -- JUDGE=PICKS:JUDGED[+PICKS:JUDGED] ...
BANK: src/tenbank.c's files. CLAIMS: `tenrival says`' on it. The first NAME is the one the others are held to. PICKS and JUDGED as tools/tenapart.py's; more of them after a + add landings, whose places in PICKS say which.
wrong: landings called on the wrong side of a line, a share of the best one's chance, in % of all landings. line 'mean' is the average of the four. lost: the share of the best chance the favourite gives up, in %, each board alike (line 'lost'). Errors are by board; more is over the first NAME on the same boards. Boards whose best is under 0.01% by the judge are left out."""
import sys,os,csv,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
out,bank,kinds=sys.argv[1:4];i=sys.argv.index('--');c=np.fromfile(bank+'.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(bank+'.boards','u2').reshape(-1,20);k=np.loadtxt(bank+'.csv',delimiter=',',skiprows=1).astype(int);kind=[l.strip() for l in open(kinds)]
class A:pass
def shown(f,cur): # as tools/tenshowngaps.py
    v=np.fromfile(f,'f4').reshape(-1,5).astype(float);assert len(v)==len(c)==len(k);d=A();n=c[:,0];far=n>=9;d.n,d.own,d.av=n[far],v[far,:2].max(1),v[far,4];d.one=(R.bits[b[far]].sum(1)+4*n[far]==40)&(n[far]<=10);p=np.zeros(len(c));p[far]=R.show(d,cur);known=c[:,2]>=0;p[known]=12.25*c[known,2];return p
V={}
for a in sys.argv[4:i]:
    n,x=a.split('=');f,j=x.split(':');V[n]=shown(f,R.read(j))
names=list(V);X=np.stack([V[n] for n in names],1);start={g:s for s,g in reversed(list(enumerate(k[:,0])))};LINES=(.95,.85,.75,.5);rows=[]
def table(f):return {int(r[0]):r[1:] for r in list(csv.reader(open(f)))[1:]}
for a in sys.argv[i+1:]:
    judge,x=a.split('=');S={}
    for pj in x.split('+'):
        P,J=(table(f) for f in pj.split(':'))
        for g,v in J.items():S.setdefault(g,{}).update({int(j):12.25*float(q) for j,q in zip(P[g][3::2],v)})
    B=[]
    for g,s in sorted(S.items()):
        J=np.array(sorted(s));q=np.array([s[j] for j in J])
        if q.max()<1e-4:continue
        x=X[start[g]+J];w=np.stack([((q<l*q.max())[:,None]!=(x<l*x.max(0))).sum(0) for l in LINES]);B.append((kind[g],c[start[g],0],len(J),w,1-q[x.argmax(0)]/q.max(),q.max()))
    K=np.array([y[0] for y in B]);N=np.array([y[1] for y in B]);n=np.array([y[2] for y in B]);W=np.stack([y[3] for y in B]).astype(float);W=np.concatenate([W,W.mean(1,keepdims=True)],1);L=np.stack([y[4] for y in B])
    for part,m in [('all',N>-1),*((t,K==t) for t in dict.fromkeys(kind)),('over 20 to come',N>20),('9 to 20',(N>=9)&(N<=20)),('9 and 10',(N>=9)&(N<=10))]:
        if not m.any():continue
        for line,l in [*enumerate([*map(str,LINES),'mean']),(None,'lost')]:
            w=100*(L[m] if line is None else W[m,line]);u=np.ones(m.sum()) if line is None else n[m]
            for z,name in enumerate(names):
                def rate(v):r=v.sum()/u.sum();return r,((v-r*u)**2).sum()**.5/u.sum()
                r,d=rate(w[:,z]),rate(w[:,z]-w[:,0]);rows.append([judge,part,int(m.sum()),l,name,'%.3f'%r[0],'%.3f'%r[1],'%.3f'%d[0],'%.3f'%d[1],'%.2f'%(d[0]/d[1]) if d[1] else '0'])
h='judge,boards_of,boards,line,pair,percent,se,more_than_first,se,errors'.split(',');csv.writer(open(out,'w'),lineterminator='\n').writerows([h]+rows)
for r in rows:
    if r[3] in('mean','lost') or r[1]=='all':print(*r)
