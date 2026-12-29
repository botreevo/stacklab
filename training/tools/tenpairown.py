"""Of the landings each taught pair likes on kept-out fitting boards, how many are proved lost? PLAN.md, "Mending the app's pair with played-out lessons".
  python3 tools/tenpairown.py RESULT.csv     reads the logs of tenpairasks (LOST=1), 32 parts of games a pair. E, Q: ten-ending-4 or ten-columns taught; C, S: ten-careless-1 or seed 912 taught. Errors by part."""
import glob,re,numpy as np,csv,sys
A='/home/user/turbostack/training/runs-ten/app/own/'
P=['today','search','EC1','EC2','ES1','ES2','QC1','QC2','QS1','QS2'];X={}
B=sorted({f.split('/')[-1][:-7] for f in glob.glob(A+'*.claims')});print(len(B))
for p in P:
    r=[]
    for b in B:
        t=open(A+p+'-'+b+'.log').read();r.append([int(re.search(r'(\d+) asked',t)[1]),int(re.search(r'(\d+) doubted',t)[1]),int(re.search(r'(\d+) boards',t)[1])])
    X[p]=np.array(r,float)
def ratio(x,k):
    return x[:,1].sum()/x[:,k].sum()
rows=[]
def out(name,x):
    t=X['today'];r=[]
    for k in(0,2):
        j=lambda i:ratio(np.delete(x,i,0),k)-ratio(np.delete(t,i%len(B),0),k) if len(x)==len(B) else ratio(np.delete(x,[i,i+len(B)],0),k)-ratio(np.delete(t,i,0),k)
        d=np.array([j(i) for i in range(len(B))]);n=len(B);r+=[ratio(x,k),ratio(x,k)-ratio(t,k),((n-1)/n*((d-d.mean())**2).sum())**.5]
    row=[name,int(x[:,1].sum()),int(x[:,0].sum()),int(x[:,2].sum())]+['%.6f'%v for v in r];rows.append(row);print(*row)
print('pair lost liked boards | lost/liked, less today, se | lost/board, less today, se')
for p in P:out(p,X[p])
for k in('EC','ES','QC','QS'):out(k,np.r_[X[k+'1'],X[k+'2']])
csv.writer(open(sys.argv[1],'w'),lineterminator='\n').writerows([['pair','proved_lost','liked','boards','lost_per_liked','less_today','se','lost_per_board','less_today','se']]+rows)
