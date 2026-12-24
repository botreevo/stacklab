#!/bin/bash
# Teaches the 10,000-piece dial what its own search finds (PLAN.md).  tools/dialteach.sh WORK STEP     finished parts are kept
#   build, room (stop 1), labels (4 cores, 45 minutes), fit, positions, choose (stop 3), race BLOCK..., direct
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; export M=$PWD/models/tetris-s24-36-24-96-high-dial-3.bin RATES=$PWD/results/grown-dial/rate-table-leg-2.csv PRUNE_MASS=.97 PRUNER_NET=$PWD/models/pruner/larger-high-dial-3.net judge=$PWD/models/tetris-rc-high-dial-1.bin NEW=${NEW:-$W/taught.bin}
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
dial="-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."; shape="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"
part(){ f=$W/$1/$2-$3.bin; [ -s $f ] || { timeout 7000 $W/diallabels boards $3 $4 $2 $M > $f.tmp 2> $f.err && mv $f.tmp $f; }; }; export -f part # DIR KIND SEED N
place(){ f=$W/pos/$1-$2; [ -s $f.pos ] || { timeout 7000 $W/diallabels positions $2 $3 $1 $M > $f.tmp 2> $f.err && mv $f.tmp $f.pos; }; }; export -f place
judged(){ f=$W/pos/$1-$2; o=$W/chosen/$1-$2; [ -s $o.csv ] || { timeout 7000 $W/diallabels choose $NEW < $f.pos > $o.new; python3 tools/dialchoices.py pair $f.pos $o.new | timeout 7000 $W/diallabels value $M > $o.tmp && mv $o.tmp $o.csv; }; }; export -f judged
one(){ f=$W/races/$1-$2; [ -s $f.csv ] || { TIMES=$f.moves RACES=$2-$(($2+7)) timeout 7000 $W/race $1 $1 $NEW > $f.tmp 2> $f.err && mv $f.tmp $f.csv; }
 [ -s $f.luck ] || { $W/dialluck $f.moves $judge results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err && mv $f.ltmp $f.luck && rm $f.moves; }; }; export -f one
case $2 in
build) $cc $shape $dial -DPRUNED=1 src/diallabels.c -o $W/diallabels -lm -ldl; $cc $shape $dial -DTHREADS=4 -DEXPECT=1 -fopenmp fitted/dialfit.c -o $W/dialfit -lm -ldl; $cc $shape $dial src/both.c -o $W/both -lm -ldl
 $cc $shape $dial -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1 src/race.c -o $W/race -lm -ldl; $cc -DWIDTH=16 $dial src/dialluck.c -o $W/dialluck -lm -ldl;;
labels) mkdir -p $W/learn $W/test; { for i in $(seq 1 60); do echo learn race $((100+i)) 25000; echo learn danger $((100+i)) 12500; echo learn prices $((100+i)) 12500; [ $((i%10)) = 0 ] && for k in race danger prices; do echo test $k $((500+i)) 16667; done; done; } | xargs -P 4 -L 1 bash -c 'part $0 $1 $2 $3';;
fit) cat $W/test/*.bin > $W/test.taught; [ -s ${LEARN:=$W/learn.taught} ] || cat $W/learn/*.bin > $LEARN; OMP_NUM_THREADS=4 OMP_WAIT_POLICY=passive $W/dialfit ${SEED:-1} ${STEPS:-60000} $M $NEW $W/test.taught $LEARN | tee ${NEW%.bin}.log;;
positions) mkdir -p $W/pos; { for i in $(seq 1 40); do echo race $((700+i)) 1000; echo danger $((700+i)) 250; done; } | xargs -P 4 -L 1 bash -c 'place $0 $1 $2';;
choose) mkdir -p $W/chosen; for i in $(seq 1 40); do echo race $((700+i)); echo danger $((700+i)); done | xargs -P 4 -L 1 bash -c 'judged $0 $1'; python3 tools/dialchoices.py read $W;;
race) mkdir -p $W/races; export PRUNE=99,.97; shift 2; for r in $(seq 0 8 248); do for b in $*; do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1';;
*) sed -n 2,3p $0; exit 2;;
esac
