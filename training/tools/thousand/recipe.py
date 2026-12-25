"""Reads the from-scratch players at 1,000 pieces in the record player's time, by the rule in PLAN.md ("The simplest from-scratch player for 1,000 pieces").
usage: recipe.py OUT 340 SEED... [1000 SEED...]   OUT is tools/recipe1000.sh's; joins its races into results/recipe-1000/races-record-time.csv.gz. A player is read only when all its races are there."""
import csv,gzip,os,statistics,sys
sys.path.insert(0,os.path.dirname(__file__)+'/..');from luck import less,stat
R=os.path.dirname(__file__)+'/../../results/';to=R+'recipe-1000/races-record-time.csv.gz';C='player,block,race,points,topped,tetrises,lines,pieces,nes,luck'.split(',');rows=[];groups={}
for a in sys.argv[2:]:
    if a in('340','1000'):groups[g:=a]=[];continue
    groups[g].append(a)
    for b in range(700,716):
        A,L=(list(csv.DictReader(open(f'{sys.argv[1]}/out/{a}-{b}{x}.csv'))) for x in('','-luck'));assert len(A)==len(L)==256
        for p,l in zip(A,L):assert all(p[k]==l[k] for k in('block','race','tetrises','points'));rows.append([a]+[p[c] for c in C[1:9]]+[l['luck']])
f=gzip.open(to,'wt',newline='');w=csv.writer(f,lineterminator='\n');w.writerow(C);w.writerows(rows);f.close()
G={}
def add(f,want):
    for r in csv.DictReader(gzip.open(f,'rt')):
        if r['player'] in want and 700<=int(r['block'])<716:G.setdefault(want[r['player']],{})[int(r['block']),int(r['race'])]={k:float(r[k]) for k in C[1:]}
add(R+'confirmation-1000-holes-pruner/races.csv.gz',{'new record':'record'});S=[s for v in groups.values() for s in v];add(to,{s:s for s in S})
K=sorted(G['record']);n=len(K);assert n==4096 and all(sorted(g)==K for g in G.values());c=lambda g,x:[G[g][k][x] for k in K]
P={g:c(g,'tetrises') for g in G};U={g:less(P[g],c(g,'luck'))[0] for g in G};sh=lambda d:'%+.3f ± %.3f'%tuple(stat(d))
for g in G:
    left=[1000-x for x in c(g,'pieces')]
    print(g,'luck out %.2f ± %.2f, plain %.2f ± %.2f'%(*stat(U[g]),*stat(P[g])),'NES %.0f'%stat(c(g,'nes'))[0],'rate %.1f%%'%(400*sum(P[g])/sum(c(g,'lines'))),'ended early %.2f%%: over 340 left %.2f%%, 20 to 340 %.2f%%, under 20 %.2f%%;'%tuple(100*sum(map(t,left))/n for t in(lambda l:l>0,lambda l:l>340,lambda l:20<=l<=340,lambda l:0<l<20)),'no Tetris',sum(x==0 for x in P[g]),'luck %+.0f'%stat(c(g,'luck'))[0])
mean=lambda Q,v:[sum(x)/len(v) for x in zip(*(Q[s] for s in v))];M={}
for name,v in groups.items():
    for s in v:print(s,'less record: luck out',sh([a-b for a,b in zip(U[s],U['record'])]),'plain',sh([a-b for a,b in zip(P[s],P['record'])]))
    m,e=stat([a-b for a,b in zip(mean(U,v),U['record'])]);sp=statistics.stdev(stat(U[s])[0] for s in v)/len(v)**.5 if len(v)>1 else 0;e=max(e,sp);gap=-m
    print(f'== {name}: mean less record, luck out {m:+.3f} ± {e:.3f} (between seeds {sp:.3f}), plain',sh([a-b for a,b in zip(mean(P,v),P['record'])]),'| mark of .5:','reached' if gap+2*e<.5 else 'missed' if gap-2*e>.5 else 'unclear')
    kinds={'both finish':0,'over 340 left':0,'20 to 340 left':0,'under 20 left':0};many=dict(kinds)
    for s in v:
        for i,k in enumerate(K):
            l=1000-min(G[s][k]['pieces'],G['record'][k]['pieces']);q='both finish' if l==0 else 'over 340 left' if l>340 else '20 to 340 left' if l>=20 else 'under 20 left';kinds[q]+=(P[s][i]-P['record'][i])/n/len(v);many[q]+=1/n/len(v)
    print('   the plain gap by the earliest death of the two:',', '.join(f'{q} {x:+.3f} ({100*many[q]:.1f}% of races)' for q,x in kinds.items()));M[name]=(v,sp)
if len(M)==2:
    (a,x),(b,y)=M['340'],M['1000'];m,e=stat([p-q for p,q in zip(mean(U,b),mean(U,a))]);e=max(e,(x*x+y*y)**.5);print(f'== 1000 less 340: {m:+.3f} ± {e:.3f}','plain',sh([p-q for p,q in zip(mean(P,b),mean(P,a))]),'earns its place' if m>2*e else 'does not earn its place')
