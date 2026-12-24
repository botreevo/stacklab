#!/bin/bash
# Plays six weak players on the same 400 deals and draws tools/looks.py's pictures: tools/looks.sh WORK OUT. Two minutes on four cores. Needs build-goals/table10.bin (make test-goals).
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; W=$(cd $1 && pwd); O=$2; M=$PWD/models; export TEN_TABLE=$PWD/build-goals/table10.bin
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DKIND=3 -DDELTA=0 -DSPATIAL=0"
gcc $(printf 'include Makefile\nshow:\n\t@echo $(GOALS)\n' | make -s -f - show ARCH=native) -DKNOWNI=1 -DDROP=1 src/looks.c -lm -ldl -o $W/dropping
$C -DLONG_CYCLE=1 -DCAP=340 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=14 src/looks.c -lm -ldl -o $W/tiny; $C -DCAP=100 -DWIDTH=32 src/looks.c -lm -ldl -o $W/young
python3 -c "import random;r=random.Random(24122026);print('\n'.join(''.join(r.choice('IOJLSZT') for _ in range(99))+'I' for _ in range(400)))" > $W/deals
S=$M/hundred/goals-known-evenly-48000-avg3000.bin; T=$M/small/totals-238-642556484-10000.bin; E=$M/early/points
player(){ echo "$2 $W/$3 land $4 ${*:5}" > $W/$1.land; env $2 $W/$3 play $W/deals ${*:5} > $W/$1.moves; }
player full "" dropping 1 $S 0 & player drop-4.5 "" dropping 1000 $S .2 & player drop-2.5 "" dropping 1000 $S .35 & player small-4.5 "" tiny 1 $T & wait
player small-2.5 "LAPSE=.09 MISTAKE=lesser" tiny 1000 $T & player early-4.5 "" young 1 $E-8000.bin & player early-2.5 "" young 1 $E-2000.bin & wait
cat > $W/players <<'P'
drop-4.5|Dropout|20% switched off
small-4.5|Small network|238 weights
early-4.5|Early version|8,000 updates
drop-2.5|Dropout|35% switched off
small-2.5|Small network|238 weights, 9% slips
early-2.5|Early version|2,000 updates
P
cat > $W/notes <<'P'
A red outline beside solid blue is dropout's commonest other move. Percentages: how often, in 1,000 tries. Dropout switches off different parts each time. A slip takes the small network to its own 2nd, 3rd or 4th choice.
Dropout and full strength go for 5 or more Tetrises. The small and early networks go for points, over the pieces left.
P
python3 tools/looks.py $W $O
