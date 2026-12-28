"""How true a pair's shown chance is on boards with holes, for tools/tenholes.sh's files. From training/.
  python3 tools/tenholes.py pick DIR CARELESS CURVES.json      the boards to play on, DIR/boards.txt and picked.csv: first holes in careless hunts, and landings that make a hole beside the best that doesn't
  python3 tools/tenholes.py games DIR CURVES.json OUT.csv      shown against made in the games DIR has links to
  python3 tools/tenholes.py read DIR OUT.csv                   the boards played on
Chances in %. With 8 or fewer to come there is nothing shown by the networks, and the tenth column is how many boards ended in a ten or a chance of one. ratio: made over shown, and its error by game."""
import sys,os,csv,glob,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];NAMES=['no hole','could open','provably lost','not settled','no ten by its cells'];BANDS=((61,100),(41,60),(21,40),(12,20),(9,11))
hx=lambda r:''.join('%03x'%v for v in r)
if what=='pick':
    rng=np.random.default_rng(1);cur=R.read(sys.argv[4]);U=sys.argv[3]+'/moves';T=list(csv.DictReader(open(U+'.csv')));L=[]
    H=np.fromfile(O+'/hunts.holes','u1').reshape(-1,4);b=np.fromfile(U+'.boards','u2').reshape(-1,20);v=np.fromfile(U+'.a','f4').reshape(-1,5)[:,0].astype(float);n=np.array([float(t['to_come']) for t in T]);p=np.minimum(.999,R.X.says(np.stack([n,np.maximum(v,1e-12)],1),None,cur[0])*(v>0))
    first={}
    for i,t in enumerate(T):
        if t['led']=='a' and H[i,0] and t['hunt'] not in first:first[t['hunt']]=i
    at=np.array(sorted(first.values()));print(len(at),'careless hunts meet a hole');at=np.sort(rng.choice(at,min(300,len(at)),False))
    for i in at:L.append(['careless','first hole',int(n[i]),NAMES[H[i,3]],'%.5g'%p[i],hx(b[i])])
    look={}
    for k in('strong','untidy','wrecked'):
        J=[];looked=0
        for f in sorted(glob.glob(f'{O}/made-{k}-*')):
            pre=None
            for l in open(f):
                r=l.strip().split(',')
                if r[0]=='looked':looked+=int(r[1]);continue
                if pre is None:c=np.fromfile(r[0]+'.claims','f4').reshape(-1,3)[:,0];game=np.cumsum(np.r_[0,np.diff(c)>=0]);pre=r[0]
                J.append((f,game[int(r[1])],r))
        other=[j for j in J if float(j[2][7])>0];one={}
        for q in rng.permutation(len(other)):one.setdefault(other[q][:2],other[q][2])
        g=list(one.values())[:100];print(k,'looked at',looked,'best landing makes a hole',len(J),'and there is one that does not',len(other),'played on',len(g))
        for r in g:
            m=int(r[2]);c=np.array([float(r[6]),float(r[7])]);s=np.minimum(.999,R.X.says(np.stack([[m,m],c],1).astype(float),None,cur[m<=20]))
            for j,(t,h) in enumerate((('makes a hole',r[8]),('does not',r[9]))):L.append([k,t,m,'','%.5g'%s[j],h])
    w=csv.writer(open(O+'/picked.csv','w'),lineterminator='\n');w.writerow('kind,what,to_come,verdict,shown,rows'.split(','));w.writerows(L);open(O+'/boards.txt','w').write(''.join(' '.join(map(str,[l[2],*(int(l[5][3*i:3*i+3],16) for i in range(20))]))+'\n' for l in L));print(len(L),'boards')
if what=='games':
    cur=R.read(sys.argv[3]);s=__import__('json').load(open(sys.argv[3]+'.slope'));out=[]
    for k in('strong','untidy','lucky','wrecked'):
        pre=f'{O}/{k}-';d=R.D(pre);V=[]
        for f in sorted(glob.glob(pre+'*.pair')):c=np.fromfile(f[:-5]+'.claims','f4').reshape(-1,3);V.append(np.fromfile(f[:-5]+'.holes','u1').reshape(-1,4)[c[:,0]>=9])
        V=np.concatenate(V);assert len(V)==len(d.n);p=R.show(d,cur);y=d.less(s);v=V[:,3];start=np.r_[True,d.g[1:]!=d.g[:-1]]
        sets=[('no hole',v==0),('any hole',v>0),('could open',v==1),('provably lost',v==2),('not settled',v==3),('no ten by its cells',v==4),('any hole, first board of the game',(v>0)&start),('1 hole',(v>0)&(V[:,0]==1)),('2 or 3 holes',(v>0)&(V[:,0]>1)&(V[:,0]<4)),('4 holes or more',(v>0)&(V[:,0]>3))]
        for name,m in sets:
            for lo,hi in((9,100),*BANDS):
                z=m&(d.n>=lo)&(d.n<=hi);N=int(z.sum())
                if not N:continue
                r=R.off(p[z],y[z],d.g[z]) if p[z].sum()>0 else(np.nan,np.nan);out.append([k,name,f'{lo}-{hi}',N,len(np.unique(d.g[z])),'%.4f'%(100*p[z].mean()),'%.4f'%(100*y[z].mean()),'%.3f'%r[0],'%.3f'%r[1],*(int((p[z]>=t).sum()) for t in(.001,.01,.05))])
        c,m,v=(np.concatenate([np.fromfile(f[:-5]+e,q).reshape(-1,z) for f in sorted(glob.glob(pre+'*.pair'))]) for e,q,z in(('.claims','f4',3),('.more','f4',2),('.holes','u1',4)))
        g=np.cumsum(np.r_[0,np.diff(c[:,0])>=0]);z0=c[:,0]<=8 # counted exactly there, so only what was made
        for name,q in(('no hole',v[:,3]==0),('any hole',v[:,3]>0),('could open',v[:,3]==1),('provably lost',v[:,3]==2)):
            z=q&z0
            if z.any():y8=1225*c[z,2].astype(float);out.append([k,name,'1-8',int(z.sum()),len(np.unique(g[z])),'','%.4f'%y8.mean(),'','',int((y8>0).sum()),'',''])
    f=open(sys.argv[4],'w');w=csv.writer(f,lineterminator='\n');w.writerow('kind,boards,to_come,number,games,shown,made,ratio,ratio_se,shown_0.1_or_more,shown_1_or_more,shown_5_or_more'.split(','));w.writerows(out);f.close()
if what=='read':
    F=list(csv.DictReader(open(O+'/picked.csv')));M=[];Q=[];out=[]
    for x in 'EC':
        G=np.array([(int(r['game'])//1000,1225*float(r['chance']),1225*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);m=np.bincount(i);assert len(m)==len(F) and m.min()>0;c,l=(np.bincount(i,G[:,q])/m for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];b=(dc*dl).sum()/(dl**2).sum();M.append(c-b*l);Q.append(np.bincount(i,(dc-b*dl)**2)/m/(m-1))
    made=np.mean(M,0);se=np.sqrt(np.sum(Q,0))/2;said=100*np.array([float(r['shown']) for r in F]);what_=np.array([r['what'] for r in F]);kind=np.array([r['kind'] for r in F]);ver=np.array([r['verdict'] for r in F]);err=lambda x:x.std(ddof=1)/len(x)**.5
    def row(name,k,m):
        r=made[m].sum()/said[m].sum();out.append([name,k,int(m.sum()),'%.4f'%said[m].mean(),'%.4f'%made[m].mean(),'%.3f'%r,'%.3f'%(((made[m]-r*said[m])**2).sum()**.5/said[m].sum())])
    c=what_=='first hole'
    for v in('any',*NAMES[1:]):
        if (c&((ver==v)|(v=='any'))).any():row('first hole in a careless hunt',v,c&((ver==v)|(v=='any')))
    a=np.flatnonzero(what_=='makes a hole')
    for k in('all','strong','untidy','wrecked'):
        z=a[(kind[a]==k)|(k=='all')];w=np.zeros(len(F),bool);w[z]=1;row('best landing, which makes a hole',k,w);w[:]=0;w[z+1]=1;row('best that does not',k,w);d=made[z+1]-made[z];e=np.hypot(se[z],se[z+1]);clear=lambda s:int(((s*d>2*e)&(np.where(s>0,made[z+1]>1.25*made[z],made[z]>1.25*made[z+1]))).sum())
        out.append(['the hole is worth less by',k,len(z),'','%.4f'%d.mean(),'%.4f'%err(d),'clearly worse %d, clearly better %d'%(clear(1),clear(-1))])
    f=open(sys.argv[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('what,where,places,shown,made,ratio_or_se,ratio_se'.split(','));w.writerows(out);f.close();print(open(sys.argv[3]).read())
