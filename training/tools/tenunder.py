"""Does the mended pair underrate a kind of good board? For tools/tenunder.sh's files (PLAN.md). From training/.
  python3 tools/tenunder.py boards DIR            the hunts' boards for `tenearly ahead`
  python3 tools/tenunder.py pick DIR              where the two disagree most: picked.json, .txt, .claims, .boards
  python3 tools/tenunder.py read DIR OUT          OUT/*.csv
Shown at once: each pair's claim x 12.25 by its own curve. Searched: 21 to 85 to come by app-luck/ten-early's curve, 9 to 20 as the app does now (mended); the old pair only from 9 to 20. Errors by hunt"""
import sys,os,csv,glob,json,numpy as np
sys.path[:0]=['tools','app'];os.environ['RENET']='1'
import tenrefit as R
what,O=sys.argv[1:3];SOURCES='even','old','mended';SPANS=(9,20),(21,85);TOP,PLAIN,LEAST=100,150,.005
J=lambda f,k:np.array(json.load(open(f))[k],float).ravel()
OLD,MENDED,EARLY='app-luck/ten-deep90/curves.json','app-luck/ten-mended/curves.json','app-luck/ten-early/curves.json'
def sh(n,x,c):n,x=np.asarray(n,float),np.asarray(x,float);return np.minimum(.999,R.X.says(np.stack([n,np.maximum(x,1e-12)],1),None,c)*(x>0))
def held(f):return np.fromfile(f+'.claims','f4').reshape(-1,3),np.fromfile(f+'.boards','u2').reshape(-1,20)
def look(rows,n): # what kind of board: the well on the right
    b=((rows[:,None]>>np.arange(9,-1,-1))&1).astype(int);top=np.where(b.any(0),20-b.argmax(0),0);full=b.sum()
    if top[0]<top[9]:b=b[:,::-1];top=top[::-1]
    holes=int(top.sum()-full);t=top[:9];return dict(tricks=10-(full+4*n)//40,height=int(t.max()),rough=int(np.abs(np.diff(t)).sum()),covered=holes,empty_edge=int(top[9]==0),low_side=int(t.max()-min(t[0],t[8])),wells=int(sum(max(0,min(t[i-1] if i else 20,t[i+1] if i<8 else 20)-t[i]-1) for i in range(9))))
if what=='boards':
    for f in sorted(glob.glob(O+'/hunts/*.deals7')):
        d=np.fromfile(f,'i4').reshape(-1,10);b=np.fromfile(f[:-7]+'.boards','u2').reshape(-1,20);k=(d[:,1]>=9)&(d[:,1]<=85);d,b=d[k],b[k]
        g=f[:-7].replace('/hunts/','/hunts/b-');np.stack([d[:,1],d[:,0],0*d[:,0]],1).astype('f4').tofile(g+'.claims');b.tofile(g+'.boards')
if what=='pick':
    r=np.random.default_rng(20261229);a,m=J(OLD,'far'),J(MENDED,'far');out=[]
    for s in SOURCES:
        n,g,u,v,B=([] for _ in range(5))
        for f in sorted(glob.glob(f'{O}/hunts/b-{s}_*.claims')):
            c,b=held(f[:-7]);x,y=(np.fromfile(f[:-7]+'.'+p,'f4').reshape(-1,4) for p in('old','mended'));assert len(x)==len(y)==len(c)
            n.append(c[:,0]);g.append(c[:,1]);u.append(x[:,2]);v.append(y[:,2]);B.append(b)
        n,g,u,v,B=(np.concatenate(q) for q in(n,g,u,v,B));u,v=sh(n,u,a),sh(n,v,m);ratio=np.log(np.maximum(u,1e-6)/np.maximum(v,1e-6))
        for lo,hi in SPANS:
            k=(n>=lo)&(n<=hi)&(np.maximum(u,v)>=LEAST);print(s,lo,hi,int(k.sum()),'boards; the pairs apart by',np.round(np.exp(np.quantile(np.abs(ratio[k]),(.5,.9,.99,.999))),2))
            for way,score in(('old higher',ratio),('mended higher',-ratio),('plain',r.random(len(n)))):
                i=np.flatnonzero(k);i=i[np.argsort(-score[i],kind='stable')];_,first=np.unique(g[i],return_index=True);i=i[np.sort(first)][:PLAIN if way=='plain' else TOP] # one a hunt, the furthest apart
                for j in i:out.append(dict(source=s,way=way,span=f'{lo} to {hi}',hunt=int(g[j]),left=int(n[j]),old=float(u[j]),mended=float(v[j]),rows=B[j].tolist()))
                print('  ',way,len(i),'times apart, least and most',np.round(np.exp(np.abs(ratio[i])).min(),2),np.round(np.exp(np.abs(ratio[i])).max(),2))
    json.dump(out,open(O+'/picked.json','w'));open(O+'/picked.txt','w').write(''.join(' '.join(map(str,[p['left'],*p['rows']]))+'\n' for p in out))
    np.array([[p['left'],p['hunt'],0] for p in out],'f4').tofile(O+'/picked.claims');np.array([p['rows'] for p in out],'u2').tofile(O+'/picked.boards');print(len(out),'boards')
if what=='read':
    out=sys.argv[3];os.makedirs(out,exist_ok=True);P=json.load(open(O+'/picked.json'));n=np.array([p['left'] for p in P]);col=lambda k:np.array([p[k] for p in P])
    S,W,G,H=col('source'),col('way'),col('span'),col('hunt');hunt=np.unique([f'{s}{h}' for s,h in zip(S,H)],return_inverse=True)[1];near=n<=20
    x,y=(np.fromfile(O+'/picked.'+p,'f4').reshape(-1,4) for p in('old','mended'));assert (x[:,1]==n).all() and (y[:,1]==n).all()
    a,m=col('old'),col('mended');assert np.allclose(sh(n,x[:,2],J(OLD,'far')),a,rtol=1e-3) and np.allclose(sh(n,y[:,2],J(MENDED,'far')),m,rtol=1e-3)
    ms=np.where(near,sh(n,y[:,3],J(MENDED,'near')),sh(n,y[:,3],J(EARLY,'early')));os_=np.where(near,sh(n,x[:,3],J(OLD,'near')),np.nan)
    D=np.array([(int(r['game'])//1000,12.25*float(r['chance']),12.25*float(r['luck']),float(r['seconds'])) for f in glob.glob(O+'/play/*.csv') for r in csv.DictReader(open(f))]);i=D[:,0].astype(int);k=np.bincount(i,minlength=len(P));assert k.min()>0 and len(k)==len(P);print(len(D),'games,',k.min(),'to',k.max(),'a board,',round(D[:,3].sum()/3600,2),'core-hours')
    c,l=(np.bincount(i,D[:,q])/k for q in(1,2));dc,dl=D[:,1]-c[i],D[:,2]-l[i];made=c-(dc*dl).sum()/(dl**2).sum()*l
    def save(name,head,rows):f=open(f'{out}/{name}.csv','w');w=csv.writer(f,lineterminator='\n');w.writerow(head.split(','));w.writerows(rows);f.close();print('\n'+name);print(open(f'{out}/{name}.csv').read())
    f3=lambda v:['%.3f'%q for q in v]
    def row(k):
        o=[int(k.sum()),*('%.3f'%(100*v[k].mean()) for v in(made,a,m,ms))]
        for v in(a,m,ms):o+=f3(R.off(v[k],made[k],hunt[k]))
        return o
    head='boards,made_percent,old_percent,mended_percent,mended_searched_percent,made_over_old,se,made_over_mended,se,made_over_mended_searched,se'
    far=W!='plain';rows=[]
    for s in('all',*SOURCES):
        for g in('all','9 to 20','21 to 85'):
            for w in('old higher','mended higher','plain'):rows.append([s,g,w,*row((W==w)&((S==s)|(s=='all'))&((G==g)|(g=='all')))])
    save('made','hunts,to_come,boards_where,'+head,rows)
    rows=[]
    for s in('all',*SOURCES):
        for g in('all','9 to 20','21 to 85'):
            for name,q in(('far apart',far),('plain',~far)):
                k=q&((S==s)|(s=='all'))&((G==g)|(g=='all'));rows.append([s,g,name,int(k.sum()),*f3((*R.score(m[k],a[k],made[k],np.unique(hunt[k],return_inverse=True)[1]),*R.score(ms[k],m[k],made[k],np.unique(hunt[k],return_inverse=True)[1]),*R.score(ms[k],a[k],made[k],np.unique(hunt[k],return_inverse=True)[1]))),int((np.abs(np.log(np.maximum(made[k],1e-5)/m[k]))<np.abs(np.log(np.maximum(made[k],1e-5)/a[k]))).sum())])
    save('nearer','hunts,to_come,boards_where,boards,mended_truer_than_old,se,mended_searched_truer_than_mended,se,mended_searched_truer_than_old,se,boards_where_mended_is_nearer',rows)
    # a kind of board
    F=[look(np.array(p['rows']),p['left']) for p in P];rows=[];best=None;even=H%2==0
    for name in F[0]:
        v=np.array([f[name] for f in F]);cut=np.median(v[far])
        for side,q in((f'over {cut:g}',v>cut),(f'{cut:g} or less',v<=cut)):
            k=q&far&(W=='old higher');z=[]
            for half in(even,~even):
                r,e=R.off(m[k&half],made[k&half],hunt[k&half]) if (k&half).sum()>20 else (np.nan,np.nan);z+=[int((k&half).sum()),'%.3f'%r,'%.3f'%e]
            t=(float(z[1])-1)/float(z[2]) if z[1]!='nan' else -9;rows.append([name,side,*z]);
            if t>(best[0] if best else -9):best=(t,name,side,z[3:])
    save('kinds','what,split,boards_even_hunts,made_over_mended,se,boards_odd_hunts,made_over_mended,se',rows);print('clearest in even hunts',best)
    w=csv.writer(open(out+'/boards.csv','w'),lineterminator='\n');w.writerow('hunts,boards_where,hunt,to_come,rows,old_percent,mended_percent,mended_searched_percent,made_percent'.split(','));w.writerows([S[j],W[j],H[j],n[j],''.join('%03x'%r for r in P[j]['rows']),*('%.4f'%(100*v[j]) for v in(a,m,ms,made))] for j in range(len(P)))
