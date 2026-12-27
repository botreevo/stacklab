import sys;sys.argv=['x','check']
src=open(__import__('os').path.dirname(__import__('os').path.abspath(__file__))+'/read.py').read().split('# --- 1a')[0];exec(src)
q=load(B+'ownmatch.csv');idx=np.load(B+'ownmatch.idx.npy');v=val[idx];e=expect(q['to_come'].astype(int),q['claim']);g=game[idx]
def r(s,name):
    a=v[s]-e[s];u,k=np.unique(g[s],return_inverse=True);t=np.bincount(k,a);print('%-40s %6d boards %5d games made %.3g ours %.3g ratio %.3f +- %.3f'%(name,s.sum(),len(u),v[s].mean(),e[s].mean(),v[s].sum()/e[s].sum(),np.sqrt((t**2).sum())/e[s].sum()))
sl,ov=q['slab']>0,q['overhang']>0
r(sl,'ready over a hollow');r(q['slab']>=4,'  4 or more cells');r(ov,'overhang');r(ov&~sl,'overhang only');r(~sl&~ov,'neither')
for a,b in((12,21),(21,41)):r(sl&(q['to_come']>=a)&(q['to_come']<b),'ready over a hollow %d-%d'%(a,b-1))
z=n==10;print('ours at 10: mean made %.3g mean claim %.3g median claim %.3g share claim>1e-6 %.2f'%(val[z].mean(),c[z,1].mean(),np.median(c[z,1]),(c[z,1]>1e-6).mean()))
p=load(B+'pool3000.csv');k=p['exact']>=0
for nm,s in(('slab',p['slab']>0),('not',p['slab']==0)):print(nm,(k&s).sum(),'exact mean %.3g median %.3g claim mean %.3g'%(p['exact'][k&s].mean(),np.median(p['exact'][k&s]),p['claim'][k&s].mean()), 'claimed under 1e-6: %.3f'%(p['claim'][k&s]<=1e-6).mean())
o=load(B+'own10.csv');k=o['exact']>=0;s=k&(o['claim']>1e-6);print('ours counted, live',s.sum(),o['exact'][s].mean(),o['claim'][s].mean());print('ours slab at 10',(o['slab']>0).sum())
o=load(B+'ownnext.csv');bd=o['board'].astype(int);h=o['slab']>0;print('own boards with a landing making it %.2f%%, median ratio %.3f, share as good as the best .5+: %.3f%%; it is the best on %.3f%%'%(len(np.unique(bd[h]))/400,np.median(o['ratio'][h]),len(np.unique(bd[h&(o['ratio']>.5)]))/400,len(np.unique(bd[h&(o['ratio']>=1)]))/400))
tot=0;m=np.zeros(40000);np.maximum.at(m,bd[h],(o['best']*np.maximum(o['ratio'][h].max()*0,0)).max() if 0 else (o['best']*np.maximum(0,2*o['ratio']-1))[h]);live=((n>=11)&(c[:,1]>0)).sum()/40000.;print('if every such landing were worth twice its claim: %.2f%% of the tens'%(100*2*m.mean()*live/tens))
for nm in('0','.5','1'):
    x=load(B+'grown%s.csv'%nm);print(nm,'claims over 1e-6: %.3f, slab %.3f, overhang %.3f'%((x['claim']>1e-6).mean(),(x['slab']>0).mean(),(x['overhang']>0).mean()))
bestk=np.zeros(40000,bool);bestk[bd[h&(o['ratio']>=1)]]=True;print('boards that could make it but whose best does not: %.3f%%'%(100*(np.isin(np.arange(40000),bd[h])&~bestk).mean()))
for fac in(1.25,2,4,10):
    m=np.zeros(40000);y=h&~bestk[bd];np.maximum.at(m,bd[y],(o['best']*np.maximum(0,fac*o['ratio']-1))[y]);print('worth %g times: %.3f%% of the tens'%(fac,100*2*m.mean()*live/tens))
y=h&~bestk[bd];mx=np.zeros(40000);np.maximum.at(mx,bd[y],o['ratio'][y]);mx=mx[mx>0];print(len(mx),'middle best ratio',np.median(mx),'90%',np.quantile(mx,.9))
