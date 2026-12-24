"""Reads src/aheadcheck.c's boards and games: python3 tools/aheadcheck.py DIR OUTDIR. The tests are in PLAN.md, "A forecaster for the app that never goes below zero"."""
import numpy as np,sys,csv,glob
D,O=sys.argv[1:3];T=np.dtype([('rows','<u2',20),('zen','<f4'),('nes','<f4'),('came','<f4'),('start','<u4'),('kind','u1'),('step','u1'),('height','u1'),('out','u1')])
curve=lambda x:500*(x/1000+np.sqrt((x/1000)**2+.01))
def save(n,R):
    with open(f'{O}/{n}.csv','w',newline='') as f:w=csv.DictWriter(f,R[0].keys(),lineterminator='\n');w.writeheader();w.writerows(R)
    for r in R:print(*(f'{k} {v}' for k,v in r.items()),sep=' | ')
    print()
b=np.concatenate([np.fromfile(f,T) for f in sorted(glob.glob(D+'/b*.bin'))]);b=b[np.any(b['rows'],1)]
F={'zen38':b['zen'].astype(float),'zen38 curve':curve(b['zen'].astype(float)),'nes-value':b['nes'].astype(float),'nes-value curve':curve(b['nes'].astype(float))};y=b['came'].astype(float)
_,g=np.unique(b['start'],return_inverse=True)
def err(x,s): # standard error of a mean over boards of the same start
    n=np.bincount(g[s],minlength=g.max()+1);t=np.bincount(g[s],x-x.mean(),minlength=g.max()+1);return np.sqrt((t**2).sum())/n.sum()
kinds=['own games','2-30% slips','sloppier, stack 10+','junk'];R=[]
G=[(f'{k}, {w}',(b['kind']==i)&((b['height']<13)==(w=='under 13'))) for i,k in enumerate(kinds) for w in('under 13','13 and up')]
G+=[(f'height {h}',b['height']==h) for h in range(1,16)]+[(f'height {h}, no junk',(b['height']==h)&(b['kind']<3)) for h in range(10,16)]+[(f'height {h}, junk',(b['height']==h)&(b['kind']==3)) for h in range(10,16)]+[('tests own and slips under 13',(b['kind']<2)&(b['height']<13)),('all',b['height']>0)]
for n,s in G:
    if s.sum()<20:continue
    r=dict(boards=n,count=int(s.sum()),topped_out=f"{100*b['out'][s].mean():.0f}%",came=f'{y[s].mean():.0f}',came_error=f'{err(y[s],s):.0f}')
    for k,v in F.items():r[k+' mean']=f'{v[s].mean():.0f}'
    base=(F['zen38'][s]-y[s])**2
    for k,v in F.items():
        e=(v[s]-y[s])**2;r[k+' typical miss']=f'{e.mean()**.5:.0f}'
    d=(F['nes-value curve'][s]-y[s])**2-base;r['curve less zen38, squared, in errors']=f'{d.mean()/err(d,s):.1f}';r['zen38 below 0 %']=f'{100*(F["zen38"][s]<0).mean():.1f}';r['nes-value below 0 %']=f'{100*(F["nes-value"][s]<0).mean():.1f}';r['zen38 least']=f'{F["zen38"][s].min():.0f}';r['nes-value least']=f'{F["nes-value"][s].min():.0f}';r['curve least']=f'{F["nes-value curve"][s].min():.3f}';R.append(r)
save('boards',R)
E0={'zen38':6314.03,'zen38 curve':curve(6314.03),'nes-value':7740.22,'nes-value curve':curve(7740.22)};R=[];Q=[]
for p in('nes-0','dist5-0','dist5-0.05','dist5-0.1'):
    z=[np.fromfile(f,'<i4').reshape(-1,400,4) for f in sorted(glob.glob(f'{D}/g-{p}-*.bin'))]
    if not z:continue
    a=np.concatenate(z).astype(float);live=a[...,3]>=0;S={}
    for k in F:
        v=a[...,1 if 'zen' in k else 2];v=curve(v) if 'curve' in k else v;S[k]=np.where(live,a[...,0]+v-E0[k],a[...,0]-E0[k])
    n=len(a)//2*2;A,B=slice(0,n,2),slice(1,n,2);end=a[A,399,0]-a[B,399,0];ok=end!=0;t=np.arange(24,300,25)
    right={k:np.where(ok[:,None],((s[A][:,t]>s[B][:,t])==(end>0)[:,None])*1.+0,np.nan) for k,s in S.items()};z0=np.nanmean(right['zen38'],1)
    if not ok.any():continue
    r=dict(player=p,pairs=int(ok.sum()),out_by_400=f'{100*(~live[:,399]).mean():.1f}%')
    for k,q in right.items():r[k+' right %']=f'{100*np.nanmean(q):.2f}'
    for k in list(F)[1:]:
        d=np.nanmean(right[k],1)-z0;d=d[~np.isnan(d)];r[k+' less zen38']=f'{100*d.mean():.2f} ± {100*d.std()/len(d)**.5:.2f}'
    R.append(r);i=np.where(~live[:,399])[0];m=np.argmin(live[i],1);keep=m>0;i,m=i[keep],m[keep];q=dict(player=p,top_outs=len(i))
    for k,s in S.items():
        j=s[i,m]-s[i,m-1];v5=s[i,np.maximum(m-6,0)];q[k+' rises by over 200 %']=f'{100*(j>200).mean():.1f}';q[k+' mean change']=f'{j.mean():.0f}';q[k+' most']=f'{j.max():.0f}'
    Q.append(q)
save('races',R);save('topouts',Q)
