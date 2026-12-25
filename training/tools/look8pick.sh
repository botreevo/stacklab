#!/bin/bash
# The best setting of ordinary search at the cheap look's time (PLAN.md, "The best player at about 8 ms a move").   tools/look8pick.sh CHEAP OUT [CORES]     CHEAP: tools/cheaplook.sh's folder, for its .moves.
# Judges four settings' choices on the same 512 races. Finished files are kept: run it again to go on. Read with tools/look8pick.py OUT.
set -e; export C=$(cd $1 && pwd); mkdir -p $2; export O=$(cd $2 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; . tools/together.env; export ADAPT2=$PWD/models/adaptive/run1-two-ahead.txt
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DRACE_H=340 -DWAYS=1024 -DMORE_ON_HOLES=1 -DMEMO=18"
[ -x $O/far6 ] || for r in 3 6; do gcc $F -DREPLIES=$r src/farbank.c -lm -o $O/far$r; done
one(){ s=$1; o=$O/$s; [ -f $o.judged ] && return
 pick(){ [ -f $o.$1 ] || { PRUNE=99,$3 HOLES_KEEP=$3 PRICE=$4 HOLES_PRICE=$5 $O/far$2 pick $C/$s.moves $RECORD_NET > $o.$1.t 2> $o.$1.ms && mv $o.$1.t $o.$1; }; }
 pick k90 3 .9 .0000056 .0000037 && pick k95 3 .95 .0000125 .00000825 && pick k98 3 .98 .00004 .0000264 && pick r6 6 .95 .000065 .0000429 &&
 $O/far3 judge $C/$s.moves 32 $RECORD_NET $o.k90 $o.k95 $o.k98 $o.r6 > $o.j && mv $o.j $o.judged || { echo "FAILED $s" >&2; exit 255; }; }; export -f one
seq 4100 4131 | xargs -P${3:-4} -I{} bash -c 'one {}'; touch $O/alldone
