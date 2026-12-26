#!/bin/bash
# Luck in hunts with another network as the dealer (PLAN.md, "Strengths for the app's new perfect-ten network"): src/pushten.c with networks of both clocks in one program.   tools/luckswap.sh OUT LIST [CORES]
# LIST has a line a run: NAME FIRST GAMES STRENGTH DEALER. PLAYER= is the player, x:m:models/hundred/ten-ending-4.bin unless given, always with 1.5 ms of search as when the first strengths were found. x: before a path is for networks from random weights, m: for a well on the left, b: values a board both ways round and takes the larger, l: and r: ask by the lower edge (src/eval.c). A+B as the dealer is both, by the root of the product of their claims.
# Makes OUT/NAME_FIRST.csv, .left, and .deals7 (every deal's seven chances) and .boards with DUMPS=1. Finished files are kept: run it again to go on. SLIP=.02 for a weaker player.
set -e; mkdir -p $1; export W=$(cd $1 && pwd); L=$(realpath $2); cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || make build/table10.bin
[ -s $W/table8.bin ] || python3 -c "
import struct,sys
f=open('build/table10.bin','rb');o=open(sys.argv[1],'wb')
for d in range(8):
    b=f.read(8);o.write(b);o.write(f.read(24*struct.unpack('Q',b)[0]))" $W/table8.bin
[ -x $W/pushten ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DCLOCK=340 -DTWOCLOCKS=100 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 src/pushten.c -lm -o $W/pushten
export TEN_TABLE=$W/table8.bin THIRD=1 UNDER=.001 MARGIN=1 PRUNE=8,.95 REPLIES=3 PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net P=${PLAYER:-x:m:models/hundred/ten-ending-4.bin}
one(){ o=$W/$1_$2; [ -f $o.csv ] && return; [ -z "$DUMPS" ] || export DUMP=$o.deals7 BOARDS=$o.boards; LEFT=$o.left DEALMODEL=$5 $W/pushten $4 $2 $3 3 $P 2>$o.time >$o.tmp; [ $(wc -l < $o.tmp) = $3 ] && mv $o.tmp $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; export -f one
xargs -P${3:-4} -L1 bash -c 'one $0 "$@"' < $L; echo "$2: all there"
