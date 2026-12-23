"""Reads the matches of tools/handicap.sh: `price OUT PRICE` interpolates the equal-time price, `table OUT` gives win shares and edges."""
import csv,glob,math,re,sys
import numpy as np
O=sys.argv[2]
if sys.argv[1]=='price':
    v=[]
    for x in (5,9,15):
        t=[re.search(r'move ([\d.]+), rival ([\d.]+)',open(f).read()).groups() for f in glob.glob(f'{O}/time{x}.*.err')]
        v.append((math.log(x),math.log(sum(float(a) for a,_ in t)/sum(float(b) for _,b in t))))
    (a,b),(c,d)=v[:2] if v[1][1]<=0 else v[1:]
    print('%.2g'%(float(sys.argv[3])*math.exp(a-b*(c-a)/(d-b))));sys.exit()
def load(name):
    r={int(r['start']):r for f in glob.glob(f'{O}/{name}.[0-9]*.csv') for r in csv.DictReader(open(f))}
    return {k:np.array([100*float(v['win']),100*(float(v['win'])-float(v['luck'])),float(v['tetrises']),float(v['rival_tetrises']),100*float(v['topped']),100*float(v['rival_topped'])]) for k,v in r.items()}
m=lambda x:(np.mean(x,0),np.std(x,0)/len(x)**.5)
def say(name,x):a,s=m(x);print(f'{name:34} {len(x):5}  plain {a[0]:5.1f} ± {s[0]:.1f}  luck out {a[1]:5.1f} ± {s[1]:.1f}  Tetrises {a[2]:.2f} v {a[3]:.2f}  topped {a[4]:.0f} v {a[5]:.0f}')
def edge(name,x):a,s=m(x);print(f'{name:34} {len(x):5}  plain {a[0]:+5.1f} ± {s[0]:.1f}  luck out {a[1]:+5.1f} ± {s[1]:.1f}')
w0=load('win_0_0');say('aiming to win, even pieces',list(w0.values()));edges={0:np.array([w0[k][:2]-50 for k in w0])}
o=load('old_0_0');say('the older correction, even pieces',list(o.values()));edge('older less new',np.array([o[k][:2]-w0[k][:2] for k in o]))
curve=[(0.,)+tuple(m(list(w0.values()))[i][1] for i in (0,1))]
for f in ('.25','.75'):
    b,a,p=load(f'win_0_{f}'),load(f'win_{f}_0'),load(f'points_0_{f}');ks=sorted(set(a)&set(b)&set(p))
    say(f'aiming to win, rival favoured {f}',[b[k] for k in ks]);say(f'for Tetrises, rival favoured {f}',[p[k] for k in ks]);say(f'aiming to win, itself favoured {f}',[a[k] for k in ks])
    edge(f'edge when the rival is favoured {f}',[b[k][:2]-p[k][:2] for k in ks]);edge(f'edge when favoured itself {f}',[a[k][:2]+p[k][:2]-100 for k in ks])
    edges[f]=np.array([(a[k][:2]+b[k][:2])/2-50 for k in ks]);curve.append((float(f),)+tuple(m([b[k] for k in ks])[i][1] for i in (0,1)))
for f,x in edges.items(): edge(f'edge, both ways, favour {f}',x)
rng=np.random.default_rng(1)
for f in ('.25','.75'):
    d=edges[f].mean(0)-edges[0].mean(0);s=np.hypot(edges[f].std(0)/len(edges[f])**.5,edges[0].std(0)/len(edges[0])**.5);print(f'edge at {f} less edge at 0: plain {d[0]:+.1f} ± {s[0]:.1f}  luck out {d[1]:+.1f} ± {s[1]:.1f}')
# the favour that makes it even: log odds of a win taken as a straight line in favour, fitted to the three shares, luck out
x=np.array([c[0] for c in curve]);y=np.array([c[1] for c in curve]);s=np.array([c[2] for c in curve])
def even(y):
    q=np.clip(y/100,.01,.99);w=q*(1-q)/(s/100);b,a=np.polyfit(x,np.log(q/(1-q)),1,w=w);return -a/b,b
v=[even(y+s*rng.standard_normal(3))[0] for _ in range(4000)];print(f'even match at favour {even(y)[0]:.3f} to the rival (95% {np.percentile(v,2.5):.3f} to {np.percentile(v,97.5):.3f}), slope {even(y)[1]:.2f} in log odds')
