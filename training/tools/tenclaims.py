"""Do networks' claims drift above what happens? The mean chance each gives 20,000 held-out boards (results/tens/app-new/held-out-boards.csv), beside what deep90's games made from them, luck out. From training/.
  python3 tools/tenclaims.py SAYS NET...    SAYS: src/tensays.c built as in tools/luckswap.sh. NET is asked by its lower edge with the well on the right, unless it has prefixes of its own (x:l: for the left)"""
import sys,csv,subprocess,numpy as np,os
R=list(csv.DictReader(open('results/tens/app-new/held-out-boards.csv')));K=np.array([r['kind'] for r in R]);L=np.array([int(r['to_come']) for r in R]);y=np.array([float(r['made'])-1.25*float(r['luck']) for r in R])*100
q=''.join(r['to_come']+' '+' '.join(str(int(r['rows'][i:i+3],16)) for i in range(0,60,3))+'\n' for r in R)
print('%-34s'%'made',*['%s %.3f+-%.3f'%(k,y[K==k].mean(),y[K==k].std()/(K==k).sum()**.5) for k in ('strong','untidy')],'all %.3f+-%.3f'%(y.mean(),y.std()/len(y)**.5))
for n in sys.argv[2:]:
    o=subprocess.run([sys.argv[1],'x',('' if ':' in n else 'x:r:')+n],input=q,capture_output=True,text=True,check=True,env=dict(os.environ)|{"OWN":"1","CLAIMCAP":"1","TEN_TABLE":os.path.abspath("build/table10.bin")}).stdout.split();c=np.array([[float(x) for x in l.split(',')] for l in o])
    if len(c)!=len(R):sys.exit(f'{len(c)} lines, {c.shape}')
    if n==sys.argv[2]:print(c.shape,c[0],R[0])
    m=c.mean(1)*100 if c.shape[1]>1 else c[:,0]*100
    print('%-34s'%n[-34:],*['%s %.3f'%(k,m[K==k].mean()) for k in ('strong','untidy')],'all %.3f'%m.mean(),'by pieces to come',*['%d-%d %.2f'%(a,b,m[(L>=a)&(L<b)].mean()/y[(L>=a)&(L<b)].mean()) for a,b in((11,30),(30,50),(50,70),(70,101))])
