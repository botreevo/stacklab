#!/bin/bash
# PLAN.md, "Two tests on the recipe's gap at 340 pieces". Finished files are kept, so run any step again to carry on.
#   tools/gap340.sh OUT build    the programs, and a check that a recipe player repeats stored races, holes setting off
#   tools/gap340.sh OUT price    sets every price by the clock, nothing else running. No score is looked at
#   tools/gap340.sh OUT step     the network taught by the record network's search gets the recipe's playout step
#   tools/gap340.sh OUT races    blocks 0-31, 8,192 a player, with their luck. Prints no result
set -e; cd "$(dirname "$0")/.."; mkdir -p "$1/out"; export O=$(cd "$1" && pwd) M=$PWD/models; PY=${PYTHON:-python3}
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1"
S="$F -DEXPECT=1 -DTETRIS_ONLY=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 -DCOLF=0 -DRESIDUAL=0"
T=tetris-only-1-24000-avg3000; plain=$M/playouts/rows-2469936583-105600-playouts.bin
old(){ [ $1 = 20261224 ] && echo .00010645 || echo .00011350; } # the recipe players' own prices, set by the clock on 24 December
case $2 in
build)
 gcc $S src/race.c -lm -o "$O/race"; gcc $S -DMORE_ON_HOLES=1 src/race.c -lm -o "$O/holes"; gcc $F src/luck.c -lm -o "$O/luck"
 for s in 20261224 20261225; do f=whole-recipe-races; [ $s = 20261225 ] && f=second-seed; p=$(old $s)
  for b in race holes; do HOLES_FROM=1 HOLES_KEEP=.8 HOLES_PRICE=$p PRUNE=99,.8 PRICE=$p PRUNER_NET=$M/pruner/simple-$s-medium.net ADAPT=$M/adaptive/simple-$s-three-ahead.txt RACES=0-7 "$O/$b" 0 0 $M/playouts/simple-$s.bin 2>/dev/null | tail -n +2 | cut -d, -f1-8 > "$O/check"
   [ $(wc -l < "$O/check") = 8 ] && cmp "$O/check" <(zcat results/tetris-full/$f.csv.gz | grep '^finished,0,[0-7],' | cut -d, -f2-9) && echo "$s $b repeats its stored races"; done; done;;
step) tools/last_step.sh results/size-step/32809-2469936583.bin "$O/taught" "16 24 64";;
price)
 O=$O M=$M T=$T PLAIN=$plain "$PY" - <<'P'
import csv,io,os,subprocess,sys
from math import log
E=os.environ;O,M,T=E['O'],E['M'],E['T'];tp=f"{M}/adaptive/{T}-three-ahead.txt {M}/pruner/{T}-medium.net";jobs=[]
for s,p in(('20261224',.00010645),('20261225',.00011350)):
    q=f"{M}/adaptive/simple-{s}-three-ahead.txt {M}/pruner/simple-{s}-medium.net {M}/playouts/simple-{s}.bin";jobs.append((f'holes-{s}',f"base {O}/race {p:.8f} .8 {q}",'holes',q,p*1.43,{'HOLES_FROM':'1','HOLES_KEEP':'.9','HOLES_PRICE':f'{p:.8f}'}))
if os.path.exists(O+'/taught/network.bin'):jobs.append(('taught',f"base {O}/race .000058 .8 {tp} {E['PLAIN']}",'race',f"{tp} {O}/taught/network.bin",.000058,{}))
for n,base,prog,rest,p,env in jobs:
    if os.path.exists(f'{O}/{n}.price'):continue
    tried=[]
    while not tried or abs(tried[-1][1]-1)>.02:
        if len(tried)>7:sys.exit(n+': not within .02')
        if len(tried)==1:p*=tried[0][1]**1.6
        elif tried:
            (a,x),(b,y)=sorted(tried,key=lambda t:abs(log(t[1])))[:2];k=min(max(log(x/y)/log(a/b),-1.5),-.2);p=a*x**(-1/k)
        open(f'{O}/{n}.turns','w').write(f"{base}\n{n} {O}/{prog} {p:.8f} .8 {rest}\n")
        r=list(csv.DictReader(io.StringIO(subprocess.run([sys.executable,'tools/turns.py',f'{O}/{n}.turns','32','4','60'],env={**E,**env},capture_output=True,text=True,check=True).stdout)))
        tried.append((p,float(r[1]['ratio'])));print(f"{n},{p:.8f},{r[1]['us_a_move']},{r[0]['us_a_move']},{r[1]['ratio']},{r[1]['se']}",flush=True)
    open(f'{O}/{n}.price','w').write(f'{p:.8f}\n')
P
 ;;
races)
 one(){ n=$1 o=$O/out/$1-$2; [ -f $o-luck.csv ] && return; x=race T=tetris-only-1-24000-avg3000; export PRUNE=99,.8 PRUNER_NET=$M/pruner/$T-medium.net ADAPT=$M/adaptive/$T-three-ahead.txt
  case $n in taught) net=$O/taught/network.bin PRICE=$(cat $O/taught.price);; plain) net=$M/playouts/rows-2469936583-105600-playouts.bin PRICE=.000058;;
   holes-*) s=${n#holes-} x=holes; net=$M/playouts/simple-$s.bin PRICE=$(cat $O/$n.price); export HOLES_FROM=1 HOLES_KEEP=.9 HOLES_PRICE=.00010645 PRUNER_NET=$M/pruner/simple-$s-medium.net ADAPT=$M/adaptive/simple-$s-three-ahead.txt; [ $s = 20261225 ] && HOLES_PRICE=.00011350;; esac
  export PRICE; TIMES=$o.times $O/$x $2 $2 $net > $o.tmp 2> $o.err && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o-luck.tmp 2>> $o.err && [ $(wc -l < $o-luck.tmp) = 257 ] && rm $o.times && mv $o.tmp $o.csv && mv $o-luck.tmp $o-luck.csv; }; export -f one
 W="holes-20261224 holes-20261225"; [ -f $O/taught.price ] && W="$W taught plain"
 for b in {0..31}; do for n in $W; do echo $n $b; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1'; for n in $W; do echo "$n: $(ls $O/out/$n-*-luck.csv | wc -l) of 32 blocks"; done;;
*) sed -n 2,7p "$0"; exit 2;;
esac
