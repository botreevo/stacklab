"""Tetrises against time a move at 340 pieces: reads results/speed-curve, draws results/speed-curve/chart.png.
  tools/speed_curve.py        the table, the crossings and the chart, from points.csv
Races come from tools/speed_curve.sh. points.csv holds one row a setting: Tetrises against the record player's usual setting with luck
taken out, on the same deals, and microseconds a move on one core with 16-bit numbers (swift)
and without (ordinary), over 256 races or more: a few races can be out by a factor of three, as the hard ones take most of the time."""
import csv,os,sys
import numpy as np
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','results','speed-curve')
P=[{**r,**{k:float(r[k]) if r[k] else None for k in ('swift','ordinary','behind','se','rate','topped')}} for r in csv.DictReader(open(D+'/points.csv'))]
def line(who,t='swift',kept='.8'): return sorted((r[t],r['behind']) for r in P if r['who']==who and r['kept']==kept and r[t])
def at(L,t): return np.interp(np.log(t),np.log([a for a,_ in L]),[b for _,b in L])
def cross(a,b,t):
    A,B=line(a,t),line(b,t); x=np.exp(np.linspace(np.log(max(A[0][0],B[0][0])),np.log(min(A[-1][0],B[-1][0])),20000))
    d=at(A,x)-at(B,x); return x[1:][d[1:]*d[:-1]<0]
def best(who): # settings that nothing quicker matches
    out=[]
    for t,b in sorted((r['swift'],r['behind']) for r in P if r['who'].startswith(who)):
        if not out or b>out[-1][1]: out.append((t,b))
    return out
def chart():
    import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
    ink,grey,blue,orange,aqua='#191919','#666666','#257de0','#f47230','#00b894'
    plt.rcParams.update({'font.family':'DejaVu Sans','font.size':15})
    f,a=plt.subplots(figsize=(7.2,8.6),dpi=150); f.subplots_adjust(left=.13,right=.96,top=.86,bottom=.15)
    R=best('rec'); S=line('said'); F=line('five')
    a.axhline(0,color='#bbbbbb',lw=1,zorder=1)
    a.plot(*zip(*F),color=aqua,lw=2,zorder=2); a.plot(*zip(*F),'o',color=aqua,ms=8,mec='white',mew=1.5,zorder=3)
    for L,c in ((R,blue),(S,orange)): a.plot(*zip(*L),color=c,lw=2.6,zorder=4); a.plot(*zip(*L),'o',color=c,ms=9,mec='white',mew=1.5,zorder=5)
    rest=[(r['swift'],r['behind']) for r in P if r['who'].startswith('rec') and (r['swift'],r['behind']) not in R]
    if rest: a.plot(*zip(*rest),'o',mfc='white',mec=blue,mew=1.6,ms=7,zorder=4)
    a.set_xscale('log'); a.set_xlim(10.5,100000); a.set_ylim(-2.6,.46)
    a.set_xticks([20,100,1000,10000]); a.set_xticklabels(['0.02','0.1','1','10']); a.minorticks_off()
    a.set_xlabel('Milliseconds a move, one core (log scale)',color=grey); a.tick_params(colors=grey,length=0)
    a.grid(color='#ececec',lw=1); a.set_axisbelow(True)
    for s in a.spines.values(): s.set_visible(False)
    def note(text,xy,at,rel=(.5,.5),**k): a.annotate(text,xy,at,color=ink,fontsize=13,arrowprops=dict(arrowstyle='-',color='#999999',lw=1,shrinkB=6,relpos=rel),**k)
    c=cross('said','rec','swift')[0]; note(f'Lines cross\nat {c/1000:.3f} ms',(c,at(line('rec'),c)),(12.5,-.3),ha='left',va='center')
    use=[r for r in P if r['who']=='rec' and r['price']=='.00028' and r['kept']=='.8'][0]['swift']; note(f'Usual setting\n{use/1000:.1f} ms',(use,0),(330,.3),ha='right',va='center')
    old=[r for r in P if r['who']=='rec' and r['kept']=='.95' and r['price']=='.00028'][0]
    note(f"The old record's time,\n{old['swift']/1000:.1f} ms: {old['behind']:+.2f}",(old['swift'],old['behind']),(1270,.35),ha='left',va='center',rel=(.06,0))
    stop=[r for r in P if r['who']=='rec' and r['kept']=='.95' and r['price']=='.0001'][0]
    note(f"More time stops\nhelping: {stop['swift']/1000:.1f} ms",(stop['swift'],stop['behind']),(4200,-.36),ha='left',va='center')
    for y,col,t in ((-1.42,blue,'Record network\n51,898 weights'),(-1.80,orange,'Small network\n13,342 weights'),(-2.18,aqua,'five-pair-1, taught\nfor NES score')):
        a.plot([520,1050],[y,y],color=col,lw=3); a.text(1350,y,t,color=ink,fontsize=13.5,va='center')
    f.text(.04,.955,'More thinking time soon stops paying',fontsize=19,weight='bold',color=ink)
    f.text(.04,.885,'Tetrises a 340-piece race, against the record\nplayer at its usual setting. Luck taken out.',fontsize=13.5,color=grey,linespacing=1.35)
    f.text(.04,.02,'Hollow dots: settings that a quicker one matches or beats.',fontsize=12,color=grey)
    f.savefig(D+'/chart.png',facecolor='white')
if __name__=='__main__':
    for r in sorted(P,key=lambda r:(r['who'],r['swift'])): print(f"{r['who']:6}{r['kept']:>4}{r['price']:>9}{r['swift']:8.0f}{r['ordinary'] or 0:6.0f}{r['behind']:+8.3f} ± {r['se']:.3f}{r['rate']:6.1f}{r['topped']:6.1f}  {r['races']}")
    for t in ('swift','ordinary'): print('said-2 and the record network cross at',t,cross('said','rec',t))
    chart()
