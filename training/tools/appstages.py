import csv,sys,numpy as np,collections,glob
W=sys.argv[1]; pre=sys.argv[2]
G={}
for f in sorted(glob.glob(W+'/'+pre+'[0-9].csv')):
    for r in csv.reader(open(f)):
        s,m,L,p,t,fin=map(int,r[:6]); cells=sum(bin(int(r[6][3*y:3*y+3],16)).count('1') for y in range(20)); G.setdefault(s,[(0,130,0,0,0,0)]).append((m,L,p,t,fin,cells))
print(len(G),'games')
B=[(101,130),(71,100),(41,70),(21,40),(11,20),(7,10),(5,6),(3,4),(1,2)]
A={b:collections.defaultdict(list) for b in B}
last=collections.Counter(); over=[]; tot=[];die=0;cellsEnd=[];lastL=[]
for s,g in G.items():
    end=g[-1]; T=end[0]; done=end[1]==0; 
    if not done: die+=1
    else:
        a,b=g[-2],end; last[(a[1],(b[2]-a[2]))]+=1; cellsEnd.append(b[5])
    per=collections.defaultdict(lambda:[0,0,0]); 
    for a,b in zip(g,g[1:]):
        L=a[1]
        for k in B:
            if k[0]<=L<=k[1]:
                n=max(1,min(340,(10*L+84-a[5])//4)); 
                if done: A[k]['err'].append(n-(T-a[0]))
                per[k][0]+=b[2]-a[2]; per[k][1]+=a[1]-b[1]; per[k][2]+=1
    for k in B:
        A[k]['pts'].append(per[k][0]); A[k]['lines'].append(per[k][1]); A[k]['pcs'].append(per[k][2])
    if not done:
        for k in B:
            if k[0]<=g[-2][1]<=k[1]: A[k]['dead'].append(1)
    tot.append(end[2])
n=len(G); print('points %.0f +- %.0f; died %.1f%%; cells at end %.1f'%(np.mean(tot),np.std(tot)/n**.5,100*die/n,np.mean(cellsEnd)))
print('stage  pts  lines pieces  pts/piece  died%  guess-actual mean sd')
for k in B:
    a=A[k]; e=np.array(a['err']); print(k,'%.0f %.1f %.1f %.1f  %.2f  %+.1f %.1f'%(np.mean(a['pts']),np.mean(a['lines']),np.mean(a['pcs']),np.sum(a['pts'])/np.sum(a['pcs']),100*len(a['dead'])/n,e.mean(),e.std()))
print('final clear: lines left before, points -> share'); 
c=collections.Counter(); 
for (L,p),v in last.items(): c[p]+=v
f=sum(last.values()); print({p:'%.1f%%'%(100*v/f) for p,v in c.most_common()})
for L in range(1,8): print(L,{p:v for (l,p),v in sorted(last.items()) if l==L})
