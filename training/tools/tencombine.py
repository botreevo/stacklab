"""Which combination of networks should the app's chance go by? Candidates on the same boards, each with curves of its own fitted on the other half of the games (PLAN.md, "Which networks the app's chance goes by"). From training/.
  python3 tools/tencombine.py OUT.csv REF NAME,NAME... KIND=GAMES...     NAMEs are the endings of `tenrival says`' files beside each GAMES file; the score is over REF, in hundredths of a point per ten, with its error by game
Overhang boards: by the lower outer edge, a row with the outer two columns open and the second of them covered higher up."""
import sys,csv,glob,importlib.util,numpy as np
s=importlib.util.spec_from_file_location('t','tools/tenrefit.py');t=importlib.util.module_from_spec(s);s.loader.exec_module(t)
def overhang(b):
    out=np.zeros(len(b),bool)
    for a,c in((0,1),(9,8)):
        A=(b>>(9-a)&1)>0;B=(b>>(9-c)&1)>0;E=(b>>a&1)>0;top=lambda M:np.where(M.any(1),20-M.argmax(1),0);first=lambda M:M.argmax(1)
        mine=top(A)<=top(E);covered=(np.cumsum(B,1)>0)&~B;out|=mine&((covered&(np.cumsum(A,1)==0)).any(1))
    return out
if __name__=='__main__':
    ref=sys.argv[2];names=sys.argv[3].split(',');kinds=[a.split('=') for a in sys.argv[4:]];S={};W={}
    for k,p in kinds:
        S[k]={n:t.D(p,n) for n in names};w=[]
        for f in sorted(glob.glob(p+'*.'+ref)):
            o=f[:-len(ref)-1];c=np.fromfile(o+'.claims','f4').reshape(-1,3);w.append(overhang(np.fromfile(o+'.boards','u2').reshape(-1,20))[c[:,0]>=9])
        W[k]=np.concatenate(w)
    slope=t.slopes([S[k][ref] for k,_ in kinds]);P={k:{n:np.zeros(len(W[k])) for n in names} for k,_ in kinds}
    for n in names:
        for h in(0,1):
            c=t.curves([S[k][n] for k,_ in kinds],slope,np.concatenate([S[k][n].g%2==h for k,_ in kinds]))
            for k,_ in kinds:q=S[k][n].g%2!=h;P[k][n][q]=t.show(S[k][n],c)[q]
    rows=[]
    for k,_ in kinds:
        d=S[k][ref];y=d.less(slope)
        for part,m in(('all',W[k]>-1),('overhang',W[k]),('no overhang',~W[k]),('overhang over 20',W[k]&(d.n>20)),('to show 1% or more by '+ref,P[k][ref]>=.01)):
            if m.sum()<50 or y[m].sum()<=0:continue
            for n in names:
                r,z=t.off(P[k][n][m],y[m],d.g[m]);g,e=t.score(P[k][n][m],P[k][ref][m],y[m],d.g[m]);rows.append([k,part,n,int(m.sum()),len(np.unique(d.g[m])),'%.4f'%(100*y[m].mean()),'%.4f'%(100*P[k][n][m].mean()),'%.3f'%r,'%.3f'%z,'%.3f'%g,'%.3f'%e]);print(*rows[-1])
    w=csv.writer(open(sys.argv[1],'w'),lineterminator='\n');w.writerow('boards_from,part,claims,boards,games,happened_percent,shown_percent,happened_over_shown,se,score_over_reference,se'.split(','));w.writerows(rows)
