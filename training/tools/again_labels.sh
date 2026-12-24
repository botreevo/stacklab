#!/bin/bash
# Playout labels by the record candidate from its own races, two kinds in turn: PLAN.md, "Does repeating the step from the new network gain again?"
#   tools/again_labels.sh OUT SKIP [CORES] [SECONDS]
# far: positions with a rival within 75 points, every fourth move, seeds 44001+SKIP on. close: within 20 points, every move, seeds 45001+SKIP on.
# Each kind stops once it has had SECONDS of core time (9900: half of the 5.5 core-hours). Finished chunks are kept: run it again to go on.
set -e; cd "$(dirname "$0")/.."; export M=$PWD/models T=$PWD/tools LIMIT=${4:-9900}; mkdir -p $1/far $1/close; export O=$(cd $1 && pwd)
[ -x $O/headroom ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=${SWIFT:-0} -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/headroom.c -lm -o $O/headroom
export PRUNE=99,.8 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt ADAPT2=$M/adaptive/run1-two-ahead.txt PRICE=.01 PRICE2=.01 WITHIN=10
one(){ k=$1; s=$2; o=$O/$k/$s; [ -f $o.csv ] && return; [ $(cat $O/$k/*.sec 2>/dev/null | awk '{a+=$1}END{print int(a)}') -ge $LIMIT ] && return
 if [ $k = far ]; then export GAP=75 STEP=4; else export GAP=20 STEP=1; fi; TIMEFORMAT=%U
 { time BOARDS=$o.b $O/headroom $s 1000 6 $M/playouts/tetris-only-1-leaffit-then-playouts-1.bin > $o.p 2>/dev/null; } 2> $o.tm && python3 $T/playout_labels.py $o.p $o.b $s > $o.tmp && mv $o.tm $o.sec && mv $o.tmp $o.csv && rm $o.p $o.b || { echo "FAILED $k $s" >&2; exit 255; }; }; export -f one
for i in $(seq $((1+$2)) $((350+$2))); do echo far $((44000+i)); echo close $((45000+i)); done | xargs -P${3:-4} -L1 bash -c 'one $0 $1'
for k in far close; do echo "$k: $(ls $O/$k/*.csv | wc -l) chunks, $(cat $O/$k/*.sec | awk '{a+=$1}END{print int(a)}') core-seconds, $(cat $O/$k/*.csv | awk -F, '$5==0' | wc -l) positions"; done
