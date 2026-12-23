"""How far off are a network's values, by how far ahead they were backed up? Against stored playouts of the same landings.
usage: targets.py VALUES (from src/targets.c, one line for each landing with a rival in the sample 'whole' of headroom-landings.csv.gz)
The error of a rival's gap to the chosen landing is what a straight line leaves, less the playouts' own noise. ± is over races."""
import csv,gzip,sys,numpy as np
R=[r for r in csv.DictReader(gzip.open('results/headroom-landings.csv.gz','rt')) if r['sample']=='whole' and int(r['rivals'])>0]
V=np.loadtxt(sys.argv[1],delimiter=',')+np.array([[float(r['move_points'])] for r in R]);assert len(V)==len(R)
first={};rows=[]
for i,r in enumerate(R):
    k=r['seed'],r['position']
    if r['candidate']=='0':first[k]=i
    else:rows.append((i,first[k]))
i,j=np.array(rows).T;G=V[i]-V[j];race=np.unique([R[a]['seed']+'-'+R[a]['race'] for a in i],return_inverse=True)[1];n=race.max()+1
names=['own','one ahead','two ahead','three ahead'];rng=np.random.default_rng(1)
W=np.r_[[np.ones(len(i))],[np.bincount(rng.integers(0,n,n),minlength=n)[race] for _ in range(2000)]]+1e-9
print(len(set((R[a]['seed'],R[a]['position']) for a in i)),'positions',len(i),'rivals',n,'races')
def err(g,y,s,w):
    mx,my=(w*g).sum()/w.sum(),(w*y).sum()/w.sum();b=(w*(g-mx)*(y-my)).sum()/(w*(g-mx)**2).sum();return (w*((y-my-b*(g-mx))**2-s**2)).sum()/w.sum(),b
print('pieces,values,error_points,error_variance,slope,variance_against_one_ahead,se')
for m in (3,10,30,100):
    y=np.array([float(R[a][f'gap_{m}']) for a in i]);s=np.array([float(R[a][f'gap_se_{m}']) for a in i])
    E=np.array([[err(G[:,d],y,s,w)[0] for d in range(4)] for w in W])
    for d in range(4):print(f'{m},{names[d]},{max(E[0,d],0)**.5:.1f},{E[0,d]:.0f},{err(G[:,d],y,s,W[0])[1]:.2f},{E[0,d]/E[0,1]:.3f},{(E[1:,d]/E[1:,1]).std():.3f}')
