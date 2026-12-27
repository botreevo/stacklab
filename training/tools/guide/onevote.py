"""Agreement with A and B as one network, and without E where a rule is about the open column. python3 onevote.py TAG"""
import sys
from rules import *
print('rule,A and B as one: all five,four or more of five,and without E: all four,three or more of four')
for k,(P,w) in out.items():
    d=v[:,P[:,1]]-v[:,P[:,2]];z=np.stack([d[0]+d[1],*d[2:]])>0;y=z[[0,1,2,4]]
    print(k,*[f'{100*q.mean():.1f}' for q in(z.all(0),z.sum(0)>=4,y.all(0),y.sum(0)>=3)],sep=',')
