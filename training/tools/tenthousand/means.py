"""Joins the races with their luck into results/recipe-10000/races.csv and compares the players, paired."""
import csv,os,sys,numpy as np
R='../../results/recipe-10000/';C='player,block,race,points,tetrises,nes,pieces,lines,topped,luck,made,lost'.split(',');rows=[]
for s in('record','20261224','20261225'):
    for b in(24,25):
        for r in range(0,256,8):
            o=f'out/{s}-{b}-{r}';A=list(csv.DictReader(open(o+'.csv')));L=list(csv.DictReader(open(o+'.luck')));assert len(A)==len(L)==8
            for a,l in zip(A,L):assert all(a[k]==l[k] for k in('block','race','tetrises','points'));rows.append([s]+[a[c] for c in C[1:9]]+[l[c] for c in C[9:]])
os.makedirs(R,exist_ok=True);w=csv.writer(open(R+'races.csv','w'),lineterminator='\n');w.writerow(C);w.writerows(rows)
G={}
for r in rows:G.setdefault(r[0],[]).append([float(x) for x in r[1:]])
G={k:np.array(v) for k,v in G.items()};assert all(len(v)==512 for v in G.values());T,N,P,L,U=3,4,5,6,8
sh=lambda d:'%+.1f ± %.1f'%(d.mean(),d.std(ddof=1)/len(d)**.5)
out={g:a[:,T]-a[:,U] for g,a in G.items()};early={g:a[:,P]<10000 for g,a in G.items()}
dead={g:(10000-a[:,P])*a[:,T].sum()/a[:,P].sum() for g,a in G.items()} # what the pieces not played would have made at the player's own rate
for g,a in G.items():
    left=10000-a[early[g],P];print(g,'luck out',sh(out[g]),'plain',sh(a[:,T]),'NES %.2f%%'%(a[:,N].mean()/12000),'rate %.1f%%'%(400*a[:,T].sum()/a[:,L].sum()),'ended early',early[g].sum(),'median pieces left %.0f'%(np.median(left) if len(left) else 0),'no Tetris',(a[:,T]==0).sum(),'lost by dying %.1f'%dead[g].mean(),'deaths a million pieces %.1f'%(1e6*early[g].sum()/a[:,P].sum()),'Tetrises a 1,000 pieces %.2f'%(1000*a[:,T].sum()/a[:,P].sum()))
a,b='20261224','20261225'
for n,o,p,q,d in[(s,out[s],G[s][:,T],early[s],dead[s]) for s in(a,b)]+[('mean of both',(out[a]+out[b])/2,(G[a][:,T]+G[b][:,T])/2,early[a]|early[b],(dead[a]+dead[b])/2)]:
    k=~q&~early['record'];z=p-G['record'][:,T];print(n,'less record: luck out',sh(o-out['record']),'plain',sh(z),'both finish (%d)'%k.sum(),sh(z[k]),'more lost by dying',sh(d-dead['record']))
print('second less first',sh(out[b]-out[a]))
