#!/bin/bash
# One network for a race to ten Tetrises that knows the luck, and its dealer (PLAN.md, "One network that knows the luck"; src/luckaware.c). Four cores. Rerun to resume.
#   luckaware.sh train OUT UPDATES SEED...       a core a network. SHAPE=large: twice the weights. PLAIN=1: the ordinary twin, no luck at all; for read it's 2,000 races at level 0. TWINS=DIR for read: those twins against the networks, at every level under both dealers. TRAINMORE: compiler flags. DEALER=1: today's network plays and a variant of it only deals. With that also ONTOP=1: learns only what comes on top of today's network. GAME=endless with or without it. And round two's WEIGH, SIDE, FALL, WIDE (src/luckaware.c), for read DEEP=1. FROM=DIR: begins from another train job's share. FAR=1000: looks 1,000 pieces ahead and not 500. Networks and logs are left in OUT/share
#   luckaware.sh read OUT COINS UPDATE SEED... -- DIR   its dealer and its play, 500 races a level, of the networks in DIR (a train job's share). COINS: today's table of what saved coins are worth
#   luckaware.sh today OUT COINS                 the same races by today's player and today's dealer, which all of them are compared with
set -e; cd "$(dirname "$0")/.."; what=$1; mkdir -p $2/share; O=$(cd $2 && pwd); shift 2
f="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -w -Isrc -DTETRIS_ONLY=1 -DSURVIVAL=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0"
shape="-DWIDTH=16"; [ "$SHAPE" != large ] || shape="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"; law="-DINPUTS=48"; [ "$DEALER" != 1 ] || law="-DINPUTS=64 -DFIXED=1 -DCACHES=2 -DTWOCLOCKS=340"; [ "$GAME" != endless ] || law="$law -DFOREVER=1"; [ "$ONTOP" != 1 ] || law="$law -DONTOP=1"; own="$shape $law $TRAINMORE -DCAP=99 -DFAR=${FAR:-500}."
export MODEL=$PWD/models/race/longer-2.bin RULE=$PWD/models/race/longer-2.rule
[ "$GAME" != endless ] || export MODEL=$PWD/models/tetris-s16-24-16-64-steady40-61-further.bin PRICE=1907694129.84 HEAD=$PWD/models/app/forecast-endless-further.bin
case $what in
train) to=$1; shift; gcc $f $own src/luckaware.c -lm -o $O/law; printf '%s\n' "$shape $law $TRAINMORE" "${FAR:-500}" > $O/share/made
 for s; do mkdir -p $O/$s; [ -z "$FROM" ] || [ -e $O/$s/resume-$s.bin ] || { cp $FROM/log-$s.csv $O/$s/; cp $FROM/resume-$s.bin $O/$s/r.part; mv $O/$s/r.part $O/$s/resume-$s.bin; }; (cd $O/$s; KEEP=${KEEP:-$((to/4))} $O/law train $s $to 2> err; cp law-$s-*.bin log-$s.csv resume-$s.bin $O/share/) & p="$p $!"; done; for x in $p; do wait $x; done;;
read|today) export COINS=$(realpath $1); race(){ if [ "$GAME" = endless ]; then tools/endlessapp.sh $O/race src/luckawareendless.c; return; fi; gcc $f -DWIDTH=16 -DCAP=340 -DCACHES=2 -DFAR=$1. src/luckawarerace.c -lm -ldl -o $O/race; }
 export HONEST=$O/honest.f64 O GAME
 python3 -c "import numpy as np;h=np.load('models/race/longer-2-honest.npz');np.concatenate([h['sums'].astype('<f8').ravel(),h['to_go'].astype('<f8').ravel()]).tofile('$O/honest.f64')"
 # a part: NAME LEVEL PLAYER DEALER FIRST. Where a race hardly ends, 50 of 1,500 pieces, and elsewhere 125 of at most 5,000
 part(){ if [ "$GAME" = endless ]; then o=$O/share/$1,$2,$3,$4,$5; [ -e $o ] || { [ $4 = today ] || export SAYS=$o.says.part; $O/race $(($5*25)) 25 3000 $2 $4 $3 > $o.part; [ $4 = today ] || mv $o.says.part $o.says; mv $o.part $o; }; return; fi; n=125 m=5000; case $2 in -10|-15|-20) n=50 m=1500;; esac; o=$O/share/$1,$2,$3,$4,$5; [ -e $o ] || { [ $4 = today ] || export SAYS=$o.says.part; $O/race $(($5*n)) $n $m $2 $3 $4 > $o.part; [ $4 = today ] || mv $o.says.part $o.says; mv $o.part $o; }; }; export -f part
 levels="0 -5 5 -2 2 1 -1 10 20 -10 -20"
 if [ $what = today ]; then race 500; for l in $levels; do for i in 0 1 2 3; do echo today $l today today $i; done; done | xargs -P4 -L1 bash -c 'part $0 "$@"'
 else u=$2; shift 2; s=; while [ $1 != -- ]; do s="$s $1"; shift; done; D=$(realpath $2); gcc $f $(head -1 $D/made) -DCAP=99 -DFAR=$(tail -1 $D/made). -shared -fPIC -DLIBRARY src/luckaware.c -lm -o $O/law.so; race $(tail -1 $D/made); export LIB=$O/law.so; blind=0; ! grep -q FIXED $D/made || blind=1
  if [ "$PLAIN" ]; then for x in $s; do export LAW=$D/law-$x-$u.bin; for i in $(seq 0 15); do echo $x-$u 0 aware aware $i; done | xargs -P4 -L1 bash -c 'part $0 "$@"'; done; echo "JOB ENDED read"; exit; fi
  if [ "$TWINS" ]; then W=$(realpath $TWINS); cp $O/law.so $O/twin.so; export LIB2=$O/twin.so; for x in $s; do export LAW=$D/law-$x-$u.bin TWIN=$W/law-$x-$u.bin; for l in $levels; do for i in 0 1 2 3; do for d in aware today; do [ $l$d = 0today ] || for w in aware twin; do echo $x-$u $l $w $d $i; done; done; done; done | xargs -P4 -L1 bash -c 'part $0 "$@"'; done; echo "JOB ENDED read"; exit; fi
  for x in $s; do export LAW=$D/law-$x-$u.bin; { for l in $levels; do for i in 0 1 2 3; do [ $l = 0 ] || echo $x-$u $l today aware $i; [ $blind = 1 ] || echo $x-$u $l aware aware $i; done; done; [ $blind = 1 ] || for i in 0 1 2 3; do echo $x-$u 0 aware0 aware $i; done; } | xargs -P4 -L1 bash -c 'part $0 "$@"'; done; fi;;
esac
echo "JOB ENDED $what"
