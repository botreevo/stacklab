"""Is what a pair shows true on landings drawn at random? No unrelated network has a part in the choice. PLAN.md, "Mending the app's pair with played-out lessons". From training/.
  python3 tools/tenpairdraw.py draw DIR EACH OLD.json NEW.json KIND...     DIR/KIND.asks by `DRAW=1 tenpairasks`, DIR/KIND.old and .new by `tenrival says`: EACH landings for each kind, pair and band of what that pair shows, 0.1 to 1% and 1% or more: DIR/drawn.csv and DIR/boards.txt for src/tenspots.c
  python3 tools/tenpairdraw.py read DIR OUT.csv     by DIR/play-{E,C}-*.csv, src/tentime.c's games. Each draw is of one pair's band and both pairs are held to what was made. made/shown, its error by board; hopeless: made a tenth of what's shown or less"""
import sys,os,csv,glob,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
D=np.dtype([('g','i4'),('n','i2'),('k','i1'),('c','i1'),('rows','u2',20),('pair','f4'),('a','f4'),('b','f4'),('o','f4')]);what,O=sys.argv[1:3]
class A:pass
def shown(f,n,c):v=np.fromfile(f,'f4').reshape(-1,5).astype(float);d=A();d.n,d.own,d.av,d.one=n,v[:,:2].max(1),v[:,4],np.zeros(len(n),bool);return R.show(d,c)
if what=='draw':
    each=int(sys.argv[3]);cur=[R.read(f) for f in sys.argv[4:6]];r=np.random.default_rng(20261229);T=[]
    for k in sys.argv[6:]:
        q=np.fromfile(f'{O}/{k}.asks',D);p=np.stack([shown(f'{O}/{k}.{s}',q['n'].astype(float),c) for s,c in zip(('old','new'),cur)],1)
        for s in(0,1):
            for b,(lo,hi) in enumerate(((.001,.01),(.01,9))):
                at=np.flatnonzero((p[:,s]>=lo)&(p[:,s]<hi)&(q['n']>=9));at=r.permutation(at)[:each]
                T+=[[k,'old new'.split()[s],b,q['n'][i],'%.5g'%p[i,0],'%.5g'%p[i,1],''.join('%03x'%v for v in q['rows'][i])] for i in at]
    w=csv.writer(open(O+'/drawn.csv','w'),lineterminator='\n');w.writerow('kind,drawn_by,band,to_come,old_shows,new_shows,rows'.split(','));w.writerows(T)
    open(O+'/boards.txt','w').write(''.join(' '.join(map(str,[t[3],*(int(t[6][3*i:3*i+3],16) for i in range(20))]))+'\n' for t in T));print(len(T),'landings')
else:
    T=list(csv.DictReader(open(O+'/drawn.csv')));S=[]
    for x in 'EC':
        G=np.array([(int(r['game'])//1000,12.25*float(r['chance']),12.25*float(r['luck'])) for f in glob.glob(f'{O}/play-{x}-*.csv') for r in csv.DictReader(open(f))]);i=G[:,0].astype(int);m=np.bincount(i);assert len(m)==len(T);c,l=(np.bincount(i,G[:,q])/m for q in(1,2));dc,dl=G[:,1]-c[i],G[:,2]-l[i];S.append(c-(dc*dl).sum()/(dl**2).sum()*l)
    made=np.mean(S,0);old,new=(np.array([float(t[k]) for t in T]) for k in('old_shows','new_shows'));out=[]
    for by in('old','new','both'):
        for b in '01':
            for k in(*dict.fromkeys(t['kind'] for t in T),'all'):
                z=np.array([(t['drawn_by']==by or by=='both') and t['band']==b and k in(t['kind'],'all') for t in T]);row=[by,'0.1 to 1%' if b=='0' else '1% or more',k,z.sum(),'%.4f'%(100*made[z].mean())]
                for p in(old,new):a=p[z];y=made[z];w=y.sum()/a.sum();row+=['%.4f'%(100*a.mean()),'%.3f'%w,'%.3f'%(((y-w*a)**2).sum()**.5/a.sum()),int((y<=a/10).sum())]
                e=(np.abs(np.log(np.maximum(new[z],1e-5)/np.maximum(made[z],1e-5)))-np.abs(np.log(np.maximum(old[z],1e-5)/np.maximum(made[z],1e-5))));row+=['%.4f'%e.mean(),'%.4f'%(e.std()/len(e)**.5)];out.append(row)
    f=open(sys.argv[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('drawn_by,shown_there,boards,landings,made_percent,old_shows_percent,made_over_old,se,old_hopeless,new_shows_percent,made_over_new,se,new_hopeless,new_further_off_in_the_log,se'.split(','));w.writerows(out);f.close();print(open(sys.argv[3]).read())
