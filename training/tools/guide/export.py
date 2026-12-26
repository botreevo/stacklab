"""The chosen boards with what's known about them, for the two pages"""
import json,sys
sys.argv=['x','te']
from rules import *;from draw import spots
from whys import after
CH=dict(low=[(10066,1,9),(12423,3,4),(2709,8,12)],wait=[(11635,1,6),(31321,25,15),(10584,3,33)],waitexc=[(6521,22,1)],gap=[(29802,8,9),(26692,5,2),(5647,7,4)],gapexc=[(32441,2,3)],slot=[(30751,25,26),(17248,26,27),(5569,25,26)],slotexc=[(5109,8,19)])
o={}
for k,L_ in CH.items():
    o[k]=[]
    for i,p,q in L_:
        x,y=off[i]+p,off[i]+q;s=after(land['rows'][[x,y]]);d=v[:,x]-v[:,y]
        o[k].append(dict(board=int(i),piece=N[a['piece'][i]],rows=a['rows'][i].tolist(),good=[list(map(int,c)) for c in spots(land[x])],bad=[list(map(int,c)) for c in spots(land[y])],after=[land['rows'][x].tolist(),land['rows'][y].tolist()],margin=[round(float(z),3) for z in d],lines=[int(ln[x]),int(ln[y])],
            clear=[''.join(N[j] for j in range(7) if s['clear'][z,j]) for z in (0,1)],place=[''.join(N[j] for j in range(7) if s['place'][z,j]) for z in (0,1)],h=[f.h[x].tolist(),f.h[y].tolist()]))
        e=o[k][-1];print(k,i,e['piece'],'margins',e['margin'],'clear',e['clear'],'clean place',e['place'],'before',b0.h[i].tolist(),'after',e['h'])
json.dump(o,open('sample.json','w'))
