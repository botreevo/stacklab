"""Tune the weights of src/hand.c by CMA-ES: tune_hand.py HAND_PROGRAM SEED GENERATIONS OUT START_WEIGHT...
Each generation plays fresh races from blocks 5,000 up, the same ones for all its candidates. OUT gets the mean of the
search, OUT.log one line a generation, and OUT.state everything needed to resume."""
import os,pickle,subprocess,sys
import numpy as np
program,seed,generations,out=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4]
start=np.array([float(x) for x in sys.argv[5:]]);n=len(start)
P=24;mu=P//2;w=np.log(mu+.5)-np.log(np.arange(1,mu+1));w/=w.sum();mueff=1/(w**2).sum()
cs=(mueff+2)/(n+mueff+5);ds=1+cs+2*max(0,((mueff-1)/(n+1))**.5-1);cc=(4+mueff/n)/(n+4+2*mueff/n)
c1=2/((n+1.3)**2+mueff);cm=min(1-c1,2*(mueff-2+1/mueff)/((n+2)**2+mueff));chi=n**.5*(1-1/(4*n)+1/(21*n*n))
scale=np.maximum(np.abs(start),1)  # each weight is searched in units of its own starting size
if os.path.exists(out+'.state'):g,m,C,s,ps,pc,rng=pickle.load(open(out+'.state','rb'))
else:g,m,C,s,ps,pc,rng=0,start/scale,np.eye(n),.3,np.zeros(n),np.zeros(n),np.random.default_rng(seed)
while g<generations:
    d,B=np.linalg.eigh(C);d=np.sqrt(np.maximum(d,1e-12));z=rng.standard_normal((P,n));y=z*d@B.T;x=m+s*y
    blocks=1 if g<100 else 2 if g<200 else 4;first=5000+seed*100000+4*g
    text='\n'.join(' '.join(f'{v:.6g}' for v in r*scale) for r in x)
    f=[float(v) for v in subprocess.run([program,str(first),str(first+blocks-1),'-'],input=text,capture_output=True,text=True,check=True).stdout.split()]
    assert len(f)==P;o=np.argsort(f)[::-1][:mu];yw=w@y[o];m=m+s*yw
    ps=(1-cs)*ps+(cs*(2-cs)*mueff)**.5*(B@(B.T@yw/d));h=np.linalg.norm(ps)/(1-(1-cs)**(2*g+2))**.5<(1.4+2/(n+1))*chi
    pc=(1-cc)*pc+h*(cc*(2-cc)*mueff)**.5*yw
    C=(1-c1-cm)*C+c1*(np.outer(pc,pc)+(1-h)*cc*(2-cc)*C)+cm*(y[o].T*w)@y[o];s*=np.exp(cs/ds*(np.linalg.norm(ps)/chi-1));g+=1
    open(out+'.log','a').write(f'{g} {max(f):.3f} {np.mean(f):.3f} {s:.3f}\n')
    with open(out+'.tmp','wb') as t:pickle.dump((g,m,C,s,ps,pc,rng),t)
    os.replace(out+'.tmp',out+'.state')
    v=m*scale;open(out,'w').write(' '.join(f'{q:.4g}' for q in v/np.abs(v).max()*100)+'\n')
