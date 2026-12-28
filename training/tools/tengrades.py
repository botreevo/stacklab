"""The app's warnings and grades, held to the judged boards: how often does each version call a landing on the wrong side of 0.95, 0.85, 0.75 or 0.5 of the best one? From training/.
  python3 tools/tengrades.py OUT.csv BANK PICKS KINDS CLAIMS=NAME,NAME,... JUDGED...     BANK as for tools/tenshowngaps.py, CLAIMS its table (- skips a column), JUDGED one file a judge, PICKS their landings
Boards whose best is under 0.01% by the judge are left out. Pieces to come are counted after the landing. Missed: under the line by the judge, not by the version, as a share of those under it. False: the other way round, as a share of those over it. Wrong: both together, of all landings, and its error by board. gap: ln of a landing's chance over the best's, the version's against the judge's, for landings within a tenth of the best (1 is right). The last two: how much more often wrong than the first version named, on the same boards, and its error."""
import sys,csv,numpy as np
out,bank,picks,kinds,claims=sys.argv[1:6];f,names=claims.split('=');names=names.split(',');t=np.loadtxt(f,delimiter=',',skiprows=1);k=t[:,:2].astype(int);left=np.fromfile(bank+'.claims','f4').reshape(-1,3)[:,0]
start={g:i for i,g in reversed(list(enumerate(k[:,0])))};kind=[l.strip() for l in open(kinds)];P={int(r[0]):[int(v) for v in r[4::2]] for r in list(csv.reader(open(picks)))[1:]};rows=[]
for file in sys.argv[6:]:
    B=[]
    for r in list(csv.reader(open(file)))[1:]:
        g=int(r[0]);S={j:12.25*float(v) for j,v in zip(P[g],r[1:])};J=np.array(sorted(S));q=np.array([S[j] for j in J])
        if q.max()<1e-4:continue
        B.append((kind[g],left[start[g]],q,t[start[g]+J][:,2:]))
    for part,ok in(('all',lambda K,n:1),('over 20',lambda K,n:n>20),('9 to 20',lambda K,n:9<=n<=20),('overhang',lambda K,n:K=='overhang')):
        Q=[b for b in B if ok(*b[:2])]
        base={}
        for c,name in enumerate(names):
            if name=='-':continue
            xy=xx=0
            for _,_,q,x in Q:
                m=(q>.1*q.max())&(q<q.max());a=np.log(np.maximum(x[m,c],1e-9)/max(x[q.argmax(),c],1e-9)).clip(-5,5);b=np.log(q[m]/q.max());xy+=(a*b).sum();xx+=(b*b).sum()
            for line in(.95,.85,.75,.5):
                v=np.array([((m&~w).sum(),m.sum(),(~m&w).sum(),(~m).sum()) for _,_,q,x in Q for m,w in [(q<line*q.max(),x[:,c]<line*x[:,c].max())]],float);s=v.sum(0);w=v[:,0]+v[:,2];n=v[:,1]+v[:,3];r=w.sum()/n.sum()
                rows.append([file.split('judged-')[-1][:-4],part,len(Q),name,line]+['%.2f'%z for z in(100*s[0]/s[1],100*s[2]/s[3],100*r,100*((w-r*n)**2).sum()**.5/n.sum())]+['%.3f'%(xy/xx)]);d=(w-base.setdefault(line,w));e=d.sum()/n.sum();rows[-1]+=['%.2f'%(100*e),'%.2f'%(100*((d-e*n)**2).sum()**.5/n.sum())]
h='judge,pieces_to_come,boards,version,line,missed_percent,false_percent,wrong_percent,se,gap,wrong_more_than_first,se'.split(',');csv.writer(open(out,'w'),lineterminator='\n').writerows([h]+rows)
print(*h);[print(*r) for r in rows]
