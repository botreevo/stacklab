"""Who wins the app's matches, from src/luckmatch.c's games: python3 tools/luckmatch.py PIECES FAIR.bin NAME=FILE.bin...   FAIR.bin: level 0 on the same deals
A lead of 2 tricks by the forecast held for 10 s wins. Each player places a piece every 3 s, the second half a turn behind. Undecided after PIECES: whoever's ahead (counted in `open`). Each game meets the 8 fair ones next to it on their deals: its own (the same draws), and 7 others as a check that sharing draws doesn't change much"""
import sys,numpy as np
N=int(sys.argv[1])
def load(f):
    a=np.fromfile(f,'<f4')
    a=a.reshape(-1,2+2*N);return a[:,0],a[:,1:N+2],a[:,N+2:]
def won(a,b,lead=2,hold=10):
    # times 1.5 s apart: a places at 3, 6, .. s and b 1.5 s later; whoever goes first turns about with the game
    n=len(a);w=np.zeros(n);long=np.full(n,3.*N)
    for i in range(n):
        x,y=(a[i],b[i]);first=i%2
        p=np.repeat(x,2)[1:] if first else np.repeat(x,2)[:-1];q=np.repeat(y,2)[:-1] if first else np.repeat(y,2)[1:]
        d=np.round(p-q,1);s=(d>=lead-1e-6).astype(int)-(d<=-lead+1e-6);k=0;who=0
        for t in range(len(s)):
            if s[t]==who and who:
                k+=1
                if k*1.5>=hold:w[i]=who;long[i]=t*1.5;break
            else:who=s[t];k=0
        if not w[i]:w[i]=.5*np.sign(d[-1])
    return w,long
def share(name,E,dealt,spent): # a name ends in its level: the push spent over the first 100 pieces, as a share of the level's, and the games that were ever over their budget
    c=(.0425*float(re.search(r'-?\d+$',name)[0]))**2;return '%.3f'%(E[:,:100].sum()/dealt[:,:100].sum()/c)**.5,'%.3f'%((spent>c*(1+np.arange(N))*(1+1e-5)).any(1).mean())
_,fair,_=load(sys.argv[2]);print('rule,matches_won,se,open,seconds,push,push_max_over_budget,score_at_20,score_at_60,score_at_150,topped,share_of_push_first_100,ever_over')
import re
for q in sys.argv[3:]:
    name,f=q.split('=');n,s,e=load(f);m=min(len(s),len(fair));w,l=won(s[:m],fair[:m]);v=(np.sign(w)+1)/2
    dealt=np.arange(N)[None]<n[:,None];E=np.where(dealt,e,0);spent=np.cumsum(E,1);g=s-s[:,:1]
    print(name,'%.3f'%v.mean(),'%.3f'%(v.std()/m**.5),'%.3f'%(abs(w)<1).mean(),'%.0f'%l.mean(),'%.4f'%(E.sum()/dealt.sum())**.5,'%.3f'%np.max(spent[:,59]/60)**.5,*('%.3f'%(s[:m,k]-fair[:m,k]).mean() for k in (20,60,150)),'%.3f'%(n<N).mean(),*share(name,E,dealt,spent),sep=',')
