"""Draw results/size-frontier.csv as an SVG: size_chart.py IN.csv OUT.svg. Needs only the standard library."""
import csv,math,sys
rows=[r for r in csv.DictReader(open(sys.argv[1])) if r['tetrises']]
W,H,L,R,T,B=920,560,64,40,112,64;x0,x1,y0,y1=math.log10(800),math.log10(500000),16,23
X=lambda w:L+(math.log10(w)-x0)/(x1-x0)*(W-L-R);Y=lambda p:H-B-(p-y0)/(y1-y0)*(H-T-B)
C={'scratch':'#257de0','fit':'#f47230'};N={'scratch':'Trained from random weights','fit':'Started as a copy of stronger networks'}
o=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
t=lambda x,y,s,a='start',f='#666',z=13,w=400:o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L,30,'Best known player at each network size, without search','start','#191919',18,600)
t(L,52,'340-piece races, average over training runs. Some points are one run, and race sets differ.')
x=L
for k in ('scratch','fit'):
    o.append(f'<circle cx="{x+6}" cy="77" r="6" fill="{C[k]}"/>');t(x+18,81.5,N[k]);x+=18+len(N[k])*6.6+22
o.append(f'<circle cx="{x+6}" cy="77" r="5" fill="#fff" stroke="#666" stroke-width="2"/>');t(x+18,81.5,'Hollow: probably undertrained, or unknown')
for p in range(16,24):
    o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>');t(L-8,Y(p)+4.5,f'{p}','end')
for w in (1000,3000,10000,30000,100000,300000):t(X(w),H-B+20,f'{w:,}','middle')
t((L+W-R)/2,H-16,'Weights (log scale)','middle');t(L,T-6,'Tetrises in 340 pieces (the maximum is 34)')
best={}
for r in rows:
    if r['start']=='scratch':best[int(r['weights'])]=float(r['tetrises'])
o.append(f'<polyline fill="none" stroke="{C["scratch"]}" stroke-width="2" points="'+' '.join(f'{X(w):.1f},{Y(p):.1f}' for w,p in sorted(best.items()))+'"/>')
for r in rows:
    w,p=int(r['weights']),float(r['tetrises']);hollow=r['undertrained']!='no';c=C[r['start']];up=r['start']=='fit' and w>5000
    o.append(f'<circle cx="{X(w):.1f}" cy="{Y(p):.1f}" r="{5 if hollow else 6}" fill="{"#fff" if hollow else c}" stroke="{c if hollow else "#fff"}" stroke-width="2"/>')
    left=r['start']=='scratch' and w<50000                # the line climbs here, so the label goes below and to the right
    x,y,a=(X(w)+9,Y(p)+18,'start') if left else (X(w),Y(p)+(-28 if up or w>200000 else 38 if w<100000 else 24),'middle')
    t(x,y,f'{p:.1f} ({p/.34:.0f}%)',a,'#191919',13,600);t(x,y+15,f'{w:,}',a)
o.append('</svg>');open(sys.argv[2],'w').write('\n'.join(o))
