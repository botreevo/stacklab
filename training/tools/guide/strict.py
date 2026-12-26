"""The same pairs without boards where the piece could make a trick, and only where one of the two landings is some network's pick"""
from rules import *
trick=np.bincount(idx,ln==4,n)>0
print(tag)
for r,(P,w) in out.items():
    i,x,y=P.T;t=~trick[i];px=(best[:,i]==x);py=(best[:,i]==y)
    def s(m,l):print(f'  {l:44s} {m.sum():5d} {100*m.sum()/n:4.1f}% of boards. by network',np.round(100*w[:,m].mean(1),1),f'all six {100*w[:,m].all(0).mean():.1f}',f'five+ {100*(w[:,m].sum(0)>=5).mean():.1f}',f'none {100*(~w[:,m]).all(0).mean():.1f}')
    print(r);s(np.ones(len(P),bool),'all');s(t,'no trick on offer');s(t&(px|py).any(0),'and one of the two is some network\'s pick')
    m=t&(px|py).any(0);print('     picks: rule\'s',np.round(100*px[:,m].mean(1)),' other',np.round(100*py[:,m].mean(1)),' median worth',np.round(np.median(np.median(v[:,x]-v[:,y],0)[m]),2),' rule\'s picked by 5+ of all pairs without a trick',round(100*(px[:,t].sum(0)>=5).mean()),' other by 5+',round(100*(py[:,t].sum(0)>=5).mean()))
    if r=='no deep slot':
        q=f.h[x,8]>b0.h[i,8];s(t&~q,'off column 9, no trick on offer');s(t&q,'on column 9, no trick on offer');s(t&q&(px|py).any(0),'on column 9, and a pick')
