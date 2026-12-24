"""What does less training buy? python3 tools/less_training.py, from training/. Paired by race, luck out, error from race luck."""
import csv,gzip,sys
sys.path.insert(0,'tools');from luck import less,stat
G={}
for r in csv.DictReader(gzip.open('results/tetris-full/less-training-races.csv.gz','rt')):G.setdefault(r['side'],{})[int(r['block']),int(r['race'])]=r
K=sorted(G['record-network']);assert len(K)==4096 and all(sorted(g)==K for g in G.values())
c=lambda g,n:[float(G[g][k][n]) for k in K]
P={g:c(g,'tetrises') for g in G};U={g:less(P[g],c(g,'luck'))[0] for g in G}
def show(a,b):
    m,e=stat([x-y for x,y in zip(U[a],U[b])]);p,q=stat([x-y for x,y in zip(P[a],P[b])]);print(f'{a} less {b}: {m:+.3f} ± {e:.3f}, {m-1.96*e:+.3f} to {m+1.96*e:+.3f}, plain {p:+.2f} ± {q:.2f}')
for g in G:print(g,'%.2f, %.1f%% of 34, rate %.1f%%, topped out %.1f%%, NES score %.1f%% of max'%(stat(U[g])[0],stat(U[g])[0]/.34,400*sum(P[g])/sum(c(g,'lines')),sum(c(g,'topped'))/40.96,stat(c(g,'nes'))[0]/408))
for g in G:
    if g!='record-network':show(g,'record-network')
show('train-28800-playouts','train-52800');show('whole-new-settings','whole-first-run')
m,e=stat([x-y for x,y in zip(U['whole-new-settings'],U['whole-first-run'])]);print('new settings against the rule: %.4f ± %.4f, low end %.4f:'%(m,e,m-1.96*e),'no worse' if m>-2*e and m-1.96*e>-.04 else 'not shown to be no worse')
