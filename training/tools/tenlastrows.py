"""The shown chance of a perfect ten with 9, 10 and 11 pieces to come, apart, and by whether one Tetris is left to make: python3 tools/tenlastrows.py NOW.json NEW.json OUT.csv KIND=GAMES...   from tools/tenrefit.sh's files, as `tenrefit.py test`. Run from training/.
happened is with the luck since taken out, by NEW's slopes; over is happened over shown. Truer: hundredths of a point per ten that NEW is ahead of NOW, as in tenrefit.py."""
import sys,csv;sys.argv,a=['x'],sys.argv
sys.path[:0]=['tools'];import tenrefit as T,json,numpy as np
now,new=T.read(a[1]),T.read(a[2]);slope=json.load(open(a[2]+'.slope'));R=[]
for kind,pre in(x.split('=') for x in a[4:]):
    d=T.D(pre);y=d.less(slope);e,o=T.show(d,new),T.show(d,now)
    for n in(9,10,11):
        for what,k in(('all',d.n==n),('one Tetris to make',(d.n==n)&d.one),('more to make',(d.n==n)&~d.one)):
            if not k.any() or y[k].sum()<=0:continue
            r,z=T.off(e[k],y[k],d.g[k]);r0,z0=T.off(o[k],y[k],d.g[k]);t,u=T.score(e[k],o[k],y[k],d.g[k]);R.append([kind,n,what,int(k.sum())]+['%.4g'%v for v in(100*y[k].mean(),100*e[k].mean(),100*o[k].mean(),r,z,r0,z0,t,u)])
f=open(a[3],'w');w=csv.writer(f,lineterminator='\n');w.writerow('games,to_come,boards_with,boards,happened_percent,shown_percent,shown_before_percent,happened_over_shown,se,happened_over_shown_before,se,truer,se'.split(','));w.writerows(R);f.close();print(open(a[3]).read())
