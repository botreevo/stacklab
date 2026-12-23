"""What the disagreement labels say of the best network's choices: python3 tools/disagree_worth.py DIR   DIR has tools/disagree_labels.sh's CSVs
The best landing is picked by half the playouts and judged by the other half, so luck in the pick isn't counted as gain."""
import glob,csv,sys,numpy as np
from collections import defaultdict
P=defaultdict(list);F=glob.glob(sys.argv[1]+'/*.csv');R=20*len(F)
for f in F:
    for r in csv.reader(open(f)): P[r[0],r[1],r[2]].append([float(x) for x in r[5:6]+r[11:13]])
n=len(P);k=np.bincount([len(v) for v in P.values()]);print(n,'races',R,n/R,'landings per position',k)
worse=[];sel=[];two=[]
for v in P.values():
    a=np.array(v)[:,1:]                       # two halves of 8 playouts, after 10 pieces (columns 10 and 11 are after 3)
    d=a-a[0]; worse+=list(d[1:].mean(1));two+=list(map(tuple,d[1:]))
    A=d[:,0];B=d[:,1]
    sel.append((B[A.argmax()]+A[B.argmax()])/2)
worse=np.array(worse);sel=np.array(sel)
print('rivals',len(worse),'mean rival less C',worse.mean(),worse.std()/len(worse)**.5,'share measured better',(worse>0).mean())
print('gain of picking by half, judged by other half: per position',sel.mean(),sel.std()/n**.5,'per race',sel.sum()/R)
x=np.array(two);c=np.cov(x.T);s=c[0,1]**.5;m=x.mean();from math import erf,exp,pi
print('true gaps spread by',s,'points, noise of all the playouts',(c.trace()/4-c[0,1]/2)**.5)
z=m/s;print('if gaps were normal and known exactly: gain a rival',m*(1+erf(z/2**.5))/2+s*exp(-z*z/2)/(2*pi)**.5)
