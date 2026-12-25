#!/bin/bash
# Real endless lives of one row of tools/twonets.sh, to hold against its estimate: ordinary play with the search on, deaths counted.
#   reallives.sh OUT.csv WORK ROW FIRST LAST     a stream of a million pieces each from FIRST to LAST. Rerun to resume.
set -e; mkdir -p "$2"; O=$(realpath -m "$1"); W=$(realpath "$2"); row=$3 a=$4 z=$5; cd "$(dirname "$0")/.."
T=$PWD; C="-DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1"; D="-DDIAL=64 -DDIAL_LOW=1200*3. -DDIAL_HIGH=1200*6e4 -DDISCOUNT=.997 -DREBORN=1"
export SPATIAL=1 DELTA=2 PRUNE_MASS=.9 SEARCHED=1 TIMED=1 SEARCH=3 SEARCH_ABOVE=-99 SEARCH_DEPTH=2 SEARCH_NEXT=3
case $row in # H64 and P64 as in tools/twonets.sh, DIES the 40% record's player at a ten-thousandth of its price
 DIES) export WIDTH=24 PRICE=386970.0486455377 SEARCH_ABOVE=-16 SEARCH_DEEP_ABOVE=-12 PRUNE_BELOW=-10 PRUNER_NET=$T/models/pruner/endless-steady40-54-by-losses-1.net; F="-DROWF=36 -DCOLF=24 -DHID=96 $C" M=models/tetris-s24-36-24-96-steady40-61-long.bin;;
 H64) export WIDTH=24 PRICE=4270000.0 SEARCH_DEEP_ABOVE=-6.7 PRUNE_BELOW=-6 PRUNER_NET=$T/models/pruner/larger-high-dial-3-by-losses-1.net; F="-DROWF=36 -DCOLF=24 -DHID=96 $C $D" M=models/tetris-s24-36-24-96-high-dial-1.bin;;
 P64) export WIDTH=16 PRICE=1560000.0 SEARCH_DEEP_ABOVE=-7.2 PRUNE_BELOW=-5.2 PRUNER_NET=$T/models/pruner/larger-high-dial-3-by-losses-1.net; F="-DROWF=24 -DCOLF=16 -DHID=64 $C $D" M=models/tetris-rc-high-dial-1.bin;;
 *) echo "no row $row"; exit 1;; esac
make -s ARCH=native CAP=1 WIDTH=$WIDTH SPATIAL=1 DELTA=2 BUILD="$W/build" CFLAGS="$F -DLONG_CYCLE=1" "$W/build/doomboth"
[ -s "$O" ] || echo stream,pieces,deaths,tetrises,lines,seconds > "$O"
export O W M PIECES=${PIECES:-1000000}
one(){ grep -q "^$1," "$O" && return; r=$("$W/build/doomboth" spells $M $1 $PIECES 0 "$W/s$1" 2>"$W/t$1"); rm -f "$W/s$1"; echo "$1,$r,$(cut -d, -f1 "$W/t$1")" >> "$O"; rm -f "$W/t$1"; }; export -f one
seq $a $z | xargs -P "${WORKERS:-$(nproc)}" -I{} bash -c 'one {}'
