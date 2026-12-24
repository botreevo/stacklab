"""The price at which a player from tools/simple.sh looks at EVALS boards a move: simple_price.py DIR EVALS. Practice races of block 60; no score is read.
Boards a move go close to a power of the price, so each try reads the next one off a line through the two nearest in logs."""
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from math import exp,log
d,want=sys.argv[1],float(sys.argv[2]);cores=int(os.environ.get('CORES','4'));races=int(os.environ.get('PRICE_RACES','256'))
def part(a):
    price,i,j=a;e=dict(os.environ,PRUNE='99,.8',PRUNER_NET=d+'/pruner.net',ADAPT=d+'/table.txt',PRICE=f'{price:.8f}',RACES=f'{i}-{j}');e.pop('TIMES',None)
    t=subprocess.run([d+'/build/player','60','60',d+'/network.bin'],env=e,capture_output=True,text=True,check=True).stderr
    return float(re.search(r'([\d.]+) networks/move',t)[1]),int(re.search(r'(\d+) moves',t)[1])
def look(price):
    step=races//(2*cores);jobs=[(price,i,min(i+step,races)-1) for i in range(0,races,step)]
    with ThreadPoolExecutor(cores) as p:r=list(p.map(part,jobs))
    n=sum(a*m for a,m in r)/sum(m for _,m in r);print(f'{price:.8f} {n:.1f}',flush=True);return n
tried={log(p):log(look(p)) for p in (.00006,.00012)}
for _ in range(6):
    (a,x),(b,y)=sorted(tried.items(),key=lambda t:abs(t[1]-log(want)))[:2]
    if abs(x-log(want))<.005:break
    p=a+(log(want)-x)*(b-a)/(y-x) if x!=y else a;tried[p]=log(look(exp(p)))
else:sys.exit('no price found')
print(f'{exp(a):.8f}')
