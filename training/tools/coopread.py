"""Reads src/coopfar.c's games for PLAN.md, "Co-op to a hundred Tetrises".
python3 tools/coopread.py players OUT.csv DIR     DIR/NAME-*.csv: long, cheap, packed (to 100, with the piece of each 15th, 25th, 50th), swiftG, changeG
python3 tools/coopread.py luck OUT.csv DIR        DIR/GOAL-A_B-*.csv
python3 tools/coopread.py jumps OUT.csv DIR       DIR/jLEVEL-*, dLEVEL-*"""
import csv,glob,os,sys
import numpy as np
what,out,D=sys.argv[1:4];rows=[]
def load(p):
    a=[np.loadtxt(f,delimiter=',',ndmin=2) for f in sorted(glob.glob(p)) if os.path.getsize(f)]
    if not a:return None
    a=np.concatenate(a);return a[np.argsort(a[:,0])]
se=lambda v:v.std()/max(1,len(v))**.5
def done(name,goal,won,pieces): # pieces: all that were placed
    n=len(won);r=pieces.sum()/won.sum();e=np.sqrt(((pieces-r*won)**2).sum())/won.sum();rows.append([name,goal,n,'%.2f'%(100*won.mean()),'%.2f'%(100*max(se(won),1/n if won.all() else 0)),'%.1f'%pieces[won].mean(),'%.1f'%se(pieces[won]),'%.1f'%r,'%.1f'%e])
if what=='players':
    head='player,goal,games,finished_pct,error,pieces_when_finished,error,pieces_played_per_game_finished,error'
    for goal in(15,25,50,100):
        for name in('long','cheap','packed'):
            a=load(f'{D}/{name}-*.csv')
            if a is None:continue
            m=a[:,1] if goal==100 else a[:,{15:5,25:6,50:7}[goal]];won=a[:,2]==1 if goal==100 else m>0;done(name,goal,won,np.where(won,m,a[:,1]))
        for name in('swift','change'):
            a=load(f'{D}/{name}{goal}-*.csv')
            if a is not None:done(name,goal,*((a[:,1]==1,a[:,2]) if name=='swift' else (a[:,2]==1,a[:,1])))
    a,b=load(f'{D}/long-*.csv'),load(f'{D}/packed-*.csv')
    if b is not None:a=a[np.isin(a[:,0],b[:,0])];both=(a[:,2]==1)&(b[:,2]==1);d=(b-a)[both,1];print('packed less long, same games: pieces %+.1f ± %.1f of %.0f; finished %d and %d of %d; %d games the same'%(d.mean(),se(d),a[both,1].mean(),b[:,2].sum(),a[:,2].sum(),len(a),(a[:,1]==b[:,1]).sum()))
elif what=='luck':
    head='goal,level_a,level_b,games,finished_pct,pieces_when_finished,error,push_spent_pct_a,push_spent_pct_b,most_over_budget,deals_checked_again'
    for goal in(15,25,50,100):
        for l in('-5_-5','0_0','2_2','5_5','10_10','10_-5'):
            a=load(f'{D}/{goal}-{l}-*.csv')
            if a is None:continue
            A,B=map(float,l.split('_'));w=a[:,2]==1;s=lambda j,L:'%.1f'%(100*a[:,j+1].sum()/(a[:,j].sum()*(.0425*L)**2)) if L else '';same=[open(f).read().split()[0] for f in glob.glob(f'{D}/{goal}-{l}-*.same') if os.path.getsize(f)]
            rows.append([goal,int(A),int(B),len(a),'%.1f'%(100*w.mean()),'%.1f'%a[w,1].mean() if w.any() else '','%.1f'%se(a[w,1]) if w.any() else '',s(8,A),s(12,B),'%.1e'%max(a[:,11].max(),a[:,15].max(),0),sum(map(int,same))])
else:
    head='level,to_go,deals,mean_push_as_share_of_level,error_by_game,x_size,x_moves_one_fewer_to_go,share'
    for L in(-5,2,5,10):
        d,j=load(f'{D}/d{L}-*'),load(f'{D}/j{L}-*')
        for k in range(1,31):
            m=d[:,2]==k;p=d[m,5]/(.0425*L)**2;g=np.unique(d[m,0],return_inverse=True)[1];by=np.bincount(g,p-p.mean());q=j[:,0]==k+1
            rows.append([L,k,m.sum(),'%.3f'%p.mean(),'%.3f'%(np.sqrt((by**2).sum())/m.sum()),'%.3f'%j[q,4].mean(),'%.4f'%j[q,3].mean(),'%.3f'%(j[q,3].mean()/j[q,4].mean())])
csv.writer(open(out,'w'),lineterminator='\n').writerows([head.split(',')]+rows);print(head)
for r in rows:print(*r)
