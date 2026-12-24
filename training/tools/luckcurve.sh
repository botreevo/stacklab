#!/bin/bash
# ON HOLD since 24 December, 11:05 UTC: the rule for luck levels is not settled. Stopped after a few files; nothing is set from it.
# How much luck a pull deals, by game and player. tools/luckcurve.sh WORK STAGE [CORES]     run a stage again and it makes what's missing. Read with tools/luckcurve.py.
#   today: the app's points dealer at today's levels -10 to 20. app: nes-value, greedy, 130 lines. app100: the same player in 100 pieces. myth: the perfect-ten player in 100 pieces
#   hunt:  the hunt's dealer, chance^power with a floor of a thousandth, over a range of powers, for the perfect-ten player and for one that plays for points but clears no one to three lines
#   check: WORK/check.list, a line a run: KIND PULL FIRST GAMES
# A file is KIND_PULL_FIRST.csv
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; export NES=$PWD/app/nes-value.weights TENNET=${TENNET:-$PWD/models/hundred/ten-ending-1.bin} TEN_TABLE=$W/table4.bin
[ -f $W/table4.bin ] || { g++ -O3 -fopenmp -march=native -fpermissive -w -Isrc -o $W/finishall tools/finishall.cpp; $W/finishall 4 1 $W/table4.bin > /dev/null; }
[ -x $W/tenluck ] || gcc $(printf 'include Makefile\nshow:\n\t@echo $(GOALS)\n' | make -s -f - show ARCH=native) -DKNOWNI=1 -DCACHES=3 -w src/tenluck.c -lm -o $W/tenluck
[ -x $W/dealtapp ] || gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/dealtapp.c -lm -o $W/dealtapp
one(){ o=$W/$1_$2_$3; [ -f $o.csv ] && return; case $1 in
  app) $W/dealtapp $2 130 0 $3 $4;; app100) $W/dealtapp $2 1000 100 $3 $4;; myth) ALL=1 $W/tenluck ten worth $2 $3 $4 2>/dev/null | grep '^[0-9]';;
  hunt) ALL=1 UNDER=.001 $W/tenluck ten chance $2 $3 $4 2>/dev/null | grep '^[0-9]';; huntpoints) RULE=1 ALL=1 UNDER=.001 $W/tenluck score chance $2 $3 $4 2>/dev/null | grep '^[0-9]';; esac > $o.tmp
 [ $(wc -l < $o.tmp) = $4 ] && mv $o.tmp $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; export -f one
pulls(){ for l in 1 2 -1 -2 5 10 20 -5 -10 $(seq 3 4) $(seq 6 9) $(seq 11 19) -3 -4 $(seq -9 -6); do awk -v l=$l 'BEGIN{print l, (l>=2?2.4+1.5*(l-2):l<=-2?-2.3+1.6*(l+2):l+0)}'; done; }
{ case $2 in
 today) pulls | while read l p; do n=500; case $l in 1|2) n=6000;; -1|-2) n=2000;; esac; for s in $(seq 0 500 $((n-500))); do echo app $p $s 500; done; for s in $([ $n = 500 ] && echo 0 || echo 0 500 1000 1500); do echo app100 $p $s 500; echo myth $p $s 500; done; done;;
 hunt) for p in .02 .05 .1 .15 .2 .3 .4 .55 .75 1 1.5 2 3 -.02 -.05 -.1 -.15 -.2 -.3 -.4 -.55 -.75; do for s in 0 500; do echo hunt $p $s 500; done; for s in 0; do echo huntpoints $p $s 500; done; done;;
 check) cat $W/check.list;; esac; } | xargs -P${3:-4} -L1 bash -c 'one $0 "$@"'
echo "$2: all there"
