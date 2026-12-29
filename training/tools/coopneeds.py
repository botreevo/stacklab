"""The pieces still needed for 1 to 100 Tetrises, as strong play goes, from the last 64 sums of the co-op network. PLAN.md, "Co-op to a hundred Tetrises".
usage: python3 tools/coopneeds.py try HEADS,HEADS.. GAMES.csv DUMP [...]     how far off fits with so many numbers are on games left out, a fifth at a time
       python3 tools/coopneeds.py fit HEADS OUT.f64 GAMES.csv DUMP [...]     OUT.f64 is what src/coopfar.c reads
       python3 tools/coopneeds.py check FIT.f64 TABLE.csv NAME GAMES.csv DUMP [...]     by the Tetrises to go, one line each, with errors by games
GAMES.csv and DUMP are src/coopfar.c's or src/anyrace.c's. A top-out counts as starting again from an empty board with the same number to make, 15.2 pieces each and 8 more.
pieces = constant(to go) + the sum over the heads of share(to go) x (weights . sums + one more weight). The first head's share is 1 at every count, and the others' fall by half in 1, 3 and 9 Tetrises."""
import csv,sys
import numpy as np
KIND=np.dtype([('game','<i4'),('t','<i4'),('go','<i4'),('span','<i4'),('sum','<f4',64),('y','<f4'),('l','<f4')]);K=np.arange(101.)
SHARES=np.array([np.ones(101)]+[.5**((K-1)/h) for h in(1,3,9)]);FLAT=np.array([np.ones(101),K]+[.5**((K-1)/h) for h in(.5,1,2,4,8,16)])
def load(files):
    out=[];base=0
    for g,d in zip(files[::2],files[1::2]):
        r=[[int(x) for x in l[:3]] for l in csv.reader(open(g))];wide=len(open(g).readline().split(','))>10;g=np.array(r)
        if wide:g=g[:,[0,2,1]] # coopfar's order
        d=np.fromfile(d,KIND);i=np.searchsorted(g[:,0],d['game']);i=np.minimum(i,len(g)-1);ok=g[i,0]==d['game'];d,i=d[ok],i[ok];came=g[i,2]-d['t']+(g[i,1]==0)*(15.2*d['go']+8);out.append((d['sum'].astype('f8'),d['go'],came,i+base,g[i,1]==0));base+=len(g)
    return [np.concatenate(x) for x in zip(*out)]
def solve(x,k,y,H):
    A=np.concatenate([x*SHARES[h][k][:,None] for h in range(H)]+[FLAT[:,k].T],1);v=1/(6.+3*k);s=np.maximum(A.std(0),1e-9);s[64*H:]=1;Z=A/s;G=(Z.T*v)@Z;ridge=np.r_[np.full(64*H,1e-5*v.sum()),np.full(len(FLAT),1e-9*v.sum())];return np.linalg.solve(G+np.diag(ridge),Z.T@(v*y))/s
def said(a,x,k,H):return sum((x@a[64*h:64*h+64])*SHARES[h][k] for h in range(H))+a[64*H:]@FLAT[:,k]
def saved(name):
    f=np.fromfile(name,'<f8');H=int(f[0]);w=f[1:1+65*H].reshape(H,65);s=f[1+65*H:1+166*H].reshape(H,101);return lambda x,k:np.maximum(1,sum((x@w[h,:64]+w[h,64])*s[h][k] for h in range(H))+f[1+166*H:][k])
GROUPS=[(j,j) for j in range(1,11)]+[(11,20),(21,50),(51,100)]
def lines(p,k,y,g,dead):
    for lo,hi in GROUPS:
        m=(k>=lo)&(k<=hi)
        if not m.any():continue
        e=y[m]-p[m];_,i=np.unique(g[m],return_inverse=True);by=np.bincount(i,e);n=np.bincount(i);d=e.mean();yield lo,hi,m.sum(),len(n),p[m].mean(),y[m].mean(),d,np.sqrt(((by-d*n)**2).sum())/m.sum(),e.std(),np.corrcoef(p[m],y[m])[0,1],100*dead[m].mean()
def main():
    what=sys.argv[1]
    if what=='try':
        x,k,y,g,dead=load(sys.argv[3:]);print(len(k),'boards',g.max()+1,'games')
        for H in map(int,sys.argv[2].split(',')):
            p=np.zeros(len(k))
            for f in range(5):m=g%5==f;p[m]=said(solve(x[~m],k[~m],y[~m],H),x[m],k[m],H)
            print('heads',H,'miss by count',' '.join('%d:%.2f(%+.2f)'%(r[0],r[8],r[6]) for r in lines(np.maximum(1,p),k,y,g,dead)))
    elif what=='fit':
        H=int(sys.argv[2]);x,k,y,g,dead=load(sys.argv[4:]);a=solve(x,k,y,H);np.concatenate([[H],np.concatenate([np.r_[a[64*h:64*h+64],0] for h in range(H)]),SHARES[:H].ravel(),a[64*H:]@FLAT]).astype('<f8').tofile(sys.argv[3])
    else:
        x,k,y,g,dead=load(sys.argv[5:]);p=saved(sys.argv[2])(x,k);new=not __import__('os').path.exists(sys.argv[3]);f=open(sys.argv[3],'a');w=csv.writer(f,lineterminator='\n')
        if new:w.writerow('boards_from,to_go,boards,games,said,came,came_less_said,error,typical_miss,correlation,topped_out_pct,within_mark'.split(','))
        for lo,hi,n,G,s,c,d,e,m,r,t in lines(p,k,y,g,dead):row=[sys.argv[4],f'{lo}' if lo==hi else f'{lo} to {hi}',n,G,'%.1f'%s,'%.1f'%c,'%+.2f'%d,'%.2f'%e,'%.1f'%m,'%.2f'%r,'%.2f'%t,'yes' if abs(d)<=max(3,.02*c,3*e) else 'NO'];w.writerow(row);print(*row)
if __name__=='__main__':main()
