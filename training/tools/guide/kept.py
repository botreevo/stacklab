"""Burn above four ready rows: python3 kept.py TAG make | test      make: takes the boards that can count out of ../tt/all.bin into TAG/all.bin (then the networks are asked)
Nothing covered, no trick on offer, a column at least 11 high, four or more rows ready. The smoothest burn that stays off column 9 and leaves four rows ready, over the smoothest clean wait, where waiting is at least 3 rougher."""
import sys
if sys.argv[2]=='make':
    from lib import *
    a=np.fromfile('tt/all.bin',A);b=F(a['rows']);k=(b.gaps==0)&(b.run>=4)&(b.top>=11);a=a[k];print(k.sum(),'of',len(k));np.savetxt(sys.argv[1]+'/count.txt',[k.sum(),len(k)],'%d')
    a=a[np.random.default_rng(3).permutation(len(a))[:7200]];a=a[:len(a)//24*24];a.tofile(sys.argv[1]+'/all.bin')
else:
    t=sys.argv[1];sys.argv=['x',t]
    from burn import *
    P=np.array(pick(np.where((b0.gaps==0)&~trick&(b0.run>=4)&(b0.top>=11))[0],burn&~up9&(f.run>=4),cleanwait,rough,3));w=beats(P);i,x,y=P.T;np.save(f'{t}/pairs-kept.npy',P)
    d=np.median(v[:,x]-v[:,y],0);print(len(P),'pairs on',n,'boards, by network',(100*w.mean(1)).round(1),f'all six {100*w.all(0).mean():.1f} five+ {100*(w.sum(0)>=5).mean():.1f} none {100*(~w).all(0).mean():.1f} worth {np.median(d):.2f} its pick is best of all {100*(best[:,i]==x).mean():.0f}, the other {100*(best[:,i]==y).mean():.0f}','HOLDS' if (w.mean(1)>=.75).all() and (w.sum(0)>=5).mean()>=.7 else 'FAILS')
