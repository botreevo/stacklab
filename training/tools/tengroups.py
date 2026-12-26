import csv,sys,numpy as np
"""How often setting Y changes setting X, and what the changes are worth, by pieces to come: python3 tools/tengroups.py FOLDER X Y   from `tentime scores` (all0-3.csv) and `tentime judge` (judged0-3.csv)."""
K=sys.argv[1];X,Y=sys.argv[2:4];A=[];J={}
for i in range(4):
    r=list(csv.DictReader(open(f'{K}/all{i}.csv')));A+=r
    for x in csv.DictReader(open(f'{K}/judged{i}.csv')):J[x['board']]=x
D=[]
for a in A:
    j=J.get(a['board']);rel=0
    if j:
        t=max(float(v) for k,v in j.items() if k!='board')
        if t<=0:continue
        rel=(float(j[Y])-float(j[X]))/t
    c=float(a['count']);D.append((int(a['left']),c,rel,a[X]!=a[Y],float(a[X+'_ms']),float(a[Y+'_ms']),c/float(a['chance'])))
D=np.array(D);L,c,g,ch,mx,my,w=D.T
print('left boards  %of stake  changed%(by stake)  gain%/game  se   ms',X,Y,' share of extra time')
T=(w*(my-mx)).sum()
for lo,hi in [(11,15),(16,20),(21,25),(26,35),(36,50),(51,70),(71,85),(86,100),(11,100)]:
    m=(L>=lo)&(L<=hi);G=89*100*(c*g)[m].sum()/c.sum();se=89*100*np.sqrt(((c*g)[m]**2).sum())/c.sum()
    print(f'{lo:3d}-{hi:3d} {m.sum():6d} {100*c[m].sum()/c.sum():6.1f} {100*(c*ch)[m].sum()/c[m].sum():6.2f} {G:7.2f} {se:.2f}  {(w*mx)[m].sum()/w[m].sum():6.2f} {(w*my)[m].sum()/w[m].sum():6.2f} {100*(w*(my-mx))[m].sum()/T:6.1f}')
