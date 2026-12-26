"""Hopeless boards called likely, for several combinations of networks: from `tenrival wild`'s passes over the same boards (SHOWN), played on by the best player. Run from training/.
  python3 tools/tenwild.py list OUT.txt PASS...              every landing any of them flagged, once, as lines for src/tenspots.c
  python3 tools/tenwild.py read OUT.csv LIST.txt CSV,CSV... NAME=COLUMN:PASS+PASS...     games of src/tentime.c with EACH=TRIES from those boards. Flagged: says 1% or more and ten times the judge. Hopeless: it made a tenth of what was said or less, with the luck of the deals taken out"""
import sys,csv,collections,numpy as np
def rows(f):
    for l in open(f):
        r=l.strip().split(',')
        if r[0]!='looked':yield r
key=lambda r:' '.join([r[2]]+[str(int(r[-1][3*i:3*i+3],16)) for i in range(20)])
if sys.argv[1]=='list':
    L=sorted({key(r) for f in sys.argv[3:] for r in rows(f)});open(sys.argv[2],'w').write('\n'.join(L)+'\n');print(len(L),'landings')
else:
    L=[l.strip() for l in open(sys.argv[3])];T=collections.defaultdict(list)
    for f in sys.argv[4].split(','):
        for r in csv.DictReader(open(f)):T[int(r['game'])//1000].append((12.25*float(r['chance']),12.25*float(r['luck'])))
    assert len(T)==len(L),(len(T),len(L));T={i:np.array(v) for i,v in T.items()};D={i:v-v.mean(0) for i,v in T.items()};s=sum((v[:,0]*v[:,1]).sum() for v in D.values())/sum((v[:,1]**2).sum() for v in D.values());truth={};wide=[]
    for i,l in enumerate(L):
        v=T[i][:,0]-s*T[i][:,1];truth[l]=max(0,v.mean());wide.append(v.std()/len(v)**.5)
    print('slope %.3f, median error of a landing %.3g%%, raw %.3g%%'%(s,100*np.median(wide),100*np.median([v[:,0].std()/len(v)**.5 for v in T.values()])));out=[['claims','flagged','hopeless','median_said_percent','mean_made_percent']]
    for a in sys.argv[5:]:
        name,x=a.split('=');c,fs=x.split(':');seen={}
        for f in fs.split('+'):
            for r in rows(f):
                u=float(r[4+int(c)])
                if u>=.01 and u>=10*float(r[8]):seen[(r[0],r[1],r[3],r[-1])]=(u,truth[key(r)])
        v=np.array(list(seen.values())).reshape(-1,2);out.append([name,len(v),int((v[:,1]<=v[:,0]/10).sum()),'%.3g'%(100*np.median(v[:,0])) if len(v) else '','%.3g'%(100*v[:,1].mean()) if len(v) else '']);print(*out[-1])
    csv.writer(open(sys.argv[2],'w'),lineterminator='\n').writerows(out)
