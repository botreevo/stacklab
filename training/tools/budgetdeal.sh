#!/bin/bash
# The same push budget for every hunt, on paper. tools/budgetdeal.sh WORK OUT DUMPS...     DUMPS: hunts kept with DUMPS=1 by tools/pushluck.sh (*.deals7). Makes OUT/RULE-NUMBER.csv and OUT/solve.table, which tools/pushluck.sh plays with budget:price:FILE. About 15 minutes on four cores
set -e; cd "$(dirname "$0")/.."; W=$1 O=$2; shift 2; mkdir -p $W $O; gcc -std=gnu11 -Ofast -march=native -fopenmp -w tools/budgetdeal.c -lm -o $W/budgetdeal
r(){ $W/budgetdeal "$@" > $O/$1-$2.csv; }
for s in .061626 .11957 .27657 .5608 1.4691; do r fixed $s 4 "$@"; done; for p in .4 .25 .163 .11 .095 .08 .05 .017 .005 .0012 .0003; do r price $p 4 "$@"; done
r even 1 10 "$@"; for k in .1 .35 1; do r spread $k 10 "$@"; done; for f in .5 1 2 2.8 4; do r logs $f 10 "$@"; done; for f in 2 8 16 32 64; do r plain $f 10 "$@"; done
KEEP=$O/solve.table r solve 1 10 "$@"; r solve -1 30 "$@"
