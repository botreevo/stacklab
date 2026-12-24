#!/bin/bash
# Races for Tetrises against time a move at 340 pieces: PLAN.md, "What does a faster player buy at 340 pieces?"
#   tools/speed_curve.sh WORK build                                  builds race and luck, 16-bit numbers (SWIFT=2, AVX-512)
#   tools/speed_curve.sh WORK race WHO KEPT PRICE FIRST LAST         blocks FIRST to LAST, 16 races a file, with their luck: WORK/WHO-KEPT-PRICE-BLOCK-RACE.csv. Finished files are kept.
#   tools/speed_curve.sh WORK time WHO KEPT PRICE [RACES]            microseconds a move on races 0 to RACES-1 (256) of block 60, scores thrown away. Fewer races can be far out: the hard ones take most of the time.
# WHO: rec (the record network), rec6 and rec12 (6 or 12 replies looked into, not 3), five (five-pair-1, for NES score), small (xs2-tetris-4), said (said-2), more (more-2)
cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd) M=$PWD/models R=$PWD/results
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1"
S="-DSWIFT=2 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DRACE_H=340 -DMEMO=18 -DWAYS=2048"; SMALL="-DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32"
who(){ X=tetris-only-1-24000-avg3000; P=$X-medium A=$X-three-ahead N=$M/playouts/tetris-only-1-leaffit-then-playouts-1.bin
 case $1 in five) P=taught-five-pair-1-24000-avg3000-medium A=taught-five-pair-1-24000-avg3000-three-ahead N=$M/taught/five-pair-1-24000-avg3000.bin;;
  small|said|more) P=xs-copy1-0001-20000-medium A=xs2-tetris-4-20000-two-ahead N=$R/size/xs2-tetris-4-20000.bin; [ $1 = said ] && N=$R/small-step/said-2.bin; [ $1 = more ] && N=$R/small-step/more-2.bin;; esac
 export PRUNE=99,$2 PRICE=$3 PRUNER_NET=$M/pruner/$P.net ADAPT=$M/adaptive/$A.txt; B=$W/race-$1; }
one(){ who $1 $2 $3; o=$W/$1-$2-$3-$4-$5; [ -s $o.csv ] && return
 TIMES=$o.times RACES=$5-$(($5+15)) $B $4 $4 $N > $o.races 2> $o.err && $W/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck 2>/dev/null && [ $(wc -l < $o.races) = 17 ] &&
 paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv && rm $o.times $o.races $o.luck || echo "FAILED $o"; }; export -f who one
case $2 in
build) set -e; for r in 3 6 12; do n=rec$r; [ $r = 3 ] && n=rec; gcc $F $S -DWIDTH=16 -DREPLIES=$r -DTETRIS_ONLY=1 src/race.c -lm -o $W/race-$n; done
 gcc $F $S -DWIDTH=16 -DREPLIES=3 -DTETRIS_ONLY=0 src/race.c -lm -o $W/race-five; gcc $F $S $SMALL -DREPLIES=3 -DTETRIS_ONLY=1 src/race.c -lm -o $W/race-small; cp $W/race-small $W/race-said; cp $W/race-small $W/race-more
 gcc $F -DWIDTH=16 src/luck.c -lm -o $W/luck;;
race) for b in $(seq $6 $7); do for r in $(seq 0 16 ${LAST:-240}); do echo $3 $4 $5 $b $r; done; done | xargs -P4 -L1 bash -c 'one "$@"' _;;
time) who $3 $4 $5; RACES=0-$((${6:-256}-1)) $B 60 60 $N 2>&1 >/dev/null | grep -o '[0-9.]* us/move';;
esac
