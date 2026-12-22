"""Race networks on every core and compare them on the same races.

usage: paired.py RACE OUT FIRST LAST NAME=MODEL [NAME=MODEL ...]
RACE is build/race. Blocks go to OUT/NAME-BLOCK.csv and finished ones are not run again, so the same
command resumes. Prints each player's mean and its paired difference from the first one named, with
standard errors over races. Not for blocks 100-115 unless a confirmation has been agreed.
"""
import csv,os,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
def block(race,out,name,model,j):
    path=f'{out}/{name}-{j}.csv'
    if not os.path.exists(path):
        with open(path+'.tmp','w') as f:subprocess.run([race,str(j),str(j),model],stdout=f,stderr=subprocess.DEVNULL,check=True)
        os.rename(path+'.tmp',path)
    rows=list(csv.DictReader(open(path)));assert len(rows)==256
    return [(int(r['points']),int(r['topped']),int(r['tetrises'])) for r in rows]
def run(race,out,blocks,players,workers=None):
    os.makedirs(out,exist_ok=True)
    with ThreadPoolExecutor(workers or os.cpu_count()) as pool:
        jobs={n:[pool.submit(block,race,out,n,m,j) for j in blocks] for n,m in players}
        return {n:np.array([r for f in v for r in f.result()],float) for n,v in jobs.items()}
def table(got):
    base=next(iter(got.values()))[:,0];lines=['name,races,points,se,diff,diff_se,topped,tetrises']
    for n,a in got.items():
        p=a[:,0];d=p-base;k=len(p)**.5
        lines.append(f'{n},{len(p)},{p.mean():.1f},{p.std(ddof=1)/k:.1f},{d.mean():.1f},{d.std(ddof=1)/k:.1f},{a[:,1].mean():.4f},{a[:,2].mean():.3f}')
    return '\n'.join(lines)
if __name__=='__main__':
    race,out,a,b=sys.argv[1:5];assert int(b)<100,'blocks 100 and up are reserved'
    print(table(run(os.path.abspath(race),out,range(int(a),int(b)+1),[x.split('=',1) for x in sys.argv[5:]])))
