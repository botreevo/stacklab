"""Covered wells: each pair of networks against ten-candidate-1 on the same 20,000 deals, luck out, and what they say and make on the covered boards. usage: from training/, coveredpairs.py COV   (COV: coveredwells.sh's work folder)"""
import sys,os,csv,numpy as np
C=sys.argv[1];sys.argv=['x',C+'/ref/games','50000000','20000','lesson-903','net-918'];os.environ['ERRORS']='1'
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):exec(open('tools/tensturdy.py').read())
D={n:load(n) for n in ('lesson-903','net-918','net-928','net-912','net-922')}
def adj(c,l):return less(c,l)
def out(name,c,l):
    d=adj(c,l);print(name,'%.4f +- %.4f (one error), %.2f errors; %.2f%% of today +- %.2f (95%%)'%(d.mean(),d.std(ddof=1)/len(d)**.5,d.mean()/(d.std(ddof=1)/len(d)**.5),100*d.mean()/1.3147,196*d.std(ddof=1)/len(d)**.5/1.3147))
b=D['lesson-903']
def pair(p,q):return (D[p][0]+D[q][0])/2,np.c_[D[p][1],D[q][1]]
A,H=pair('net-918','net-928'),pair('net-912','net-922')
out('eighth less today',A[0]-b[0],np.c_[A[1],b[1]]);out('half less today',H[0]-b[0],np.c_[H[1],b[1]]);out('eighth less half',A[0]-H[0],np.c_[A[1],H[1]])
for p in (('918','928'),('912','922')):
    w=np.array([[float(l.split(',')[2]) for l in open(f'{C}/say-{s}.txt') if l.startswith('tidy')] for s in p]);print(p,'says, tidy 1-8 %.3f, tidy 9 %.3f'%(w[:,:8].mean(),w[:,8].mean()), 'by column',w.mean(0).round(3))
