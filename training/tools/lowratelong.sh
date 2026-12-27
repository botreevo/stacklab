#!/bin/bash
# The long run for low rates and its judging. Rules, marks and the order: PLAN.md, "The long run proposed for 15 to 64%". Needs its approval first.
#   lowratelong.sh train WORK                                 WORK/long/final-4-3600000000.bin, four cores, about 2.5 hours. Rerun the same line to carry on after any stop
#   lowratelong.sh gate  WORK                                 lives without search beside the start and the parent, about 45 minutes, into WORK/gate.txt
#   lowratelong.sh rate  WORK AIM PRICE DEEP STREAM           the Tetris rate over 2 million pieces, four cores. PRICE in points a life (1,200 times the Tetrises)
#   lowratelong.sh turns WORK AIM PRICE DEEP ROUNDS           time a move by turns with the reference on one core, all else idle
#   lowratelong.sh lives WORK AIM PRICE DEEP SEEDS            lives with search into WORK/lives-AIM.csv. Rerun to carry on
#   lowratelong.sh parent30 WORK SEEDS                        the parent's own lives at 30%, the one reference that isn't stored
# AIM is 40, 60, 64, 20 or 30. DEEP is the log risk above which it looks two ahead. NETWORK=file judges another network of the same kind
set -e; what=$1; mkdir -p "$2"; W=$(cd "$2" && pwd); shift 2; cd "$(dirname "$0")/.."; T=$PWD; M=$T/models/tetris-s24-36-24-96; NEW=${NETWORK:-$W/long/final-4-3600000000.bin}
UPDATES=${UPDATES:-50000} FALL=${FALL:-12500}; low=$T/models/pruner/endless-steady40-54-by-losses-1.net high=$T/models/pruner/larger-high-dial-3-by-losses-1.net
case $what in
train) exec 9>$W/lock; flock -n 9 || { echo "already running"; exit 1; }
 [ -x $W/build/selfprice ] || make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2 BUILD=$W/build CFLAGS="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DSWIFT=1 -DREBORN=1 -DDIAL=64 -DDIAL_LOW=1200*30. -DDIAL_HIGH=1200*1e8 -DDISCOUNT=.99 -DTHREADS=4 -DEXPECT=1 -fopenmp" $W/build/selfprice
 mkdir -p $W/long; cd $W/long; ls final-* 2>/dev/null && exit; echo "training from update $(tail -qn1 log-4.csv 2>/dev/null | cut -d, -f1), $(date -u +%H:%M)"
 LOSS=mean ADAPT=0 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none BANK_TURNS=1 RAMP=200 NEAR=.5,1e6,1e7 OMP_NUM_THREADS=${CORES:-4} OMP_WAIT_POLICY=passive \
  $W/build/selfprice run 4 $UPDATES $FALL 2500 3600000000 both:$M-every-rate-long.bin; ls final-*; exit;;
gate) export SEEDS=175,176,177,178; { python3 tools/nosearchlives.py $W/gate long $NEW; python3 tools/nosearchlives.py $W/gate start $M-every-rate-long.bin; python3 tools/nosearchlives.py $W/gate parent $M-steady40-61-long.bin parent; } | tee $W/gate.txt; exit;;
parent30) NETWORK=$M-steady40-61-long.bin PRICE=16446227067.43535 DEEP=-13 WHOLE=-10 PRUNER_NET=$low LEVELS=-13,-10,-7,-4 TIMES=10,20,20,20 tools/ratecurve.sh lives $W/parent30 $1; exit;; esac
aim=$1 price=$2 deep=$3; shift 3; H="NETWORK=$M-high-dial-1.bin PRUNER_NET=$high ABOVE=-99 DIAL=1 LOOK=.997" L="NETWORK=$M-steady40-61-long.bin PRUNER_NET=$low" # the references, at the settings of their stored lives
case $aim in # above which log risk the pruner is off, where replays start and stages end, replays a spell, the pruner, the reference
40) set -- $1 -10 -13,-10,-7,-4 10,20,20,20 $low; R="$L PRICE=7004157880.484232 DEEP=-12 WHOLE=-10";;
60) set -- $1 -6.5 -8.5,-7,-5.5,-3.5 10,20,10,10 $high; R="$H PRICE=25900000 DEEP=-7.7 WHOLE=-6.8";;
64) set -- $1 -5.7 -7.5,-6,-5,-3 10,20,10,10 $high; R="$H PRICE=4270000 DEEP=-6.7 WHOLE=-6";;
20) set -- $1 -12 -14,-11,-8,-4 10,20,10,10 $low; R="$L ABOVE=-99 PRICE=21800000000 DEEP=-12.2 WHOLE=-12";;
30) set -- $1 -10 -13,-10,-7,-4 10,20,20,20 $low; R="$L PRICE=16446227067.43535 DEEP=-13 WHOLE=-10";; *) echo "AIM is 40, 60, 64, 20 or 30"; exit 1;; esac
new="NETWORK=$NEW PRUNER_NET=$5 PRICE=$price DEEP=$deep WHOLE=$2 ABOVE=-99 DIAL=1 LOOK=.99 LOW=30. HIGH=1e8"
case $what in
rate) env $new tools/ratecurve.sh rate $W/new $1 500000;;
lives) env $new LEVELS=$3 TIMES=$4 tools/ratecurve.sh lives $W/lives-$aim $1; cp $W/lives-$aim/lives.csv $W/lives-$aim.csv;;
turns) f=$W/turns-$aim-$deep.csv; n=$(cat $f 2>/dev/null | wc -l); for i in $(seq $1); do s=$((6400000+n+i)); a="$new" d=new; b="$R" e=reference; [ $(((n/2+i)%2)) = 0 ] && { a="$R" d=reference b="$new" e=new; }
  for x in "$d $a" "$e $b"; do set -- $x; k=$1; shift; o=$(env $* taskset -c 3 tools/ratecurve.sh time $W/t-$k $s 100000); echo "$k,$o" >> $f; done; done
 python3 - $f <<'P'
import csv, sys, math
r = list(csv.reader(open(sys.argv[1]))); t = [[float(x[9]) for x in r if x[0] == k] for k in ('new', 'reference')]; q = [math.log(a / b) for a, b in zip(*t)]; m = sum(q) / len(q)
print(f'{len(q)} rounds: new {sum(t[0]) / len(q):.1f} us, reference {sum(t[1]) / len(q):.1f}, ratio {math.exp(m):.3f} +- {math.sqrt(sum((x - m) ** 2 for x in q) / max(1, len(q) - 1) / len(q)):.3f}')
P
 ;; esac
