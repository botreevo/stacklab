"""A random dozen pairs a rule, no trick on offer, with every network's vote"""
import json,sys
sys.argv=['x','te']
from rules import *;from draw import spots
trick=np.bincount(idx,ln==4,n)>0;rng=np.random.default_rng(2612);o={}
for k,(P,w) in out.items():
    t=np.where(~trick[P[:,0]])[0];o[k]=[]
    for j in rng.permutation(t)[:12]:
        i,x,y=P[j];o[k].append(dict(board=int(i),piece=N[a['piece'][i]],rows=a['rows'][i].tolist(),good=[list(map(int,c)) for c in spots(land[x])],bad=[list(map(int,c)) for c in spots(land[y])],votes=''.join(NETS[z] for z in range(6) if w[z,j])))
json.dump(o,open('random.json','w'));print({k:[len(e['votes']) for e in q] for k,q in o.items()})
