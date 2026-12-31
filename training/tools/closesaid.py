"""What a network says of close pairs before any search, against what came. usage, from training/: closesaid.py FOLDER PROGRAM   FOLDER has pairs.txt and by.csv (tools/closepairs.py with BY=), PROGRAM is src/startfrom.c built"""
import subprocess,csv,os,sys,numpy as np
D=sys.argv[1]
P=[l.strip().split(',') for l in open(D+'/pairs.txt')]
open(D+'/b.txt','w').write(''.join(p[5]+'\n'+p[7]+'\n' for p in P))
R=''
o=subprocess.run([sys.argv[2],'play',R+'models/tetris-s16-24-16-64-left-wells-71.bin','1','1',D+'/x.bin'],stdin=open(D+'/b.txt'),env=dict(os.environ,PRICE='2768232886',HEAD=R+'results/app-players/left-wells/third-output.bin'),capture_output=True,text=True);assert not o.stderr,o.stderr
s=np.array(sorted(tuple(map(float,l.split(','))) for l in o.stdout.split()))
now=np.array([[int(p[4]),int(p[6])] for p in P],float)
q=s[:,2].reshape(-1,2)+now;F=s[:,4].reshape(-1,2)+now;r=s[:,3].reshape(-1,2)
B={r_['name']:r_ for r_ in csv.DictReader(open(D+'/by.csv'))}
for k in('plain','high','rare'):
  i=[j for j,p in enumerate(P) if p[0]==k];g=lambda c:np.array([float(B[P[j][1]][c]) for j in i])
  for nm,f,m,e in(('F',(F[:,0]-F[:,1])[i],g('diff'),g('error')),('q',(q[:,0]-q[:,1])[i],g('soon'),g('soon_error'))):
    d=m-f;print(k,nm,'measured less said: mean %.4f sd %.4f noise %.4f true %.4f | corr %.2f, said sd %.3f came sd %.3f'%(d.mean(),d.std(ddof=1),(e**2).mean()**.5,max(0,d.var(ddof=1)-(e**2).mean())**.5,np.corrcoef(m,f)[0,1],f.std(ddof=1),m.std(ddof=1)))
  for j,a,b,e in zip(i,(q[:,0]-q[:,1])[i],g('soon'),g('soon_error')):print(' ',P[j][1],'said %+.3f came %+.3f (%.3f) log risk %+.2f %+.2f now %d %d'%(a,b,e,r[j,0],r[j,1],*now[j]))
