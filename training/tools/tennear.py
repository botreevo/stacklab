"""python3 tools/tennear.py OUT.csv NEAR GAMES     Which way of choosing between near ties makes more perfect tens? PLAN.md, "Do short playouts on near ties make more perfect tens?"
NEAR: a directory with src/tennear.c's files, FROM-FILE.csv, 24 short playouts and 12 judging ones a landing. GAMES: where the .claims files are, 1,000 games each.
A landing scores a x its playouts' mean over the tie's + b x ln(its value three ahead). a and b are fitted on the files of one half and used on the other. Gains over today's choice, in % of all tens; errors by game."""
import csv,glob,re,sys
import numpy as np
out,near,games=sys.argv[1:4];Tens,Q,J=1.102,24,12;Stretch={12:'12 to 24',25:'25 to 49',50:'50 to 100'}
T=[];files={a:0 for a in Stretch}
for f in sorted(glob.glob(f'{near}/*-*.csv')):
    a,i=map(int,re.findall(r'(\d+)-(\d+)\.csv',f)[0]);L=open(f).read().split('\n')
    if not L[-2].startswith('all,'):sys.exit(f'{f} is cut short')
    files[a]+=1;left=np.fromfile(f'{games}/t-{i}.claims',np.float32).reshape(-1,3)[:,0];game=np.cumsum(np.r_[0,np.diff(left)>0])
    for l in L[:-2]:
        x=np.array(l.split(','),float);k=int(x[5]);y=x[6:-3].reshape(k,4+2*Q+2*J);q=(y[:,4:4+2*Q:2]-y[:,5:4+2*Q:2]);m=(y[:,4+2*Q::2]-y[:,5+2*Q::2]).mean(1)
        if y[:,2].max()<=0:continue
        T.append(dict(a=a,half=i%2,game=(i,int(game[int(x[1])-1])),take=x[3],three=y[:,2],wide=y[:,3],q={n:q[:,:n].mean(1) for n in(8,16,24)},m=m,secs=x[-3:]))
lg=lambda v:np.log(np.maximum(v,1e-9)/max(v.max(),1e-9))
def parts(t,way): # what is weighed, a column each
    c=[]
    for w in way:
        if w in(8,16,24):v=t['q'][w];c.append(np.clip(v/max(v.mean(),1e-12)-1,-.5,.5))
        else:c.append(np.clip(lg(t[w]),-.5,.5))
    return np.array(c).T
def fit(S,way):
    A=np.zeros((len(way),)*2);B=np.zeros(len(way))
    for t in S:
        X=parts(t,way);s=t['three'].mean()*12.25/1e5;y=t['m']/s;w=s/t['take']/files[t['a']] # the scale is the search's, never the judge's, so the judge's noise can't pick its own weight
        X=X-X.mean(0);y=y-y.mean();A+=w*X.T@X;B+=w*X.T@y
    return np.linalg.solve(A+1e-12*np.eye(len(way)),B)
def gain(S,picks): # % of all tens
    g={};n=0;big=[]
    for t,p in zip(S,picks):
        d=500*(t['m'][p]-t['m'][int(np.argmax(t['three']))])/t['take']/(1000*files[t['a']])/(Tens/100);n+=p!=int(np.argmax(t['three']));g[t['game']]=g.get(t['game'],0)+d
    v=np.array(list(g.values()));return v.sum(),(v**2).sum()**.5,100*n/max(len(S),1),100*np.sort(v**2)[::-1][:10].sum()/max((v**2).sum(),1e-30)
Ways={'8 playouts':(8,'three'),'16 playouts':(16,'three'),'24 playouts':(24,'three'),'wider third piece, weighed':('wide','three'),'24 playouts and the wider third piece':(24,'wide','three')}
w=csv.writer(open(out,'w'),lineterminator='\n');w.writerow('way,stretch,near_ties,weight_first,weight_second,weight_third,gain_percent_of_tens,se,changed_percent,ten_largest_share_of_variance'.split(','))
def show(name,where,S,picks,b):
    r=gain(S,picks);row=[name,where,len(S),*['%.3f'%x for x in b],*['']*(3-len(b)),*['%.2f'%x for x in r]];w.writerow(row);print(*row,sep=' | ')
for name,way in Ways.items():
    b=[fit([t for t in T if t['half']!=h],way) for h in(0,1)];every=fit(T,way);pick=[int(np.argmax(parts(t,way)@b[t['half']])) for t in T];show(name,'all',T,pick,every);print('   halves',*[np.round(x,3) for x in b])
    for a in Stretch:S=[(t,p) for t,p in zip(T,pick) if t['a']==a];show(name,Stretch[a],[t for t,_ in S],[p for _,p in S],[])
    own={(a,h):fit([t for t in T if t['a']==a and t['half']!=h],way) for a in Stretch for h in(0,1)};show(name,'all, weights by stretch',T,[int(np.argmax(parts(t,way)@own[t['a'],t['half']])) for t in T],[])
show('wider third piece alone','all',T,[int(np.argmax(t['wide'])) for t in T],[])
for a in Stretch:print(Stretch[a],files[a],'files, fits',*[(n,np.round(fit([t for t in T if t['a']==a],x),2)) for n,x in Ways.items()])
print('ms a landing: three ahead, wider, one playout',np.round(1e3*np.mean([t['secs'] for t in T],0),2))
