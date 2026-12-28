#!/bin/bash
# Luck counted as push, for TurboStack's levels and the hunt for a perfect ten. Measuring only. tools/pushluck.sh WORK LIST [CORES]     finished files are kept: run it again and it makes what's missing. Read with tools/pushluck.py.
# LIST has a line a run: NAME FIRST GAMES KIND ARGS...
#   app PULL SLIP      the app's 130 lines by nes-value playing greedily (src/pushapp.c)
#   best PULL          the same game by the record network with its search (src/dealtbest.c)
#   ten S LOOK UNDER EACH     the hunt (src/pushten.c), LOOK=3 with 1.5 ms of search, 0 without. EACH=1 scales every deal by its own spread. UNDER=chance: worth is the chance itself; tilt: the odds go as 1 + S x chance; tilt:A: as that to the power A; net:FILE: the trained dealer (src/dealernet.h), S the level; bend:A: x goes as A x chance / (chance + S); a file: that table of the best rule, by its full path; a number: its logarithm, with that floor. ten3 instead of ten: the third from last is lucky too, after three types that can't lead to a ten are taken out (THIRD in src/pushten.c)
#       UNDER=dealv:FILE, S the budget, below 0 for bad luck: the same push for every hunt by the small trained dealer (src/dealv.h)
#       UNDER=dealp:PRICE:FILE, S the budget: the same push for every hunt and a price on unlikely luck (src/dealp.h)
#       UNDER=purse:FILE, S the budget: the same push for every hunt by the trained dealer (src/pursenet.h)
#       UNDER=even:STRENGTH:K:C, S the level: the level's push for every hunt (src/evenpush.h). LATER=file for STRENGTH 0
#       UNDER=budget:PACE:FILE, S the budget: the same push for every hunt (src/pushbudget.h; FILE by its full path from tools/budgetdeal.c, or with PACE small results/luck/budget/small)
# DUMPS=1: every deal's seven chances, WORK/NAME_FIRST.deals7 (DUMP in src/pushten.c). KEEPS=1: WORK/NAME_FIRST.keep, to train a dealer on
# EVERY=1: every deal's mean square of x but the third from last, WORK/NAME_FIRST.deals. The csv ends with the best odds any one piece had in a deal before it
#   CARELESS=.3 for all of LIST: another weaker player (src/pushten.c)
#   SLIP=.02 for all of LIST: a weaker player in the hunt, who takes any landing at all on that share of moves
# Makes WORK/NAME_FIRST.csv and, for app and best, WORK/NAME_FIRST.deals: each deal's mean square of x
set -e; mkdir -p $1; export W=$(cd $1 && pwd); L=$(realpath $2); cd "$(dirname "$0")/.."; . tools/recordplayer.env; export NES=$PWD/app/nes-value.weights TEN_TABLE=$W/table8.bin TENMODEL=$PWD/models/hundred/ten-ending-2.bin
[ -f $W/table8.bin ] || { g++ -O3 -fopenmp -march=native -fpermissive -w -Isrc -o $W/finishall tools/finishall.cpp; $W/finishall 8 1 $W/table8.tmp > /dev/null; mv $W/table8.tmp $W/table8.bin; } # the last Tetris exactly, about 5 minutes on four cores
[ -x $W/pushapp ] || gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/pushapp.c -lm -o $W/pushapp
[ -x $W/pushten ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/pushten.c -lm -o $W/pushten
[ -x $W/dealtbest ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 -w src/dealtbest.c -lm -o $W/dealtbest
one(){ o=$W/$1_$2; [ -f $o.csv ] && return; f=$2 n=$3; case $4 in
  app) DEALS=$o.deals $W/pushapp $5 $6 $f $n;; best) DEALS=$o.deals $W/dealtbest $5 $f $n;;
  ten|ten3) [ $4 = ten ] || export THIRD=1; if [ "$8" = 1 ]; then export EACH=1; fi; if [ "$7" = chance ] || [ "${7%%:*}" = tilt ] || [ "${7%%:*}" = bend ]; then export WORTH=${7%%:*}; case $7 in *:*) export RAISE=${7#*:};; esac; elif [ "${7%%:*}" = even ]; then export WORTH=even EVEN=${7#*:}; elif [ "${7%%:*}" = budget ]; then t=${7#*:}; export WORTH=budget PACE=${t%%:*} TABLE=${t#*:}; elif [ "${7%%:*}" = purse ] || [ "${7%%:*}" = dealv ]; then export WORTH=${7%%:*} DEALER=${7#*:}; elif [ "${7%%:*}" = dealp ]; then t=${7#*:}; export WORTH=dealp PRICE=${t%%:*} DEALER=${t#*:}; elif [ "${7%%:*}" = net ]; then export WORTH=net DEALER=${7#*:}; elif [ -f "$7" ]; then export WORTH=table TABLE=$7; else export UNDER=$7; fi; [ -z "$DUMPS" ] || export DUMP=$o.deals7; [ -z "$FEELS" ] || export FEEL=$o.feel; [ -z "$KEEPS" ] || export KEEP=$o.keep; [ -z "$EVERY" ] || export DEALS=$o.deals; LEFT=$o.left MARGIN=1 PRUNE=8,.95 REPLIES=3 $W/pushten $5 $f $n $6 $TENMODEL 2>$o.time;; esac > $o.tmp
 [ $(wc -l < $o.tmp) = $n ] && mv $o.tmp $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; export -f one
xargs -P${3:-4} -L1 bash -c 'one $0 "$@"' < $L
echo "$2: all there"
