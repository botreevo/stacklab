#!/bin/bash
# One averaged pair of perfect-ten networks against another, as the app would use them (PLAN.md, "The careless network in the app's pair, on data nobody has read"): tools/tenpair.sh OUT NEW.bin [CORES]
# Each pair is ten-ending-2 with either NEW or ten-ending-4, both files with the well on the right and the 340 clock (tools/tenturn.py). Finished parts are kept. Read with tools/tenpair.py OUT NEWCURVES.json
# Whole games with the small search (taught50 and the pruner taught by chance), wrecked boards by src/tenrival.c, half of them with NEW and half with ten-ending-4 leading, and hunts without search at luck 0.
set -e; mkdir -p $1; export O=$(cd $1 && pwd) N=$(realpath $2); cd "$(dirname "$0")/.."
export T=$PWD/models/shared/teachers/ten-ending-4-mirrored.bin B=models/hundred/ten-ending-2.bin TEN_TABLE=$PWD/build/table10.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"
[ -x $O/tenrival ] || gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival
[ -x $O/tentime ] || gcc $F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1 src/tentime.c -lm -o $O/tentime
export MARGIN=1 REPLIES=3 BELIEVE=1.5 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
one(){ x=$N; [ $2 = new ] || x=$T; o=$O/$1-$2-$3; [ -f $o.csv ] && return; case $1 in
 tens) TRACE=$o.t $O/tentime $3 250 $B,$x > $o.tmp; mv $o.t $O/$2-$3.trace; cp $o.tmp $O/$2-$3.csv;;
 careless) KIND=0 $O/tenrival wrecks $B $x $3 $4 40 > $o.tmp;; led) $O/tenrival wrecks $B $x $3 $4 40 | grep -v ^0, > $o.tmp;;
 hunts) $O/tenrival hunts $B $x 4 0 $3 $4 > $o.tmp;; esac; mv $o.tmp $o.csv; }; export -f one
{ for i in $(seq 0 63); do echo careless $([ $((i%2)) = 0 ] && echo new || echo old) $((69050000+500*i)) 500; done
  for i in $(seq 0 39); do echo led $([ $((i%2)) = 0 ] && echo new || echo old) $((69090000+100*i)) 100; done
  for a in $(seq 77000000 250 77059750); do echo tens new $a; echo tens old $a; done
  for a in $(seq 75100000 2000 75178000); do echo hunts new $a 2000; echo hunts old $a 2000; done; } | xargs -P${3:-4} -L1 bash -c 'one $0 "$@" || exit 255'
# each pair's claims on the other's boards
for k in careless led; do cat $O/$k-new-*.csv > $O/$k-by-new.lines; cat $O/$k-old-*.csv > $O/$k-by-old.lines; for w in new old; do python3 tools/tenwrecks.py boards $O/$k-by-$w $O/$k-by-$w.lines; x=$T; [ $w = new ] || x=$N; $O/tenrival says $B $x 4 $O/$k-by-$w $O/$k-by-$w.other; done; done
