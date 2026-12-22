#!/bin/bash
# Self-play from random weights for the network with 5 times today's arithmetic, on four cores. From training/:
#   [MARKS="2400 7200 15000"] tools/five.sh SEED OUTDIR [CORES]
# Constant rate, saved every 200 updates up to the last mark. At each mark a copy is finished with 1,000 updates of
# falling rate and scored: OUTDIR/decay-N/model-N.bin and races.csv (greedy, blocks 0-31), N = mark + 1,000. The marks
# are those of today's network, and don't affect the constant-rate run. Run the same command again after an
# interruption. More marks continue a finished run. The playing network is also kept every 40 updates, as copies/N.bin,
# for averaging later. Stopping to keep it doesn't change the run.
set -e
seed=$1; mkdir -p "$2"; out=$(realpath "$2"); export OMP_NUM_THREADS=${3:-4}; b=$PWD/build-five; marks=${MARKS:-2400 7200 15000}
F="ARCH=native SPATIAL=1 WIDTH=40 CAP=340 DELTA=2"
X="-DEXPECT=1 -DFAST=1 -DRATE=.0005f -DROWF=56 -DCOLF=32 -DHID=160 -mprefer-vector-width=512"
# A run keeps the programs it started with, even if the source has changed since. Remove the builds to update them.
[ -x $b/train ] || make -s $F CFLAGS="$X -DTHREADS=4 -fopenmp" BUILD=$b $b/train
[ -x $b-decay/train ] || make -s $F DECAY=1000 CFLAGS="$X -DTHREADS=4 -fopenmp" BUILD=$b-decay $b-decay/train
[ -x $b/race ] || make -s $F CFLAGS="$X" BUILD=$b $b/race
cd "$out"; for last in $marks; do :; done
at=$(ls -d save-* 2>/dev/null | cut -d- -f2 | sort -n | tail -n1); at=${at:-0}
[ $at = 0 ] || cp save-$at/state.bin save-$at/training.csv .
finish(){ # a decayed, scored copy of the state just saved, unless it exists
 case " $marks " in *" $at "*) ;; *) return;; esac
 local end=$((at+1000)) d i; d=decay-$end; mkdir -p $d
 if [ ! -f $d/trained ]; then cp save-$at/state.bin save-$at/training.csv $d/; (cd $d; $b-decay/train --resume state.bin $end >> log.txt); touch $d/trained; fi
 [ -f $d/races.csv ] && return
 local p=(); for i in 0 1 2 3; do $b/race $((i*8)) $((i*8+7)) $d/model-$end.bin > $d/races-$i.tmp 2> $d/speed-$i.txt & p+=($!); done
 for i in ${p[@]}; do wait $i; done
 (cat $d/races-0.tmp; tail -qn +2 $d/races-[123].tmp) > $d/races.all; mv $d/races.all $d/races.csv; rm $d/races-?.tmp
 echo "$(date -u +%H:%M) scored $d"
}
finish
while [ $at -lt $last ]; do
 for i in 1 2 3 4 5; do
  at=$((at+40))
  if [ $at = 40 ]; then TRAIN_STOP=$at $b/train $seed $((last+1000)) >> log.txt; else TRAIN_STOP=$at $b/train --resume state.bin $((last+1000)) >> log.txt; fi
  mkdir -p copies; mv model-$at.bin copies/$at.tmp; mv copies/$at.tmp copies/$at.bin
 done
 rm -rf next; mkdir next; cp state.bin training.csv next/; mv next save-$at # complete or absent
 for s in save-*; do [ $s = save-$at ] || rm -rf $s; done
 finish
done
echo "$(date -u +%H:%M) complete"
