"""gather.py NAME: joins this folder's races with their luck, and the opponents' from the first run, into results/tetris-full/NAME.csv.gz."""
import csv,gzip,os,sys
R='../../results/tetris-full/';C='side,block,race,points,topped,tetrises,lines,pieces,nes,luck'.split(',');out=[]
def get(n,b):
    A=list(csv.DictReader(open(f'out/{n}-{b}.csv')));L=list(csv.DictReader(open(f'out/{n}-{b}-luck.csv')));assert len(A)==len(L)==256
    for a,l in zip(A,L):assert all(a[k]==l[k] for k in('block','race','tetrises','points'));a['luck']=l['luck']
    return A
for s in('finished','borrowed','before'):
    for b in range(32):out+=[[s]+[r[k] for k in C[1:]] for r in get(s,b)]
for r in csv.DictReader(gzip.open(R+'whole-recipe-races.csv.gz','rt')):
    if r['side'] in('tetris-only-1','record-network'):out.append([r[c] for c in C])
to=R+sys.argv[1]+'.csv.gz';assert len(out)==5*8192 and not os.path.exists(to),to
with gzip.open(to,'wt',newline='') as f:w=csv.writer(f,lineterminator='\n');w.writerow(C);w.writerows(out)
print(len(out))
