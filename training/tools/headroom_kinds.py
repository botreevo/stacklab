"""Where better choices would win, by kind of position, from the chunks of tools/playout_labels.sh.

  python3 tools/headroom_kinds.py MARK OUT.csv CHUNK.csv ...     MARK: 3 or 10 pieces played on

A landing is chosen by one half of a position's playouts, shrunk toward the search's gap, and scored by the other half, so the
gains are measured but too small in size: with six playouts most of the choices stay as they were. Compare kinds, not totals.
Points are 1200 a Tetris. Errors are over chunks. The pieces before a position are dealt again from its seed.
"""
import csv,sys,numpy as np
M32=0xffffffff
def mix(z):
    z=(z^z>>30)*0xbf58476d1ce4e5b9&2**64-1;z=(z^z>>27)*0x94d049bb133111eb&2**64-1;return z^z>>31
def dealt(seed,race): # board.h's nextPiece from headroom.c's start
    a=mix((seed<<32)+race+0x51)&M32;out=''
    for _ in range(340):a=a+0x6D2B79F5&M32;t=(a^a>>15)*(1|a)&M32;t=(t+((t^t>>7)*(61|t)&M32)&M32)^t;out+='IOJLSZT'[int((t^t>>14)/2**32*7)]
    return out
MARK=int(sys.argv[1]);c0=9 if MARK==3 else 11
def feat(h):
    r=[int(h[3*i:3*i+3],16) for i in range(20)];H=[0]*10;holes=0
    for x in range(10):
        col=[v>>(9-x)&1 for v in r]
        if 1 in col:t=col.index(1);H[x]=20-t;holes+=col[t:].count(0)
    ready=max(sum(v==1023^(1<<x) for v in r) for x in range(10))
    return max(H),holes,ready
Q=[]
for f in sys.argv[3:]:
    P={}
    for r in csv.reader(open(f)):P.setdefault(int(r[2]),[]).append(r)
    seed=int(next(iter(P.values()))[0][0]);seqs={}
    for n,q in P.items():
        q.sort(key=lambda r:int(r[4]))
        if len(q)<2 or q[0][4]!='0':continue
        left=int(q[0][3]);race=int(q[0][1]);s=seqs[race] if race in seqs else seqs.setdefault(race,dealt(seed,race));i=340-left;w=0
        while i-1-w>=0 and s[i-1-w]!='I':w+=1
        h,o,rd=feat(q[0][7]);aft=[feat(r[8])[1] for r in q];x=np.array([[float(v) for v in r[c0:c0+2]] for r in q])
        # burns: rows that go without a Tetris, from the count of cells
        cells=lambda b:sum(bin(int(b[3*i:3*i+3],16)).count('1') for i in range(20))
        cl=[(cells(r[7])+4-cells(r[8]))//10 for r in q];sv=np.array([float(r[6]) for r in q])
        Q.append(dict(chunk=f,left=left,height=h,holes=o,ready=rd,wait=w,piece=s[i],hole=max(aft)>o,chole=aft[0]>o,burn=len({0<c<4 for c in cl})>1,tet=cl[0]==4,g=sv[1:]-sv[0],d=x[1:]-x[0]))
n=len(Q);pos=np.concatenate([[i]*len(q['g']) for i,q in enumerate(Q)]);G=np.concatenate([q['g'] for q in Q]);D=np.concatenate([q['d'] for q in Q]);G=np.maximum(G,-200)
chunks=sorted({q['chunk'] for q in Q});ch=np.array([chunks.index(q['chunk']) for q in Q])
S={'pieces left':lambda q:'1-60' if q['left']<=60 else '61-200' if q['left']<=200 else '201-340','height':lambda q:'0-4' if q['height']<5 else '5-8' if q['height']<9 else '9-12' if q['height']<13 else '13+','holes':lambda q:str(min(q['holes'],2)),'rows ready':lambda q:str(min(q['ready'],4)),'since last I':lambda q:'0-4' if q['wait']<5 else '5-9' if q['wait']<10 else '10-14' if q['wait']<15 else '15+','piece':lambda q:q['piece'],'new hole':lambda q:'one of them' if q['hole'] else 'none','burn':lambda q:'burn or not' if q['burn'] else 'same','both':lambda q:'hole or burn' if q['hole'] or q['burn'] else 'neither',
 'rule':lambda q:'new or 2+' if q['hole'] or q['holes']>1 else 'neither','four':lambda q:('new hole, ' if q['hole'] else 'no new, ')+('2+ now' if q['holes']>1 else '0-1 now'),'chosen':lambda q:'choice makes' if q['chole'] else 'rival makes' if q['hole'] else 'none','x height':lambda q:('holes ' if q['hole'] or q['holes']>1 else 'clean ')+('13+' if q['height']>12 else '0-12'),'x end':lambda q:('holes ' if q['hole'] or q['holes']>1 else 'clean ')+('1-60' if q['left']<61 else '61+')}
def top(e):
    m=np.zeros(n);np.maximum.at(m,pos,e);return m
def gain(u):
    """Choose by one half, score by the other; the shrinkage is fitted in the group u."""
    v=u[pos];A,B=D[v].T;g=G[v];b,c=np.polyfit(g,(A+B)/2,1);f=b*g+c;t=max(((A-f)*(B-f)).mean(),0);s=((A-B)**2).mean()/2;out=np.zeros(n)
    for x,y in((A,B),(B,A)):
        e=np.full(len(G),-1e9);e[v]=(t*x+s*f)/(t+s);k=top(e);hit=(e>=k[pos])&(e>0);out+=np.bincount(pos[hit],D[hit][:,1 if x is A else 0],n)/2
    return out,t**.5,s**.5
print(n,'positions with a rival,',len(chunks),'chunks, mark',MARK)
table=[]
for name,b in S.items():
    lab=np.array([b(q) for q in Q]);tot=0;res=[]
    for l in sorted(set(lab),key=lambda x:(len(x.split('-')[0]),x)):
        u=lab==l;o,t,s=gain(u);res.append((l,u.sum(),o,t));tot=tot+o
    for l,k,o,t in res:
        per=np.bincount(ch,o,len(chunks));T=np.bincount(ch,tot,len(chunks));m=o.sum()/k;cnt=np.bincount(ch,lab==l,len(chunks))
        se=(((per-m*cnt)**2).sum())**.5/k;R=o.sum()/tot.sum();sr=(((per-R*T)**2).sum())**.5/tot.sum()
        table.append([MARK,name,l,k,round(R,4),round(sr,4),round(m,3),round(se,3),round(t,1)])
        print(f'{name:12} {l:12} {k/n:6.1%} of positions  {R:6.1%} ± {sr:.1%} of gain   {m:6.2f} ± {se:.2f} points each   error {t:.0f}')
with open(sys.argv[2],'w') as f:w=csv.writer(f,lineterminator='\n');w.writerow('pieces_on split kind positions share_of_gain share_error points_each points_error search_error'.split());w.writerows(table)
