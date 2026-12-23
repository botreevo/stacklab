"""Draw how often each goal is made by the number of I pieces: kindgoals_chart.py results/kind/goals-by-i.csv OUT.svg. Standard library only."""
import csv,sys
rows=[r for r in csv.DictReader(open(sys.argv[1])) if 7<=int(r['i_pieces'])<=22]
W,H,L,R,T,B=920,580,64,112,92,64;X=lambda u:L+(u-7)/15*(W-L-R);Y=lambda p:H-B-p/100*(H-T-B)
o=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
t=lambda x,y,s,a='start',f='#666',z=13,w=400:o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}">{s}</text>')
t(L,30,'More I pieces, better odds, whatever the goal','start','#191919',18,600)
t(L,52,'100-piece games by the player that goes for exactly that goal, no search, last piece a known I. 200,000 deals.')
t(L,T-10,'Games that make it')
for i in range(0,101,25):o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(i):.1f}" y2="{Y(i):.1f}" stroke="#e7e7e7"/>');t(L-8,Y(i)+4.5,f'{i}%','end')
for u in range(8,23,2):t(X(u),H-B+20,f'{u}','middle')
t((L+W-R)/2,H-16,'I pieces among the first 97 (the average is 13.9)','middle')
for g,c in zip((5,6,7,8,9),('#84b9f3','#519ced','#257de0','#1b64be','#0e3d7e')):
    q=[(int(r['i_pieces']),float(r[f'made{g}_pct'])) for r in rows]
    o.append(f'<polyline fill="none" stroke="{c}" stroke-width="2" points="'+' '.join(f'{X(u):.1f},{Y(p):.1f}' for u,p in q)+'"/>')
    for u,p in q:o.append(f'<circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="4" fill="{c}" stroke="#fff" stroke-width="1.5"/>')
    y=Y(q[-1][1])+4.5+{5:-7,6:7}.get(g,0);o.append(f'<circle cx="{W-R+14}" cy="{y-4.5:.1f}" r="4" fill="{c}"/>');t(W-R+24,y,f'{g} or more','start','#191919',13,600)
o.append('</svg>');open(sys.argv[2],'w').write('\n'.join(o))
