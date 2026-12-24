"""Example boards from `goal differ`: python tools/win_moves_draw.py 'OUT/*.csv' out.png (START:PIECE or LEAD,N) ..."""
import csv,sys,glob,numpy as np,matplotlib;matplotlib.use('Agg');import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
from win_moves import grid
B={'I':['1111'],'O':['11','11'],'T':['111','010'],'S':['011','110'],'Z':['110','011'],'J':['111','001'],'L':['111','100']}
O={k:{tuple(map(tuple,np.rot90(np.array([list(map(int,r)) for r in v]),q))) for q in range(4)} for k,v in B.items()}
def places(b,after,cleared):
    out=[]
    for k,shapes in O.items():
        for s in shapes:
            s=np.array(s);h,w=s.shape
            for x in range(11-w):
                for y in range(21-h):
                    p=np.zeros((20,10),int);p[y:y+h,x:x+w]=s
                    if (p&b).any():continue
                    if y+h<20 and not (np.roll(p,1,0)&b).any():continue
                    f=b|p;full=f.all(1);
                    if full.sum()!=cleared:continue
                    if (np.vstack([np.zeros((full.sum(),10),int),f[~full]])==after).all():out.append((k,p,full))
    return out
R={}
for f in glob.glob(sys.argv[1]):
    for r in csv.DictReader(open(f)):
        if r['board']:R[int(r['start']),int(r['piece'])]=r
def solve(r):
    b=grid(r['board']);a=places(b,grid(r['landing']),int(r['cleared']));c=places(b,grid(r['other']),int(r['other_cleared']));ks={x[0] for x in a}&{x[0] for x in c}
    return b,[x for x in a if x[0] in ks],[x for x in c if x[0] in ks],ks
if __name__=='__main__':
    kind={}
    for r in list(R.values())[:400]:
        ks=solve(r)[3]
        if ks:kind[r['kind']]=kind.get(r['kind'],ks)&ks
    print(kind)
    ex=[]
    for a in sys.argv[3:]:
        if ':' in a:ex.append(tuple(map(int,a.split(':'))));continue
        lead,n=map(int,a.split(','));by={} # LEAD,N: the middle one of a deal's differing landings at that lead, from the first N deals with any, while the rival plays
        end={}
        for d,t in R:end[d]=max(end.get(d,0),t)
        for (d,t),r in R.items():
            if t<end[d] and r['rival']==R[d,end[d]]['rival']:continue # the rival has finished: its board no longer changes
            if int(r['tetrises'])-int(r['rival_tetrises'])==lead:by.setdefault(d,[]).append(t)
        ex+=[(d,sorted(by[d])[(len(by[d])-1)//2]) for d in sorted(by)[:n]]
    BG,CELL,PIECE,CLEAR,INK='#ffffff','#9aa3ad','#2563eb','#f59e0b','#1f2937'
    fig,ax=plt.subplots(len(ex),3,figsize=(7.4,4.9*len(ex)),gridspec_kw=dict(wspace=.12,hspace=.46))
    for i,e in enumerate(ex):
        r=R[e];b,a,c,_=solve(r);k=next(iter(kind[r['kind']]));a=[x for x in a if x[0]==k][0];c=[x for x in c if x[0]==k][0];print(e,k,r['cleared'],r['other_cleared'])
        l=int(r['tetrises'])-int(r['rival_tetrises']);st='level' if not l else '%d %s'%(abs(l),'ahead' if l>0 else 'behind')
        for j,(p,full,t) in enumerate(((None,None,'Board, and a%s %s'%('n' if k in 'ILSO' else '',k)),(a[1],a[2],'Playing to win'),(c[1],c[2],'Tetris player'))):
            A=ax[i,j];A.set_xlim(0,10);A.set_ylim(20,0);A.set_aspect('equal');A.set_xticks([]);A.set_yticks([])
            for s in A.spines.values():s.set_color('#4b5563')
            for y in range(20):
                if p is not None and full[y]:A.add_patch(Rectangle((0,y),10,1,color='#fde68a'))
                for x in range(10):
                    pc=p is not None and p[y,x]
                    if b[y,x] or pc:A.add_patch(Rectangle((x+.06,y+.06),.88,.88,color=PIECE if pc else CLEAR if p is not None and full[y] else CELL))
            if p is not None:
                n=int(full.sum());A.set_xlabel('%s\nchance to win %.1f%%'%('clears %d line%s'%(n,'s'*(n>1)) if n else 'clears nothing',100*float(r['chance' if j==1 else 'other_chance'])),color=INK,fontsize=12)
            else:
                m=[row for row in O[k] if len(row)<=len(row[0])][0];s=np.array(B[k]);
                for yy,row in enumerate(B[k]):
                    for xx,v in enumerate(row):
                        if v=='1':A.add_patch(Rectangle((3+xx+.06,1+yy+.06),.88,.88,color=PIECE))
                A.set_xlabel('%d lines left, rival %d'%(int(r['lines']),int(r['rival_lines'])),color=INK,fontsize=12)
            A.set_title(t,fontsize=12,color=INK)
        ax[i,0].text(0,-2.6,'%s in Tetrises (%s v %s)'%(st.capitalize(),r['tetrises'],r['rival_tetrises']),fontsize=14,fontweight='bold',color=INK)
    fig.text(.5,.11-.17/len(ex),'Blue: the piece. Orange: rows about to clear. Chance to win: the player\'s own forecast.',ha='center',fontsize=12,color=INK)
    fig.savefig(sys.argv[2],dpi=130,bbox_inches='tight',facecolor=BG)
