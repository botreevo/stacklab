"""Opinions that are wrong the way people are, as the second 32 units of a goals network.
  opinions.py fit KIND BOARDS OUT.npz    fits 32 units to a simple rule over the landings of the boards in BOARDS (dropplay's BOARDS=)
  opinions.py early MODEL OUT.npz        takes units 1 to 32 of MODEL instead, an early copy trained with only those
  opinions.py mix GOOD OPINION.npz OUTDIR L...   GOOD's units 1 to 32 plus L times the opinion
KIND: clear (fewest cells left, low), flat (even tops, low, no thought for holes), both"""
import sys,numpy as np
NET=[('kernel',(13,16)),('rows',(161,24)),('cols',(289,16)),('dense',(608,64)),('residual',(65,64)),('out',(65,)),('win',(65,)),('head',(65,10))]
def load(f):
    z=np.fromfile(f,'<f4');d={};i=0
    for n,s in NET:k=int(np.prod(s));d[n]=z[i:i+k].reshape(s).copy();i+=k
    assert i==len(z);return d
def save(d,f):np.concatenate([d[n].ravel() for n,_ in NET]).astype('<f4').tofile(f)
SH=['####|','##|##','#..|###','..#|###','.#.|###','##.|.##','.##|##.']
def shapes():
    out=[]
    for s in SH:
        a=np.array([[c=='#' for c in r] for r in s.split('|') if r]);seen=[]
        for k in range(4):
            b=np.rot90(a,k)
            if not any(b.shape==c.shape and (b==c).all() for c in seen):seen.append(b)
        out.append(seen)
    return out
def landings(b,shp): # straight drops
    top=np.where(b.any(0),b.argmax(0),20);res=[]
    for s in shp:
        h,w=s.shape;low=h-s[::-1].argmax(0) # cells below each column's top, down to its lowest
        for x in range(11-w):
            y=(top[x:x+w]-low).min()
            if y<0:continue
            n=b.copy();n[y:y+h,x:x+w]|=s;full=n.all(1)
            if full.any():n=np.vstack([np.zeros((full.sum(),10),bool),n[~full]])
            res.append(n)
    return res
def rule(kind,B):
    h=20-np.where(B.any(1),B.argmax(1),20);cells=B.sum((1,2));bump=np.abs(np.diff(h,axis=1)).sum(1)
    clear=-.5*cells-.5*h.max(1);flat=-1.*bump-.3*h.sum(1)
    return {'clear':clear,'flat':flat,'both':clear+flat}[kind].astype('f4')
def windows(B):
    n=len(B);p=np.ones((n,21,12),'f4');p[:,:20,1:11]=B;return np.stack([p[:,r:r+18,c:c+10] for r in range(4) for c in range(3)],-1)
def act(x):return np.where(x>0,x,.05*x)
def der(x):return np.where(x>0,1,.05).astype('f4')
def forward(P,B):
    X=windows(B);n=len(B);a=X.reshape(-1,12)@P['k']+P['kb'];A=act(a).reshape(n,18,10,8)
    r=A.reshape(n*18,80)@P['r']+P['rb'];c=A.transpose(0,2,1,3).reshape(n*10,144)@P['c']+P['cb']
    x=np.hstack([act(r).reshape(n,216),act(c).reshape(n,80)]);h=x@P['d']+P['db'];H=act(h);e=H@P['e']+P['eb'];S=H+act(e)
    return S@P['h']+P['hb'],(X,a,r,c,x,h,H,e,S)
def grads(P,g,t):
    X,a,r,c,x,h,H,e,S=t;n=len(g);G={'h':S.T@g,'hb':g.sum(keepdims=True)};s=np.outer(g,P['h']);de=s*der(e);G['e']=H.T@de;G['eb']=de.sum(0)
    dh=(s+de@P['e'].T)*der(h);G['d']=x.T@dh;G['db']=dh.sum(0);dx=dh@P['d'].T;dr=dx[:,:216].reshape(-1,12)*der(r);dc=dx[:,216:].reshape(-1,8)*der(c)
    A=act(a).reshape(n,18,10,8);G['r']=A.reshape(n*18,80).T@dr;G['rb']=dr.sum(0);G['c']=A.transpose(0,2,1,3).reshape(n*10,144).T@dc;G['cb']=dc.sum(0)
    dA=(dr@P['r'].T).reshape(n,18,10,8)+(dc@P['c'].T).reshape(n,10,18,8).transpose(0,2,1,3);da=dA.reshape(-1,8)*der(a);G['k']=X.reshape(-1,12).T@da;G['kb']=da.sum(0);return G
def fit(kind,boards,out):
    rng=np.random.default_rng(5);z=np.fromfile(boards,np.dtype([('rows','<u2',20),('x','V16')]));z=z[rng.permutation(len(z))[:9000]]
    sh=shapes();L=[];I=[]
    for i,q in enumerate(z['rows']):
        l=landings((q[:,None]>>np.arange(10)&1).astype(bool),sh[rng.integers(7)]);L+=l;I+=[i]*len(l)
    B=np.array(L);I=np.array(I);y=rule(kind,B);_,I=np.unique(I,return_inverse=True)
    spread=lambda v:v-(np.bincount(I,v)/np.bincount(I))[I]
    sd=spread(y).std();m=y.mean();y=(y-m)/sd;test=I>=I.max()*.9;tr=np.where(~test)[0];print(kind,len(B),'landings',flush=True)
    u=lambda n,*s:(np.sqrt(6/n)*(rng.random(s)-.5)).astype('f4');o=lambda n:np.zeros(n,'f4')
    P=dict(k=u(12,12,8),kb=o(8),r=u(80,80,12),rb=o(12),c=u(144,144,8),cb=o(8),d=u(296,296,32),db=o(32),e=u(32,32,32),eb=o(32),h=u(32,32),hb=o(1))
    M={k:0*v for k,v in P.items()};V={k:0*v for k,v in P.items()};T=5000
    for t in range(1,T+1):
        j=rng.choice(tr,200);v,c=forward(P,B[j]);G=grads(P,(np.clip(v-y[j],-3,3)/200).astype('f4'),c);lr=.003*(.02+.49*(1+np.cos(np.pi*t/T)))
        for k in P:M[k]=.9*M[k]+.1*G[k];V[k]=.99*V[k]+.01*G[k]**2;P[k]=P[k]-(lr*M[k]/(1-.9**t)/(np.sqrt(V[k]/(1-.99**t))+1e-8)).astype('f4')
    v=np.concatenate([forward(P,B[i:i+500])[0] for i in range(0,len(B),500)]);e=spread(v-y)[test];w=spread(y)[test];same=[y[I==i][v[I==i].argmax()]>=y[I==i].max()-1e-4 for i in np.unique(I[test])]
    print(kind,'explains %.3f of the differences between landings, picks a best landing on %.0f%% of new boards'%(1-e.var()/w.var(),100*np.mean(same)),flush=True)
    np.savez(out,**P)
def early(model,out):
    n=load(model);x=np.arange(592);on=np.where(x<432,x%24<12,(x-432)%16<8);i=np.arange(160)%16<8;j=np.arange(288)%16<8
    np.savez(out,k=n['kernel'][:12,:8],kb=n['kernel'][12,:8],r=n['rows'][:160][i][:,:12],rb=n['rows'][160,:12],c=n['cols'][:288][j][:,:8],cb=n['cols'][288,:8],d=n['dense'][:592][on][:,:32],clock=n['dense'][592:,:32],e=n['residual'][:32,:32],eb=n['residual'][64,:32],h=n['head'][:32],hb=n['head'][64])
def mix(good,op,out,ls):
    r=load(good);P=np.load(op);x=np.arange(592);on=np.where(x<432,x%24>=12,(x-432)%16>=8);i=np.arange(160)%16>=8;j=np.arange(288)%16>=8
    r['kernel'][:12,8:]=P['k'];r['kernel'][12,8:]=P['kb'];r['rows'][np.ix_(np.where(i)[0],range(12,24))]=P['r'];r['rows'][160,12:]=P['rb'];r['cols'][np.ix_(np.where(j)[0],range(8,16))]=P['c'];r['cols'][288,8:]=P['cb']
    r['dense'][np.ix_(np.where(on)[0],range(32,64))]=P['d']
    if 'clock' in P:r['dense'][592:,32:]=P['clock']
    else:r['dense'][607,32:]=P['db'] # the input that is always 1
    r['residual'][32:64,32:]=P['e'];r['residual'][64,32:]=P['eb'];bias=r['head'][64].copy()
    for l in ls:r['head'][32:64]=float(l)*(P['h'] if P['h'].ndim==2 else P['h'][:,None]);r['head'][64]=bias+float(l)*P['hb'];save(r,f'{out}/{l}.bin')
a=sys.argv
if a[1]=='fit':fit(*a[2:5])
elif a[1]=='early':early(*a[2:4])
else:mix(a[2],a[3],a[4],a[5:])
