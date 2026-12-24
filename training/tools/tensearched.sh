#!/bin/bash
# tools/tensearched.sh OUT_PREFIX FIRST GAMES     the searching perfect-ten player's games for tools/tensearched.py: OUT_PREFIX.csv, .claims and .boards. Run from training/, after `make test-ten` has made build/table10.bin
# The player: ten-ending-1.bin, 3 landings within 1 of the best, two pieces further with 3 replies, exact from 8 to come, the game's own ending. About 1.5 ms a move. Finished files are kept
set -e; o=$1; [ -s $o.csv ] && exit; p=build/tensearched
[ -x $p ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tenplay.c -lm -o $p
KIND=1 DEPTH=8 SAYS=8 CLAIMS=$o.claims BOARDS=$o.boards MARGIN=1 PRUNE=8,.95 REPLIES=3 TEN_TABLE=build/table10.bin PRUNER_NET=models/pruner/tetris-only-1-24000-avg3000-medium.net $p $2 $3 3 models/hundred/ten-ending-1.bin > $o.part; mv $o.part $o.csv
