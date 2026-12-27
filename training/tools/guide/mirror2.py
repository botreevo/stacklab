"""Do the boards drawn in the guide have the same landings in a mirror?"""
import json;from lib import *;import subprocess
a=np.fromfile('te/all.bin',A);t=np.fromfile('tt/t-all.bin',A);S=json.load(open('sample.json'))
ids=[e["board"] for k in S for e in S[k]];q=np.concatenate([a[ids],t])
src=open('mirror.py').read().split('\n');ns={}
code='\n'.join(l for l in src if l.startswith(('sw=','flip=')));exec(code.split(';m[')[0]+'\n'+code.split('\n')[1])
def run(q):
    q.tofile('m2-in.bin');subprocess.run(['./ask-A','list','m2-in.bin','m2-out.bin'],check=True);raw=np.fromfile('m2-out.bin','u1');p=0;o=[]
    for i in range(len(q)):
        n=int(raw[p:p+4].view('i4')[0]);p+=4;o.append(raw[p:p+n*L.itemsize].view(L));p+=n*L.itemsize
    return o
m=q.copy();m['rows']=flip(q['rows']);m['piece']=sw[q['piece']];x,y=run(q),run(m)
bad=[i for i in range(len(q)) if {r.tobytes() for r in x[i]['rows']}!={r.tobytes() for r in flip(y[i]['rows'])}]
print(len(ids),'drawn boards;',len(q)-len(ids),'tradeoff boards; differ:',[ids[i] for i in bad if i<len(ids)],[i-len(ids) for i in bad if i>=len(ids)])
