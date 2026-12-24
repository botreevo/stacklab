"""The two seeds of tools/simple.sh together, race by race, luck out. Run from training/tools: python3 two_seeds.py"""
import csv,gzip,sys
sys.path.insert(0,'.');from luck import less,stat
def load(n):
    G={}
    for r in csv.DictReader(gzip.open('../results/tetris-full/'+n+'.csv.gz','rt')):G.setdefault(r['side'],{})[int(r['block']),int(r['race'])]=r
    K=sorted(G['record-network']);return K,{g:less([float(G[g][k]['tetrises']) for k in K],[float(G[g][k]['luck']) for k in K])[0] for g in G}
K,A=load('whole-recipe-races');K2,B=load('second-seed');assert K==K2
for s in('finished','borrowed','before'):print('second less first',s,'%+.3f ± %.3f'%tuple(stat([b-a for a,b in zip(A[s],B[s])])))
for x,y in(('finished','record-network'),('finished','tetris-only-1'),('finished','borrowed'),('finished','before'),('borrowed','record-network')):print('mean of both',x,y,'%+.3f ± %.3f'%tuple(stat([(a-c+b-d)/2 for a,c,b,d in zip(A[x],A[y],B[x],B[y])])))
print('mean of both before record-network %+.3f ± %.3f'%tuple(stat([(a-c+b-d)/2 for a,c,b,d in zip(A['before'],A['record-network'],B['before'],B['record-network'])])))
