"""Reads tools/tenopens.sh.   python3 tools/tenopens.py DIR OUT.csv NEW,NEW..     each player's mean chance on each set of boards, in %, and the NEWs' average against `today`'s on the same boards and pieces, all with errors by board, by pieces to come.
share: a set's mean as a part of what `today` makes of good-held, the good boards before they were spoiled, one piece earlier, piece by piece to come.   GOOD=name for another set than good-held; JOIN=name,.. reads the sets that start so as one"""
import sys,glob,os,csv,numpy as np
D,out,new=sys.argv[1:4];new=new.split(',');R={}
for f in glob.glob(D+'/*.csv'):s,n=os.path.basename(f)[:-4].rsplit('-',1);R.setdefault(s,{})[n]=np.loadtxt(f,delimiter=',',skiprows=1)
good=os.environ.get('GOOD','good-held')
for j in filter(None,os.environ.get('JOIN','').split(',')): # sets whose names start alike, read as one
    P=sorted(s for s in R if s.startswith(j));R[j]={n:np.concatenate([R[s][n] for s in P]) for n in R[P[0]]}
e=lambda v:v.std()/max(1,len(v))**.5
G=R.get(good,{}).get('today');rows=[]
for s,X in sorted(R.items()):
    if any(n not in X for n in new) or(s!=good and'today' not in X):print(s,'has no',[n for n in new+['today'] if n not in X]);continue
    k=X[new[0]][:,:2]
    for x in X.values():assert (x[:,:2]==k).all()
    n=k[:,1];C={a:100*x[:,2] for a,x in X.items()};C['new']=sum(C[a] for a in new)/len(new)
    for name,lo,hi in(('all',0,99),('10 to 13',10,13),('14 to 20',14,20),('21 to 40',21,40),('41 to 60',41,60),('61 to 91',61,91)):
        m=(n>=lo)&(n<=hi)
        if m.sum()<50:continue
        ref=np.nan
        if G is not None and s!=good: # the good boards with one more to come, near that number, weighed as this set is
            u,w=np.unique(n[m],return_counts=True);v=[100*G[abs(G[:,1]-j-1)<=2,2].mean() if (abs(G[:,1]-j-1)<=2).any() else np.nan for j in u];ref=(w*np.array(v)).sum()/w.sum()
        for a in sorted(C):
            d=(C[a]-C['today'])[m] if 'today' in C else np.zeros(m.sum());rows.append([s,name,m.sum(),a,'%.5f'%C[a][m].mean(),'%.5f'%e(C[a][m]),'%.5f'%d.mean(),'%.5f'%e(d),'%.2f'%(d.mean()/e(d) if d.any() else 0),'%.4f'%(100*C[a][m].mean()/ref),(C[a][m]>0).sum()])
h='boards_from,pieces_to_come,boards,player,chance_percent,se,more_than_today,se,in_errors,share_of_unspoiled_percent,boards_with_any'.split(',');csv.writer(open(out,'w'),lineterminator='\n').writerows([h]+rows);print(*h);[print(*r) for r in rows]
