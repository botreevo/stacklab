"""Which taught pair comes nearest the playouts on the lessons' kept-out boards? PLAN.md, "Mending the app's pair with played-out lessons". From training/.
  python3 tools/tenpairpick.py boards OUT LESSON...              the LESSONs' .asks as one OUT.claims and OUT.boards, for `tenrival says A B 4 OUT OUT.NAME`
  python3 tools/tenpairpick.py read OUT RESULT.csv LESSON... -- NAME...     errors by game file's group. The first NAME is what the others are held to
Each pair's claims are brought to the playouts' level first, by pieces to come, apart for short and whole plays, as in fitted/tenpairfit.c. rivals and closing: the mean square of a landing's gap to its group's mean, claimed less made, in shares of the group's mean, the playouts' noise taken out by their halves.
doubted: the same for a board by itself. overrated: claimed over made, all together"""
import sys,csv,numpy as np
D=np.dtype([('g','i4'),('n','i2'),('k','i1'),('c','i1'),('rows','u2',20),('pair','f4'),('a','f4'),('b','f4'),('o','f4')])
what,out=sys.argv[1:3]
if what=='boards':
    q=np.concatenate([np.fromfile(f+'.asks',D) for f in sys.argv[3:]]);q['rows'].tofile(out+'.boards');np.stack([q['n'].astype('<f4'),q['pair']/12.25,0*q['pair']],1).astype('<f4').tofile(out+'.claims');print(len(q));sys.exit()
i=sys.argv.index('--');L,N=sys.argv[4:i],sys.argv[i+1:];Q=[np.fromfile(f+'.asks',D) for f in L];off=0;G=[]
for q in Q:G.append(q['g']+off);off+=q['g'].max()+1
q=np.concatenate(Q);g=np.unique(np.concatenate(G),return_inverse=True)[1];P=[np.concatenate([np.fromfile(f'{f}.{m}','<f4').reshape(-1,2) for f in L]) for m in 'EC'];many=np.bincount(g);band=np.minimum(11,q['n']//9)+12*(q['k']>0);honest=(q['k']<2)&(q['c']==0)
V={x:np.fromfile(f'{out}.{x}','<f4').reshape(-1,5)[:,0].astype(float) for x in N};S0=(np.bincount(g,V[N[0]])/many)[g]
half=np.zeros((len(q),2));ref=V[N[0]]
for p in P:
    ok=honest&(abs(p).max(1)<.5);r=np.bincount(band[ok],ref[ok],24)/np.maximum(1e-9,np.bincount(band[ok],p[ok].mean(1),24));half+=p*r[band][:,None]/2
wild=np.bincount(g,(q['k']==0)&(abs(half).max(1)>4*S0))>0;ok=~wild[g]&(S0>0);t=half.mean(1);noise=(half[:,0]-half[:,1])/2;rows=[]
def terms(v,k):
    r=np.bincount(band[honest],ref[honest],24)/np.maximum(1e-9,np.bincount(band[honest],v[honest],24));d=(v*r[band]-t)/S0;e=noise/S0
    if k<2:d=d-(np.bincount(g,d)/many)[g];e=e-(np.bincount(g,e)/many)[g]
    z=ok&(q['k']==k);return np.bincount(g[z],(d**2-e**2)[z],len(many))[np.unique(g[z])],z,v*r[band]
for k,name in enumerate(('rivals','closing','doubted')):
    first=None
    for x in N:
        s,z,c=terms(V[x],k);first=s if first is None else first;d=s-first;w=z&((q['c']==1)|(k==2));rows.append([name,x,len(s),'%.5f'%s.mean(),'%.5f'%(s.std()/len(s)**.5),'%.5f'%d.mean(),'%.5f'%(d.std()/len(d)**.5),'%.2f'%(c[w].sum()/t[w].sum()) if k and w.any() else ''])
f=open(sys.argv[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('boards,pair,groups,squared_error,se,less_the_first,se,overrated'.split(','));w.writerows(rows);f.close();print(open(sys.argv[3]).read())
