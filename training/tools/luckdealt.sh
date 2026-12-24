#!/bin/bash
# How much luck do the app's luck levels deal? tools/luckdealt.sh WORK [CORES]     about 45 minutes on four cores; run it again and it makes what's missing. Read with tools/luckdealt.py WORK.
# 100 pieces by the perfect-ten player (src/tenluck.c, ALL=1), 2,000 games a level and 4,000 at 0. The whole game by the record network with its search (src/dealtbest.c), 1,000 a level and 2,500 at 0.
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; export NES=$PWD/app/nes-value.weights TENNET=$PWD/models/hundred/ten-ending-1.bin TEN_TABLE=$W/table4.bin
if [ ! -x $W/dealtbest ]; then
 g++ -O3 -fopenmp -march=native -fpermissive -w -Isrc -o $W/finishall tools/finishall.cpp; $W/finishall 4 1 $W/table4.bin > /dev/null # the last pieces' exact chances
 gcc $(printf 'include Makefile\nshow:\n\t@echo $(GOALS)\n' | make -s -f - show ARCH=native) -DKNOWNI=1 -DCACHES=3 -w src/tenluck.c -lm -o $W/tenluck
 gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 -w src/dealtbest.c -lm -o $W/dealtbest
fi
# app-luck/README.md's pulls: 1 at +1, 2.4 at +2 and 1.5 more a level; -1 at -1, -2.3 at -2 and 1.6 more a level
one(){ o=$W/$1_$2_$3; [ -f $o.csv ] && return; pull=$(awk -v l=$2 'BEGIN{print (l>=2?2.4+1.5*(l-2):l<=-2?-2.3+1.6*(l+2):l+0)}')
 if [ $1 = ten ]; then ALL=1 $W/tenluck ten worth $pull $3 $4 2>/dev/null | grep '^[0-9]' > $o.tmp; else $W/dealtbest $pull $3 $4 > $o.tmp; fi; [ $(wc -l < $o.tmp) = $4 ] && mv $o.tmp $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; export -f one
{ for l in 1 2 0 4 10 -1 -2 -4 3 5 6 7 8 9 $(seq 11 20) 25 30; do for s in $(seq 0 500 $([ $l = 0 ] && echo 3500 || echo 1500)); do echo ten $l $s 500; done; done
  for l in 0 1 2 4 10; do for s in $(seq 0 125 $([ $l = 0 ] && echo 2375 || echo 875)); do echo whole $l $s 125; done; done; } | xargs -P${2:-4} -L1 bash -c 'one $0 "$@"'
# What pulls of 1 and 2.4 would each deal on the same boards, those of the games at levels 0, 1 and 2
mkdir -p $W/same; for l in "0 0" "1 1" "2 2.4"; do set -- $l; [ -f $W/same/$1.csv ] || { ALL=1 WOULD=1 $W/tenluck ten worth $2 0 1000 2>/dev/null | grep '^[0-9]' > $W/same/$1.tmp && mv $W/same/$1.tmp $W/same/$1.csv; } & done; wait
echo "all there"
