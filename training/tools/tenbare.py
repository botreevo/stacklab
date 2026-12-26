"""Perfect tens with no search, for several networks on the same deals: `tentime FIRST N NETS` games, DIR/NAME-FIRST.csv. The luck of the deals comes out by one slope for all, found on all of them.
  python3 tools/tenbare.py DIR OUT.csv NAME... ; differences are from the first NAME"""
import sys,glob,csv,numpy as np
D={}
for n in sys.argv[3:]:
    r=np.vstack([np.loadtxt(f,delimiter=',',skiprows=1,usecols=(0,3,4)) for f in sorted(glob.glob(f'{sys.argv[1]}/{n}-*.csv'))]);D[n]={int(g):(1225*c,1225*l) for g,c,l in r}
G=sorted(set.intersection(*[set(d) for d in D.values()]));X={n:np.array([d[g] for g in G]) for n,d in D.items()}
s=sum(((x[:,0]-x[:,0].mean())*(x[:,1]-x[:,1].mean())).sum() for x in X.values())/sum(((x[:,1]-x[:,1].mean())**2).sum() for x in X.values())
e=lambda v:v.std()/len(v)**.5;f=X[sys.argv[3]];o=csv.writer(open(sys.argv[2],'w'),lineterminator='\n');o.writerow(['network','games','tens_percent','se','luck_out_percent','se','more_than_first','se','luck_out','se']);print('slope %.3f, %d deals'%(s,len(G)))
for n,x in X.items():
    a=x[:,0];b=a-s*x[:,1];r=[n,len(G)]+['%.4f'%v for v in(a.mean(),e(a),b.mean(),e(b),(a-f[:,0]).mean(),e(a-f[:,0]),(b-(f[:,0]-s*f[:,1])).mean(),e(b-(f[:,0]-s*f[:,1])))];o.writerow(r);print(*r)
