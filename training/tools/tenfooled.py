"""Hopeless boards called likely and sudden drops, by what the app would show, for tools/tenfooled.sh's files. From training/.
  python3 tools/tenfooled.py list DIR WILD...       every landing any pass kept, once: DIR/union.{claims,boards} for `tenrival says`, and union.csv
  python3 tools/tenfooled.py flag DIR A.json B.json    those either pair shows at 1% or more and at ten times the judge or more: DIR/flagged.csv and DIR/boards.txt for src/tenspots.c
  python3 tools/tenfooled.py read DIR A.json B.json OUT.csv     ONLY=errors: the errors without who leads
hopeless: it makes a tenth of what's shown or less, the two players averaged, the luck of the pieces taken out. b_less_a and its error go by game. A drop: what's shown for the board after a move is under a fifth of what it was before, where that was 0.1% or more"""
import sys,os,csv,glob,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];U=O+'/union'
class A:pass
def shown(f,n,cur): # as the app: the claim from 21 to come on, the mean over the next piece's best from 20 down
    v=np.fromfile(f,'f4').reshape(-1,5).astype(float);assert len(v)==len(n);d=A();d.n,d.own,d.av,d.one=n,v[:,:2].max(1),v[:,4],np.zeros(len(n),bool);return R.show(d,cur)
if what=='list':
    L={}
    for f in sys.argv[3:]:
        k=os.path.basename(f).split('-')[2];N={}
        for l in open(f):
            r=l.strip().split(',')
            if r[0]=='looked':continue
            if r[0] not in N:n=np.fromfile(r[0]+'.claims','f4').reshape(-1,3)[:,0];N[r[0]]=np.cumsum(np.r_[0,np.diff(n)>=0])
            L[(r[0],int(r[1]),int(r[3]),r[9])]=(k,int(N[r[0]][int(r[1])]),int(r[2]),float(r[8]))
    K=sorted(L);rows=np.array([[int(k[3][3*i:3*i+3],16) for i in range(20)] for k in K],'<u2');rows.tofile(U+'.boards');np.array([[L[k][2],0,-1] for k in K],'<f4').tofile(U+'.claims')
    w=csv.writer(open(U+'.csv','w'),lineterminator='\n');w.writerow('kind,game,to_come,judge'.split(','));w.writerows([L[k][0],os.path.basename(k[0])+':'+str(L[k][1]),L[k][2],L[k][3]] for k in K);print(len(K),'landings')
if what=='flag':
    T=list(csv.DictReader(open(U+'.csv')));n=np.array([int(t['to_come']) for t in T]);j=np.array([float(t['judge']) for t in T]);p=np.stack([shown(U+'.'+s,n,R.read(f)) for s,f in zip('ab',sys.argv[3:5])],1);k=(p>=.01)&(p>=10*j[:,None]);b=np.fromfile(U+'.boards','u2').reshape(-1,20);at=np.flatnonzero(k.any(1))
    w=csv.writer(open(O+'/flagged.csv','w'),lineterminator='\n');w.writerow('kind,game,to_come,judge,a_shows,b_shows,a_flags,b_flags,rows'.split(','));w.writerows([T[i]['kind'],T[i]['game'],n[i],j[i],'%.5g'%p[i,0],'%.5g'%p[i,1],int(k[i,0]),int(k[i,1]),''.join('%03x'%r for r in b[i])] for i in at)
    open(O+'/boards.txt','w').write(''.join(' '.join(map(str,[n[i],*b[i]]))+'\n' for i in at));print(len(at),'landings to play on')
if what=='read':
    only=os.environ.get('ONLY');out=[];F=list(csv.DictReader(open(O+'/flagged.csv')));S=[]
    for x in 'EC':
        G=[(int(r['game'])//1000,1225*float(r['chance']),1225*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))];G=np.array(G);i=G[:,0].astype(int);assert len(np.unique(i))==len(F),(len(np.unique(i)),len(F));m=np.bincount(i);c,l=(np.bincount(i,G[:,q])/m for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append(c-(dc*dl).sum()/(dl**2).sum()*l)
    made=np.maximum(0,np.mean(S,0))/100;said=np.array([[float(r['a_shows']),float(r['b_shows'])] for r in F]);fl=np.array([[int(r['a_flags']),int(r['b_flags'])] for r in F])>0;bad=fl&(made[:,None]<=said/10);kind=np.array([r['kind'] for r in F]);game=np.unique([r['game'] for r in F],return_inverse=True)[1]
    looked={}
    for f in glob.glob(O+'/wild-a-*'):k=os.path.basename(f).split('-')[2];looked[k]=looked.get(k,0)+int(open(f).read().split(',')[-1])
    for k in[*sorted(looked),'all']:
        m=(kind==k)|(k=='all')
        for name,z in(('called likely',fl),('hopeless',bad)):
            d=np.bincount(game[m],z[m,1].astype(float)-z[m,0]);e=(d**2).sum()**.5;out.append([name,k,looked.get(k,sum(looked.values())),*([''] if only else [int(z[m,0].sum())]),*([''] if only else [int(z[m,1].sum())]),'' if only else int(d.sum()),'%.1f'%e])
    if not glob.glob(O+'/jumps-a-*'):C=J=[] # no hunts were asked for
    else:J=[np.array([[float(v) for v in l.split(',')] for f in sorted(glob.glob(f'{O}/jumps-{s}-*'),key=lambda f:int(f.split('-')[-1])) for l in open(f)]) for s in 'ab'];C=[R.read(f)[0] for f in sys.argv[3:5]]
    for k,name in enumerate(('plain','changes sides','careless')) if J else ():
        q=[]
        for c,j in zip(C,J):
            p=np.minimum(.999,R.X.says(np.stack([j[:,3],np.maximum(j[:,7],1e-12)],1),None,c)*(j[:,7]>0));z=(j[1:,0]==j[:-1,0])&(j[1:,2]==k)&(p[:-1]>1e-3);f=(p[1:]<.2*p[:-1])[z].astype(float);g=np.unique(j[:-1,0],return_inverse=True)[1][z];q.append((100*f.mean(),100*(np.bincount(g,f-f.mean())**2).sum()**.5/len(f),len(f)))
        out.append(['drops_percent',name,q[0][2],*(['',''] if only else ['%.4f'%q[0][0],'%.4f'%q[1][0]]),'' if only else '%.4f'%(q[1][0]-q[0][0]),'%.4f'%np.hypot(q[0][1],q[1][1])])
    f=open(sys.argv[5],'w');w=csv.writer(f,lineterminator='\n');w.writerow('what,where,looked_at,a,b,b_less_a,se'.split(','));w.writerows(out);f.close();print(open(sys.argv[5]).read())
