#!/bin/bash
# Builds everything the game-mode study plays with into DIR: bash tools/modebuild.sh DIR   (from training/)
# Judges need the START their network was trained with, -10 for every survivor so far. Without it they still run, but
# rate all seven pieces the same on dangerous boards, so the adversary goes easy where it matters.
# To check a build, `DIR/zen100 DIR/judge.so models/survive-long-1.bin models/zen-countdown-100.bin .5 3000 600000 25`
# starts with games of 284, 186 and 108 pieces. Without -march=native, long games can drift apart from rounding.
set -e; O=$1; mkdir -p $O
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DLONG_CYCLE=1"
BAND="-DWIDTH=32 -DCAP=1 -DSPATIAL=0 -DDELTA=0 -DSTART=-10"
LARGE="-DWIDTH=16 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512"
LIB="-shared -fPIC -fvisibility=hidden"
$C $BAND $LIB src/judge.c -lm -o $O/judge.so               # models/survive-long-1.bin
$C $LARGE $LIB src/judge.c -lm -o $O/judgerc.so            # models/survive-rc-bank-1.bin
$C $LARGE $LIB src/judgeboth.c -lm -o $O/judgeboth.so      # models/both-rc-3e8.bin with JUDGE_PRICE=3e8
# Players. Networks trained with only Tetrises counting must be played that way too.
$C $LARGE -DKIND=0 src/mode.c -lm -ldl -o $O/bothrc
$C $LARGE -DKIND=0 -DTETRIS_ONLY=1 src/mode.c -lm -ldl -o $O/tetrisrc
$C $BAND -DKIND=0 src/mode.c -lm -ldl -o $O/both
$C $BAND -DKIND=0 -DTETRIS_ONLY=1 src/mode.c -lm -ldl -o $O/tetrisband
$C -DKIND=2 src/mode.c -lm -ldl -o $O/hand
for cap in 100 500; do $C -DKIND=3 -DWIDTH=32 -DCAP=$cap -DSPATIAL=0 -DDELTA=1 src/mode.c -lm -ldl -o $O/zen$cap; done
# The same players for src/restart.c
$C $LARGE -DKIND=0 src/restart.c -lm -ldl -o $O/re-bothrc
$C $LARGE -DKIND=0 -DTETRIS_ONLY=1 src/restart.c -lm -ldl -o $O/re-tetrisrc
$C $BAND -DKIND=0 src/restart.c -lm -ldl -o $O/re-both
$C $BAND -DKIND=0 -DTETRIS_ONLY=1 src/restart.c -lm -ldl -o $O/re-tetrisband
$C -DKIND=2 src/restart.c -lm -ldl -o $O/re-hand
for cap in 100 500; do $C -DKIND=3 -DWIDTH=32 -DCAP=$cap -DSPATIAL=0 -DDELTA=1 src/restart.c -lm -ldl -o $O/re-zen$cap; done
