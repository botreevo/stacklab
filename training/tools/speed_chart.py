"""Draw Tetrises against time per move from results/size/copies-search.csv or second-search.csv: speed_chart.py IN.csv OUT.svg. Standard library only."""
import csv,math,sys
g={}
for r in csv.DictReader(open(sys.argv[1])):g.setdefault(r['player'],{}).setdefault(r['price'],[]).append((float(r['us_per_move']),float(r['tetrises_less_luck'])))
S={'13342 copy':('#f47230','13,342 weights, average of two copies'),'51898 taught':('#257de0','51,898 weights, the record network')} if '13342 copy' in g else {
 '13342 second':('#f47230','13,342 weights'),'51898 tetris':('#257de0','51,898, Tetris-only 1 (the record)'),'51898 taught':('#8a8a8a','51,898, taught seed 1')}
W,H,L,R,T,B=920,560,64,40,112,64;x0,x1,y0,y1=math.log(17),math.log(560 if '13342 copy' in g else 125),21,24
X=lambda u:L+(math.log(u)-x0)/(x1-x0)*(W-L-R);Y=lambda p:H-B-(p-y0)/(y1-y0)*(H-T-B)
o=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
t=lambda x,y,s,a='start',f='#666',z=13,w=400:o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L,30,'A small network that looks further, against a large one','start','#191919',18,600)
t(L,52,'340-piece races, 4,096 a point, luck of the pieces taken out. The first point of each line is without search.')
x=L
for c,n in S.values():o.append(f'<circle cx="{x+6}" cy="77" r="6" fill="{c}"/>');t(x+18,81.5,n);x+=18+len(n)*6.6+26
for i in range(7):
    p=21+i/2;o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(p):.1f}" y2="{Y(p):.1f}" stroke="#e7e7e7"/>');t(L-8,Y(p)+4.5,f'{p:.1f}','end')
for u in ((20,30,50,100,200,500) if x1>5 else (20,30,40,50,70,100)):
    t(X(u),H-B+20,f'{u}','middle')
t((L+W-R)/2,H-16,'Microseconds a move on one core (log scale)','middle');t(L,T-6,'Tetrises in 340 pieces (the maximum is 34)')
for k,(c,n) in S.items():
    q=sorted((v[0][0],sum(b for a,b in v)/len(v)) for v in g[k].values());o.append(f'<polyline fill="none" stroke="{c}" stroke-width="2" points="'+' '.join(f'{X(u):.1f},{Y(p):.1f}' for u,p in q)+'"/>')
    for i,(u,p) in enumerate(q):
        o.append(f'<circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
        if i in (0,len(q)-1) and not(i and k=='13342 second'):t(X(u),Y(p)+(-12 if (k=='51898 tetris' and i if len(S)==3 else k[0]=='5') else 22),f'{p:.1f}','middle','#191919',13,600)
o.append('</svg>');open(sys.argv[2],'w').write('\n'.join(o))
