#!/bin/bash
# Where the app's old and mended pairs disagree most about a perfect ten, which is nearer? (PLAN.md, "Does the mended pair underrate a kind of good board?")   STEP=1|2 tools/tenunder.sh OUT CORES, tools/tenunder.py between and after
# 1: hunts with even pieces and at +10 dealt by each pair, played by ten-candidate-1, and what each pair says at once of every board.  2: what each says searched of the boards picked, and the best player's games from them. Finished parts are kept
set -e; mkdir -p $1/{hunts,play}; export O=$(cd $1 && pwd) K=$2; cd "$(dirname "$0")/.."; export T=$PWD S=$PWD/models/shared/teachers
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DTEN=1"
[ -x $O/tentime ] || { gcc -w $F -DCLOCK=340 -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenearly.c -lm -o $O/tenearly; for p in tenspots tentime; do gcc -w $F -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DPRUNER=1 -DSWIFT=1 src/$p.c -lm -o $O/$p; done; }
export TEN_TABLE=$T/build/table10.bin; old="$S/ten-ending-4-mirrored.bin $S/ten-careless-1-mirrored.bin"; mended="$S/ten-mended-ending-mirrored.bin $S/ten-mended-careless-mirrored.bin"; export old mended
claims(){ [ -s $1.$2 ] || { $O/tenearly ahead ${!2} 1 9 $1.$2.t $1 && mv $1.$2.t $1.$2; }; }; export -f claims
play(){ o=$O/play/$1; [ -s $o.csv ] || { n=$(wc -l < $O/picked.txt); m=$((n-$1)); TABLE=10 LASTDEEP=1 BELIEVE=10 FLOOR=1e-6 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.85 SPLIT=0:keep95,13:top12-85,26:g9.6-3.2-80 SETTINGS=$T/tools/tentime.txt SEED=98700000000 FROM=$O/picked.spots EACH=$2 $O/tentime $1 $((m<20?m:20)) $T/models/hundred/ten-candidate-1.bin > $o.t && mv $o.t $o.csv; }; }; export -f play
case ${STEP:-1} in
1) for i in 0 1 2 3; do echo even $((1760000+i*1000)) 1000 0 r:${mended/ /+r:}; echo old $((1764000+i*1000)) 1000 .56879 x:l:models/hundred/ten-ending-4.bin+x:l:models/hundred/ten-careless-1.bin; echo mended $((1764000+i*1000)) 1000 .58677 r:${mended/ /+r:}; done > $O/list.txt
  DUMPS=1 PLAYER=x:models/hundred/ten-candidate-1.bin CLAIMCAP=1 tools/luckswap.sh $O/hunts $O/list.txt $K; python3 tools/tenunder.py boards $O; for f in $O/hunts/b-*.claims; do for p in old mended; do echo claims ${f%.claims} $p; done; done | ONCE=1 xargs -P$K -L1 bash -c '$0 "$@" || exit 255';;
2) for p in old mended; do echo claims $O/picked $p; done | xargs -P2 -L1 bash -c '$0 "$@" || exit 255'; [ -s $O/picked.spots ] || $O/tenspots $T/models/hundred/ten-candidate-1.bin 0 $O/picked.spots < $O/picked.txt
  for i in $(seq 0 20 $(($(wc -l < $O/picked.txt)-1))); do echo play $i ${EACH:-60}; done | xargs -P$K -L1 bash -c '$0 "$@" || exit 255';;
esac
