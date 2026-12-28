"""Which pair is right where one's shown chance collapses in careless play and the other's doesn't, for tools/tendrops.sh's files. From training/.
  python3 tools/tendrops.py list DIR                         every board of both pairs' careless hunts: DIR/moves.{claims,boards} for `tenrival says`, and moves.csv
  python3 tools/tendrops.py pick DIR A.json B.json C.json    drops by each pair on the same moves, and SAMPLE (400) at random of those that are one for A or B and not for both, and a quarter as many from each pair's hunts that are one for both: DIR/rates.csv, DIR/picked.csv, DIR/boards.txt (before, after, before, ...)
  python3 tools/tendrops.py read DIR OUT.csv
A drop is tools/tenfooled.py's: under a fifth of what was shown before the move, where that was 0.1% or more"""
import sys,os,csv,glob,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];U=O+'/moves'
if what=='list':
    L=[[s,*l.strip().split(',')] for s in 'ab' for f in sorted(glob.glob(f'{O}/jumps-{s}-*'),key=lambda f:int(f.split('-')[-1])) for l in open(f)]
    np.array([[int(l[-1][3*i:3*i+3],16) for i in range(20)] for l in L],'<u2').tofile(U+'.boards');np.array([[int(l[4]),0,-1] for l in L],'<f4').tofile(U+'.claims')
    w=csv.writer(open(U+'.csv','w'),lineterminator='\n');w.writerow('led,hunt,to_come'.split(','));w.writerows([l[0],l[1],l[4]] for l in L);print(len(L),'boards')
if what=='pick':
    T=list(csv.DictReader(open(U+'.csv')));n=np.array([float(t['to_come']) for t in T]);hunt=np.array([t['led']+t['hunt'] for t in T]);b=np.fromfile(U+'.boards','u2').reshape(-1,20);assert n.min()>=21
    def shown(s,f):v=np.fromfile(U+'.'+s,'f4').reshape(-1,5)[:,0].astype(float);return np.minimum(.999,R.X.says(np.stack([n,np.maximum(v,1e-12)],1),None,R.read(f)[0])*(v>0))
    p=np.stack([shown(s,f) for s,f in zip('abc',sys.argv[3:6])],1);z=hunt[1:]==hunt[:-1];q=z[:,None]&(p[:-1]>1e-3);d=q&(p[1:]<.2*p[:-1])
    g=np.unique(hunt[1:],return_inverse=True)[1];w=csv.writer(open(O+'/rates.csv','w'),lineterminator='\n');w.writerow('led,pair,moves,drops,percent,less_a,less_a_se,drops_a_only,drops_not_a,drops_both'.split(','))
    for l in 'ab':
        m=np.array([h[0]==l for h in hunt[1:]]);R0=100*d[m].sum(0)/q[m].sum(0);e=[(d[m,c]-q[m,c]*R0[c]/100)/q[m,c].sum()*100 for c in range(3)]
        for c in range(3):w.writerow([l,'abc'[c],q[m,c].sum(),d[m,c].sum(),'%.4f'%R0[c],'%.4f'%(R0[c]-R0[0]),'%.4f'%(np.bincount(g[m],e[c]-e[0])**2).sum()**.5,(d[m,0]&~d[m,c]).sum(),(d[m,c]&~d[m,0]).sum(),(d[m,0]&d[m,c]).sum()])
    rng=np.random.default_rng(1);take=lambda at,k:rng.choice(at,min(k,len(at)),False);led=np.array([h[0] for h in hunt[1:]]);k=int(os.environ.get('SAMPLE',400));both=d[:,0]&d[:,1]
    at=np.sort(np.concatenate([take(np.flatnonzero(d[:,0]!=d[:,1]),k),*(take(np.flatnonzero(both&(led==l)),k//4) for l in 'ab')]))
    w=csv.writer(open(O+'/picked.csv','w'),lineterminator='\n');w.writerow('hunt,to_come_after,drop_for,a_before,a_after,b_before,b_after,c_before,c_after,rows_before,rows_after'.split(','));hx=lambda r:''.join('%03x'%v for v in r)
    w.writerows([hunt[i],int(n[i+1]),'both' if both[i] else 'a' if d[i,0] else 'b',*('%.5g'%p[i+j,c] for c in range(3) for j in(0,1)),hx(b[i]),hx(b[i+1])] for i in at)
    open(O+'/boards.txt','w').write(''.join(' '.join(map(str,[int(n[j]),*b[j]]))+'\n' for i in at for j in(i,i+1)));print(len(at),'moves picked')
if what=='read':
    F=list(csv.DictReader(open(O+'/picked.csv')));S=[]
    for x in 'EC':
        G=np.array([(int(r['game'])//1000,100*12.25*float(r['chance']),100*12.25*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);assert len(np.unique(i))==2*len(F);m=np.bincount(i);c,l=(np.bincount(i,G[:,q])/m for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append(c-(dc*dl).sum()/(dl**2).sum()*l)
    made=np.mean(S,0).reshape(-1,2);V=np.stack([made]+[100*np.array([[float(r[s+'_before']),float(r[s+'_after'])] for r in F]) for s in 'abc']);who=np.array([r['drop_for'] for r in F]);led=np.array([r['hunt'][0] for r in F]);g=np.unique([r['hunt'] for r in F],return_inverse=True)[1];rng=np.random.default_rng(1);out=[]
    W=np.array([np.bincount(rng.integers(0,g.max()+1,g.max()+1),minlength=g.max()+1) for _ in range(4000)])[:,g].astype(float)
    for k in('a or b','a','b','both, led by a','both, led by b'):
        m=who==k if k in('a','b') else who!='both' if k=='a or b' else (who=='both')&(led==k[-1]);N=int(m.sum())
        if N<2:continue
        s=V[:,m].sum(1);t=np.einsum('rm,vmj->rvj',W[:,m],V[:,m]);far=lambda s:np.abs(np.log(s[...,1:,1]/s[...,1:,0])-np.log(np.maximum(s[...,:1,1],1e-6)/np.maximum(s[...,:1,0],1e-6)))
        e=np.nanstd(t/W[:,m].sum(1)[:,None,None],0)
        for v,name in enumerate(('made','a','b','c')):out.append([k,N,name,*('%.4f'%x for x in(s[v,0]/N,e[v,0],s[v,1]/N,e[v,1],100*s[v,1]/s[v,0],np.nanstd(100*t[:,v,1]/t[:,v,0]))),'' if not v else '%.3f'%far(s)[v-1]])
        z=far(t);out.append([k,N,'b further off than a','','','','','','','%.3f +- %.3f'%(far(s)[1]-far(s)[0],np.nanstd(z[:,1]-z[:,0]))])
    f=open(sys.argv[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('drop_for,moves,whose,before,before_se,after,after_se,left_percent,left_se,off_by_log'.split(','));w.writerows(out);f.close();print(open(sys.argv[3]).read())
