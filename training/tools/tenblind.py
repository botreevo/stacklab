#!/usr/bin/env python3
"""Picks boards for src/tenblind.c and ranks what it finds (PLAN.md, "Hunting blind spots for perfect tens").

tenblind.py boards OUT BANK...            OUT/given.bin (A1: 1,500 hunts, 3 boards each) and OUT/live.bin (A2: 1,500 boards drawn by their chance), with .csv beside them: board, hunt, to come, chance, tens in the hunt's place, the landing played
tenblind.py second OUT given|live|detours   after the first pass: OUT/WHAT-pick.csv, what is played again on fresh pieces, and WHAT-best.csv, which network plays it best
tenblind.py read OUT given|live|detours     the ranking, from the second pass alone: half of its plays choose the landing and the other half count it, then the other way round

First pass files are OUT/WHAT-1-NETWORK-*.csv, second OUT/WHAT-2-NETWORK-*.csv. Networks: today, covered, columns, ending."""
import sys,os,glob,collections,numpy as np
KINDS=('nothing odd','covered well','covered hole','well elsewhere','two open columns','step of four','well filled low','tower')
NETS=('today','covered','columns','ending');Rng=np.random.default_rng(31);G=12.25*100 # percent with the game's ending
def taken(files):
    B=np.dtype([('h','<i4'),('p','<i4'),('v','<f4'),('take','<f4'),('cols','<u4',10),('rows','<u2',20),('lines','<i4'),('horizon','<i4'),('finished','<i4'),('score','<i4'),('tetrises','<i4')])
    hunts=[]
    for f in files:
        x=np.fromfile(f,B);assert (x['h']<=100).all() and x['h'][0]==100;cut=np.flatnonzero(x['h']==100);hunts+=np.split(x,cut[1:])
    return hunts
hexed=lambda rows:''.join('%03x'%r for r in rows)
def boards(O,files):
    H=taken(files);print(len(H),'hunts');gave=[]
    for i,x in enumerate(H):
        k=np.flatnonzero(x['v']<1e-7)
        if len(k) and k[0]>0:gave.append((i,k[0]))
    print('given up: %.1f%%'%(100*len(gave)/len(H)));share=len(gave)/len(H);Rng.shuffle(gave);out=[];meta=[]
    def add(i,j,what):
        x=H[i];after=hexed(x['rows'][j+1]) if j+1<len(x) else '-';out.append(x[j]);meta.append((len(out)-1,what,i,x['h'][j],'%.4g'%x['v'][j],after))
    for i,j in gave[:1500]:
        add(i,j-1,'before');add(i,j,'after')
        if j>=5:add(i,j-5,'five')
    np.array(out,H[0].dtype).tofile(O+'/given.bin');open(O+'/given.csv','w').write('board,what,hunt,left,chance,next,share\n'+''.join(','.join(map(str,m))+f',{share:.4f}\n' for m in meta))
    P=[(i,j) for i,x in enumerate(H) for j in range(len(x)-1) if 15<=x['h'][j]<=95];v=np.array([H[i]['v'][j] for i,j in P],float);at=Rng.choice(len(P),1500,replace=False,p=v/v.sum());out,meta=[],[]
    for a in at:add(*P[a],'live')
    np.array(out,H[0].dtype).tofile(O+'/live.bin');open(O+'/live.csv','w').write('board,what,hunt,left,chance,next,share\n'+''.join(','.join(map(str,m))+',1\n' for m in meta))
def groups(l,n):z=np.array(l[n:],float).reshape(-1,3);return z[:,0]
def passed(O,what,p):
    D=collections.defaultdict(dict)
    for n in NETS:
        for f in sorted(glob.glob(f'{O}/{what}-{p}-{n}-*.csv')):
            for l in open(f):
                l=l.rstrip('\n').split(',')
                if what=='detours':key=(int(l[0]),int(l[2]),l[5],l[3]);D[key][n]=(l[:8],groups(l,9))
                else:key=(int(l[0]),int(l[3]));D[key][n]=(l[:8],groups(l,8))
    return D
def turned(D): # only landings today's network rates under .8 of its best, and None for the rest
    top=collections.defaultdict(float)
    for key,d in D.items():top[key[0]]=max(top[key[0]],float(d['today'][0][6]))
    return {key for key,d in D.items() if float(d['today'][0][6])<.8*top[key[0]]}
def second(O,what):
    D=passed(O,what,1);low=turned(D) if what=='live' else None;by=collections.defaultdict(list)
    for key,d in D.items():
        m={n:x.mean() for n,(l,x) in d.items()};best=max(m,key=m.get);by[key[0]].append((m[best],best,key,d))
    pick=collections.defaultdict(list);meta={int(r.split(',')[0]):r.rstrip('\n').split(',') for r in open(f'{O}/{what}.csv').readlines()[1:]} if what!='detours' else {}
    for k,L in by.items():
        L.sort(key=lambda t:-t[0])
        if what=='detours':
            plain={t[2][1]:t[0] for t in L if t[2][3]=='any'};best={}
            for t in L:
                if t[2][3]!='any':best.setdefault(t[2][1:2]+t[2][3:],t) # L is sorted: the kind's best end
            chosen=[t for t in L if t[2][3]=='any']+[t for q,t in best.items() if t[0]>0 and t[0]>=.9*plain.get(q[0],1e9)]
        else:
            own=[t for t in L if next(iter(t[3].values()))[0][4]==meta[k][5]];top=own[0][0] if own else 0;chosen=own+[t for t in L if t[2] not in [o[2] for o in own] and (low is None or t[2] in low) and t[0]>0 and t[0]>=.9*top][:3]
        for m,n,key,d in chosen:pick[n].append((key,d))
    with open(f'{O}/{what}-best.csv','w') as f:
        for n in NETS:
            with open(f'{O}/{what}-pick-{n}.csv','w') as g:
                for key,d in pick[n]:
                    if what=='detours':print(','.join(next(iter(d.values()))[0]),file=g)
                    else:print(*key,sep=',',file=g)
                    print(n,*key,sep=',',file=f)
    print({n:len(v) for n,v in pick.items()})
def halves(x):return x[::2].mean(),x[1::2].mean()
def err(hunt,x): # one error of a sum, over hunts
    n=np.unique(hunt);s=np.bincount(hunt,x)[n];return s.std(ddof=1)*n.size**.5
def switched(own,others): # own: two halves; others: (halves, kind). What's won by going over to the best of them, chosen on one half and counted on the other
    out=[]
    for i in (0,1):
        t=max(others,key=lambda t:t[0][i],default=None)
        if t and t[0][i]>own[i]:out.append((t[1],(t[0][1-i]-own[1-i])/2))
    return out
def ranking(O,what):
    meta=[r.rstrip('\n').split(',') for r in open(O+('/live.csv' if what=='detours' else f'/{what}.csv')).readlines()[1:]];D=passed(O,what,2)
    first=passed(O,what,1);low=turned(first) if what=='live' else None
    if what=='detours':
        S=collections.defaultdict(dict);seen={key[0] for key in first}
        for key,d in D.items():S[key[:2]][key[3]]=halves(next(iter(d.values()))[1])
        meta=[m for m in meta if int(m[0]) in seen and any(b==int(m[0]) and 'any' in q for (b,_),q in S.items())];at={int(m[0]):i for i,m in enumerate(meta)}
    n=len(meta);hunt=np.array([int(m[2]) for m in meta]);base=np.zeros(n);won=collections.defaultdict(lambda:np.zeros(n));met=collections.Counter()
    if what=='detours':
        for (b,left),q in S.items():
            if 'any' not in q:continue
            i=at[b];base[i]=np.mean(q['any']);spell=int(meta[i][3])-left
            for k in KINDS[1:]:
                if k in q:
                    met[k]+=1
                    for _,g in switched(q['any'],[(q[k],k)]):won[k][i]+=g/spell
            for k,g in switched(q['any'],[(v,k) for k,v in q.items() if k!='any']):won['all'][i]+=g/spell
    else:
        L=collections.defaultdict(list)
        for key,d in D.items():
            for l,x in d.values():L[key[0]].append((halves(x),KINDS[int(l[7])],l[4],key))
        for i,m in enumerate(meta):
            own=max((t for t in L[int(m[0])] if t[2]==m[5]),key=lambda t:sum(t[0]),default=((0.,0.),))[0];base[i]=np.mean(own)
            for k,g in switched(own,[t[:2] for t in L[int(m[0])] if t[2]!=m[5]]):won[k][i]+=g;won['all'][i]+=g;met[k]+=.5;met['all']+=.5
    lines=lambda T:[('all',T['all'])]+sorted(((k,x) for k,x in T.items() if k!='all'),key=lambda t:-t[1].sum())
    if what=='given':
        share=float(meta[0][6]);tens=1.38;w=np.array([m[1] for m in meta])
        for s in ('five','before','after'):
            i=w==s;c=100*share*G/i.sum()/tens;print(f'{s}: {i.sum()} boards of given-up hunts ({100*share:.0f}% of all). Worth with the landing played {G*base[i].mean():.5f}%, {c*base[i].sum():.3f}% of all tens. Lost by it, % of all tens:')
            for k,x in lines(won):print(f'  {k:18} {(x[i]!=0).sum():5} boards  {c*x[i].sum():+7.3f} +- {1.96*c*err(hunt[i],x[i]):.3f}')
    else: # drawn by their chance, so each counts for one over it
        v=np.array([float(m[4]) for m in meta]);c=81*100/(base/v).sum();print(f'{n} boards, whose worth is {(base/v).mean():.2f} of the chance they were drawn by. Lost a move, times 81 moves: % of all tens')
        for k,x in lines(won):print(f'  {k:18} {met[k]:6.0f} {"spells" if what=="detours" else "boards"}  {c*(x/v).sum():+7.2f} +- {1.96*c*err(hunt,x/v):.2f}')
if __name__=='__main__':
    c=sys.argv[1]
    if c=='boards':boards(sys.argv[2],sys.argv[3:])
    elif c=='second':second(*sys.argv[2:4])
    else:ranking(*sys.argv[2:4])
