#!/bin/bash
# Is what playouts know, and the network doesn't, the same for the next player and the next board? PLAN.md. tools/alike.sh WORK BIG [POSITIONS]     BIG: the held-out positions
# Plays 2,000 of them out again, 64 playouts of 10 pieces a landing on new deals: as they are, by another player, with 4 fewer pieces left, and with one and two cells changed.
# About a core-hour and a quarter. Parts of 100 positions are kept: run it again to go on. tools/alike.py reads it.
set -e; mkdir -p $1; export W=$(cd $1 && pwd) BIG=$(realpath $2) N=${3:-2000}; cd "$(dirname "$0")/.."; export M=$PWD/models
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340"
[ -x $W/revalue ] || { gcc $F -DMEMO=18 -DWAYS=1024 src/changes.c -lm -o $W/changes; gcc $F src/revalue.c -lm -o $W/revalue; }
[ -f $W/made ] || { python3 tools/alike.py make $BIG $N $W > $W/making; for k in same fewer one two; do split -l 100 -d -a 3 $W/$k.pos $W/$k.part; done; for f in $W/same.part*; do cp $f ${f/same.part/other.part}; done; mv $W/making $W/made; }; cat $W/made
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt
play(){ f=$1; [ -f $f.done ] && return; n=taught/tetris-only-1-24000-avg3000; [[ $f = */other.part* ]] && n=onephase-tetris-642556484-51800-avg3000; $W/changes label $M/$n.bin 64 10 < $f > $f.tmp && mv $f.tmp $f.done; }
value(){ k=$1; $W/revalue $M/playouts/tetris-only-1-leaffit-then-playouts-1.bin < $W/$k.raw > $W/$k.csv; $W/revalue $M/leaves/tetris-only-1-leaffit-1.bin < $W/$k.raw > $W/start-$k.csv; }; export -f play value
ls $W/*.part??? | awk -F.part '{print $2" "$0}' | sort | cut -d' ' -f2 | xargs -P4 -I{} bash -c 'play {}' # a share of every way at a time
cp $W/orig.csv $W/orig.raw.tmp; [ -f $W/orig.raw ] || mv $W/orig.raw.tmp $W/orig.raw; rm -f $W/orig.raw.tmp
for k in same other fewer one two; do cat $W/$k.part*.done > $W/$k.raw; done
echo same other fewer one two orig | tr ' ' '\n' | xargs -P4 -I{} bash -c 'value {}'
echo "all there"
