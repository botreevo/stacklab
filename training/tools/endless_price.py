"""The price on dying at which an endless player makes a given Tetris rate with its search: endless_price.py OUT.csv MODEL PRICE SETTING [RATE] -> the last line is the price.
SETTING is tools/searchlives.py's, without a *FACTOR. 2 million pieces a try, on SEEDS (61). The rate falls about 8 points when the price goes up e times, so a try moves by that until one is above and one below, and then goes between them (a player with little training falls five times as fast). No life is estimated.
START: the factor of PRICE to try first (1.8, as a player that searches is safer than it thinks). NEAR (.2): how close in points is close enough. Environment for searchlives.py as usual.
PEAK=1: if no price gives that rate, a line "unreached,RATE" and then the price with the highest rate."""
import csv,os,subprocess,sys
from math import exp,log
out,model,price,setting=sys.argv[1:5];want=float(sys.argv[5]) if len(sys.argv)>5 else 40;near=float(os.environ.get('NEAR','.2'));f=float(os.environ.get('START','1.8'))
def rate(f,d=3):
    s=f'{setting}*{f:.{d}f}'
    if os.path.exists(out):os.rename(out,out+'.last')
    subprocess.run([sys.executable,os.path.dirname(os.path.abspath(__file__))+'/searchlives.py',out,model,price,s],env=dict(os.environ,ONLY='play',SEEDS=os.environ.get('SEEDS','61')),check=True,stdout=sys.stderr)
    r=float(list(csv.DictReader(open(out)))[-1]['tetris_rate_pct']);print(f'{s},{r}',flush=True);return r
def done(f,d=3):print(repr(float(price)*round(f,d)));sys.exit()
seen=[]
for _ in range(8):
    r=rate(f)
    if abs(r-want)<=near:done(f)
    seen.append((r,log(float(f'{f:.3f}'))));over=[x for x in seen if x[0]>want];under=[x for x in seen if x[0]<want]
    if over and under:
        (a,x),(b,y)=min(over),max(under);f=exp(x+(y-x)*(a-want)/(a-b))
    else:f*=min(2,max(.5,exp((r-want)/8.3)))
if os.environ.get('PEAK')!='1':sys.exit('no price found')
# PEAK=1: up to 16 more, and if no price gives that rate, the one with the highest rate (PLAN.md, "When no price gives a 40.4% Tetris rate")
at={x:r for r,x in seen};first=seen[0][1];far=log(64)+.01
def more(x):
    x=log(float(f'{exp(x):.5f}'));at[x]=rate(exp(x),5)
    if abs(at[x]-want)<=near:done(exp(x),5)
for _ in range(16):
    k=sorted(at);pair=[(x,y) for x,y in zip(k,k[1:]) if at[x]>want>at[y]];best=max(k,key=at.get)
    if pair:
        x,y=pair[-1];m=(at[x]-want)/(at[x]-at[y])
        if y-x<log(1.03):done(exp(x+(y-x)*m),5)
        more(x+(y-x)*min(.9,max(.1,m)))
    elif at[k[-1]]>want:
        if k[-1]-first>far:sys.exit('no price found: every one gives more')
        more(k[-1]+min(log(2),max(log(1.1),(at[k[-1]]-want)/8.3)))
    elif at[best]>want:sys.exit('no price found: the rate rises with the price') # more at a low price only is a pair, so this can't be
    elif best==k[-1] and best+log(2)-first<=far:more(best+log(2))
    elif best==k[0] and first-best+log(2)<=far:more(best-log(2))
    else:
        side=[x for x in(best-log(1.4),best+log(1.4)) if min(abs(x-y) for y in k)>log(1.15)]
        if not side:break
        more(side[0])
best=max(at,key=at.get)
if at[best]>want:sys.exit('no price found in 24 tries')
print(f'unreached,{at[best]}');done(exp(best),5)
