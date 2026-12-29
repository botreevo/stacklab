"""The endless game's luck table in matches and co-op, against its marks (PLAN.md): python3 tools/luckshared.py DIR OUT    DIR/m from src/luckmatch.c, DIR/c from src/luckcoop.c. OUT-matches.csv and OUT-coop.csv, and the marks to the screen
Matches: a player at a level against the same kind at level 0 on the same draws, as tools/luckmatch.py. Co-op: pieces, a game that ends early counting as 400"""
import sys,glob,os,csv
import numpy as np
sys.argv,ask=[sys.argv[0],'150',os.devnull],sys.argv[1:]
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'luckmatch.py')).read();exec(src[:src.index('def share')]) # load, won
D,out=ask;L=[-20,-10,-5,-2,-1,1,2,5,10,20];N=150;rows={}
def games(p,r,l):
    f=[f'{D}/m/{p}-{r}-{l}.{q}' for q in range(4)]
    if not all(map(os.path.exists,f)):return None
    x=[load(g) for g in f];return [np.concatenate(v) for v in zip(*x)]
w=csv.writer(open(out+'-matches.csv','w'),lineterminator='\n');w.writerow('player,rule,level,games,won,se,open,seconds,score_after_60_over_fair,topped,push_share_first_100,push_share_all,ever_over'.split(','))
W={};P={}
for p in('app','slips','loose','deep'):
    fair=games(p,'fair',0)
    for r in('purse','today','same'):
        for l in L:
            g=games(p,r,l)
            if g is None:continue
            n,s,e=g;v,t=won(s,fair[1]);v=(np.sign(v)*1.+1)/2;dealt=np.arange(N)[None]<n[:,None];e=np.where(dealt,e,0).astype(float);c=(.0425*l)**2;sh=(e[:,:100].sum()/dealt[:,:100].sum()/c)**.5
            over=(np.cumsum(e,1)>c*(1+np.arange(N))*(1+3e-6)).any(1).mean();W[p,r,l]=v;P[p,r,l]=sh
            w.writerow([p,r,l,len(v),'%.4f'%v.mean(),'%.4f'%(v.std()/len(v)**.5),'%.3f'%((s*0).sum() if 0 else (np.abs(won(s,fair[1])[0])<1).mean()),'%.0f'%t.mean(),'%.3f'%(s[:,60]-fair[1][:,60]).mean(),'%.3f'%(n<N).mean(),'%.4f'%sh,'%.4f'%(e.sum()/dealt.sum()/c)**.5,'%.3f'%over])
            if r=='purse':assert over==0,(p,l)
w=csv.writer(open(out+'-coop.csv','w'),lineterminator='\n');w.writerow('player,goal,rule,level_a,level_b,games,reached,pieces_when_reached,pieces_early_ends_as_400,se,push_share_a,push_share_b,most_over_budget'.split(','))
C={};Q={}
for f in sorted(glob.glob(D+'/c/*.csv')):
    import re;p,g,r,a,b=re.match(r'(\w+)-(\d+)-(\w+?)-(-?\d+)-(-?\d+)\.csv',os.path.basename(f)).groups();x=np.loadtxt(f,delimiter=',');v=np.where(x[:,2]==1,x[:,1],400.);C[p,g,r,int(a),int(b)]=v;q=[]
    for k,l in((0,int(a)),(1,int(b))):q.append((x[:,5+4*k].sum()/x[:,4+4*k].sum())**.5/.0425/abs(l) if l else None)
    Q[p,g,r,int(a),int(b)]=q;over=max([x[:,7+4*k].max() for k,l in((0,int(a)),(1,int(b))) if l] or [0]);w.writerow([p,g,r,a,b,len(x),'%.4f'%x[:,2].mean(),'%.2f'%x[x[:,2]==1,1].mean() if x[:,2].any() else '','%.2f'%v.mean(),'%.2f'%(v.std()/len(v)**.5),*['' if z is None else '%.4f'%z for z in q],'%.2g'%over])
    if r=='purse':assert over<1e-9,f
print('1. no seat over budget: holds')
gap=lambda a,b:((a-b).mean(),(a-b).std()/len(a)**.5)
def side(name,get):
    for up in(1,-1):
        d=[gap(*get(l)) for l in L if l*up>0];print(f"3. {name} {'above' if up>0 else 'below'} 0: the table better by",', '.join('%.3f±%.3f'%(m*up,s) for m,s in d),'| mean %.3f'%(np.mean([m for m,_ in d])*up),'| holds' if np.mean([m for m,_ in d])*up>=0 and all(m*up>-2*s for m,s in d) else '| MISSED')
side('matches won',lambda l:(W['app','purse',l],W['app','same',l]))
for g in('3','10'):side(f'pieces to {g}',lambda l:(-C['app',g,'purse',l,l],-C['app',g,'same',l,l]))
bad=[]
for p in('app','slips','loose','deep'):
    l=[l for l in L if(p,'purse',l) in W];bad+=[('match',p,a,b,gap(W[p,'purse',b],W[p,'purse',a])) for a,b in zip(l,l[1:]) if gap(W[p,'purse',b],W[p,'purse',a])[0]<-2*gap(W[p,'purse',b],W[p,'purse',a])[1]]
for p in('app','slips','loose','wide'):
    for g in('3','10'):bad+=[('co-op',p,g,a,b) for a,b in zip(L,L[1:]) if (lambda m,s:m>2*s)(*gap(C[p,g,'purse',b,b],C[p,g,'purse',a,a]))]
print('4. more luck never does worse:',bad or 'holds')
low=[('match',p,l,round(P[p,'purse',l],3)) for p in('app','slips','loose','deep') for l in L if l>0 and(p,'purse',l) in P and P[p,'purse',l]<.85]
low+=[('co-op',p,g,l,[round(z,3) for z in Q[p,g,'purse',l,l]]) for p in('app','slips','loose','wide') for g,m in(('3',.8),('10',.85)) for l in L if l>0 and min(Q[p,g,'purse',l,l])<m]
print('5. push spent above 0:',low or 'holds')
for g in('3','10'):
    for l in(5,-5):
        for r in('purse','today'):print('6.',r,'to',g,'at',l,'beside 0: %.3f %.3f, beside the same: %.3f %.3f, beside the other sign: %.3f'%(Q['app',g,r,l,0][0],Q['app',g,r,0,l][1],*Q['app',g,r,l,l],Q['app',g,r,5,-5][0 if l>0 else 1]))
