"""Does the chance the app shows tell landings apart as well as before? Two sets of curves on the 4,000 judged boards (store: turbo7/app-networks-apart.tgz and apart-judged.tgz), as a table of claims for `tools/tenapart.py read`. From training/.
  python3 tools/tenshowngaps.py BANK NOW.json NEW.json OUT     BANK: the start of the names of src/tenbank.c's files, with `tenrival says`' BANK.pair (and BANK.now, if NOW's networks are others)
OUT: board,landing,ak (what's shown now),new,own (the claim without curves). Then: tenapart.py read RESULT.csv KINDS JUDGED OUT=ak,new,own,-   with RESULT.csv.picks beside it"""
import sys,os,json,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
B,now,new,out=sys.argv[1:];c=np.fromfile(B+'.claims','f4').reshape(-1,3).astype(float);b=np.fromfile(B+'.boards','u2').reshape(-1,20);k=np.loadtxt(B+'.csv',delimiter=',',skiprows=1).astype(int)
class A:pass
def shown(f,cur):
    v=np.fromfile(f,'f4').reshape(-1,5).astype(float);assert len(v)==len(c)==len(k);d=A();n=c[:,0];far=n>=9;d.n,d.own,d.av=n[far],v[far,:2].max(1),v[far,4];d.one=(R.bits[b[far]].sum(1)+4*n[far]==40)&(n[far]<=10);p=np.zeros(len(c));p[far]=R.show(d,cur);o=np.zeros(len(c));o[far]=d.own;known=c[:,2]>=0;p[known]=o[known]=12.25*c[known,2];return p,o
a,own=shown(B+'.now' if os.path.exists(B+'.now') else B+'.pair',R.read(now));z,_=shown(B+'.pair',R.read(new))
with open(out,'w') as f:
    f.write('board,landing,first,second,third,fourth\n')
    for (g,j),x,y,o in zip(k,a,z,own):f.write('%d,%d,%.6g,%.6g,%.6g,0\n'%(g,j,x,y,o))
print(len(k),'landings of',len(np.unique(k[:,0])),'boards')
