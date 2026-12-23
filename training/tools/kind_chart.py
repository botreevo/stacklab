"""Draw the chance of ten Tetrises by the number of I pieces, for an even and an odd number of T: kind_chart.py results/kind/i-and-t.csv OUT.svg. Standard library only."""
import csv,sys
rows=[r for r in csv.DictReader(open(sys.argv[1])) if 8<=int(r['i_pieces'])<=24]
W,H,L,R,T,B=920,560,64,40,112,64;X=lambda u:L+16+(u-8)/16*(W-L-R-32);Y=lambda p:H-B-p/4*(H-T-B)
o=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
t=lambda x,y,s,a='start',f='#666',z=13,w=400:o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L,30,'How the pieces decide the chance of ten Tetrises','start','#191919',18,600)
t(L,52,'100-piece games by the perfect-ten player without search, last piece a known I, kinder ending. 800,000 deals.')
x=L
S={'even':('#257de0','Even number of T pieces'),'odd':('#f47230','Odd number of T pieces')}
for c,n in S.values():o.append(f'<circle cx="{x+6}" cy="77" r="6" fill="{c}"/>');t(x+18,81.5,n);x+=18+len(n)*6.6+26
for i in range(5):o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(i):.1f}" y2="{Y(i):.1f}" stroke="#e7e7e7"/>');t(L-8,Y(i)+4.5,f'{i}%','end')
for u in range(8,25,2):t(X(u),H-B+20,f'{u}','middle')
t((L+W-R)/2,H-16,'I pieces among the first 97 (the average is 13.9)','middle');t(L,T-6,'Chance of ten. The bars show ± one error')
for k,(c,n) in S.items():
    q=[(int(r['i_pieces']),float(r['chance_pct']),float(r['error'])) for r in rows if r['t_pieces']==k]
    o.append(f'<polyline fill="none" stroke="{c}" stroke-width="2" points="'+' '.join(f'{X(u):.1f},{Y(p):.1f}' for u,p,e in q)+'"/>')
    for u,p,e in q:
        if (Y(p-e)-Y(p+e))>8:o.append(f'<line x1="{X(u):.1f}" x2="{X(u):.1f}" y1="{Y(p-e):.1f}" y2="{Y(p+e):.1f}" stroke="{c}" stroke-width="1.5"/>')
        o.append(f'<circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
        if u in (14,18):t(X(u),Y(p)+(-13 if k=='even' else 24),f'{p:.1f}%','middle','#191919',13,600)
o.append('</svg>');open(sys.argv[2],'w').write('\n'.join(o))
