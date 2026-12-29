"""Reads src/luckcoop.c's games: python3 tools/luckcoop.py DIR > table   files PLAYER-GOAL-RULE-A-B.csv. Push as a share of the level's, as a root; over: games in which a seat was ever over its budget"""
import csv,glob,re,sys,os
import numpy as np
rows=[]
for f in glob.glob(sys.argv[1]+'/*.csv'):
    n,g,r,a,b=re.match(r'(\w+)-(\d+)-(\w+?)-(-?\d+)-(-?\d+)\.csv',os.path.basename(f)).groups();rows.append((['app','slips','loose','wide'].index(n),int(g),r!='today',int(a),int(b),n,r,f))
print('player,goal,rule,level_a,level_b,games,reached,reached_se,pieces_when_reached,pieces_se,share_a,share_b,ever_over')
for _,g,_,a,b,n,r,f in sorted(rows):
    x=np.loadtxt(f,delimiter=',');ok=x[:,2]==1;p=x[ok,1];c=[(.0425*l)**2 for l in (a,b)]
    share=[('%.3f'%(x[:,5+4*k].sum()/x[:,4+4*k].sum()/c[k])**.5 if c[k] else '') for k in (0,1)];over=np.zeros(len(x),bool)
    for k in (0,1):
        if c[k]:over|=x[:,7+4*k]>1e-5*c[k]
    print(n,g,r,a,b,len(x),'%.3f'%ok.mean(),'%.3f'%(ok.std()/len(x)**.5),'%.1f'%(p.mean() if len(p) else 0),'%.1f'%(p.std()/max(1,len(p))**.5 if len(p) else 0),*share,'%.3f'%over.mean(),sep=',')
