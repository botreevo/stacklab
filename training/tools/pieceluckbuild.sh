#!/bin/bash
# Players, their forecasts as judges of luck (j-) and their values as judges of order (k-), into DIR, for tools/pieceluck.sh and
# tools/sharedluck.sh:   bash tools/pieceluckbuild.sh DIR
set -e; cd "$(dirname "$0")/.."; F=$1; bash tools/moderacebuild.sh $F 59 14
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=340 -shared -fPIC -fvisibility=hidden"; R="-DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"
$C $R -DWIDTH=16 src/features.c -lm -o $F/features.so
for s in "judgeluck j" "judgerace k"; do set -- $s
 $C $R -DWIDTH=16 src/$1.c -lm -o $F/$2-taught.so
 $C $R -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/$1.c -lm -o $F/$2-13342.so
 $C $R -DWIDTH=4 -DROWF=8 -DCOLF=4 -DHID=16 src/$1.c -lm -o $F/$2-4178.so
 for n in 59:1003 14:238; do $C -DSPATIAL=0 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=${n%:*} src/$1.c -lm -ldl -o $F/$2-${n#*:}.so; done
done
