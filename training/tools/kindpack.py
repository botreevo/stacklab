"""Writes browser/kind.bin from a network of src/kind.c: kindpack.py NETWORK OUT GOAL...  (its goals, in order), then checks kind.js against the C on 300 deals."""
import sys,os,subprocess,json
import numpy as np
net,out,goals=sys.argv[1],sys.argv[2],[int(g) for g in sys.argv[3:]];H,X,M=64,74,10;G=len(goals)
w=np.fromfile(net,'<f4');n=3*H*X;assert len(w)==n+M*H+M*M
np.concatenate([[G],goals,w[:n],w[n:n+G*H],w[n+M*H:].reshape(M,M)[:G,9]]).astype('<f4').tofile(out)
B=os.environ.get('BUILD','build');p=subprocess.run([f'{B}/kind','deal','50000000','300'],stdout=subprocess.PIPE,check=True).stdout
c=np.frombuffer(subprocess.run([f'{B}/kind','ask',net,str(G)],input=p,stdout=subprocess.PIPE,check=True).stdout,'<f4').reshape(-1,G)
js="const k=require('./browser/kind.js')(new Uint8Array(require('fs').readFileSync(process.argv[1])).buffer),p=JSON.parse(require('fs').readFileSync(0));const t=performance.now(),a=p.map(k);console.error((performance.now()-t)/p.length+' ms a deal');console.log(JSON.stringify(a))"
a=np.array(json.loads(subprocess.run(['node','-e',js,out],input=json.dumps(np.frombuffer(p,np.uint8).reshape(-1,97).tolist()).encode(),stdout=subprocess.PIPE,check=True).stdout))
print(os.path.getsize(out),'bytes, furthest from the C, as a share:',np.abs(a/c-1).max())
