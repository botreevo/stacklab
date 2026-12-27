"""How many of the 20,000 held-out boards does a network claim more for than BELIEVE=1.5 lets a search believe?  python3 tools/tenover.py SAYS NET...   SAYS: src/tensays.c, built as in tools/luckswap.sh. The well on the right"""
import sys,csv,subprocess,numpy as np,os
R=list(csv.DictReader(open('results/tens/app-new/held-out-boards.csv')));K=np.array([r['kind'] for r in R]);L=np.array([int(r['to_come']) for r in R])
q='100'+' 0'*20+'\n'+''.join(r['to_come']+' '+' '.join(str(int(r['rows'][i:i+3],16)) for i in range(0,60,3))+'\n' for r in R)
at=[12,16,20,25,30,40,50,60,70,80,88,100];most=[.0096,.0061,.0050,.0040,.0038,.0028,.0022,.0017,.0013,.00103,.00082,.00063]
cap=12.25*np.exp(np.interp(L,at,np.log(most)))
for n in sys.argv[2:]:
    c=np.array([float(x) for x in subprocess.run([sys.argv[1],'x','x:r:'+n],input=q,capture_output=True,text=True,check=True,env=dict(os.environ)|{'OWN':'1','TEN_TABLE':os.path.abspath('build/table10.bin')}).stdout.split()]);e,c=c[0],c[1:];m=L>=12
    print(n[-28:],'empty %.2f%% (its limit at 1.5: %.2f%%)'%(100*e,150*12.25*most[-1]),'| over 1.5x: strong %.2f%% all %.2f%% | over 10x %.3f%% | highest share of the 1.0 mark %.2f'%(100*(c>1.5*cap)[m&(K=='strong')].mean(),100*(c>1.5*cap)[m].mean(),100*(c>10*cap)[m].mean(),(c/cap)[m].max()),'far out (80+): %.1f%%'%(100*(c>1.5*cap)[L>=80].mean()))
