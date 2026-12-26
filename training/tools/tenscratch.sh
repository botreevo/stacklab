#!/bin/bash
# A perfect-ten network from random weights, on one core (PLAN.md, "The best perfect-ten network from random weights"):   tools/tenscratch.sh OUT SEED HOURS [rows|columns]
# 9,600 updates of Tetrises in 100 pieces, then tens from those weights at a constant rate, no board given up, the model an average over 1,000 updates.
# It ends past HOURS of training, both parts together, and prints the last network saved before then. Run it again to go on after a stop, or for more HOURS: it loses 2,000 updates at most.
# Needs AVX-512 for the first part. Run one for each seed side by side. Needs build/table10.bin (made here, about 7 minutes on 4 cores: make it before starting several at once).
# TENS="-DKINDDEALS=1 -DEVENDEALS=1 -DTENAHEAD=1" adds to the build of the second part: here values looked at one piece on, for even deals (src/zen.c). STEP=1000 saves the state twice as often as the usual 2,000 updates.
# SHAPE="-DWIDTH=24 -DROWF=36 -DHID=96" is a larger network. FALL="136000 281000 .1" lets the rate of the second part fall in a straight line from .001 at the first number of updates to .1 of it at the second, in steps of STEP. LAST=281000 ends it there.
# KEEP="66000 134000" keeps a copy of the state at those updates, as state-66000.bin. TENS="-UTENQUIT -DTENQUIT=2e-6f" gives boards up as the other recipes do; TENS=-DTENFROM=1 with TEN_FROM=FILE starts half the games part-way (tools/tenstarts.py).
set -e; s=$2 h=$3 x=${4:-rows}; mkdir -p $1/$x-$s/tetris; O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || make build/table10.bin; export TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net OMP_NUM_THREADS=1
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DAVERAGE=1000 -DSURVIVAL=0"; [ $x = columns ] || F="$F -DCOLF=0 -DRESIDUAL=0"; F="$F $SHAPE"
D=$O/$x-$s; [ -x $D/tens ] || { gcc $F -fopenmp -DTHREADS=4 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DNESFIRST=1000 -DRATE=.0005f src/pool.c -o $D/tetrises -lm; gcc $F -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f $TENS src/pool.c -o $D/tens -lm; }
cd $D/tetris; [ -s model-9600.bin ] || $D/tetrises $s 9600 > out 2> err; T=$(tail -n1 training.csv | cut -d, -f2); cd ..
[ -s state.bin ] || FROM=tetris/model-9600.bin ./tens $s 2000 > out 2> err
at=0; for m in model-*.bin; do k=${m#model-}; k=${k%.bin}; if [ ! $m -nt state.bin ] && [ $k -gt $at ]; then at=$k; fi; done; head -n $((at+1)) training.csv > t; mv t training.csv # what came after the last saved state is trained again
while awk -F, -v t=$T -v h=$h 'END{exit $2+t>=h*3600}' training.csv; do u=$(tail -n1 training.csv | cut -d, -f1); [ -z "$LAST" ] || [ $u -lt $LAST ] || break
 [ -z "$FALL" ] || export TRAIN_RATE=$(echo "$FALL $u ${STEP:-2000}" | awk '{x=($4+$5/2-$1)/($2-$1);x=x<0?0:x>1?1:x;printf "%.7f",.001*(1-(1-$3)*x)}'); ./tens --resume state.bin $((u+${STEP:-2000})) > out 2> err; case " $KEEP " in *" $((u+${STEP:-2000})) "*) cp -p state.bin state-$((u+${STEP:-2000})).bin;; esac; done
awk -F, -v t=$T -v h=$h -v d=$D 'NR>1&&$1%1000==0&&$2+t<h*3600{u=$1;x=$2+t}END{printf "%s/model-%d.bin  %.2f core-hours\n",d,u,x/3600}' training.csv
