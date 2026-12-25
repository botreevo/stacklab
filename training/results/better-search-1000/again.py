"""The longer-trained dials at 1,000 pieces, again, by the rule in PLAN.md: against Tetris-only 1 and against their own faulty races. Run in this directory."""
import csv,sys
sys.path.insert(0,'../../tools');from luck import less,stat
def load(n):
    a,l=([r for r in csv.DictReader(open(n+x)) if int(r['block'])<4] for x in('.csv','-luck.csv'));assert len(a)==len(l)==1024
    G={}
    for p,q in zip(a,l):assert all(p[k]==q[k] for k in('block','race','tetrises','points'));G[int(p['block']),int(p['race'])]={**{k:float(v) for k,v in p.items()},'luck':float(q['luck'])}
    return G
N=['tetris-only-1','longer-dial-1','longer-dial-1-again','longer-dial-2','longer-dial-2-again'];G={n:load(n) for n in N};K=sorted(G[N[0]]);assert all(sorted(g)==K for g in G.values())
c=lambda n,x:[G[n][k][x] for k in K];U={n:less(c(n,'tetrises'),c(n,'luck'))[0] for n in N};sh=lambda d:'%+.2f ± %.2f'%stat(d)
for n in N:print(n,'luck out',sh(U[n]),'plain',sh(c(n,'tetrises')),'NES %.0f'%stat(c(n,'nes'))[0],'rate %.1f%%'%(400*sum(c(n,'tetrises'))/sum(c(n,'lines'))),'topped %.1f%%, ended early %.1f%%, over 340 left %.2f%%, no Tetris %d'%tuple([100*sum(c(n,'topped'))/1024,100*sum(p<1000 for p in c(n,'pieces'))/1024,100*sum(p<660 for p in c(n,'pieces'))/1024,sum(t==0 for t in c(n,'tetrises'))]))
for s in '12':
    a=f'longer-dial-{s}-again'
    for b in('tetris-only-1',f'longer-dial-{s}'):print(a,'less',b,'luck out',sh([p-q for p,q in zip(U[a],U[b])]),'plain',sh([p-q for p,q in zip(c(a,'tetrises'),c(b,'tetrises'))]))
    print('races that differ',sum(any(G[a][k][x]!=G[f'longer-dial-{s}'][k][x] for x in('tetrises','pieces','lines')) for k in K))
