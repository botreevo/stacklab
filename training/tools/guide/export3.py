"""The guide's boards, all from strong play (seed 31021), with what's known about them: python3 export3.py     writes sample.json"""
import json,sys
sys.argv=['x','sa']
from burn import *;from draw import spots
from whys import after
CH=dict(low=[(3286,5,6),(6755,0,8),(5575,25,11)],high=[(4896,6,1),(8256,12,0)],clean=[(2236,6,3),(5583,21,28)],gap=[(1496,0,4),(5104,9,15)],wait=[(6144,25,13),(17209,0,7)],gapexc=[(8948,33,19)],slot=[(7597,25,0),(5411,8,0),(6902,8,9)])
o={}
for k,L_ in CH.items():
    o[k]=[]
    for i,p,q in L_:
        x,y=off[i]+p,off[i]+q;d=v[:,x]-v[:,y]
        if d.min()<=0:p,q=q,p;x,y=y,x;d=-d
        assert d.min()>0 and (best[:,i]==x).all() and not trick[i];s=after(land['rows'][[x,y]])
        assert not cells(a['rows'][i][None])[0].all(1).any() and cells(a['rows'][i][None]).sum()%2==0
        o[k].append(dict(board=int(i),piece=N[a['piece'][i]],rows=a['rows'][i].tolist(),good=[list(map(int,c)) for c in spots(land[x])],bad=[list(map(int,c)) for c in spots(land[y])],margin=[round(float(z),3) for z in d],lines=[int(ln[x]),int(ln[y])],clear=[''.join(N[j] for j in range(7) if s['clear'][z,j]) for z in (0,1)],place=[''.join(N[j] for j in range(7) if s['place'][z,j]) for z in (0,1)],h=[f.h[x].tolist(),f.h[y].tolist()]))
        e=o[k][-1];print(k,i,e['piece'],'good at columns',sorted({c[1]+1 for c in e['good']}),'bad',sorted({c[1]+1 for c in e['bad']}),'lines',e['lines'],'clear',e['clear'],'place',e['place'],'top',int(b0.top[i]),'ready',int(b0.run[i]),'before',b0.h[i].tolist(),'after',e['h'],'gaps',int(b0.gaps[i]))
json.dump(o,open('sample.json','w'))
