# goals_fresh.py LOOK [OUT.csv CAL.csv], in a folder with ev/fresh/NAME-LOOK-GOAL-PART.csv from src/goals.c and src/hundredplay.c : each goal's rate on fresh games, the ordinary player's on the same deals, the network's claim, and bands of the claim
import csv,glob,math,sys
L=sys.argv[1]
def read(name,g):
    R=[]
    for i in range(200):
        try:R+=csv.DictReader(open(f'ev/fresh/{name}-{L}-{g}-{i}.csv'))
        except FileNotFoundError:pass
    return {int(r['game']):r for r in R}
def st(x):
    n=len(x);m=sum(x)/n;return m,math.sqrt(sum((v-m)**2 for v in x)/(n-1)/n)
rows=[];cal=[];plain={}
for name,o in (('known','ord-known'),('even','ord-even'),('kind','ord-known')):
    O=read(o,0)
    for g in range(1,11):
        P=read(name,g)
        if not P:continue
        won={k:float(r['won']) for k,r in P.items()};ex={k:float(r['exact']) for k,r in P.items()};use=ex if g==10 and name!='kind' else won
        if name=='known':plain[g]=won
        both=[k for k in P if k in O];b=[float(int(O[k]['tetrises'])>=g) for k in both]
        m,e=st(list(use.values()));w=st(list(won.values()));c=float(next(iter(P.values()))['at100'])
        d=st([use[k]-y for k,y in zip(both,b)]) if both else (float('nan'),)*2;bm=st(b) if both else (float('nan'),)*2
        x=[k for k in P if k in plain.get(g,{})] if name=='kind' else [];kd=st([won[k]-plain[g][k] for k in x]) if x else ('','')
        rows.append([name,L,g,len(P),100*m,100*e,100*w[0],100*w[1],100*c,len(both),100*bm[0],100*bm[1],100*d[0],100*d[1]]+[100*v if x else '' for v in kd])
        print(name,f'{g}+ games {len(P)} rate {100*m:.4f} ± {100*e:.4f} (counted {100*w[0]:.4f} ± {100*w[1]:.4f}) claim {100*c:.3f} | ordinary {100*bm[0]:.2f}, gain {100*d[0]:+.2f} ± {100*d[1]:.2f}',f'| kinder {100*kd[0]:+.3f} ± {100*kd[1]:.3f}' if x else '')
        edge=[0,.001,.01,.05,.1,.2,.3,.4,.5,.6,.7,.8,.9,.95,.99,1.0001]
        for h in range(100,0,-10):
            B={}
            for k,r in P.items():
                if r[f'at{h}']=='':continue
                q=float(r[f'at{h}']);i=max(j for j in range(len(edge)-1) if q>=edge[j]);B.setdefault(i,[]).append((q,use[k]))
            for i,v in sorted(B.items()):
                a=[y for _,y in v];cal.append([name,L,g,h,edge[i],min(1,edge[i+1]),len(v),sum(q for q,_ in v)/len(v),sum(a)/len(a),st(a)[1] if len(a)>1 else ''])
    # all goals and times together, by band
    for h0,h1 in ((100,60),(50,30),(20,10)):
        for i in sorted({c[4] for c in cal if c[0]==name}):
            v=[c for c in cal if c[0]==name and c[4]==i and h1<=c[3]<=h0 and c[2]<10]
            if v:n=sum(c[6] for c in v);print(f'  {name} left {h0}-{h1} claim from {i}: n {n} claimed {100*sum(c[6]*c[7] for c in v)/n:.2f} happened {100*sum(c[6]*c[8] for c in v)/n:.2f}')
if len(sys.argv)>2:
    w=csv.writer(open(sys.argv[2],'w'));w.writerow('game,search,goal,games,rate,rate_error,counted,counted_error,claim,same_deals,ordinary,ordinary_error,gain,gain_error,kinder_gain,kinder_gain_error'.split(','));w.writerows(rows)
    w=csv.writer(open(sys.argv[3],'w'));w.writerow('game,search,goal,left,from,to,boards,claimed,happened,error'.split(','));w.writerows(cal)
