#!/bin/bash
# The match of PLAN.md, "Are small mistakes worth tens?": tools/tensmall.sh OUT TAUGHT [FIRST GAMES CORES]
# ten-candidate-1 (today) and the network TAUGHT (taught), both by the best player's search, on the same deals. Files of 250 games in OUT, today-FIRST and taught-FIRST (.csv, .trace), as tools/tensturdy.py reads them.
# The two take turns lot by lot. Finished files are kept: run it again to go on. It prints no score. Needs AVX-512 and build/table10.bin.
# SECOND=network: both ask it about boards with LATE (11) pieces to come or fewer, as the best player does.
# SAVE=command, if set, is run as `SAVE FILE.tgz NAME` for each 10,000 deals that both have finished.
set -e; mkdir -p $1; export O=$(realpath $1) TAUGHT=$(realpath $2); first=${3:-106000000} games=${4:-240000} cores=${5:-4}; [ -z "$SECOND" ] || SECOND=$(realpath $SECOND); cd "$(dirname "$0")/.."; [ -s build/table10.bin ]
exec 9>$O/lock; flock -n 9 || { echo "already running in $O"; exit 1; }
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"
[ -z "$SECOND" ] || { F="$F -DONE_OF"; export SECOND LATE=${LATE:-11}; }
[ -x $O/tentime ] || { gcc $F src/tentime.c -lm -o $O/tentime.x; mv $O/tentime.x $O/tentime; }
export MARGIN=1 PRUNE=8,.85 REPLIES=3 BELIEVE=10 FLOOR=1e-6 TABLE=10 LASTDEEP=1 TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net SETTINGS=$PWD/tools/tentime.txt TODAY=$PWD/models/hundred/ten-candidate-1.bin
SPLIT=$(grep '^deep80-12-85-t80-last ' $SETTINGS | cut -d' ' -f2); export SPLIT; [ -n "$SPLIT" ]
one(){ o=$O/$1-$2; [ -f $o.csv ] && return; m=$TODAY; [ $1 = taught ] && m=$TAUGHT; m=$m${SECOND:+,$SECOND}
 TRACE=$o.trace.t $O/tentime $2 250 $m > $o.t && [ $(wc -l < $o.t) = 251 ] && mv $o.trace.t $o.trace && mv $o.t $o.csv || { echo "FAILED $1 $2" >&2; exit 255; }; }; export -f one
for((b=first;b<first+games;b+=10000)); do n=$((first+games-b)); [ $n -le 10000 ] || n=10000
 for((d=b;d<b+n;d+=250)); do echo today $d; echo taught $d; done | xargs -P$cores -L1 bash -c 'one $0 $1'
 echo "$b done $(date -u +%H:%M)"
 if [ -n "$SAVE" ] && [ ! -e $O/saved-$b ]; then for((d=b;d<b+n;d+=250)); do for p in today taught; do echo $p-$d.csv; echo $p-$d.trace; done; done > $O/list
  tar czf $O/save.tgz -C $O -T $O/list && $SAVE $O/save.tgz tensmall-$b.tgz > $O/save.log 2>&1 && touch $O/saved-$b || echo "not saved: $b"; rm -f $O/save.tgz; fi
done; echo SMALLDONE
