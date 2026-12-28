#!/bin/bash
# One network for every Tetris rate at the app's size (16/24/16/64, 51,898 weights). The plan and marks: PLAN.md, "One network for every rate at the app's size"
#   everysmall.sh train WORK SEED            the first leg and its check, the long leg with a check half way, and the end's check. Rerun the same line to carry on after any stop
#   everysmall.sh refs  WORK                 the two references without search
# WORK/SEED/checks.txt gets every life. WORK/SEED/stopped says why, if a check failed. CORES (4)
set -e; what=$1; mkdir -p "$2"; W=$(cd "$2" && pwd); seed=$3; cd "$(dirname "$0")/.."; T=$PWD; M=$T/models; export SMALL=1 SEEDS=175,176,177,178
START=${START:-$M/tetris-s16-24-16-64-steady40-61-further.bin}
check(){ [ -e $1/$2.checked ] || { python3 tools/nosearchlives.py $1/checks $2 $3 | tee -a $1/checks.txt; touch $1/$2.checked; }; }
pooled(){ python3 - $1/checks/$2-$3.csv <<'P'
import csv, math, sys
r = list(csv.DictReader(open(sys.argv[1]))); w = [float(x['rel_se']) ** -2 for x in r]; print(math.exp(sum(a * math.log(float(x['tetrises_per_life'])) for a, x in zip(w, r)) / sum(w)))
P
}
atleast(){ python3 -c "import sys; a, b, s = map(float, sys.argv[1:]); print(f'{a:.0f} of {b:.0f}: {a / b:.2f}, needs {s}'); sys.exit(a < s * b)" $1 $2 $3; }
if [ $what = refs ]; then mkdir -p $W/refs; python3 tools/nosearchlives.py $W/refs/checks parent $M/tetris-s16-24-16-64-steady40-61-further.bin parent | tee $W/refs/checks.txt; HIGH=1 python3 tools/nosearchlives.py $W/refs/checks high $M/tetris-rc-longer-dial-1.bin | tee -a $W/refs/checks.txt; exit; fi
exec 9>$W/lock; flock -n 9 || { echo "already running"; exit 1; }
[ -x $W/build/selfprice ] || make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 BUILD=$W/build CFLAGS="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DSWIFT=1 -DREBORN=1 -DDIAL=64 -DDIAL_LOW=1200*30. -DDIAL_HIGH=1200*1e8 -DDISCOUNT=.99 -DTHREADS=4 -DEXPECT=1 -fopenmp" $W/build/selfprice
leg(){ mkdir -p $1; ( cd $1; ls final-* > /dev/null 2>&1 || LOSS=mean ADAPT=0 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none BANK_TURNS=1 RAMP=200 NEAR=${NEAR:-.5,3e5,3e6} OMP_NUM_THREADS=${CORES:-4} OMP_WAIT_POLICY=passive $W/build/selfprice run $seed $2 $3 2500 1200000000 $4 >> out 2>&1; ls final-* > /dev/null ); }
D=$W/$seed; mkdir -p $D; parent=$(pooled $W/refs parent 40); high=$(pooled $W/refs high 60); echo "$seed, first leg $(date -u +%H:%M)" >> $D/log
leg $D/first ${EARLY:-10000} $((${EARLY:-10000}/4)) dial:$START; check $D first $D/first/final-*.bin
atleast $(pooled $D first 40) $parent ${FIRST:-.4} >> $D/log || { echo "stopped after the first leg" | tee $D/stopped; exit; }
echo "long leg $(date -u +%H:%M)" >> $D/log
H=${HALFWAY:-50000}; from=both:$(ls $D/first/final-*.bin) # the long leg stops at half way, and a copy of it is finished quickly for the check
[ -e $D/at-half ] || { ( export TRAIN_STOP=$H; leg $D/long $((2*H)) $((H/2)) $from ) || [ "$(tail -n1 $D/long/log-$seed.csv | cut -d, -f1)" = $H ]; touch $D/at-half; }
if [ ! -e $D/half.checked ]; then
 mkdir -p $D/half; [ -e $D/half/resume-$seed.bin ] || cp $D/long/log-$seed.csv $D/long/resume-$seed.bin $D/half/; leg $D/half $((H+H/10)) $((H/10)) $from; check $D half $D/half/final-*.bin; fi
atleast $(pooled $D half 40) $parent ${HALF:-.65} >> $D/log || { echo "stopped half way" | tee $D/stopped; exit; }
leg $D/long $((2*H)) $((H/2)) $from; check $D long $D/long/final-*.bin; atleast $(pooled $D long 40) $parent .8 >> $D/log || true; atleast $(pooled $D long 60) $high .8 >> $D/log || true
echo "ended $(date -u +%H:%M)" >> $D/log; touch $D/ended
