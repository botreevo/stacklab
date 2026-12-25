#!/bin/bash
# The 10,000-piece arms of PLAN.md, "The simplest from-scratch recipe for 10,000 pieces". ROOT is any directory outside git; every line resumes.
#   arms.sh build ROOT                       A plan 340, B plan 500, C 340 and a price of 120 Tetrises on dying, D 500 and the price, E D with columns, F and G 500 and a price of 30 and 60, H 1,000, J and K are B and H with one top-out in eight starting again from empty
#   arms.sh train ROOT WORKERS               the lines of ROOT/jobs.txt, one core each: ARM SEED UPDATES, as in "B 2469936583 52800". The network is ROOT/runs/ARM/SEED/at-UPDATES/decayed.bin
#   arms.sh time ROOT NAME ARM NETWORK PRICE...   time a move against the record player, nothing else running, 96 races of block 60. Aim within 0.05
#   arms.sh race ROOT NAME ARM NETWORK PRICE [CORES]   blocks 24-25, 512 races, with luck, into ROOT/races/NAME-*
# Then arms.py ROOT NAME... compares them with the record player and each other.
set -e; do=$1; mkdir -p "$2"; export L=$(cd "$2" && pwd); shift 2; cd "$(dirname "$0")/../.."; export M=$PWD/models D=$PWD/results
build(){
 R="-DEXPECT=1 -DRATE=.0005f -DAVERAGE=1000 -DNESFIRST=1000 -DSURVIVAL=0 -DTETRIS_ONLY=1 -DRESIDUAL=0 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512" P="-DLIFE=144000 -DLIFEFROM=2400"
 mk(){ n=$1 w=$2 cap=$3 flags="$4"; mkdir -p $L/bin/$n; make -s ARCH=native SPATIAL=1 WIDTH=$w DELTA=2 CAP=$cap CFLAGS="$R $flags" BUILD=$L/bin/$n $L/bin/$n/train
  c="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=$w -DCAP=$cap -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 $R $flags"
  $c -DRACE_H=340 -DPLAY_H=340 src/race.c -o $L/bin/$n/race -lm; $c -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DMEMO=18 -DWAYS=1024 -DRACE_H=10000 src/race.c -o $L/bin/$n/long -lm; echo "$5" > $L/bin/$n/shape; }
 mk A 16 340 "-DCOLF=0" "16 24 0 64"; mk B 16 500 "-DCOLF=0" "16 24 0 64"; mk C 16 340 "-DCOLF=0 $P" "16 24 0 64"; mk D 16 500 "-DCOLF=0 $P" "16 24 0 64"
 mk E 14 500 "-DROWF=22 -DCOLF=16 -DHID=48 $P" "14 22 16 48"
 mk H 16 1000 "-DCOLF=0" "16 24 0 64"
 mk J 16 500 "-DCOLF=0 -DEMPTY=8" "16 24 0 64"; mk K 16 1000 "-DCOLF=0 -DEMPTY=8" "16 24 0 64" # K carries on from H's state
 for p in F:36000 G:72000; do mk ${p%:*} 16 500 "-DCOLF=0 -DLIFE=${p#*:} -DLIFEFROM=2400" "16 24 0 64"; done
 sed "s#^set -e; to=.*#to=$L/bin; cd $PWD#" tools/tenthousand/build.sh | bash; }
one(){ o=$L/races/$1-$5-$6; [ -s $o.luck ] && return; export TIMES=$o.moves RACES=$6-$(($6+7)) PRICE=$4 PRUNE=99,.8 PRUNER_NET=$M/pruner/simple-20261224-medium.net ADAPT=$M/adaptive/simple-20261224-three-ahead.txt
 $L/bin/$2/long $5 $5 $3 > $o.tmp 2> $o.err && mv $o.tmp $o.csv && $L/bin/dialluck $o.moves $M/tetris-rc-high-dial-1.bin $D/dial/rate-table-high-1.csv > $o.ltmp 2>> $o.err && [ $(wc -l < $o.ltmp) = 9 ] && mv $o.ltmp $o.luck && rm $o.moves; }; export -f one
case $do in
build) build;;
train) STEER=2400 python3 tools/sweep.py $L ${1:-4};;
time) mkdir -p $L/times; for p in "${@:4}"; do f=$L/times/$1-$p.txt
  { echo "record $L/bin/drace 0 .97 none $M/pruner/larger-high-dial-3.net $M/tetris-s24-36-24-96-high-dial-3.bin"; echo "$1 $L/bin/$2/long $p .8 $M/adaptive/simple-20261224-three-ahead.txt $M/pruner/simple-20261224-medium.net $3"; } > $f
  echo "price $p"; RATES=$D/grown-dial/rate-table-leg-2.csv python3 tools/turns.py $f 16 3 60; done;;
race) mkdir -p $L/races; for r in $(seq 0 8 248); do for b in 24 25; do echo $1 $2 $3 $4 $b $r; done; done | xargs -P${5:-4} -L1 bash -c 'one $0 $1 $2 $3 $4 $5'; echo "$(ls $L/races/$1-*.luck | wc -l) of 64 parts";;
esac
