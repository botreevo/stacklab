"""weak_picture.py: one picture of how a weak player goes wrong, by what it takes a landing to be worth (src/weakplay.c).
usage: python3 tools/weak_picture.py BOARDS.txt CHANCE5.csv ODDS5.csv CHANCE8.csv ODDS8.csv OUT.html RESULTS_PREFIX     then photograph OUT.html"""
import sys,csv,numpy as np
from html import escape
B,c5,o5,c8,o8,out,res=sys.argv[1:8];NAME=('Plain chance','Log of the odds');COL=('#257de0','#f47230');INK='#191919';SOFT='#666666'
def games(f):a=np.genfromtxt(f,delimiter=',',names=True);return a
def rows(h):return [int(h[3*i:3*i+3],16) for i in range(20)]
R=[]
for l in open(B):
    h,*L=l.strip().split(':');g,left,p,b=h.split(',');L=[x.split(',') for x in L];R.append((int(g),int(left),p,rows(b),np.array([[float(v) for v in x[:3]] for x in L]),[rows(x[3]) for x in L]))
def text(x,y,s,size=13,fill=INK,anchor='start',weight=400):return f'<text x="{x:.1f}" y="{y:.1f}" font-size="{size}" fill="{fill}" text-anchor="{anchor}" font-weight="{weight}">{escape(s)}</text>'
def bar(x,base,w,h,c):
    if h<.6:return ''
    r=min(4,h);return f'<path d="M{x},{base}v{-(h-r):.1f}q0,{-r} {r},{-r}h{w-2*r}q{r},0 {r},{r}v{h-r:.1f}z" fill="{c}"/>'
def bars(cats,series,W,H,top,step,xlabel,marks):
    base=H-44;x0=40;y=lambda v:base-(base-20)*v/top;s=''
    for v in range(0,top+1,step):s+=f'<path d="M{x0},{y(v):.1f}H{W}" stroke="#e4e4e4"/>'+text(x0-6,y(v)+4,f'{v}%',11,SOFT,'end')
    slot=(W-x0)/len(cats);w=min(22,slot/2-5)
    for i,c in enumerate(cats):
        m=x0+slot*(i+.5)
        for k in(0,1):
            v=series[k][i];x=m-w-1 if k==0 else m+1;s+=bar(x,base,w,base-y(v),COL[k])
            if (k,i) in marks:s+=text(x+w/2,y(v)-5,f'{v:.0f}%',11,INK,'middle')
        s+=text(m,base+16,str(c),12,SOFT,'middle')
    return f'<svg width="{W}" height="{H}" viewBox="0 0 {W} {H}">{s}{text((W+x0)/2,H-8,xlabel,12,SOFT,"middle")}</svg>'
dist=lambda a:100*np.bincount(a['final'].astype(int),minlength=11)/len(a)
A=[games(f) for f in(c5,o5,c8,o8)];w=csv.writer(open(res+'-counts.csv','w'),lineterminator='\n');w.writerow(['worth','skill','goal','games','makes_it','average','topped_out','tetris_rate',*[f'c{i}' for i in range(11)]])
for a,(n,s,g) in zip(A,(('chance',100,5),('log odds',9.5,5),('chance',100,8),('log odds',20,8))):w.writerow([n,s,g,len(a),*(f'{x:.4g}' for x in(100*(a['final']>=g).mean(),a['final'].mean(),100*a['topped'].mean(),400*a['final'].sum()/a['lines'].sum())),*(f'{x:.4g}' for x in dist(a))])
edges=(0,.02,.1,.3,.7,.9,.98,1.01);names=('under 2%','2-10%','10-30%','30-70%','70-90%','90-98%','98% up');M=[[],[]];w=csv.writer(open(res+'-mistakes.csv','w'),lineterminator='\n');w.writerow('goal_looks,moves,chance_player,log_odds_player'.split(','))
for lo,hi,n in zip(edges,edges[1:],names):
    q=[r[4] for r in R if lo<=r[4][:,0].max()<hi];v=[100*np.mean([z[(z[:,0]<z[:,0].max()-.02)|(z[:,0]<z[:,0].max()/2),k].sum() for z in q]) for k in(1,2)];M[0].append(v[0]);M[1].append(v[1]);w.writerow([n,len(q),*(f'{x:.3g}' for x in v)])
def board(r,j,title,col,sub):
    n=r[5][j];top=20-16;c=13;s=f'<rect x="0" y="0" width="{10*c}" height="{16*c}" fill="#f5f5f5"/>'
    for y in range(top,20):
        for x in range(10):
            old=r[3][y]>>x&1;new=n[y]>>x&1 and not old
            if old or new:s+=f'<rect x="{x*c+1}" y="{(y-top)*c+1}" width="{c-2}" height="{c-2}" rx="2" fill="{INK if new else "#bcbcbc"}"/>'
    return f'<div class="b"><p><b>{title}</b></p><svg width="{10*c}" height="{16*c}">{s}</svg><p>{sub}</p></div>'
def pair(game,left,why,head):
    r=next(r for r in R if r[0]==game and r[1]==left);z=r[4];k=int(z[:,0].argmax());kind=1 if head!='In the balance' else 2;lost=(z[:,0]<z[:,0].max()-.012) if z[k,0]>.1 else z[:,0]<z[k,0]/2.9
    clean=np.array([sum(bin(v).count('1') for v in n)==sum(bin(v).count('1') for v in r[3])+4 for n in r[5]]);j=int(np.argmax(np.where(lost&clean,z[:,kind],-1)));d=1 if z[k,0]>.1 else 2;f=lambda v:f'{100*v:.0f}%' if v>=.0095 else '0%' if v<.0005 else f'{100*v:.1f}%'
    line=lambda j:f'chance after it {100*z[j,0]:.{d}f}%<br><i style="background:{COL[0]}"></i>plays it {f(z[j,1])}<br><i style="background:{COL[1]}"></i>plays it {f(z[j,2])}'
    return f'<section><h3>{head}</h3><p class="s">{why.format(p={"T":"T","O":"O","J":"J","S":"S"}.get(r[2],r[2]),left=left)}</p><div class="pair">{board(r,k,"Best landing",0,line(k))}{board(r,j,"A mistake",0,line(j))}</div></section>'
leg=''.join(f'<span><i style="background:{c}"></i>{n}</span>' for c,n in zip(COL,NAME));C=[dist(a) for a in A]
html=f'''<!doctype html><meta charset="utf-8"><style>body{{margin:0;background:#fff;color:{INK};font:14px/1.45 system-ui,sans-serif}}main{{width:1160px;padding:28px 32px}}h1{{font-size:23px;margin:0 0 6px}}h2{{font-size:16px;margin:26px 0 2px}}h3{{font-size:14px;margin:0}}p{{margin:0}}.s{{color:{SOFT};font-size:13px;margin-bottom:6px}}.row{{display:flex;gap:40px}}i{{display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:6px}}.leg span{{margin-right:20px}}.leg{{margin:10px 0 0}}.pair{{display:flex;gap:26px}}.b{{font-size:12.5px;width:150px}}.b svg{{margin:4px 0}}section{{width:350px}}</style><main>
<h1>Two ways to weaken a player who goes for n or more Tetrises</h1><p class="s">Better landings are played more often. What counts as better is either the plain chance of the goal, or the logarithm of its odds. The two are set to make the goal about equally often.</p><p class="leg">{leg}</p>
<h2>How their games end</h2><div class="row"><div><h3>Going for 5 or more: both make it in {100*(A[0]['final']>=5).mean():.0f}% and {100*(A[1]['final']>=5).mean():.0f}% of games</h3><p class="s">Plain chance gets careless once 5 is safe, so it rarely makes 6</p>{bars(range(11),C[:2],550,250,60,20,'Tetrises in the game (share of games)',{(0,5),(0,6),(1,6),(1,7)})}</div><div><h3>Going for 8 or more: both make it in 28% of games</h3><p class="s">It takes log odds a higher skill here (20 against 9.5). Plain chance has 100 in both</p>{bars(range(11),C[2:],550,250,60,20,'Tetrises in the game (share of games)',{(0,0),(1,7)})}</div></div>
<h2>When they make mistakes</h2><p class="s">Going for 5, on the same boards. A mistake gives up 2 points of the chance, or half of what's left of it. Share of moves, by how likely the goal looks before the move</p>{bars(names,M,1140,230,90,30,'Chance of the goal with the best landing',{(k,i) for k in(0,1) for i in range(7)})}
<h2>What it looks like</h2><p class="s">Picked as clear examples. The new piece is black. Below each: how often each player plays it</p><div class="row">{pair(8600044,51,'{p}, {left} pieces left, going for 5','The goal looks safe')}{pair(8600021,47,'{p}, {left} pieces left, going for 5','In the balance')}{pair(8600172,49,'{p}, {left} pieces left, going for 5','Nearly hopeless')}</div>
<p class="s" style="margin-top:18px">A stand-in: the step 1 network, whose chances assume best play afterwards. 5,000 games a player and goal, plain ending, no search. Mistakes: boards from 300 games of the log-odds player.</p></main>'''
open(out,'w').write(html)
