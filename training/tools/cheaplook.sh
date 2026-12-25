#!/bin/bash
# Part B of "A cheap look four ahead" (PLAN.md): fresh races of the record player, what each player would choose at every move, and every changed choice judged by playouts.
# tools/cheaplook.sh OUT [CORES]     32 seeds of 16 races. Finished files are kept: run it again to go on. Read with tools/cheapjudge.py OUT.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; . tools/together.env; export ADAPT2=$PWD/models/adaptive/run1-two-ahead.txt
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DWAYS=1024 -DMORE_ON_HOLES=1"
[ -x $O/far ] || gcc $F -DMEMO=18 src/farbank.c -lm -o $O/far
export FIRST="2 .7 .8 .95 .95 1 2 3 1e9 1e9 1e9"
one(){ s=$1; o=$O/$s; [ -f $o.judged ] && return; [ -f $o.moves ] || { $O/far moves $s 16 $RECORD_NET > $o.m && mv $o.m $o.moves; }
 pick(){ [ -f $o.$1 ] || { $O/far pick $o.moves $RECORD_NET > $o.$1.t 2> $o.$1.ms && mv $o.$1.t $o.$1; }; }
 CHEAP="120 35 -0.059312 -0.45186 1.3281 -1.2298" SECOND="3 .7 .7 .95 .95 1 1 3 1e9 1e9 1e9" pick look8 &&
 PRUNE=99,.95 HOLES_KEEP=.95 PRICE=.00002 HOLES_PRICE=.0000132 pick plain8 &&
 CHEAP="120 20 -0.033194 -0.55639 1.2646 -1.912" SECOND="3 .7 .9 .95 .95 1 1 2 1e9 1e9 1e9" pick look5 &&
 PRUNE=99,.95 HOLES_KEEP=.95 PRICE=.00005 HOLES_PRICE=.000033 pick plain5 &&
 $O/far judge $o.moves 32 $RECORD_NET $o.look8 $o.plain8 $o.look5 $o.plain5 > $o.j && mv $o.j $o.judged || { echo "FAILED $s" >&2; exit 255; }; }; export -f one
seq 4100 4131 | xargs -P${2:-4} -I{} bash -c 'one {}'; touch $O/alldone
