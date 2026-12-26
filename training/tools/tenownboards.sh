#!/bin/bash
# Are the networks from random weights truer on boards from their own games? (PLAN.md)   tools/tenownboards.sh OUT NETS [LIST=BUILD:NETWORK...]    4 cores, about an hour and a half
# NETS holds d1.bin, rows-7-133000.bin, rows-8-134000.bin, columns-7-66000.bin and columns-8-66000.bin. More lists, such as never1=d1:never1, are judged after the first two. Finished files are kept: run it again to go on.
set -e; mkdir -p $1; export O=$(realpath $1) N=$(realpath $2); shift 2; cd "$(dirname "$0")/.."; T=$PWD; [ -s build/table10.bin ] || make build/table10.bin
export MARGIN=1 PRUNE=8,.95 REPLIES=3 TEN_TABLE=$T/build/table10.bin PRUNER_NET=$T/models/pruner/tetris-only-1-24000-avg3000-medium.net SHAPE1=.95,3,.95,1
C="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"
build(){ for p in teachers spots; do [ -x $O/$p-$1 ] || gcc $C "${@:2}" src/ten$p.c -lm -o $O/$p-$1; done; }
build d1 -DCLOCK=340 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1; build rows -DEXPECT=1 -DSURVIVAL=0 -DCOLF=0 -DRESIDUAL=0; build columns -DEXPECT=1 -DSURVIVAL=0
to(){ [ -s $1 ] || { "${@:3}" < $2 > $1.t && mv $1.t $1; }; }; export -f to
bank(){ s=; [ $2 = d1 ] || s=$2; for ((g=0;g<$4;g+=250)); do echo $((50000000+g)); done | OUT=$O/games-$1-$3 SCRATCH=$s MODEL=$N/$3.bin xargs -P4 -I{} bash -c 'b=$OUT-{}; [ -s $b.bank ] || { SHARE=.05 BANK=$b.t tools/tentime.sh $b.d today {} 250 1 && mv $b.t $b.bank; }'; cat $O/games-$1-$3-*.bank >> $O/$1.bank.t; }
list(){ L=$O/$1; [ -s $L.bank ] || { rm -f $L.bank.t; for x in "${@:2}"; do IFS=: read b n g <<< $x; bank $1 $b $n $g; done; mv $L.bank.t $L.bank; }
 to $L-a.spots $L.bank $O/spots-d1 $N/d1.bin 10 .7; to $L-b.spots $L.bank $O/spots-rows $N/rows-7-133000.bin 10 .7; python3 tools/tenownboards.py join $L-all.bin $L-a.spots $L-b.spots
 to $L-d1.csv $L-all.bin $O/teachers-d1 values $N/d1.bin 2 & to $L-rows7.csv $L-all.bin $O/teachers-rows values $N/rows-7-133000.bin 2 & wait; python3 tools/tenownboards.py good $L $L.bank $L-all.bin $L-d1.csv $L-rows7.csv; }
judge(){ L=$O/$1; to $L-judge-d1.csv $L.bin $O/teachers-d1 full $N/d1.bin 160 & to $L-judge-rows8.csv $L.bin $O/teachers-rows full $N/rows-8-134000.bin 160 & }
rest(){ L=$O/$1; to $L-rows8.csv $L.bin $O/teachers-rows values $N/rows-8-134000.bin 2 & to $L-columns7.csv $L.bin $O/teachers-columns values m:$N/columns-7-66000.bin 2 & to $L-columns8.csv $L.bin $O/teachers-columns values $N/columns-8-66000.bin 2 & wait; }
list old d1:d1:2000; list new rows:rows-7-133000:1400 rows:rows-8-134000:1400; judge old; judge new; wait; rest old; rest new; A="$O/old $O/new"
for x in "$@"; do l=${x%%=*}; list $l ${x#*=}:2000; judge $l; wait; rest $l; A="$A $O/$l"; done
python3 tools/tenownboards.py read $O/read.csv $A -- d1 rows7 rows8 columns7 columns8 > $O/read.txt; echo finished
