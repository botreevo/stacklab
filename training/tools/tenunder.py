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
