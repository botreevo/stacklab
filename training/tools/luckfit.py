"""The middle of tools/luckfit.sh: WORK/fit/new.csv's strengths to the first piece's odds at every level (WORK/first-odds.csv), the app's table (WORK/strengths.csv) and the list of fresh hunts (WORK/fresh.txt).   python3 tools/luckfit.py WORK NET"""
import sys,os,csv,subprocess,numpy as np
W,NET=sys.argv[1:3];st={int(r['level']):float(r['strength']) for r in csv.DictReader(open(W+'/fit/new.csv'))}
def odds(q,s): # the pull is the logarithm of each piece's chance over the best one's, never under .001 of it, less their mean
    t=q.max(1,keepdims=True);w=np.log(np.maximum(q/np.maximum(t,1e-300),.001));w[t[:,0]<=0]=0;x=s*(w-w.mean(1,keepdims=True));p=np.exp(x-x.max(1,keepdims=True));return p/p.sum(1,keepdims=True)
env=dict(os.environ)|dict(TEN_TABLE=W+'/fit/table8.bin',MARGIN='1',PRUNE='8,.95',REPLIES='3',PRUNER_NET='models/pruner/tetris-only-1-24000-avg3000-medium.net',CLAIMCAP='1')
r=subprocess.run([W+'/tensays','x',*NET.split('+')],input='100'+' 0'*20,capture_output=True,text=True,env=env);assert r.returncode==0,r.stderr
e=np.array([[float(x) for x in l.split(',')] for l in r.stdout.split()]);assert e.shape==(1,7)
P={l:odds(e,st.get(l,0))[0] for l in sorted({0,*st})}
for name,head,c,row in(('first-odds','level','',lambda l:f'{l}'),('strengths','level,push,strength','first_',lambda l:f'{l},{.0425*abs(l):.4f},{st[l]:.5g}')):
    with open(f'{W}/{name}.csv','w') as f:
        f.write(head+','+','.join(c+x for x in 'IOJLSZT')+'\n');[f.write(row(l)+','+','.join(f'{x:.9f}' for x in P[l])+'\n') for l in P]
o=[1,2,5,-5,10,20,-2,-10,3,7,15,4,-1]+[l for l in range(-9,20) if l not in(1,2,5,-5,10,-2,3,7,15,4,0,-1)];o=[l for l in o if l in st]
F=[f'new{l} 760000 1000 {st[l]:.5g} {NET}\n' for l in o];F+=[f'new{l} {a} 1000 {st[l]:.5g} {NET}\n' for a in(761000,762000,763000) for l in(5,7,12)]
open(W+'/fresh.txt','w').write(''.join(F))
