# Reads tools/tenpair.sh's OUT:  python3 tools/tenpair.py OUT NEWCURVES.json RESULTS     from training/. RESULTS is a folder for tens.csv, wrecks.csv, hunts.csv
import sys,glob,csv,subprocess,numpy as np
O,C,R=sys.argv[1:4];P='app-luck/ten-both/curves.json'
def run(*a):return subprocess.run([sys.executable,*a],capture_output=True,text=True,check=True).stdout
t=run('tools/tensturdy.py',O,'77000000','60000','old','new');open(R+'/tens.csv','w').write(t);print(t)
# wrecks: column 4 (the average) is the leading candidate's pair, and the other pair's claims come from `says`. Both sorts of lots are put in one list with the new pair first
import gzip
rows=[]
for k in('careless','led'):
    for w in('new','old'):
        L=[l.strip().split(',') for l in open(f'{O}/{k}-by-{w}.lines')];o=np.fromfile(f'{O}/{k}-by-{w}.other','f4').reshape(-1,5)[:,0];assert len(o)==len(L)
        for l,x in zip(L,o):
            a,b=(l[6],f'{x:.6g}') if w=='new' else (f'{x:.6g}',l[6]);rows.append([l[0],l[1],a,b,'0','0','0','0']+l[8:12]+[l[12],w])
f=R+'/wrecks.csv.gz';h='kind,to_come,new_pair,present_pair,-,-,-,-,led_by_candidate,error,led_by_present_network,error,rows,candidate'
for name,on in(('all',lambda r:1),('new leading',lambda r:r[13]=='new'),('old leading',lambda r:r[13]=='old')):
    g=gzip.open(f if name=='all' else O+'/part.csv.gz','wt');g.write(h+'\n');[g.write(','.join(r)+'\n') for r in rows if on(r)];g.close()
    t=run('tools/tenwrecks.py','score','present','1.869',f if name=='all' else O+'/part.csv.gz','--',f'new=0:{C}',f'present=1:{P}');print(name);print(t);open(R+'/wrecks-'+name.replace(' ','-')+'.csv','w').write(t.split('\n',1)[1])
def hunts(w):return np.array(sorted((int(r['game']),float(r['chance']),int(r['fell'])) for p in glob.glob(f'{O}/hunts-{w}-*.csv') for r in csv.DictReader(open(p))))
a,b=hunts('new'),hunts('old');assert (a[:,0]==b[:,0]).all();out=['what,hunts,new_pair,present_pair,difference,se,errors']
for k in(30,45,60,80,100):
    x,y=((v[:,2]>0)&(v[:,2]<=k) for v in(a,b));d=x.astype(int)-y;e=d.std()*len(d)**.5;out.append(f'lost by {k},{len(d)},{x.sum()},{y.sum()},{d.sum()},{e:.1f},{d.sum()/e:.2f}')
d=100/12.25*(a[:,1]-b[:,1]);out.append(f'perfect tens %,{len(d)},{100/12.25*a[:,1].mean():.4f},{100/12.25*b[:,1].mean():.4f},{d.mean():.4f},{d.std()/len(d)**.5:.4f},{d.mean()/d.std()*len(d)**.5:.2f}');open(R+'/hunts.csv','w').write('\n'.join(out)+'\n');print('\n'.join(out))
