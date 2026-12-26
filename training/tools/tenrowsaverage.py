"""Rows only 7 and 8 played as one against each alone (PLAN.md): python3 tools/tenrowsaverage.py OUT   from tools/tentime.sh's files d1, rows7h10, rows8h10 and avg78, 20,000 deals from 50,000,000, luck out"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));a=sys.argv[1];sys.argv=['x',a,'50000000','20000']
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): import tentime as T
G={n:T.load(n)[:,:2] for n in ('d1','rows7h10','rows8h10','avg78')};m=(G['rows7h10']+G['rows8h10'])/2;b=T.s(T.less(*m.T))[0]
print('what,points,se,errors,percent,se')
for w,x in (('average less mean of the two',G['avg78']-m),('average less rows 7',G['avg78']-G['rows7h10']),('average less rows 8',G['avg78']-G['rows8h10']),('rows 8 less rows 7',G['rows8h10']-G['rows7h10']),('average less d1',G['avg78']-G['d1']),('mean of the two less d1',m-G['d1'])):
    d,e=T.s(T.less(*x.T));print(w,*('%.4g'%v for v in(d,e,d/e,100*d/b,100*e/b)),sep=',')
