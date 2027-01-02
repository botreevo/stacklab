#!/bin/bash
# One reading of a network with attention (ATTENTION.md), for the shared rule's table: Tetrises a life at a 40.4% Tetris rate with the app's search.
# usage: attread.sh OUT SHAPE SEED UPDATES MODEL SEEDS     SHAPE is large or small, and MODEL an average over 1,000 updates as the trainer names it. SEEDS: 4, or 8 at the cutoff.
# Resumable. Everything lands in OUT/SHAPE-SEED-UPDATES: price, above (each level's share of boards), levels, and the lives by tools/roundone.sh.
# THE LEVELS. A life is counted by splitting at levels of how likely the network holds dying to be, -13, -10, -7 and -4 for the ordinary ones. They only fit a network that reads risk
# as those do. So on seed 180, which no life is read from, the levels are first counted: where under .25% of the boards are above -13, the first level is the highest that
# .25% are above, and the other three go evenly from there to -1, up to -2. Plain counting would do without levels, but these networks live too long for it after the first readings.
set -e; net=$2; s=$3; n=$4; cd "$(dirname "$0")/.."; mkdir -p "$1/$net-$s-$n"; O=$(cd "$1" && pwd); N=$net-$s-$n; w=$O/$N; m=$(realpath "$5"); k=${6:-4}; p=${m##*-}; p=${p%.bin}
export MORE="-DATTENTION=2"; [ "$net" = large ] || MORE="$MORE -DKNOWS=16 -DHEADS=4 -DWORK=32"
export WIDTH=16 SPATIAL=1 DELTA=2 FLAGS="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 $MORE" WORK=$O/work
! grep -q @ $w/price 2> /dev/null || rm $w/price # as in tools/roundone.sh
[ -s $w/price ] || { PEAK=1 SEEDS=180 NEAR=.3 START=1.58 python3 tools/endless_price.py $w/rates.csv $m $p 3@-99 40.4 > $w/tries.part; grep ^unreached $w/tries.part > $w/unreached || rm -f $w/unreached; mv $w/tries.part $w/tries; tail -1 $w/tries > $w/price.part; mv $w/price.part $w/price; }
b=$(python3 -c "
import os
print('runs-live/build-doom'+''.join(x if x.isalnum() else '-' for x in 'WIDTH=16SPATIAL=1DELTA=2'+os.environ['FLAGS'])+'/doomboth')")
[ -s $w/above ] || { for i in 1 2 3 4; do SEARCHED=1 SEARCH=3 SEARCH_ABOVE=-99 PRICE=$(cat $w/price) $b levels $m 18000$i 125000 > $w/a$i.part & done; wait; cat $w/a?.part > $w/above.part; rm $w/a?.part; mv $w/above.part $w/above; }
L=$(python3 -c "
import collections
n=collections.Counter();a=collections.Counter()
for l in open('$w/above'):
    f=l.strip().split(',')
    if len(f)==5: n[int(f[0])]+=int(f[1]);a[int(f[0])]+=int(f[2])
top=max(x for x in n if a[x]>=.0025*n[x])
step=max(1,round((-1-top)/3))
print('-13,-10,-7,-4' if top<=-13 else ','.join(str(top+step*i) for i in range(4) if top+step*i<=-2))")
echo "$L" > $w/levels; echo "$N price $(cat $w/price) levels $L"
[ "$L" = -13,-10,-7,-4 ] || export LEVELS=$L
unset FLAGS; tools/roundone.sh $O $N $m $k
