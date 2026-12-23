"""ten_headroom.py DIR OUT.csv : what src/tenheadroom.c measured, by pieces to come: PLAN.md, "Perfect tens: is there anything left to teach?"
DIR has g*.txt (mean chances of the games), boards.bin, shares.csv and r/*.csv. All gains are shares of the chance seen before the move, then of all tens.
With "check" as a third word: what both estimates would show if each landing's claim were off by a known amount, with the real boards, claims and noise."""
import numpy as np,glob,csv,sys,re
d,out=sys.argv[1:3];Z=np.fromfile(d+'/boards.bin',np.dtype([('rows','<u2',20),('left','u1'),('piece','u1'),('made','u1'),('pad','u1'),('game','<u4'),('seen','<f4')]))
P=np.mean([float(re.search(r'chance ([\d.e-]+)',open(f).read())[1]) for f in glob.glob(d+'/g*.txt')]);share={int(r['from']):float(r['seen_a_game']) for r in csv.DictReader(open(d+'/shares.csv'))}
done=sorted(int(f.split('/')[-1][:-4]) for f in glob.glob(d+'/r/*.csv'));R=np.concatenate([np.loadtxt(f'{d}/r/{i}.csv',delimiter=',',ndmin=2) for i in done]);idx=[j for i in done for j in range(i,min(i+20,len(Z)))]
grp=lambda i:(int(Z['left'][i])-1)//10
B={i:[] for i in idx}
for r in R:B[int(r[0])].append(r)
B={i:np.array(v) for i,v in B.items()}
beta={}
for g in range(10):
    q=[(v,Z['seen'][i]) for i,v in B.items() if len(v) and grp(i)==g];beta[g]=sum((v[:,14]/s**2).sum() for v,s in q)/sum((v[:,15]/s**2).sum() for v,s in q)
L=[];used={}
for i,v in B.items():
    s=float(Z['seen'][i]);g=grp(i)
    if len(v)<2:used[i]=None;continue
    c=int(np.argmax(v[:,5]));A=(v[:,9]-beta[g]*v[:,11])/s;C=(v[:,10]-beta[g]*v[:,12])/s;used[i]=(g,c,A,C,v[:,6]/s,v[:,7]/s,(v[c,9]+v[c,10])/2/s)
ids=[i for i in idx if used[i]];none=[i for i in idx if not used[i]]
def study(ids,none,sim,rng):
    X=[];Y=[];F=[];W=[] # gaps to the chosen landing
    for i in ids:
        g,c,A,C,seen,claim,_=used[i];o=np.arange(len(A))!=c;a=(A-A[c])[o];b=(C-C[c])[o];cl=(seen-seen[c])[o];X+=[*zip(cl,a)]+[*zip(cl,b)];Y+=[*b]+[*a];F+=[(i,g)]*(2*o.sum())
    X=np.array(X);Y=np.array(Y);G=np.array([f[1] for f in F])//5;I=np.array([f[0] for f in F])%5;wt={}
    for h in(0,1):
        for f in range(5):m=(G==h)&(I!=f);wt[h,f]=np.linalg.lstsq(X[m],Y[m],rcond=None)[0]
        m=G==h;wt[h]=np.linalg.lstsq(X[m][:,:1],Y[m],rcond=None)[0][0]
    res={}
    for g in range(10):
        k=[i for i in ids if used[i][0]==g];n=len(k)+sum(grp(i)==g for i in none)
        if not n:continue
        one=two=0.;ee=[];cc=[];lv=[];gaps=[]
        for i in k:
            _,c,A,C,seen,claim,_=used[i];lv.append((A[c]+C[c])/2);w=wt[g//5,i%5]
            for a,b in((A,C),(C,A)):
                p=w[0]*(seen-seen[c])+w[1]*(a-a[c]);p[c]=0;j=int(np.argmax(p));one+=(b[j]-b[c])/2
            o=np.arange(len(A))!=c;cl=wt[g//5]*(seen-seen[c])[o];ea=(A-A[c])[o]-cl;eb=(C-C[c])[o]-cl;ee.append((ea*eb).mean());gaps.append(cl)
            if len(ea)>1:M=np.outer(ea,eb);cc.append((M.sum()-np.trace(M))/(M.size-len(ea)))
        v=np.mean(ee);t=np.sqrt(max(v,0)/2)
        for x in gaps:z=t*rng.standard_normal((sim,len(x)+1));two+=np.maximum((x+z[:,1:]-z[:,:1]).max(1),0).mean()
        res[g]=np.array([one/n,two/n,v,np.mean(cc),np.mean(lv),n,len(k)])
    return res
if sys.argv[3:]==['check']:
    rng=np.random.default_rng(1);W={g:share[10*g+1]/P for g in range(10)};real=dict(used);size=np.bincount([grp(i) for i in idx]);q={0:[],1:[]}
    for i in ids:
        g,c,A,C,seen,*_=real[i];q[g//5]+=[*zip(seen-seen[c],((A-A[c])+(C-C[c]))/2)]
    sl={h:np.linalg.lstsq(np.array(v)[:,:1],np.array(v)[:,1],rcond=None)[0][0] for h,v in q.items()};w=csv.writer(open(out,'w'),lineterminator='\n')
    w.writerow('error_a_landing,true_gain,split_halves,sd,model,sd'.split(','))
    for t in(0,.03,.05,.07,.09,.11,.14):
        S=[]
        for _ in range(40):
            true=0.
            for i in ids:
                g,c,A,C,seen,claim,lv=real[i];n=len(A);o=np.arange(n)!=c;s0=(((A-A[c])-(C-C[c]))[o]**2).mean()**.5/2;T=sl[g//5]*seen+t*rng.standard_normal(n)
                true+=(T.max()-T[c])*W[g]/size[g]
                used[i]=(g,c,T+s0*rng.standard_normal(n),T+s0*rng.standard_normal(n),seen,claim,lv)
            r=study(ids,none,30,rng);S.append([true,*(sum(r[g][j]*W[g] for g in r) for j in(0,1))])
        S=100*np.array(S);w.writerow([t]+[f'{x:.1f}' for x in(S[:,0].mean(),S[:,1].mean(),S[:,1].std(),S[:,2].mean(),S[:,2].std())])
    print(end="");sys.exit()
rng=np.random.default_rng(1);res=study(ids,none,4000,rng);boot=[]
for _ in range(200):
    s=rng.choice(idx,len(idx));r=study([i for i in s if used[i]],[i for i in s if not used[i]],100,rng);boot.append(r)
G=[g for g in res if all(g in b for b in boot)];W=np.array([share[10*g+1]/P for g in G]);w=csv.writer(open(out,'w'),lineterminator='\n')
w.writerow('pieces_to_come,boards,with_a_choice,happens_over_says,error,error_of_gaps,cov_of_gaps,gain_a_move_split_halves,error,gain_a_move_model,error,of_all_tens_split,error,of_all_tens_model,error'.split(','))
S=np.array([[b[g] for g in G] for b in boot]);M=np.array([res[g] for g in G]);E=S.std(0)
for n,g in enumerate(G):w.writerow([f'{10*g+1}-{10*g+10}',int(M[n,5]),int(M[n,6])]+[f'{x:.4g}' for x in(M[n,4],E[n,4],np.sign(M[n,2])*abs(M[n,2])**.5,M[n,3],M[n,0],E[n,0],M[n,1],E[n,1],M[n,0]*W[n],E[n,0]*W[n],M[n,1]*W[n],E[n,1]*W[n])])
t=(M[:,:2]*W[:,None]).sum(0);bt=(S[:,:,:2]*W[None,:,None]).sum(1);print(end="");print('boards',len(idx),'betas',{g:round(float(b),2) for g,b in beta.items()})
print('perfect choices add, %% of all tens: split halves %.1f ± %.1f, model %.1f ± %.1f, mean %.1f ± %.1f'%(*[x for j in(0,1) for x in (100*t[j],100*bt[:,j].std())],100*t.mean(),100*bt.mean(1).std()))
