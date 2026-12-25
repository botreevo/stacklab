"""Which network's favourite landing keeps more of the chance? python3 tools/tenrank.py POSITIONS.csv.gz RANKS WORK OUT.csv     POSITIONS: results/tens/loss/positions.csv.gz, judged by src/tenloss.c. RANKS: src/tenrank.c's files, RANKS/2-FROM-FILE.csv and 3-, for the old and the new network.
Judges as in tools/tenloss.py: S 48 playouts of 12 pieces, ending in the old network's values; F 16 played down to 10 to come. In % of the chance now, weighted by chance; errors by file."""
import csv,gzip,os,sys
import numpy as np
src,ranks,work,out=sys.argv[1:5];os.makedirs(work+'/p',exist_ok=True)
R={(v,a,i):{int(x[0]):x for x in csv.reader(open(f'{ranks}/{v}-{a}-{i}.csv'))} for v in(2,3) for a in(76,51,31,16,12) for i in range(50)};rows={};Q=[]
for l in gzip.open(src,'rt'): # which file a position is from: the one that has it
    x=l.rstrip('\n').split(',')
    if not x[0].isdigit():continue
    a,n=int(x[0]),int(x[2]);fit=[i for i in range(50) if n in R[2,a,i] and R[2,a,i][n][1:4]==[x[3],x[5],x[7]]];assert fit,x[:8];Q.append((a,fit,x[1:]))
for q,(a,fit,x) in enumerate(Q): # an empty board can be in several: then the file its neighbours in the list are from, as they're listed file by file
    if len(fit)>1:near=[Q[r][1][0] for r in(q-1,q+1) if 0<=r<len(Q) and Q[r][0]==a and len(Q[r][1])==1];fit=[i for i in fit if i in near];assert len(fit)==1,(x[:8],fit,near)
    rows.setdefault((a,fit[0]),[]).append(x)
print(len(rows),'files,',sum(map(len,rows.values())),'positions, each found again')
for (a,i),L in rows.items():open(f'{work}/p/{a}-{i}.csv','w').write(''.join(','.join(x)+'\n' for x in L)+f'all,{len(L)}\n')
code=open(os.path.dirname(os.path.abspath(__file__))+'/tenloss.py').read();code=code[:code.index('rel=')];code=code.replace("p=dict(file=i,","p=dict(id=int(x[1]),file=i,");sys.argv=['tenloss.py',work+'/p'];exec(code)
o=open(out,'w');o.write('ranked_by,pieces,positions,other_favourite_percent,of_those_judged_percent,short_judge_gain_percent,se,full_judge_gain_percent,se,new_better_short_percent_of_judged\n')
for how,col in(('own word',0),('average one ahead',1)):
    tot=[]
    for a in(76,51,31,16,12,0):
        S=[(b,p) for b in P if a in(0,b) for p in P[b]];n=diff=ok=wins=0;N=np.zeros((50,3));wd=wj=0
        for b,p in S:
            q=[np.array(R[v,b,p['file']][p['id']][4:],float).reshape(-1,2) for v in(2,3)];w=p['v']/p['take'];n+=1;N[p['file'],0]+=w;f=[int(np.argmax(z[:,col])) for z in q]
            if f[0]==f[1]:continue
            diff+=1;wd+=w
            if p['k']<2:continue
            order=np.argsort(-q[0][:,0],kind='stable');at=[int(np.flatnonzero(order==j)[0]) for j in f];r=list(p['rank'])
            if at[0] not in r or at[1] not in r:continue
            ok+=1;wj+=w;s,t=(p[k].mean(1)[r.index(at[1])]-p[k].mean(1)[r.index(at[0])] for k in 'SF');u=p['s']/p['take'];N[p['file'],1]+=u*s;N[p['file'],2]+=u*t;wins+=s>0
        rng=np.random.default_rng(1);B=N[rng.integers(0,50,(2000,50))].sum(1);g=100*N[:,1:].sum(0)/N[:,0].sum();se=(100*B[:,1:]/B[:,:1]).std(0)
        r=[how,A[a][0] if a else 'all',n,'%.1f'%(100*wd/N[:,0].sum()),'%.1f'%(100*wj/max(wd,1e-9)),'%.3f'%g[0],'%.3f'%se[0],'%.3f'%g[1],'%.3f'%se[1],'%.0f'%(100*wins/max(ok,1))];print(*r);o.write(','.join(map(str,r))+'\n')
