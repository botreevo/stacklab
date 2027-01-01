"""Part B of PLAN.md, "Hunting blind spots for perfect tens": the two half-and-half networks after 28,000 updates more of ordinary games, against ten-candidate-1 on the same 20,000 deals, and on the covered boards.   python3 tools/coveredonread.py OUT   from training/. OUT: what tools/coveredon.sh left, with today's stored games (lesson-903) in OUT/games
Counted as tools/coveredpairs.py did it before: the mean of the two networks, luck out. Beside it the same by stretches of the game (tools/tensturdy.py) and the plain average."""
import sys,os,csv,gzip,io,contextlib,numpy as np
C=sys.argv[1];sys.argv=['x',C+'/games','50000000','20000','lesson-903','net-912on']
def put(t,d):m,s=d.mean(),d.std(ddof=1)/len(d)**.5;print(f'  {t}: {m:+.4f} +- {s:.4f} points (one error), {m/s:+.2f} errors; {100*m/today:+.2f} +- {100*s/today:.2f}% of today')
for way in ('','1'):
    os.environ['STRETCHES']=way
    with contextlib.redirect_stdout(io.StringIO()):exec(open('tools/tensturdy.py').read())
    D={n:load(n) for n in ('lesson-903','net-912on','net-922on')};b=D['lesson-903'];P=D['net-912on'],D['net-922on'];today=less(*b).mean()
    print('Luck out, by stretches' if way else 'Luck out, as before (decides)',f'; today {today:.4f}%')
    put('the pair less today',less((P[0][0]+P[1][0])/2-b[0],np.c_[P[0][1],P[1][1],b[1]]))
    for n,p in zip(('912','922'),P):put(f'{n} less today',less(p[0]-b[0],np.c_[p[1],b[1]]))
today=b[0].mean();print(f'Plain; today {today:.4f}%');put('the pair less today',(P[0][0]+P[1][0])/2-b[0])
def boards(f):
    d={}
    for r in csv.DictReader(gzip.open(f,'rt') if f.endswith('gz') else open(f)):d.setdefault(int(r['game'])//1000,[]).append((1225*float(r['chance']),1225*float(r['luck'])))
    return {k:np.array(v) for k,v in sorted(d.items())}
def says(f):return [float(l.split(',')[2]) for l in open(f) if l.startswith('tidy')]
T='results/tens/covered/taught/'
for t,cs,ss in (('before the extra training',[T+f'covered-{n}.csv.gz' for n in('912','922')],[T+f'say-{n}.txt' for n in('912','922')]),('after',[f'{C}/covered-{n}on.csv' for n in('912','922')],[f'{C}/say-{n}on.txt' for n in('912','922')])):
    B=[boards(f) for f in cs];w=np.array([says(f) for f in ss]);k=list(B[0]);assert len(k)==11
    x=[np.concatenate([b[i] for i in k[2:10]]) for b in B]
    e=lambda v:v.std(ddof=1)/len(v)**.5;y=[a[:,0]-a[:,1] for a in x]
    print(f'Covered wells, columns 1 to 8, {t}: makes {np.mean([a.mean() for a in y]):.3f} +- {(e(y[0])**2+e(y[1])**2)**.5/2:.3f}% luck out, {np.mean([a[:,0].mean() for a in x]):.3f}% plain; each {y[0].mean():.3f}, {y[1].mean():.3f}; says {w[:,:8].mean():.3f}%. Column 9 makes {np.mean([(b[k[10]][:,0]-b[k[10]][:,1]).mean() for b in B]):.3f}%, says {w[:,8].mean():.3f}%')
