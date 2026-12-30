#!/bin/bash
# lessons and fits of both steps; finished files are kept
. ./env.sh # the build flags, today's networks and search settings, REPO=the training folder; runs in a work folder beside it
les(){ # dir A,B low high leaf walk
 export D=$1 AB=$2 LO=$3 HI=$4 LEAF=$5 WALK=$6 N=$7
 seq 0 17 | xargs -P4 -I{} sh -c '[ -e $D/{}.les ] || { SWAP=$(({}%2)) PRUNE=10,.95 O/back $AB $LO $HI $LEAF $N .001 $D/{}.part c/{} && mv $D/{}.part $D/{}.les; }' 2>&1; }
fit(){ # name seed start last files
 local n=$1 s=$2 b=$3 l=$4; shift 4; [ -e f/$n.bin ] || { LAST=$l OTHER=1 GAP=100 LOG=.3 RATE=1e-3 EVERY=60000 O/fit $s ${STEPS:-240000} $b f/$n.part 6 "$@" > f/$n.log && mv f/$n.part f/$n.bin; }; }
files(){ for i in 14 15; do echo $1/$i.les; done; for i in 14 15; do echo les/l/$i-12.les les/l/$i-11.les; done; for i in $(seq 0 13) 16 17; do echo $1/$i.les les/l/$i-12.les les/l/$i-11.les ${2:+$2/$i.les}; done; }
judge(){ TABLE=10 LASTDEEP=1 SETTINGS=$REPO/results/tens/last/ways.txt TRY=keep95 VALUES=1 O/tentime edges bank/all bank/x12part.csv f/$1.bin > j/$1-12v.csv; }
date -u; les l1 $C1,$C2 12 14 11 6 8; date -u
F1=$(files l1); fit s1-1 11 $C1 14 $F1 & fit s1-2 12 $C2 14 $F1 & wait; judge s1-1 & judge s1-2 & wait; date -u; echo STEP1
[ "$1" = 1 ] && exit
mkdir -p l3
les l2 f/s1-1.bin,f/s1-2.bin 15 17 14 5 8; date -u; les l3 f/s1-1.bin,f/s1-2.bin 18 18 14 4 2; date -u
F2="$(files l2 l1) $(for i in $(seq 0 13) 16 17; do echo l3/$i.les; done)"; export STEPS=360000
fit s2-1 21 f/s1-1.bin 18 $F2 & fit s2-2 22 f/s1-2.bin 18 $F2 & wait; judge s2-1 & judge s2-2 & wait; date -u; echo STEP2
B=$PWD; cd $REPO; export BOARDS=boards25f; for q in 1 2 3 4 5; do export SEED=$((10+q)); for s in 1 2; do LATE=18 tools/tenlast.sh play g$s-$q $T0,$B/f/s2-$s.bin deep80-12-85-t80-last; done; date -u; done; echo GAMES
