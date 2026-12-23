"""How far the search's gaps between landings are off, from playout labels: python3 tools/label_gaps.py DIR   DIR has far/ and close/ with again_labels.sh's CSVs
"True sd" comes from the two halves of the playouts agreeing, so their noise isn't in it."""
import glob,csv,sys,numpy as np
from collections import defaultdict
for kind,every in (('far',4),('close',1)):
    F=glob.glob(f'{sys.argv[1]}/{kind}/**/*.csv',recursive=True);P=defaultdict(list)
    for f in F:
        for r in csv.reader(open(f)): P[f,r[1],r[2]].append([float(x) for x in r[5:7]+r[11:13]])
    pos=len(F)*1000; k=np.mean([len(v) for v in P.values()])
    print(kind,len(F),'files',len(P),'with rival; share',len(P)/pos,'landings',k)
    G=[];H=[]
    for v in P.values():
        a=np.array(v)
        for x in a[1:]-a[0]: G.append(x[1]);H.append(x[2:])   # search gap; two halves of 3 playouts
    G=np.array(G);H=np.array(H);e=[-1000,-75,-50,-35,-20,-10,-5,0,1000]
    for lo,hi in zip(e,e[1:]):
        m=(G>=lo)&(G<hi)
        if m.sum()<200: continue
        h=H[m];c=np.cov(h.T);print(f'gap {lo:5} to {hi:4}: n {m.sum():6} per move {m.sum()/pos:.4f} mean search {G[m].mean():6.1f} mean played {h.mean():6.1f} +/- {h.mean(1).std()/m.sum()**.5:.1f} true sd {np.sqrt(max(0,c[0,1])):5.1f} one playout sd {np.sqrt((c.trace()/2-c[0,1])*3):.0f}')
