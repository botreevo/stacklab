"""python3 tools/tenprunejudge.py OUT.csv SHARE OLD=old.csv NEW=new.csv ...     from "prunetrain ten": the % of the chance lost to pruning by kind of board, with every pruner's share set so that it keeps as many landings
in all as the first does at SHARE. ± is from the 20 blocks. Less the first: over the same blocks."""
import sys,csv,numpy as np
P={k:np.genfromtxt(f,delimiter=',',skip_header=1)[:,1:] for k,f in (a.split('=') for a in sys.argv[3:])}
P={k:v.reshape(20,4,-1,5)[...,1:] for k,v in P.items()}; first=next(iter(P)); K='no gap,open gap,roofed,best makes a roof,all'.split(',')
def five(t): return np.concatenate([t,t[:,:3].sum(1,keepdims=True)],1)
def at(t,keep=None,share=None):  # sums a block and kind at one share, between two if need be
    s=t[0,0,:,0]; k=five(t)[:,4].sum(0); kept=k[:,2]/k[:,1]; x=np.interp(share,s,np.arange(len(s))) if share else np.interp(keep,kept,np.arange(len(s))); i=min(int(x),len(s)-2)
    f=five(t); return f[:,:,i]*(1-x+i)+f[:,:,i+1]*(x-i),np.interp(x,np.arange(len(s)),s)
base,_=at(P[first],share=float(sys.argv[2])); want=base[:,4,2].sum()/base[:,4,1].sum(); rows=[['pruner','share','boards','percent_of_stake','kept','lost_percent','se','less_first','se']]
for n,t in P.items():
    m,s=at(t,keep=want)
    for j,k in enumerate(K):
        w=m[:,j,1]; l=m[:,j,3].sum()/w.sum(); b=base[:,j,3].sum()/base[:,j,1].sum(); e=lambda r:np.sqrt((r**2).sum()*20/19)/w.sum(); r=m[:,j,3]-l*w; q=r-(base[:,j,3]-b*base[:,j,1])
        rows.append([n,'%.4f'%s,k,'%.1f'%(100*w.sum()/m[:,4,1].sum()),'%.2f'%(m[:,j,2].sum()/w.sum()),'%.3f'%l,'%.3f'%e(r),'%.3f'%(l-b),'%.3f'%e(q)])
csv.writer(open(sys.argv[1],'w'),lineterminator='\n').writerows(rows)
for r in rows: print(*(x.ljust(18) if i==2 else x.rjust(9) for i,x in enumerate(r)))
