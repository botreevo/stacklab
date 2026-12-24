"""What playing to win does differently on the same boards, from `goal differ`: python tools/win_moves.py 'OUT/*.csv'
Holes, height and the rest are means over the moves where the two differ, this player less the Tetris player."""
import csv,glob,sys,numpy as np
def rows(h):return [int(h[3*i:3*i+3],16) for i in range(20)]
def grid(h):return np.array([[r>>(9-j)&1 for j in range(10)] for r in rows(h)])
def holes(g):
    c=np.cumsum(g,0)>0;return int((c&(g==0)).sum())
def heights(g):return np.where(g.any(0),20-g.argmax(0),0)
def feats(g):
    h=heights(g);return [holes(g),h.max(),h[:9].mean(),np.abs(np.diff(h[:9])).sum(),int(g[:,9].sum()>0 and h[9]>0), ready(g)]
def ready(g): # full but for the last column, with that column open: rows of a Tetris ready
    h=heights(g);n=0
    for y in range(19-h[9],-1,-1):
        if g[y,:9].all():n+=1
        else:break
    return n
if __name__=='__main__':
    P={}
    for f in glob.glob(sys.argv[1]):
        for r in csv.DictReader(open(f)):
            l=int(r['tetrises'])-int(r['rival_tetrises']);g='behind' if l<0 else 'ahead' if l>0 else 'level'
            P.setdefault(g,[]).append(r)
    for g in('behind','level','ahead'):
        R=P[g];n=len(R);D=[r for r in R if r['board']];d=len(D)
        print(g,'moves',n,'differ %.1f%%'%(100*d/n))
        I=lambda k:np.array([int(r[k]) for r in D])
        a,b=I('cleared'),I('other_cleared')
        print('  per 1000 moves, this v other: '+', '.join('%d lines %.2f v %.2f'%(k,1000*(a==k).sum()/n,1000*(b==k).sum()/n) for k in range(1,5)),'| lines when differ %.3f v %.3f'%(a.mean(),b.mean()))
        burn=lambda v:((v>0)&(v<4)).mean()*100
        print('  burns among differing %.1f%% v %.1f%%'%(burn(a),burn(b)),'dead %d v %d'%(I('dead').sum(),I('other_dead').sum()))
        A=np.array([feats(grid(r['landing'])) for r in D],float);B=np.array([feats(grid(r['other'])) for r in D],float);E=A-B
        for j,nm in enumerate(('holes','top','mean height','roughness','well covered','rows ready')):print('  %-13s %+.3f +- %.3f  (%.2f v %.2f)'%(nm,E[:,j].mean(),E[:,j].std()/d**.5,A[:,j].mean(),B[:,j].mean()))
        same=(a==b);print('  same lines cleared %.0f%%'%(100*same.mean()),' chance gain %.4f'%np.mean([float(r['chance'])-float(r['other_chance']) for r in D]))
