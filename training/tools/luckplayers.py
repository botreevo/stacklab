"""Reads tools/luckplayers.sh.   python3 tools/luckplayers.py DIR OUT.csv
Push is the root of the mean square of x a deal, against the level's .0425 x level. push: over the deals dealt, all hunts together. budget: what hunts used of their 98 deals' worth, in %, the average hunt, and the most any used; over: hunts past it by more than a hundredth of a percent, as the sums are kept to six decimals. 'whole' columns: only hunts that reach the end, all 98 deals. Errors by hunt."""
import sys,csv,numpy as np
D,out=sys.argv[1:3];rows=[]
for l in(1,2,5,10,20):
    for rule in('solver','approved'):
        for p in('strongest','slips','loose'):
            a=np.loadtxt(f'{D}/{rule}-{p}-{l}.csv',delimiter=',');x=a[:,4]+a[:,11];d=a[:,3]+a[:,10];s=(.0425*l)**2;u=100*x/(98*s);e=d==98;t=100*a[:,12]
            def push(m):
                r=x[m].sum()/d[m].sum();return 100*(r/s)**.5,100*((x[m]-r*d[m])**2).sum()**.5/d[m].sum()/2/(r*s)**.5
            se=lambda v:v.std()/max(1,len(v))**.5;full=(push(e)+(u[e].mean(),)) if e.sum()>19 else (np.nan,)*3
            rows.append([l,rule,p,len(a),'%.1f'%d.mean()]+['%.1f'%v for v in push(d>0)]+['%.1f'%u.mean(),'%.1f'%se(u),'%.3f'%u.max(),(u>100.01).sum(),e.sum()]+['%.1f'%v for v in full]+['%.2f'%t.mean(),'%.2f'%se(t)])
h='level,rule,player,hunts,deals,push_percent,se,budget_percent,se,most_any_used_percent,over,reach_end,whole_push_percent,se,whole_budget_percent,tens_percent,se'.split(',')
csv.writer(open(out,'w'),lineterminator='\n').writerows([h]+rows);print(*h);[print(*r) for r in rows]
