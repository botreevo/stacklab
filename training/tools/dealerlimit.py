"""The trained dealer held within K deals' worth of the level's push, against the approved design (PLAN.md, "Can the single network share its push fairly?"): python3 tools/dealerlimit.py OUT.csv PLAYER:DEALER=FOLDER...
Folders by tools/pushluck.sh with FEELS=1 DUMPS=1, files K<level>_<first>, the same hunts in each; for each player the approved design comes first and the others are compared with it.
held_back_share: of all push, how much goes in deals where one piece held back is over 80% of it. last_ten_share: in the ten deals with 13 to 4 pieces to come. lost_share: in deals where the best chance of a ten is under 1 in 10,000."""
import csv,sys,glob,re
import numpy as np
T=np.dtype([('g','i4'),('h','i4'),('k','i4'),('p','f4',7)]);rng=np.random.default_rng(2);out=[];first={}
for arg in sys.argv[2:]:
    (who,rule),D=(lambda a:(a[0].split(':'),a[1]))(arg.split('='))
    for L in sorted({float(re.search(r'/K(-?[\d.]+)_',f)[1]) for f in glob.glob(D+'/K*_*.csv')}):
        F=sorted(glob.glob(f'{D}/K{L:g}_*.csv'));a=np.vstack([np.loadtxt(f,delimiter=',',ndmin=2) for f in F]);S=.0425*abs(L);V=first.setdefault((who,L),a);assert (V[:,0]==a[:,0]).all()
        x=a[:,4]+a[:,11];d=a[:,3]+a[:,10];l=a[:,5]+a[:,13];t=100*a[:,12];n=len(a);u=np.sqrt(x/d)/S;s=np.sort(x)[::-1];i=rng.integers(0,n,(1000,n));dt=t-100*V[:,12];dl=l-V[:,5]-V[:,13]
        p,q,h=[],[],[]
        for f in F:
            A=np.fromfile(f[:-3]+'feel',T);B=np.fromfile(f[:-3]+'deals7',T);B=B[B['k']>=0];assert len(A)==len(B) and (A['k']==B['k']).all();p.append(A['p']);q.append(B['p'].max(1));h.append(B['h'])
        p=np.log(np.maximum(np.concatenate(p).astype(float),1e-30));q=np.concatenate(q);h=np.concatenate(h);y=p-p.mean(1,keepdims=True);z=(y*y).sum(1);b=y[np.arange(len(y)),np.abs(y).argmax(1)];share=lambda m:f'{z[m].sum()/z.sum():.3f}'
        out.append(dict(player=who,dealer=rule,level=f'{L:g}',hunts=n,push_of_level=f'{np.sqrt(x.sum()/d.sum())/S:.3f}',**{f'own_push_{k}':f'{v:.2f}' for k,v in zip(('5th','median','95th'),np.percentile(u,[5,50,95]))},top_tenth_share=f'{s[:n//10].sum()/s.sum():.3f}',one_in_median=f'{np.exp(np.median(l)):.4g}',one_in_median_se=f'{np.exp(np.median(l[i],1)).std():.2g}',one_in_95th=f'{np.exp(np.percentile(l,95)):.4g}',one_in_95th_se=f'{np.exp(np.percentile(l[i],95,1)).std():.2g}',mean_ln=f'{l.mean():.3f}',mean_ln_less_approved=f'{dl.mean():.3f}',mean_ln_less_se=f'{dl.std()/n**.5:.3f}',tens_percent=f'{t.mean():.2f}',tens_less_approved=f'{dt.mean():.2f}',tens_less_se=f'{dt.std()/n**.5:.2f}',deals_mean=f'{d.mean():.1f}',held_back_share=share((b*b>.8*z)&(b<0)),last_ten_share=share(h<=13),lost_share=share(q<1e-4)))
w=csv.DictWriter(open(sys.argv[1],'w'),out[0],lineterminator='\n');w.writeheader();w.writerows(out)
