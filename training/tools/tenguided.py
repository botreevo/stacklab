"""Share of deals with a perfect ten found, by boards valued, from the lines of tools/tenshare.cpp built with -DGUIDE.
tenguided.py OUT.csv OUT.svg SETTLED.csv FIXED.csv UPPER_SETTLED UPPER_FIXED ALL_SETTLED ALL_FIXED     the uppers, and what every search together found, are in percent. Standard library only"""
import csv,sys,math
out,svg,*f=sys.argv[1:5];up=[float(x) for x in sys.argv[5:7]];both=[float(x) for x in sys.argv[7:9]];B=[1000*10**(k/6) for k in range(0,22)];o=open(out,'w');print('deal,boards_valued,deals,found,share_pct,error',file=o);D=[]
for name,p in zip(('settled','fixed'),f):
    r=list(csv.reader(open(p)));n=len(r);b=[int(x[8]) for x in r if x[4]=='solved'];q=[]
    for u in B:
        if u>max(int(x[8]) for x in r)*1.02:break
        k=sum(x<=u for x in b);s=k/n;q.append((u,100*s));print(name,round(u),n,k,f'{100*s:.2f}',f'{100*(s*(1-s)/n)**.5:.2f}',sep=',',file=o)
    D.append(q)
o.close()
W,H,L,R,T,E=920,560,64,40,112,64;X=lambda u:L+(math.log10(u)-3)/3.6*(W-L-R);Y=lambda p:H-E-p/90*(H-T-E)
o=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="system-ui,sans-serif" font-size="13"><rect width="{W}" height="{H}" fill="#fff"/>']
t=lambda x,y,s,a='start',f='#666',z=13,w=400:o.append(f'<text x="{x:.1f}" y="{y:.1f}" text-anchor="{a}" fill="{f}" font-size="{z}" font-weight="{w}" stroke="#fff" stroke-width="4" paint-order="stroke">{s}</text>')
t(L,30,'How many piece sequences allow a perfect ten?','start','#191919',18,600)
t(L,52,'4,000 random sequences of each kind, known in advance, always opening the board the ten player likes best.')
C=('#257de0','#f47230');x=L
for c,n in zip(C,('First 97 pieces, settled ending: a ten is still possible','All 100 pieces fixed, the last an I')):o.append(f'<circle cx="{x+6}" cy="77" r="6" fill="{c}"/>');t(x+18,81.5,n);x+=18+len(n)*6.4+26
for i in range(0,91,15):o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(i):.1f}" y2="{Y(i):.1f}" stroke="#e7e7e7"/>');t(L-8,Y(i)+4.5,f'{i}%','end')
for u,n in ((1e3,'1,000'),(1e4,'10,000'),(1e5,'100,000'),(1e6,'1 million')):t(X(u),H-E+20,n,'middle')
t((L+W-R)/2,H-16,'Boards looked at for each sequence (log scale)','middle');t(L,T-6,'Share with a ten found')
for c,q,v,z in zip(C,D,up,both):
    o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(v):.1f}" y2="{Y(v):.1f}" stroke="{c}" stroke-width="1.5" stroke-dasharray="5 5"/>');t(W-R,Y(v)-7,f'At most {v:.0f}%: the rest are proved impossible','end')
    if z>50:o.append(f'<line x1="{L}" x2="{W-R}" y1="{Y(z):.1f}" y2="{Y(z):.1f}" stroke="{c}" stroke-width="1.5"/>');t(W-R,Y(z)+18,f'At least {z:.0f}%, with a second, wide search','end')
    o.append(f'<polyline fill="none" stroke="{c}" stroke-width="2" points="'+' '.join(f'{X(u):.1f},{Y(p):.1f}' for u,p in q)+'"/>')
    for u,p in q[::3]+([q[-1]] if (len(q)-1)%3 else []):o.append(f'<circle cx="{X(u):.1f}" cy="{Y(p):.1f}" r="5" fill="{c}" stroke="#fff" stroke-width="2"/>')
    t(X(q[-1][0])+10,Y(q[-1][1])+4.5,f'{q[-1][1]:.0f}%','start','#191919',13,600)
o.append('</svg>');open(svg,'w').write('\n'.join(o))
