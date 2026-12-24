"""The three whole runs of tools/simple.sh together, race by race, luck out: two longer ones and the shorter one. From training/tools: python3 three_seeds.py"""
import csv,gzip
from luck import less,stat
def load(n):
    G={}
    for r in csv.DictReader(gzip.open('../results/tetris-full/'+n+'.csv.gz','rt')):G.setdefault(r['side'],{})[int(r['block']),int(r['race'])]=r
    K=sorted(G['record-network']);return K,{g:less([float(G[g][k]['tetrises']) for k in K],[float(G[g][k]['luck']) for k in K])[0] for g in G}
R=[load(n) for n in('whole-recipe-races','second-seed','short-recipe')];assert all(r[0]==R[0][0] for r in R);A,B,C=(r[1] for r in R);f=lambda d:'%+.3f ± %.3f'%tuple(stat(d))
for s in('finished','borrowed','before'):
    print(s,'shorter run less the mean of the two longer:',f([(c-z)-((a-x)+(b-y))/2 for a,b,c,x,y,z in zip(A[s],B[s],C[s],A['record-network'],B['record-network'],C['record-network'])]))
for x,y in(('finished','record-network'),('finished','tetris-only-1'),('finished','before'),('finished','borrowed'),('borrowed','record-network')):
    print('mean of three,',x,'less',y,f([sum(G[x][i]-G[y][i] for G in(A,B,C))/3 for i in range(8192)]))
