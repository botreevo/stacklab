"""Does a setting's mistake recur at the other settings, on the same boards?
units_same.py GAMES MODELS LOOKS JUDGE FULL OUT.csv [SETTINGS SOURCES]
GAMES has N.moves (looks play); MODELS has N.bin, or N.land, a command that reads boards as looks land does; LOOKS is a looks build for goals networks (DROP=1);
JUDGE is the judge build; FULL the full-strength network. Boards: 3,000 random moments each from the
games of settings 1, 8 and 64, or of SOURCES. SETTINGS and SOURCES are names with commas. A mistake costs .05 Tetrises or more by full strength's judgement."""
import os,random,subprocess,sys,numpy as np
G,M,LOOKS,JUDGE,J,OUT=sys.argv[1:7];MORE=[x.split(',') for x in sys.argv[7:9]]
S=MORE[0] if MORE else [1,2,3,4,5,8,16,32,64]
r=random.Random(3);B=[]
for n in MORE[1] if MORE else (1,8,64):
    L=[l.split() for l in open(f'{G}/{n}.moves')];prev={}
    rows=[]
    for m in L:
        made=prev.get(m[0],0);prev[m[0]]=int(m[5]);rows.append((m[1],str(made),m[2],m[3]))
    B+=r.sample(rows,3000)
inp='\n'.join(' '.join(b) for b in B)+'\n';C={}
ps={n:subprocess.Popen(['bash',f'{M}/{n}.land'] if os.path.exists(f'{M}/{n}.land') else [LOOKS,'land','1',f'{M}/{n}.bin','0'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) for n in S}
from concurrent.futures import ThreadPoolExecutor
def go(n):
    o=ps[n].communicate(inp)[0].splitlines();c=[x.split()[0].split(':')[1] for x in o]
    q=subprocess.run([JUDGE,J,'cost'],input='\n'.join(f'{b[0]} {b[2]} {b[3]} {x}' for b,x in zip(B,c))+'\n',stdout=subprocess.PIPE,text=True).stdout.splitlines()
    return c,np.array([float(x.split()[1])>=.05 for x in q])
with ThreadPoolExecutor(4) as e:R=dict(zip(S,e.map(go,S)))
with open(OUT,'w') as f:
    f.write('of this setting\'s mistakes % where the other makes the very same move,'+','.join(map(str,S))+',mistakes % of moves\n')
    for a in S:
        w=R[a][1];x=np.array(R[a][0]);f.write(f'{a},'+','.join(f'{100*np.mean(x[w]==np.array(R[b][0])[w]):.0f}' for b in S)+f',{100*w.mean():.1f}\n')
