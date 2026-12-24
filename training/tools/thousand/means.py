"""Joins the races of both seeds with their luck and the stored ones of the record player and its network without the price on dying, and compares them, luck out."""
import csv,glob,gzip,os,sys
sys.path.insert(0,'../../tools');from luck import less,stat
R='../../results/';to=R+'recipe-1000/races.csv.gz';C='player,block,race,points,topped,tetrises,lines,pieces,nes,luck'.split(',');rows=[]
for s in('20261224','20261225'):
    for b in range(8,24):
        A=list(csv.DictReader(open(f'out/{s}-{b}.csv')));L=list(csv.DictReader(open(f'out/{s}-{b}-luck.csv')));assert len(A)==len(L)==256
        for a,l in zip(A,L):assert all(a[k]==l[k] for k in('block','race','tetrises','points'));rows.append([s]+[a[c] for c in C[1:9]]+[l['luck']])
os.makedirs(R+'recipe-1000',exist_ok=True);f=gzip.open(to,'wt',newline='');w=csv.writer(f,lineterminator='\n');w.writerow(C);w.writerows(rows);f.close()
G={}
def add(f,names):
    for r in csv.DictReader(gzip.open(f,'rt')):
        if r['player'] in names:G.setdefault(names[r['player']],{})[int(r['block']),int(r['race'])]={k:float(r[k]) for k in C[1:]}
add(to,{s:s for s in('20261224','20261225')});add(R+'longer-1000/races-early-deaths-check.csv.gz',{'death price 44':'record'});add(R+'longer-1000/races-step2.csv.gz',{'LP':'record network, no price on dying'})
K=sorted(G['record']);assert len(K)==4096 and all(sorted(g)==K for g in G.values());c=lambda g,n:[G[g][k][n] for k in K]
P={g:c(g,'tetrises') for g in G};U={g:less(P[g],c(g,'luck'))[0] for g in G};a,b='20261224','20261225'
sh=lambda d:'%+.3f ± %.3f'%tuple(stat(d))
for x in('record','record network, no price on dying'):
    for s in(a,b):print(f'{s} less {x}: luck out',sh([p-q for p,q in zip(U[s],U[x])]),'plain',sh([p-q for p,q in zip(P[s],P[x])]))
    print(f'mean of both less {x}: luck out',sh([(p+r)/2-q for p,r,q in zip(U[a],U[b],U[x])]),'plain',sh([(p+r)/2-q for p,r,q in zip(P[a],P[b],P[x])]))
print('second less first: luck out',sh([q-p for p,q in zip(U[a],U[b])]))
for g in G:
    died=[k for k in K if G[g][k]['topped']];left=[1000-G[g][k]['pieces'] for k in died]
    print(g,'luck out %.2f plain %.2f ± %.2f'%(stat(U[g])[0],*stat(P[g])),'NES %.0f'%stat(c(g,'nes'))[0],'rate %.1f%%'%(400*sum(P[g])/sum(c(g,'lines'))),'topped %.1f%%, over 340 left %.2f%%, 20 to 340 %.2f%%'%(100*len(died)/4096,100*sum(l>340 for l in left)/4096,100*sum(20<=l<=340 for l in left)/4096),'luck %+.0f'%stat(c(g,'luck'))[0])
