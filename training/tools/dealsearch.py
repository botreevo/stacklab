"""The dealer that searches (src/dealsearch.h). dealsearch.py read FOLDER TAG_A TAG_B LEVELS...: tens, paired by hunt, with the luck drawn taken out. dealsearch.py fit OUT FILES...: a curve that brings searched chances (SEARCHED=) to the at-once scale"""
import sys,glob,numpy as np
if sys.argv[1]=='read':
  o,ta,tb=sys.argv[2:5]
  def get(t,l):
    r=[];[r.extend(open(f).read().split()) for f in glob.glob(f'{o}/{t}K{l}_*.csv')];r=np.array([list(map(float,x.split(',')[:14])) for x in r]);return r[r[:,0].argsort()]
  def one(r):
    y=100*r[:,12];z=r[:,5]-r[:,6];b=np.cov(y,z)[0,1]/z.var(ddof=1);return y,y-b*z,b
  for l in sys.argv[5:]:
    A,B=get(ta,l),get(tb,l);assert (A[:,0]==B[:,0]).all();n=len(A);bud=98*(.0425*float(l))**2
    ya,ca,ba=one(A);yb,cb,bb=one(B);m=lambda v:f'{v.mean():.2f} ± {v.std(ddof=1)/n**.5:.2f}'
    print(f'+{l}, {n} hunts: tens {ta} {m(ya)}, {tb} {m(yb)}, difference {m(yb-ya)}; luck drawn out {m(ca)}, {m(cb)}, difference {m(cb-ca)}')
    for t,r in((ta,A),(tb,B)):
      p=r[:,4]+r[:,11];e=r[:,10]==1;print(f'   {t}: push used {100*p.mean()/bud:.1f}% of the budget, {100*p[e].mean()/bud:.1f}% by hunts that reach the end ({e.sum()}), most {100*p.max()/bud:.3f}%, luck drawn {(r[:,5]-r[:,6]).mean():.3f}')
else:
  D=np.dtype([('g','<i4'),('h','<i4'),('k','<i4'),('a','<f4',7),('s','<f4',7)])
  o=sys.argv[2];d=np.concatenate([np.fromfile(f,D) for f in sys.argv[3:]])
  n=np.repeat(d['h']-1,7);a=d['a'].ravel();s=d['s'].ravel();ok=(a>0)&(s>0);A=np.log(12.25*a[ok]);B=np.log(12.25*s[ok]);n=n[ok].astype(float)
  exact=(abs(A-B)<1e-6);A,B,n=A[~exact],B[~exact],n[~exact]
  print(len(d),'deals',len(A),'pieces')
  H=np.array([4,6,8,10,13,17,21,30,45,65,85,99.]);H=H if n.min()<20 else H[H>=21];Z=np.arange(-14,0.1,1.)
  mid=(A+B)/2;x=np.log(n);out=np.zeros((len(H),len(Z)))
  for i,h in enumerate(H):
    for j,z in enumerate(Z):
      add=0
      for _ in range(12):
        w=np.exp(-.5*((x-np.log(h))/.12)**2-.5*((mid-(z+add/2))/.7)**2);W=w.sum()
        # few boards there: lean on the row's whole
        w0=np.exp(-.5*((x-np.log(h))/.2)**2-.5*((mid-(z+add/2))/3)**2);b0=(w0*(A-B)).sum()/max(w0.sum(),1e-9)
        add=(w@(A-B)+30*b0)/(W+30)
      out[i,j]=add
  for j in range(len(Z)-2,-1,-1):out[:,j]=np.minimum(out[:,j],out[:,j+1]+.8) # a higher searched chance stays higher
  np.set_printoptions(precision=2,suppress=True,linewidth=200);print(Z);
  for h,r in zip(H,out):print(int(h),r)
  print('sd of ln a - ln s by pieces to come',[(int(lo),round(float((A-B)[(n>=lo)&(n<hi)].std()),2)) for lo,hi in [(4,9),(9,21),(21,40),(40,70),(70,100)] if ((n>=lo)&(n<hi)).any()])
  with open(o,'w') as f:
    f.write(f'{len(H)} {len(Z)}\n'+' '.join(map(str,H))+'\n'+' '.join(map(str,Z))+'\n');[f.write(' '.join(f'{v:.4f}' for v in r)+'\n') for r in out]
