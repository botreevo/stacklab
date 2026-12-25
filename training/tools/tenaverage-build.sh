#!/bin/bash
# Sets up WORK for tools/tenaverage.sh to play d1 and the average d1+d2+L2+R8 (RESULTS.md, "Averaging networks for perfect tens"):   tools/tenaverage-build.sh WORK TABLE
# WORK/nets must hold d1.bin, d2.bin, L2.bin and R8.bin. TABLE is table10.bin (TENS.md). It checks its first games against known ones.
set -e; W=$(realpath $1); T=$(realpath $2); cd "$(dirname "$0")/.."; [ $W/table10.bin -ef $T ] || ln -sf $T $W/table10.bin
(cd $W/nets && sha1sum -c <<< "27294d1b30e533e5820b327472e48938f7e4695b  d1.bin
9db5a81be547008ecb131ebd81a0a866e8abd7b2  d2.bin
4ba4665717ccb9f80733c4571a08c863ab10895f  L2.bin
a93129c4025aa08f831f2a2231c0b3abf0f5e4f2  R8.bin")
H="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEVENLY=1 -DKNOWNI=1 -DTEN=1"; LIB="-DCACHES=1 -shared -fPIC -fvisibility=hidden -Wl,-Bsymbolic src/guest.c"; P="-DCLOCK=340 -DSPREAD=1 -DWIDTH=16 -DCACHES=3 -DPRUNER=1 src/tenplay.c"
gcc $H -DWIDTH=16 -DEXPECT=1 -DSURVIVAL=0 -DCOLF=0 -DRESIDUAL=0 $LIB -lm -o $W/R.so # CLOCK is 100 for this one, as it was trained
gcc $H -DCLOCK=340 -DSPREAD=1 -DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 $LIB -lm -o $W/L.so
gcc $H $P -lm -o $W/play; gcc $H -DGUESTS=1 $P -lm -ldl -o $W/playG
cat > $W/mixes.txt <<'M'
four playG ./L.so:nets/L2.bin,./R.so:nets/R8.bin nets/d1.bin nets/d2.bin
d1 play - nets/d1.bin
M
cd $W; export TEN_TABLE=$W/table10.bin; for v in DEPTH KIND PRUNE COUNT DEEP LUCK GUESTS; do unset $v; done
[ "$(./play 46000000 1000 0 nets/d1.bin 2>/dev/null | md5sum | cut -c1-8) $(GUESTS=./L.so:nets/L2.bin,./R.so:nets/R8.bin ./playG 46000000 1000 0 nets/d1.bin nets/d2.bin 2>/dev/null | md5sum | cut -c1-8)" = "57e41ce2 c3e5d602" ] && echo "ready: the first 1,000 games of both are as they were" || { echo "games differ from the known ones"; exit 1; }
