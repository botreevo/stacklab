"""Does the perfect-ten network's own chance come true? python3 tools/tenclaims.py OUT.csv, in a folder with claim/t0-3 (TRACK) and claim/g0-3.csv, 100,000 games each, from src/tenplay.c.
12.25 is for the kinder ending. The chance that happens is the exact one near the end, 0 if ten was lost before."""
import numpy as np,csv,sys
X=[];C=[]
for i in range(4):
    x=np.fromfile(f'claim/t{i}','f4').reshape(-1,10);g=np.loadtxt(f'claim/g{i}.csv',delimiter=',',skiprows=1);assert len(x)==len(g)==100000;X.append(x);C.append(g[:,3])
x=np.concatenate(X).astype(float);c=np.concatenate(C);n=len(c);print(n,'chance %.5f%% +- %.5f x12.25 %.3f%%'%(100*c.mean(),100*c.std()/n**.5,1225*c.mean()))
w=csv.writer(open(sys.argv[1],'w'),lineterminator='\n');w.writerow('pieces_to_come claim_from claim_to games says_percent happens_percent times se'.split())
def line(left,k,lo,hi):
    m=k.sum();s=x[k,j].mean();h=c[k].mean();r=h/s;e=(c[k]-r*x[k,j]).std()/m**.5/s
    w.writerow([left,lo,hi,m,'%.4g'%(1225*s),'%.4g'%(1225*h),'%.3f'%r,'%.3f'%e]);print(left,lo,hi,m,'says %.3f%% happens %.3f%% ratio %.2f +- %.2f'%(1225*s,1225*h,r,e))
for j in range(9):
    left=90-10*j;live=x[:,j]>0;line(left,live,'all','')
    for lo,hi in ((0,.001),(.001,.003),(.003,.01),(.01,.03),(.03,.1),(.1,.3),(.3,1.01)):
        y=x[:,j]*12.25;k=live&(y>=lo)&(y<hi)
        if k.sum()>=300:line(left,k,lo,hi)
