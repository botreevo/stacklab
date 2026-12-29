"""One piece of search early in a perfect-ten hunt, for tools/tenearly.sh's files (src/tenearly.c). From training/.
  python3 tools/tenearly.py moves DIR           the hunts' boards, but those of careless play, for `tenearly ahead`: DIR/jumps/part0..3
  python3 tools/tenearly.py fit DIR FIT CURVES  the searched number's curve and the one at once fitted again, 21 or more to come: DIR/curves.json
  python3 tools/tenearly.py list DIR CURVES     what's shown each way: counts, and the boards to play on: land.txt, wild.txt, drops.txt
  python3 tools/tenearly.py read DIR TESTS CURVES OUT [part]    OUT/*.csv; part: only how true and the tens
Shown now: at once, by CURVES (the app's). Searched: the mean over the next piece's best, by the fitted curve. Best of K: the best searched among the K best at once. Errors by game"""
import sys,os,csv,glob,json,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];KINDS='strong','lucky';KEEP=tuple(map(int,os.environ.get('KEEPS','2,3,5,99').split(',')));NEAR=tuple(k for k in KEEP if k%100!=85);BASE=int(os.environ.get('BASE','5')) # 285: 2, but only from 85 to come
def sh(n,x,c):n=np.asarray(n,float);x=np.asarray(x,float);return np.minimum(.999,R.X.says(np.stack([n,np.maximum(x,1e-12)],1),None,c)*(x>0))
def boards(folder,names,ah,s): # to come, at once, searched, what happened with the luck out, game
    P=[]
    for j,f in enumerate(names):
        a=np.fromfile(f'{ah}/{f}.ahead','f4').reshape(-1,4).astype(float);i=a[:,0].astype(int);c=np.fromfile(f'{folder}/{f}.claims','f4').reshape(-1,3).astype(float)[i];m=np.fromfile(f'{folder}/{f}.more','f4').reshape(-1,2).astype(float)[i]
        assert (c[:,0]==a[:,1]).all();P.append(np.stack([a[:,1],a[:,2],a[:,3],12.25*c[:,2]-np.array(s)[R.band(a[:,1])]*12.25*m[:,0],m[:,1]+j*1e7],1))
    x=np.concatenate(P);return x[:,0],x[:,1],x[:,2],x[:,3],np.unique(x[:,4],return_inverse=True)[1]
hexed=lambda h:[int(h[3*i:3*i+3],16) for i in range(20)]
def put(name,B):open(f'{O}/{name}.txt','w').write(''.join(' '.join(map(str,[n,*hexed(h)]))+'\n' for n,h in B))
def curves():J=json.load(open(O+'/curves.json'));return np.array(J['searched']),np.array(J['at_once_again'])
def games(prefix): # the game each board of a set is in
    m=np.fromfile(prefix+'.claims','f4').reshape(-1,3)[:,0];return np.cumsum(np.r_[0,np.diff(m)>=0])
def places(now,new): # every place kept: kind, game, to come, piece, whether it's shown by each way, and both landings
    out=[];looked={}
    for f in sorted(glob.glob(O+'/land/*')):
        kind=os.path.basename(f).split('-')[0]
        if f.endswith('.t') or kind not in KINDS:continue
        rows=[r for r in csv.reader(open(f))]
        for r in rows:
            if r[0]=='looked':looked[kind]=looked.get(kind,0)+int(r[1])
        rows=[r for r in rows if r[0]!='looked'];n=[int(r[3]) for r in rows];u,v=sh(n,[r[7] for r in rows],now),sh(n,[r[8] for r in rows],new);G=games(rows[0][1]);P={}
        for r,a,b in zip(rows,u,v):P.setdefault(r[0],[]).append((int(r[5]),int(r[6]),a,b,r))
        for L in P.values():
            r=L[0][4];p=dict(kind=kind,game=os.path.basename(r[1])+':'+str(G[int(r[2])]),n=int(r[3]),piece=r[4],ways={})
            for K in(0,*NEAR):
                j=2 if not K else 3;best=max((x for x in L if not K or x[0]<K),key=lambda x:x[j]);shut=[x for x in L if x[1]]
                if not shut:continue
                c=max(shut,key=lambda x:x[j])
                if c[j]>=.8*best[j]:p['ways'][K]=(c[j],best[j],c[4][9],best[4][9])
            if p['ways']:out.append(p)
    return out,looked
def wild(now,new):
    out=[];looked={};N={}
    for f in sorted(glob.glob(O+'/wild/*')):
        kind=os.path.basename(f).split('-')[0]
        if f.endswith('.t') or kind not in KINDS:continue
        rows=[r for r in csv.reader(open(f))];looked[kind]=looked.get(kind,0)+int(rows.pop()[1])
        if not rows:continue
        n=[int(r[2]) for r in rows];u,v=sh(n,[r[4] for r in rows],now),sh(n,[r[5] for r in rows],new);seen=set()
        for r,a,b in zip(rows,u,v):
            j=float(r[6]);q=(a>=.01 and a>=10*j,b>=.01 and b>=10*j)
            if not any(q) or (r[0],r[1],r[3],r[7]) in seen:continue
            seen.add((r[0],r[1],r[3],r[7]))
            if r[0] not in N:N[r[0]]=games(r[0])
            out.append(dict(kind=kind,game=os.path.basename(r[0])+':'+str(N[r[0]][int(r[1])]),n=int(r[2]),shows=(a,b),flags=q,rows=r[7]))
    return out,looked
def drops(now,new):
    T=list(csv.reader(open(O+'/jumps/moves.csv')));a=np.concatenate([np.fromfile(f'{O}/jumps/part{i}.ahead','f4').reshape(-1,4) for i in range(4)]).astype(float);assert len(T)==len(a)
    n=a[:,1];p=np.stack([sh(n,a[:,2],now),sh(n,a[:,3],new)],1);hunt=np.array([int(t[0]) for t in T]);kind=np.array([int(t[1]) for t in T]);z=(hunt[1:]==hunt[:-1])[:,None]&(p[:-1]>1e-3);return T,n,p,hunt,kind,z,z&(p[1:]<.2*p[:-1])
def played(name,m): # what each board makes, luck out, the two players averaged
    if not m:return np.zeros(0)
    S=[]
    for x in 'EC':
        G=np.array([(int(r['game'])//1000,12.25*float(r['chance']),12.25*float(r['luck'])) for f in glob.glob(f'{O}/play/{name}-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);k=np.bincount(i,minlength=m);assert len(k)==m and k.min()>0,(name,x,len(k),m)
        c,l=(np.bincount(i,G[:,q])/k for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append(c-(dc*dl).sum()/(dl**2).sum()*l)
    return np.mean(S,0)
def order(B):
    at={}
    for b in B:at.setdefault(b,len(at))
    return at
def picks(now,new):
    P,looked=places(now,new);r=np.random.default_rng(20261228);land=[]
    for k in KINDS:
        for K in(0,3):
            q=[p for p in P if p['kind']==k and K in p['ways'] and p['ways'][K][1]>=.001];g={}
            for i in r.permutation(len(q)):g.setdefault(q[i]['game'],q[i])
            land+=[(p,K) for p in list(g.values())[:100]]
    W,wl=wild(now,new);T,n,p,hunt,kind,z,d=drops(now,new);only=[np.sort(r.choice(i,min(100,len(i)),False)) for i in(np.flatnonzero(d[:,0]&~d[:,1]),np.flatnonzero(d[:,1]&~d[:,0]))]
    return P,looked,land,W,wl,(T,n,p,hunt,kind,z,d,only)
if what=='moves':
    L=[l.strip().split(',') for i in range(0,9000,750) for l in open(f'{O}/jumps/{i}')];L=[l for l in L if l[2]!='2'];csv.writer(open(O+'/jumps/moves.csv','w'),lineterminator='\n').writerows([l[0],l[2],l[3],l[-1]] for l in L);cut=np.linspace(0,len(L),5).astype(int)
    for i in range(4):
        q=L[cut[i]:cut[i+1]];np.array([[int(l[3]),0,-1] for l in q],'<f4').tofile(f'{O}/jumps/part{i}.claims');np.array([hexed(l[-1]) for l in q],'<u2').tofile(f'{O}/jumps/part{i}.boards')
    print(len(L),'boards')
if what=='fit':
    F,C=sys.argv[3:5];s=json.load(open(C+'.slope'));strong=sorted(os.path.basename(f)[:-6] for f in glob.glob(O+'/fit/fit56*.ahead'));D=[boards(F,x,O+'/fit',s) for x in(strong,['lfit-0'])];n,u,v,y=(np.concatenate([d[i] for d in D]) for i in range(4));out={}
    for name,x in(('searched',v),('at_once_again',u)):k=x>0;out[name]=[float(q) for q in R.rising(R.X.fit(np.stack([n[k],x[k],y[k]],1),None,100,None))]
    json.dump(out,open(O+'/curves.json','w'));print(len(n),'boards')
if what=='list':
    now=R.read(sys.argv[3])[0];new,_=curves();P,looked,land,W,wl,D=picks(now,new)
    put('land',order((p['n'],h) for p,K in land for h in p['ways'][K][2:]));put('wild',order((w['n'],w['rows']) for w in W));T,n=D[0],D[1];put('drops',order((int(n[j]),T[j][3]) for o in D[7] for i in o for j in(i,i+1)))
    for f in('land','wild','drops'):print(f,sum(1 for _ in open(f'{O}/{f}.txt')),'boards to play on')
if what=='read':
    Z,C,out=sys.argv[3:6];os.makedirs(out,exist_ok=True);now=R.read(C)[0];s=json.load(open(C+'.slope'));new,again=curves()
    def save(name,head,rows):f=open(f'{out}/{name}.csv','w');w=csv.writer(f,lineterminator='\n');w.writerow(head.split(','));w.writerows(rows);f.close();print('\n'+name);print(open(f'{out}/{name}.csv').read())
    # how true
    rows=[];strong=sorted(os.path.basename(f)[:-6] for f in glob.glob(O+'/test/test64*.ahead'))
    for kind,x in zip(KINDS,(strong,['ltest-0'])):
        n,u,v,y,g=boards(Z,x,O+'/test',s);a,b,c=sh(n,u,now),sh(n,v,new),sh(n,u,again)
        for lo,hi in((21,100),(86,100),(61,85),(41,60),(21,40)):
            k=(n>=lo)&(n<=hi);rows.append([kind,lo,hi,k.sum(),*('%.3f'%q for q in(*R.score(b[k],a[k],y[k],g[k]),*R.score(b[k],c[k],y[k],g[k]))),*('%.4f'%(100*q[k].mean()) for q in(y,a,b)),*('%.3f'%q for q in(*R.off(a[k],y[k],g[k]),*R.off(b[k],y[k],g[k])))])
    save('how-true','games,from,to,boards,truer_than_now,se,truer_than_at_once_refitted,se,happened_percent,now_percent,searched_percent,happened_over_now,se,happened_over_searched,se',rows)
    # tens by the hints
    H={};rows=[]
    for K in(0,*KEEP):H[K]={int(r['game']):[float(r[q]) for q in('chance','luck','fell','asked','moves','most',*(('looks','at20','luck20') if 'at20' in r else ()))] for f in glob.glob(f'{O}/hunts/{K}-*') if not f.endswith('.t') for r in csv.DictReader(open(f))}
    adj={}
    for K,h in H.items():
        x=np.array(list(h.values()));b=np.cov(x[:,0],x[:,1])[0,1]/x[:,1].var(ddof=1);adj[K]={g:100*(q[0]-b*q[1]) for g,q in h.items()}
    for K,h in H.items():
        x=np.array(list(h.values()));z=np.array(list(adj[K].values()));c=sorted(h.keys()&H[0].keys());d=np.array([adj[K][g]-adj[0][g] for g in c]);c5=sorted(h.keys()&H[BASE].keys());e=np.array([adj[K][g]-adj[BASE][g] for g in c5]);per=x[:,3].sum()/max(1,x[:,6 if x.shape[1]>6 else 4].sum())
        rows.append([{0:'none',99:'all'}.get(K,K),len(h),*('%.4f'%q for q in(100*x[:,0].mean(),z.mean(),z.std(ddof=1)/len(z)**.5,d.mean(),d.std(ddof=1)/len(d)**.5,e.mean(),e.std(ddof=1)/len(e)**.5)),round(per),int(x[:,5].max())])
    save('tens','searched,hunts,tens_percent,luck_out_percent,se,less_none,se,less_base,se,boards_a_move,most',rows)
    if x.shape[1]>6: # the last 20: what's shown with 20 to come and what happened, in the hints' hunts, and on the best player's boards
        near=R.read(C)[1];rows=[]
        for K,h in H.items():x=np.array(list(h.values()));k=x[:,7]>0;y=x[k,0]-s[5]*x[k,8];p=np.minimum(.999,sh(np.full(k.sum(),20),x[k,7],near));rows.append([{0:'hints, none searched'}.get(K,f'hints, {K} searched'),20,20,k.sum(),*('%.4f'%q for q in(100*y.mean(),100*p.mean(),*R.off(p,y,np.arange(len(y)))))])
        for kind,x in zip(KINDS,(strong,['ltest-0'])):
            P=[]
            for j,f in enumerate(x):
                c=np.fromfile(f'{Z}/{f}.claims','f4').reshape(-1,3).astype(float);m=np.fromfile(f'{Z}/{f}.more','f4').reshape(-1,2).astype(float);v=np.fromfile(f'{O}/test/{f}.last','f4').reshape(-1,5).astype(float);k=(c[:,0]>=9)&(c[:,0]<=20);b=np.array(s)[R.band(c[k,0])];P.append(np.stack([c[k,0],v[k,4],12.25*(c[k,2]-b*m[k,0]),m[k,1]+j*1e7],1))
            P=np.concatenate(P);g=np.unique(P[:,3],return_inverse=True)[1];p=sh(P[:,0],P[:,1],near)
            for lo,hi in((9,20),(16,20),(12,15),(9,11)):k=(P[:,0]>=lo)&(P[:,0]<=hi);rows.append([kind,lo,hi,k.sum(),*('%.4f'%q for q in(100*P[k,2].mean(),100*p[k].mean(),*R.off(p[k],P[k,2],g[k])))])
        save('last-20','boards_from,from,to,boards,happened_percent,shown_percent,happened_over_shown,se',rows)
    if len(sys.argv)>6:sys.exit() # tests 3 and 4 alone
    P,looked,land,W,wl,(T,n,p,hunt,kind,z,d,only)=picks(now,new)
    # closed columns
    at=order((q['n'],h) for q,K in land for h in q['ways'][K][2:]);made=played('land',len(at));rows=[]
    for k in(*[k for k in KINDS if k in looked],'all'):
        tot=sum(v for a,v in looked.items() if k in(a,'all'))
        for least in(0,.001):
            G=[q for q in P if k in(q['kind'],'all')];g=np.unique([q['game'] for q in G],return_inverse=True)[1];hit=lambda K:np.array([K in q['ways'] and q['ways'][K][1]>=least for q in G],float)
            for K in(0,*NEAR):
                x=hit(K)-hit(0);row=[k,least*100,{0:'now',99:'all'}.get(K,K),tot,int(hit(K).sum()),int(x.sum()),'%.1f'%(np.bincount(g,x)**2).sum()**.5];q=[u for u,j in land if j==K and k in(u['kind'],'all')] if least and K in(0,3) else []
                if q:
                    for a,b in((0,2),(1,3)):
                        sv=np.array([u['ways'][K][a] for u in q]);m=np.array([made[at[(u['n'],u['ways'][K][b])]] for u in q]);w=m.sum()/sv.sum();row+=['%.4f'%(100*sv.mean()),'%.4f'%(100*m.mean()),'%.3f'%w,'%.3f'%(((m-w*sv)**2).sum()**.5/sv.sum())]
                    row.append(len(q))
                rows.append(row)
    save('closed-column','boards,best_shown_from_percent,searched,places,closed,less_now,se,shows_it_percent,it_makes_percent,it_worth,se,shows_best_percent,best_makes_percent,best_worth,se,played_on',rows)
    # hopeless ones
    at=order((w['n'],w['rows']) for w in W);made=played('wild',len(at));rows=[]
    for k in(*KINDS,'all'):
        q=[w for w in W if k in(w['kind'],'all')];fl=np.array([w['flags'] for w in q]).reshape(-1,2);m=np.array([made[at[(w['n'],w['rows'])]] for w in q]);sv=np.array([w['shows'] for w in q]).reshape(-1,2);g=np.unique([w['game'] for w in q],return_inverse=True)[1] if q else np.zeros(0,int)
        for name,x in(('called likely',fl),('hopeless',fl&(m[:,None]<=sv/10)),('hopeless, shown at 2% or more',fl&(m[:,None]<=sv/10)&(sv>=.02))):e=x[:,1].astype(float)-x[:,0];rows.append([name,k,sum(v for a,v in wl.items() if k in(a,'all')),*x.sum(0),int(e.sum()),'%.1f'%(np.bincount(g,e)**2).sum()**.5])
    save('hopeless','what,boards,landings,now,searched,difference,se',rows)
    at=order((int(n[j]),T[j][3]) for o in only for i in o for j in(i,i+1));made=played('drops',len(at));rows=[];g=np.unique(hunt[1:],return_inverse=True)[1]
    for k,name in enumerate(('plain','changes sides')):
        w=kind[1:]==k;R0=[100*d[w,c].sum()/z[w,c].sum() for c in(0,1)];e=[(d[w,c]-z[w,c]*R0[c]/100)/z[w,c].sum()*100 for c in(0,1)];rows.append([name,z[w,0].sum(),*('%.4f'%q for q in(*R0,R0[1]-R0[0],(np.bincount(g[w],e[1]-e[0])**2).sum()**.5)),(d[w,0]&~d[w,1]).sum(),(d[w,1]&~d[w,0]).sum()])
    save('drops','hunts,moves,now_percent,searched_percent,difference,se,only_now,only_searched',rows);rows=[]
    for o,name in zip(only,('only now','only searched')):
        a,b=(np.array([made[at[(int(n[j]),T[j][3])]] for j in o+q]) for q in(0,1));s0=[p[o+q].mean(0)*100 for q in(0,1)];w=b.sum()/a.sum();rows.append([name,len(o),*('%.4f'%q for q in(100*a.mean(),100*b.mean(),w,((b-w*a)**2).sum()**.5/a.sum(),s0[0][0],s0[1][0],s0[1][0]/s0[0][0],s0[0][1],s0[1][1],s0[1][1]/s0[0][1]))])
    save('drops-played','dropped_for,moves,made_before_percent,made_after_percent,left,se,now_before,now_after,now_left,searched_before,searched_after,searched_left',rows)
