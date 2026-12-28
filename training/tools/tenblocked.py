"""Landings that close the last open outer column, for tools/tenblocked.sh: how often a pair shows one at 80% or more of its best, and what they make. From training/.
  python3 tools/tenblocked.py list DIR NAME=CURVES.json... EACH    the places, by what the app would show: DIR/places.csv; and EACH a pair and a kind (evenly by chance, one a game) with both landings to play on: DIR/{play.csv,boards.txt}
  python3 tools/tenblocked.py read DIR OUT.csv                     errors by game; worth: made, over what's shown, luck out, the players averaged"""
import sys,os,csv,glob,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];KINDS='strong','untidy','wrecked'
class A:pass
def shown(n,v,c):d=A();d.n=np.array(n);d.own=d.av=np.array(v,float);d.one=np.zeros(len(n),bool);assert (d.n>20).all();return R.show(d,c)
if what=='list':
    pairs=dict(x.split('=') for x in sys.argv[3:-1]);each=int(sys.argv[-1]);N={};Z=[];L=[];r=np.random.default_rng(20261228)
    for s,c in pairs.items():
        c=R.read(c);cur={}
        for f in sorted(glob.glob(f'{O}/{s}-*')):
            k=os.path.basename(f).split('-')[1];rows=[l.strip().split(',') for l in open(f)]
            for q in rows:
                if q[0]=='looked':L.append([s,k,int(q[1])])
            rows=[q for q in rows if q[0]!='looked']
            if not rows:continue
            n=[int(q[2]) for q in rows];b,t=shown(n,[q[4] for q in rows],c),shown(n,[q[5] for q in rows],c)
            for q,x,y in zip(rows,b,t):
                if x<.8*y:continue
                if q[0] not in N:m=np.fromfile(q[0]+'.claims','f4').reshape(-1,3)[:,0];N[q[0]]=np.cumsum(np.r_[0,np.diff(m)>=0])
                cur.setdefault(k,[]).append([s,k,os.path.basename(q[0])+':'+str(N[q[0]][int(q[1])]),q[1],q[2],q[3],'%.5g'%x,'%.5g'%y,q[6],q[7]])
        for k in cur:
            Z+=cur[k];g={}
            for i in r.permutation(len(cur[k])):g.setdefault(cur[k][i][2],cur[k][i])
            for z in list(g.values())[:each]:z.append('play')
    w=csv.writer(open(O+'/looked.csv','w'),lineterminator='\n');w.writerow(['pair','kind','places']);w.writerows(L)
    w=csv.writer(open(O+'/places.csv','w'),lineterminator='\n');w.writerow('pair,kind,game,board,to_come,piece,shows_it,shows_best,rows,rows_best,play'.split(','));w.writerows([z+['']*(11-len(z)) for z in Z])
    B={}
    for z in Z:
        if len(z)>10:
            for q in z[8:10]:B.setdefault((int(z[4]),q),len(B))
    open(O+'/boards.txt','w').write(''.join(' '.join(map(str,[n,*(int(q[3*i:3*i+3],16) for i in range(20))]))+'\n' for n,q in B));print(len(Z),'places,',len(B),'boards to play on')
if what=='read':
    Z=list(csv.DictReader(open(O+'/places.csv')));B={};S=[]
    for z in Z:
        if z['play']:
            for q in(z['rows'],z['rows_best']):B.setdefault((int(z['to_come']),q),len(B))
    for x in sorted({os.path.basename(f).split('-')[1] for f in glob.glob(O+'/play-*.csv')}):
        G=np.array([(int(r['game'])//1000,1225*float(r['chance']),1225*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);m=np.bincount(i);assert len(m)==len(B) and m.min()>0
        c,l=(np.bincount(i,G[:,q])/m for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append((c-(dc*dl).sum()/(dl**2).sum()*l)/100)
    made=np.mean(S,0);places={}
    for l in csv.DictReader(open(O+'/looked.csv')):k=l['pair'],l['kind'];places[k]=places.get(k,0)+int(l['places'])
    out=[]
    for s in dict.fromkeys(l[0] for l in places):
        for k in(*KINDS,'all'):
            z=[q for q in Z if q['pair']==s and k in(q['kind'],'all')];g=np.unique([q['game'] for q in z],return_inverse=True)[1] if z else np.zeros(0,int);n=sum(v for (a,b),v in places.items() if a==s and k in(b,'all'))
            if not n:continue
            row=[s,k,n,len(z),'%.3f'%(100*len(z)/n),'%.3f'%(100*(np.bincount(g)**2).sum()**.5/n) if z else 0]
            p=[q for q in z if q['play']]
            for a,b in(('shows_it','rows'),('shows_best','rows_best')):
                if not p:row+=['']*4;continue
                v=np.array([float(q[a]) for q in p]);m=np.array([made[B[int(q['to_come']),q[b]]] for q in p]);w=m.sum()/v.sum();row+=['%.5f'%v.mean(),'%.5f'%m.mean(),'%.3f'%w,'%.3f'%(((m-w*v)**2).sum()**.5/v.sum())]
            out.append(row)
    f=open(sys.argv[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('pair,kind,places,closed,closed_percent,se,shows_it,it_makes,it_worth,se,shows_best,best_makes,best_worth,se'.split(','));w.writerows(out);f.close();print(open(sys.argv[3]).read())
