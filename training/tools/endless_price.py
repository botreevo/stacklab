"""The price on dying at which an endless player makes a given Tetris rate with its search: endless_price.py OUT.csv MODEL PRICE SETTING [RATE] -> the last line is the price.
SETTING is tools/searchlives.py's, without a *FACTOR. 2 million pieces a try, on SEEDS (61). The rate falls about 8 points when the price goes up e times, so a try moves by that until one is above and one below, and then goes between them (a player with little training falls five times as fast). No life is estimated.
START: the factor of PRICE to try first (1.8, as a player that searches is safer than it thinks). NEAR (.2): how close in points is close enough. Environment for searchlives.py as usual."""
import csv,os,subprocess,sys
from math import exp,log
out,model,price,setting=sys.argv[1:5];want=float(sys.argv[5]) if len(sys.argv)>5 else 40;near=float(os.environ.get('NEAR','.2'));f=float(os.environ.get('START','1.8'))
seen=[]
for _ in range(8):
    s=f'{setting}*{f:.3f}'
    if os.path.exists(out):os.rename(out,out+'.last')
    subprocess.run([sys.executable,os.path.dirname(os.path.abspath(__file__))+'/searchlives.py',out,model,price,s],env=dict(os.environ,ONLY='play',SEEDS=os.environ.get('SEEDS','61')),check=True,stdout=sys.stderr)
    r=float(list(csv.DictReader(open(out)))[-1]['tetris_rate_pct']);print(f'{s},{r}',flush=True)
    if abs(r-want)<=near:break
    seen.append((r,log(f)));over=[x for x in seen if x[0]>want];under=[x for x in seen if x[0]<want]
    if over and under:
        (a,x),(b,y)=min(over),max(under);f=exp(x+(y-x)*(a-want)/(a-b))
    else:f*=min(2,max(.5,exp((r-want)/8.3)))
else:sys.exit('no price found')
print(repr(float(price)*round(f,3)))
