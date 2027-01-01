"""Perfect tens in one command (PLAN.md): the networks of tools/tenone.sh against their rivals, seed by seed, on the same deals.   python3 tools/tenoneread.py DIR FIRST GAMES WITH WITHOUT SEED...   from training/. DIR: the .csv and .trace files of `tenone.sh play`, all in one folder
Each seed's extra tens by tools/tensturdy.py with STRETCHES=1, which decides, by the older way and by the plain average. Then the mean over the seeds with the error that their spread gives, and the one that the luck of the deals alone gives. The larger of the two counts.
REF=NAME: another network's games there, for the gap to it."""
import sys,os,io,contextlib,numpy as np
C,F0,N0,A0,B0=sys.argv[1:6];S=sys.argv[6:];ref=os.environ.get('REF');assert len(S)>1
def read(way):
    os.environ['STRETCHES']=way;sys.argv=['x',C,F0,N0,f'{A0}-{S[0]}',f'{B0}-{S[0]}'];g={}
    with contextlib.redirect_stdout(io.StringIO()):exec(open('tools/tensturdy.py').read(),g)
    return g['load'],g['less']
for name,way in (('luck out, by stretches (decides)','1'),('luck out, the older way',''),('plain average','plain')):
    load,less=read('' if way=='plain' else way);take=(lambda c,l:c) if way=='plain' else less
    P={(k,s):load(f'{k}-{s}') for s in S for k in (A0,B0)};R=load(ref) if ref else None;print(name);rows=[]
    for s in S:
        (ca,la),(cb,lb)=P[A0,s],P[B0,s];rows.append(take(ca-cb,np.c_[la,lb]));print(f'  seed {s}: {A0} {take(ca,la).mean():.4f}%, {B0} {take(cb,lb).mean():.4f}%, {rows[-1].mean():+.4f} +- {rows[-1].std(ddof=1)/len(ca)**.5:.4f}')
    base=np.mean([take(*P[B0,s]).mean() for s in S]);each=np.array([r.mean() for r in rows]);all_=np.mean(rows,0);m=each.mean();spread=each.std(ddof=1)/len(S)**.5;luck=all_.std(ddof=1)/len(all_)**.5;e=max(spread,luck)
    print(f'  mean {m:+.4f} +- {e:.4f} (by the seeds {spread:.4f}, by the deals {luck:.4f}): {100*m/base:+.2f} +- {100*e/base:.2f}% of {B0}\'s tens, {m/e:+.2f} errors')
    if ref:
        for k in (A0,B0):
            g=[take(P[k,s][0]-R[0],np.c_[P[k,s][1],R[1]]) for s in S];x=np.array([v.mean() for v in g]);a=np.mean(g,0);q=max(x.std(ddof=1)/len(S)**.5,a.std(ddof=1)/len(a)**.5);b=take(*R).mean();print(f'  {k} less {ref} ({b:.4f}%): {100*x.mean()/b:+.2f} +- {100*q/b:.2f}%')
