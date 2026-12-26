#!/bin/bash
# Perfect tens against time a move (PLAN.md): whole games of one setting of src/tentime.c.   tools/tentime.sh OUT NAME FIRST GAMES [CORES]
# NAME is a line of tools/tentime.txt (or SETTINGS=file): name top within SHAPE1 [TWO SHAPE2 [THREE SHAPE3]]. Or name from:setting,from:setting: another setting from so many pieces to come. Files of 250 games in OUT, NAME-FIRST.csv and .trace (tools/tentime.py); finished ones are kept: run it again to go on.
# The fast build (SWIFT=1) is the default where the processor has AVX-512 (avx512f, avx512bw, avx512vbmi): the same games in 0.71 of the time for today, 0.65 for fourth40. SWIFT=0 is the ordinary one. SWIFT=2 is a little faster still, but its 16-bit sums turn near ties, so about one game in ten goes another way. The program is built once in OUT and kept: use one OUT folder a build, and the same build for both sides of a timing.
# SCRATCH=rows or columns builds the player for the networks of tools/tenscratch.sh. A folder keeps one build, so give each shape its own. SHAPE="-DWIDTH=24 -DROWF=36 -DHID=96" is the larger network, as there.
# PRUNER_NET=file and PRUNE=8,share are another pruner and the share of its odds kept in the last ten pieces; before those the share is in the setting (the .95s of tools/tentime.txt).
# MODEL=file plays another network (m: before the path for one with its well on the left). TIMING=1 plays the GAMES once, one job at a time, and prints average and median ms a move. Needs build/table10.bin (make test-ten makes it, about 7 minutes on 4 cores).
set -e; mkdir -p $1; export O=$(cd $1 && pwd) NAME=$2; cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || make build/table10.bin
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1"
[ -z "$SCRATCH" ] || F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1"; [ "$SCRATCH" != rows ] || F="$F -DCOLF=0 -DRESIDUAL=0"; F="$F $SHAPE"
if [ -z "$SWIFT" ]; then SWIFT=1; for x in avx512f avx512bw avx512_vbmi; do grep -qw -e $x -e ${x/_/} /proc/cpuinfo || SWIFT=0; done; fi
[ "$SWIFT" = 0 ] || F="$F -DFAST=1 -DSWIFT=$SWIFT -mprefer-vector-width=512"
[ -x $O/tentime ] || { gcc $F src/tentime.c -lm -o $O/tentime.x; mv $O/tentime.x $O/tentime; }
export MARGIN=1 PRUNE=${PRUNE:-8,.95} REPLIES=3 TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=${PRUNER_NET:-$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net} M=${MODEL:-models/hundred/ten-ending-2.bin}
read -r n top within s1 two s2 three s3 < <(grep "^$2 " ${SETTINGS:-tools/tentime.txt}); [ "$n" = "$2" ]
[[ $top != *:* ]] || { export SPLIT=$top SETTINGS=${SETTINGS:-tools/tentime.txt}; top=0; }
[ "$top" = 0 ] || export ONE="$top $within" SHAPE1=$s1; [ -z "$two" ] || export TWO=$two SHAPE2=$s2; [ -z "$three" ] || export THREE=$three SHAPE3=$s3
if [ "$TIMING" ]; then TRACE=$O/$2.timing $O/tentime $3 $4 $M > $O/$2.timed; python3 - $O/$2.timing $2 <<'P'
import sys,struct,statistics as s
t=[x[3]*1e3 for x in struct.iter_unpack('4f',open(sys.argv[1],'rb').read()) if x[0]>0]; print(f'{sys.argv[2]},{len(t)},{sum(t)/len(t):.3f},{s.median(t):.3f},{sorted(t)[int(.9*len(t))]:.2f},{sorted(t)[int(.99*len(t))]:.1f},{max(t):.0f}')
P
exit; fi
one(){ o=$O/$NAME-$1; [ -f $o.csv ] && return; TRACE=$o.trace.t $O/tentime $1 250 $M > $o.t && [ $(wc -l < $o.t) = 251 ] && mv $o.trace.t $o.trace && mv $o.t $o.csv || { echo "FAILED $NAME $1" >&2; exit 255; }; }; export -f one
seq $3 250 $(($3+$4-1)) | xargs -P${5:-4} -I{} bash -c 'one {}'
