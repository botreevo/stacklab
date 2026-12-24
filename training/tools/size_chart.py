"""size_chart.py OUT.svg: strength against size, from results/recipe-size/search.csv. Run from training/."""
import csv,math,sys,statistics as st
R=list(csv.DictReader(open('results/recipe-size/search.csv')))
SIMPLE=[1001,4245,13601,32809,92497];BEST=[4161,13342,51898]
S=[('none','No search','#257de0'),('40','Search, about 40 µs','#f47230'),('1000','Search, about 1 ms','#00b894')]
W,H,L,RR,T,B=920,620,64,170,112,64;lo,hi=11,25
x=lambda w:L+(math.log10(w)-2.9)/(5.05-2.9)*(W-L-RR);y=lambda v:T+(hi-v)/(hi-lo)*(H-T-B)
o=[f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" font-family="system-ui,Segoe UI,Helvetica,Arial,sans-serif"><rect width="{W}" height="{H}" fill="#fff"/>']
def t(X,Y,s,z=13,c='#666',a='start',b=400):o.append(f'<text x="{X:.1f}" y="{Y:.1f}" font-size="{z}" fill="{c}" text-anchor="{a}" font-weight="{b}">{s}</text>')
t(L-44,30,'At about 1 ms of search, seven times the weights past 13,601 adds 0.3 Tetrises',18,'#191919',b=600)
t(L-44,52,'Tetrises a race (340 pieces, at most 34), luck out, 2,048 races a network. One recipe from random weights, 52,800 updates.')
X=L
for k,n,c in S:
    o.append(f'<line x1="{X}" x2="{X+20}" y1="80" y2="80" stroke="{c}" stroke-width="2"/><circle cx="{X+10}" cy="80" r="4.5" fill="{c}"/>');t(X+27,84,n);X+=42+7*len(n)
o.append(f'<circle cx="{X+5}" cy="80" r="3" fill="#666" opacity=".45"/>');t(X+15,84,'One seed');X+=88
o.append(f'<path d="M{X} 80l6 -6l6 6l-6 6z" fill="#fff" stroke="#666" stroke-width="2"/>');t(X+19,84,'Best known at that size')
for v in range(12,26,2):
    o.append(f'<line x1="{L}" x2="{W-RR}" y1="{y(v):.1f}" y2="{y(v):.1f}" stroke="#e8e8e8"/>');t(L-10,y(v)+4,v,12,a='end')
o.append(f'<line x1="{L}" x2="{W-RR}" y1="{H-B}" y2="{H-B}" stroke="#bbb"/>')
for w in SIMPLE:t(x(w),H-B+20,f'{w:,}',12,a='middle')
t((L+W-RR)/2,H-B+44,'Weights (log scale)',12,a='middle')
g=lambda w,k:[float(r['tetrises_luck_out']) for r in R if int(r['weights'])==w and r['target_us']==k]
for k,n,c in S:
    m=[(w,st.mean(g(w,k))) for w in SIMPLE]
    for w in SIMPLE:
        for v in g(w,k):o.append(f'<circle cx="{x(w):.1f}" cy="{y(v):.1f}" r="3" fill="{c}" opacity=".45"/>')
    o.append('<polyline fill="none" stroke="%s" stroke-width="2" points="%s"/>'%(c,' '.join(f'{x(w):.1f},{y(v):.1f}' for w,v in m)))
    for w,v in m:o.append(f'<circle cx="{x(w):.1f}" cy="{y(v):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
    for w in BEST:
        v,=g(w,k);o.append(f'<path d="M{x(w)-6:.1f} {y(v):.1f}l6 -6l6 6l-6 6z" fill="#fff" stroke="{c}" stroke-width="2"/>')
    t(x(92497)+14,y(m[-1][1])+4,f'{m[-1][1]:.1f} · {n.replace("Search, about ","")}',13,'#191919')
o.append('</svg>');open(sys.argv[1],'w').write('\n'.join(o))
