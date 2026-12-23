"""Where the fits of "Does repeating the step..." lose: on moves where some other good network differs from the best one, or where none does.
usage: python3 tools/again_why.py, in a folder with all.csv (every file of tools/again_test.sh, KIND-SEED put first) and c1 to c4
(`changes choose` by the four networks of tools/disagree_labels.sh, at the same boards with the best network's landing as the player's)."""
import csv,numpy as np,sys
R={}
for i in '1234':
    for r in csv.reader(open('c'+i)): R.setdefault((r[1],r[2],r[3],r[4]),set()).add(r[7])
names=['no rival differs','picks a rival landing','picks a third landing'];G={}
for r in csv.reader(open('all.csv')):
    k,s=r[0].split('-');race=int(r[2]);riv=R.get((r[2],r[3],r[4],r[5]))
    c=0 if riv is None else 1 if r[6] in riv else 2
    g=G.setdefault(k,np.zeros((3,1500,3)));g[c,race]+=[.5,(float(r[14])+float(r[15]))/4800,(float(r[16])+float(r[17]))/4800]
print('kind,moves,changes_a_race,after10,se10,after30,se30,points_a_change')
for k,g in G.items():
    for c in (0,1,2,None):
        x=g.sum(0) if c is None else g[c];m=x.mean(0);e=x.std(0,ddof=1)/1500**.5
        print(k,'all' if c is None else names[c],*('%.4f'%v for v in (m[0],m[1],e[1],m[2],e[2])),'%.1f'%(1200*m[2]/m[0]),sep=',')
