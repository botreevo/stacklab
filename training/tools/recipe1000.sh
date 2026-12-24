#!/bin/bash
# Players from tools/simple.sh in races of 1,000 pieces against the record player there, in equal time a move. PLAN.md, "The simplest from-scratch player for 1,000 pieces".
#   tools/recipe1000.sh OUT build              the programs, and a check that the record player repeats a stored race
#   tools/recipe1000.sh OUT price NAME PLAN DIR   sets NAME's price of a look by the clock (nothing else running). PLAN is how far its network plans, 340 or 1000; DIR has network.bin, pruner.net and table.txt
#   tools/recipe1000.sh OUT races NAME...      blocks 700-715, 4,096 races a player, with their luck; carries on when run again. It prints no result
# The recipe's players keep .95 of the pruner's odds. The record player's races on these blocks are stored in results/confirmation-1000-holes-pruner.
set -e; cd "$(dirname "$0")/.."; mkdir -p "$1/out"; O=$(cd "$1" && pwd); step=$2; shift 2; export O M=$PWD/models; T=tetris-only-1-24000-avg3000
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DRACE_H=1000"
S="$F -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DMEMO=18"
record=$M/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin; export LATER_WORTH=44 HOLES_FROM=1 HOLES_KEEP=.92 HOLES_PRICE=.0001 # read by the record's program only
case $step in
build)
 gcc $S -DCAP=340 -DSWIFT=2 -DWAYS=2048 -DLATER=1 -DMORE_ON_HOLES=1 src/race.c -lm -o "$O/record"
 for p in 340 1000; do gcc $S -DCAP=$p -DSWIFT=1 -DWAYS=1024 -DCOLF=0 -DRESIDUAL=0 src/race.c -lm -o "$O/plan$p"; done
 gcc $F -DCAP=340 -DSWIFT=1 src/luck.c -lm -o "$O/luck"
 PRUNE=99,.7018 PRICE=.0004 PRUNER_NET=$M/pruner/tetris-only-1-by-losses-1-medium.net ADAPT=$M/adaptive/$T-three-ahead.txt RACES=0-0 "$O/record" 700 700 $record 2>/dev/null | tail -1 | cut -d, -f1-8 > "$O/check"
 [ "$(cat "$O/check")" = "$(zcat results/confirmation-1000-holes-pruner/races.csv.gz | grep '^new record,700,0,' | cut -d, -f2-9)" ] && echo "repeats the stored race" || { echo "DIFFERS from the stored race"; exit 1; };;
price)
 name=$1 plan=$2 dir=$(cd "$3" && pwd); echo "$plan $dir" > "$O/$name.player"
 O=$O NAME=$name PLAN=$plan DIR=$dir RECORD=$record T=$T "${PYTHON:-python3}" - <<'P'
import csv,io,os,subprocess,sys
from math import log
E=os.environ;O,n,M,T=E['O'],E['NAME'],E['M'],E['T'];tried=[]
def ratio(p):
    f=f'{O}/{n}.turns'
    open(f,'w').write(f"record {O}/record .0004 .7018 {M}/adaptive/{T}-three-ahead.txt {M}/pruner/tetris-only-1-by-losses-1-medium.net {E['RECORD']}\n{n} {O}/plan{E['PLAN']} {p:.8f} .95 {E['DIR']}/table.txt {E['DIR']}/pruner.net {E['DIR']}/network.bin\n")
    r=list(csv.DictReader(io.StringIO(subprocess.run([sys.executable,'tools/turns.py',f,'32','4','60'],capture_output=True,text=True,check=True).stdout)))
    x=float(r[1]['ratio']);tried.append((p,x));print(f"{n},{p:.8f},{r[1]['us_a_move']},{r[0]['us_a_move']},{x},{r[1]['se']}",flush=True);return x
known=[float(open(f'{O}/{f}').read()) for f in sorted(os.listdir(O)) if f.endswith('.price')];p=known[-1] if known else .0004 # the players are alike, so start from the last one's
while abs(ratio(p)-1)>.02:
    if len(tried)>7:sys.exit('not within .02')
    if len(tried)==1:p*=tried[0][1]**2.2
    else:
        (a,x),(b,y)=sorted(tried,key=lambda t:abs(log(t[1])))[:2];k=min(max(log(x/y)/log(a/b),-1),-.2);p=a*x**(-1/k)
open(f'{O}/{n}.price','w').write(f'{p:.8f}\n')
P
 ;;
races)
 one(){ o=$O/out/$1-$2; [ -f $o-luck.csv ] && return; read plan dir < $O/$1.player
  PRUNE=99,.95 PRUNER_NET=$dir/pruner.net ADAPT=$dir/table.txt PRICE=$(cat $O/$1.price) TIMES=$o.times $O/plan$plan $2 $2 $dir/network.bin > $o.tmp 2> $o.err && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o-luck.tmp 2>> $o.err && [ $(wc -l < $o-luck.tmp) = 257 ] && rm $o.times && mv $o.tmp $o.csv && mv $o-luck.tmp $o-luck.csv; }; export -f one
 for b in {700..715}; do for n; do echo $n $b; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1'; for n; do echo "$n: $(ls "$O"/out/$n-*-luck.csv | wc -l) of 16 blocks"; done;;
*) sed -n 2,6p "$0"; exit 2;;
esac
