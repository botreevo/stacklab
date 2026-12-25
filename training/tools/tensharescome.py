"""After tools/tenshares.py: what each search loses by pieces to come, and the split by them.   python3 tools/tensharescome.py SCORES..."""
import sys;sys.argv=['x','x']+sys.argv[1:]
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): from tenshares import *
al=np.ones(len(rows))
for nm,w in (('even',half*1.),('odd',(~half)*1.)):
  p=tuned(H,w,False);print(nm,[names[p[H==h][0]] for h in range(3)])
p=tuned(H,half*1.,False);v=gain(al,p);e=np.std([gain(d*1.,p) for d in draws]);print('all boards %.2f ms gain %.3f ± %.3f x%.2f = %.2f ± %.2f%%'%(time(al,p),v,e,scale(al),v*scale(al),e*scale(al)))
C=count.sum()
print('to come: share of moves; tens lost by each search; ms')
for lo,hi in ((12,20),(21,30),(31,45),(46,60),(61,80),(81,100)):
  i=(left>=lo)&(left<=hi);print(lo,hi,i.sum(),'moves %.0f%%'%(100*move[i].sum()/move.sum()),'loses',(100*89*(count[i,None]*loss[i]).sum(0)/C).round(2),'ms',np.average(ms[i],axis=0,weights=move[i]).round(1))
