"""means.py NAME, after gather.py NAME. Paired differences, race by race, error from race luck."""
import csv,gzip,sys
sys.path.insert(0,'../../tools');from luck import less,stat
G={}
for r in csv.DictReader(gzip.open('../../results/tetris-full/'+sys.argv[1]+'.csv.gz','rt')):G.setdefault(r['side'],{})[int(r['block']),int(r['race'])]=r
K=sorted(G['record-network']);assert len(K)==8192 and all(sorted(G[g])==K for g in G)
c=lambda g,n:[float(G[g][k][n]) for k in K]
U={g:less(c(g,'tetrises'),c(g,'luck'))[0] for g in G};P={g:c(g,'tetrises') for g in G}
def show(a,b,I=range(8192),n=''):
    print(f'{a} - {b}{n}:',*['%s %+.3f ± %.3f'%((t,)+tuple(stat([X[a][i]-X[b][i] for i in I]))) for t,X in(('luck out',U),('plain',P))])
for a,b in(('finished','record-network'),('finished','tetris-only-1'),('finished','borrowed'),('finished','before'),('borrowed','record-network'),('before','record-network'),('tetris-only-1','record-network')):show(a,b)
H=[i for i,k in enumerate(K) if k[0]>15];show('finished','record-network',H,' (16-31 only)')
L=[i for i,k in enumerate(K) if k[0]<24];show('finished','tetris-only-1',L,' (0-23 only)')
for g in G:print(g,'luck out %.2f plain %.2f ±%.3f'%(stat(U[g])[0],*stat(P[g])),'%.1f%% of 34'%(stat(U[g])[0]/.34),'NES %.0f'%stat(c(g,'nes'))[0],'topped %.2f%%'%(100*sum(c(g,'topped'))/8192),'rate %.1f%%'%(400*sum(P[g])/sum(c(g,'lines'))),'luck %+.0f'%stat(c(g,'luck'))[0])
