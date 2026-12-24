#!/bin/bash
# Steps 3 and 4 of tools/simple.sh alone, for a rows-only network of any width: its own close calls played out, then the fit through the search.
#   tools/last_step.sh NETWORK OUT "FILTERS ROW HIDDEN"     settings are simple.sh's. OUT/network.bin is the result. The same line resumes.
# The pruner and the two-ahead table are playout_labels.sh's borrowed ones, for the playouts and the fit alike.
set -e; cd "$(dirname "$0")/.."; M=$PWD/models; net=$(realpath "$1"); mkdir -p "$2"; out=$(cd "$2" && pwd); read f r h <<< "$3"; cores=${CORES:-$(nproc)}
[ $((h%16)) = 0 ] && swift=1 || swift=0 # SWIFT needs a hidden layer in 16s
shape="-UWIDTH -DWIDTH=$f -DROWF=$r -DHID=$h -DCOLF=0 -DRESIDUAL=0"
common="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DTETRIS_ONLY=1 -DFAST=1 -DSWIFT=$swift $shape"
search="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024"
say(){ echo "$(date -u +%H:%M:%S) $*" | tee -a "$out/log.txt"; }
for p in revalue leaves; do [ -x "$out/$p" ] || gcc $common $search src/$p.c -lm -o "$out/$p"; done; [ -x "$out/searchfit" ] || gcc $common fitted/searchfit.c -lm -o "$out/searchfit"
[ -f "$out/network.bin" ] && exit
say "playouts, $(ls "$out"/playouts/*.csv 2>/dev/null | wc -l) of 260 chunks there"
NET=$net SHAPE="$shape" SWIFT=$swift tools/playout_labels.sh "$out/playouts" 60101 60360 $cores; [ $(ls "$out"/playouts/*.csv | wc -l) = 260 ]; say "playouts done"
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt; w=$out/fit; mkdir -p "$w"
cat "$out"/playouts/*.csv > "$w/raw"; awk -F, -v n=$(wc -l < "$w/raw") -v o="$w/part" '$5==0&&NR>(p+1)*n/4{p++}{print>(o p+0)}' "$w/raw"
for p in 0 1 2 3; do { "$out/revalue" "$net" < "$w/part$p" > "$w/v$p" 2> "$w/v$p.err" && "$out/leaves" "$net" < "$w/v$p" > "$w/l$p" 2> "$w/l$p.err"; } & done; for p in $(jobs -p); do wait $p; done
cat "$w"/v[0-3] > "$w/labels.txt"; cat "$w"/l[0-3] > "$w/labels.leaves"; rm "$w"/raw "$w"/part? "$w"/v? "$w"/l?; say "searched"
awk -F, '$5==0{n++}n>200{exit}{print}' "$w/labels.txt" > "$w/few"; "$out/leaves" "$net" < "$w/few" > "$w/few.leaves" 2> /dev/null
SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.03 LEVEL=.1 FREE=1 MARK=10 EVERY=750 "$out/searchfit" 1 3000 "$net" "$w/network.tmp" "$w/labels.txt" "$w/few" "$w/labels.leaves" "$w/few.leaves" > "$w/log.txt"
rm "$w/labels.leaves" "$w/few.leaves"; mv "$w/network.tmp" "$out/network.bin"; say "fitted"
