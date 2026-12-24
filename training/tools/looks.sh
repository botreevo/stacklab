#!/bin/bash
# Plays six weak players on the same 400 deals and draws tools/looks.py's pictures: tools/looks.sh WORK OUT. Two minutes on four cores. Needs build-goals/table10.bin (make test-goals).
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; W=$(cd $1 && pwd); O=$2; M=$PWD/models; export TEN_TABLE=$PWD/build-goals/table10.bin
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DKIND=3 -DDELTA=0 -DSPATIAL=0"
gcc $(printf 'include Makefile\nshow:\n\t@echo $(GOALS)\n' | make -s -f - show ARCH=native) -DKNOWNI=1 -DDROP=1 src/looks.c -lm -o $W/dropping
$C -DLONG_CYCLE=1 -DCAP=340 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=14 src/looks.c -lm -ldl -o $W/tiny; $C -DCAP=100 -DWIDTH=32 src/looks.c -lm -ldl -o $W/young
python3 -c "import random;r=random.Random(24122026);print('\n'.join(''.join(r.choice('IOJLSZT') for _ in range(99))+'I' for _ in range(400)))" > $W/deals
S=$M/hundred/goals-known-evenly-48000-avg3000.bin; T=$M/small/totals-238-642556484-10000.bin; E=$M/early/points
player(){ echo "$2 $W/$3 land $4 ${*:5}" > $W/$1.land; env $2 $W/$3 play $W/deals ${*:5} > $W/$1.moves; }
player full "" dropping 1 $S 0 & player drop-4.5 "" dropping 1000 $S .2 & player drop-2.5 "" dropping 1000 $S .35 & player small-4.5 "" tiny 1 $T & wait
player small-2.5 "LAPSE=.09 MISTAKE=lesser" tiny 1000 $T & player early-4.5 "" young 1 $E-8000.bin & player early-2.5 "" young 1 $E-2000.bin & wait
python3 tools/looks.py $W $O
