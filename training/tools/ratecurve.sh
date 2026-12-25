#!/bin/bash
# A point on the curve of life against Tetris rate (RESULTS.md, "The same search at other Tetris rates"): endless players with the pruned search.
#   ratecurve.sh rate  WORK STREAM PIECES            Tetris rate from four streams, STREAM on, PIECES each (four cores)
#   ratecurve.sh time  WORK STREAM PIECES            one stream on one core: µs a move. Take it in turns with the 40% player, all else idle
#   ratecurve.sh lives WORK SEEDS                    lives by replay into WORK/lives.csv (tools/searchlives.py); SEEDS as 57,58
# The player: NETWORK (a full path) PRICE (points a life) DEEP (two ahead above this log risk) WHOLE (above it the pruner is off) PRUNER_NET (a full path)
#   LEVELS (lives only: where replays start and stages end). DIAL=1 for a high dial, with LOOK=.997 unless said (left out before 25 December, 02:20 UTC, by mistake). LOW=30. HIGH=1e8 for one over another range, in Tetrises a life (LOW with a dot), LOOK=.99 or .997 for the discount it was trained with, and what a death leads to.
#   ABOVE (-16): one ahead above this log risk, for a player whose boards go lower
# The 40% player: NETWORK=$PWD/models/tetris-s24-36-24-96-steady40-61-long.bin PRICE=7004179880.48 DEEP=-12 WHOLE=-10 PRUNER_NET=$PWD/models/pruner/endless-steady40-54-by-losses-1.net
# rate and time print network,price,two_ahead_above,whole_above,stream,pieces,deaths,tetris_rate_pct,us_a_move,searched_pct,two_ahead_pct
set -e; [ "$DIAL" ] && LOOK=${LOOK:-.997}; what=$1; mkdir -p "$2"; export W=$(cd "$2" && pwd); shift 2; cd "$(dirname "$0")/.."
export WIDTH=24 SPATIAL=1 DELTA=2 PRUNE_MASS=.9 PRUNE_BELOW=$WHOLE PRUNER_NET NETWORK PRICE DEEP WHOLE
F="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1${DIAL:+ -DDIAL=64 -DDIAL_LOW=1200*${LOW:-3.} -DDIAL_HIGH=1200*${HIGH:-6e4}}${LOOK:+ -DREBORN=1 -DDISCOUNT=$LOOK}"
if [ $what = lives ]; then SEEDS=$1 TIMES=${TIMES:-10,20,10,10} FLAGS="$F" WORK=$W/sl$WHOLE python3 tools/searchlives.py $W/lives.csv $NETWORK $PRICE "3@${ABOVE:--16}+2x3@$DEEP"; exit; fi
export B=$W/build${DIAL:+-dial}; [ -x $B/doomboth ] || make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2 BUILD=$B CFLAGS="$F -DLONG_CYCLE=1" $B/doomboth
one(){ f=$(mktemp -p $W); o=$(SEARCH=3 SEARCH_ABOVE=${ABOVE:--16} SEARCHED=1 SEARCH_DEPTH=2 SEARCH_NEXT=3 SEARCH_DEEP_ABOVE=$DEEP TIMED=1 $B/doomboth spells $NETWORK $1 $2 5 $f.s 2>$f.t)
 python3 -c "
n,d,t,l=map(int,'$o'.split(','));s,a,b=map(float,open('$f.t').read().split(','));print('$(basename $NETWORK .bin),%.6g,$DEEP,$WHOLE,$1,%d,%d,%.2f,%.1f,%.3f,%.4f'%(float('$PRICE'),n,d,400*t/l,1e6*s/n,100*a,100*b))"; rm -f $f $f.s $f.t; }
export -f one
if [ $what = time ]; then one $1 $2; else seq $1 $(($1+3)) | xargs -P4 -I{} bash -c "one {} $2" | tee /dev/stderr | awk -F, '{n+=$6;d+=$7;r+=$8;b+=$11}END{printf "all: %d pieces, %d deaths, rate %.2f%%, two ahead %.4f%%\n",n,d,r/NR,b/NR}'; fi
