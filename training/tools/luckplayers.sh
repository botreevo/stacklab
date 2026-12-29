#!/bin/bash
# Does a level's push depend on who is playing? (PLAN.md, "Does the hunt's luck solver give each kind of player the same push?")   tools/luckplayers.sh OUT FIRST HUNTS CORES     then tools/luckplayers.py OUT OUT.csv
# Two rules, the best solve in the small table and the approved strengths, both by the app's pair of networks; three players; +1, +2, +5, +10, +20; the same hunts for all. Finished files are kept
set -e; mkdir -p $1; export O=$(cd $1 && pwd) F=$2 N=$3; K=$4; cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || [ -s $O/table8.bin ] || make build/table10.bin
[ -s $O/table8.bin ] || python3 -c "
import struct,sys
f=open('build/table10.bin','rb');o=open(sys.argv[1],'wb')
for d in range(8):
    b=f.read(8);o.write(b);o.write(f.read(24*struct.unpack('Q',b)[0]))" $O/table8.bin
[ -x $O/pushten ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DCLOCK=340 -DTWOCLOCKS=100 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 src/pushten.c -lm -o $O/pushten
export M=$PWD/models/hundred TABLE=$PWD/results/luck/budget/small/up.txt PACE=small CLAIMCAP=1 TEN_TABLE=$O/table8.bin THIRD=1 UNDER=.001 MARGIN=1 PRUNE=8,.95 REPLIES=3 PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net; export DEALMODEL=x:l:$M/ten-ending-4.bin+x:l:$M/ten-careless-1.bin
one(){ o=$O/$1-$2-$3; [ -s $o.csv ] && return; look=0 who=x:m:$M/ten-ending-4.bin; case $2 in strongest) look=3 who=x:$M/ten-candidate-1.bin;; slips) export SLIP=.05;; loose) export CARELESS=.3;; esac
 [ $1 = approved ] || export WORTH=budget; $O/pushten $4 $F $N $look $who 2> $o.time > $o.tmp; [ $(wc -l < $o.tmp) = $N ] && mv $o.tmp $o.csv; }; export -f one
for l in 1 2 5 10 20; do a=$(awk -F, -v l=$l '$1==l{print $3}' app-luck/ten-deep90/strengths.csv); b=$(python3 -c "print(repr(98*(.0425*$l)**2))"); for p in strongest slips loose; do echo solver $p $l $b; echo approved $p $l $a; done; done | xargs -P$K -L1 bash -c 'one "$0" "$@" || exit 255'
