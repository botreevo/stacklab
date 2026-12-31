#!/bin/bash
# Part A of PLAN.md, "Hunting blind spots for perfect tens": tools/tenblind.sh OUT, from training/. OUT has bank-*.bin (src/tentime.c's BANK with SHARE=1 LEAST=1) and net-918.bin. Finished files are kept: run it again to go on. 16 plays a landing in the first pass (4 x FIRST), 400 in the second (8 x SECOND). No result depends on time.
set -e; O=$(realpath $1); [ -s build/table10.bin ] || make build/table10.bin; H=models/hundred
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"
gcc $F src/tenblind.c -lm -o $O/tenblind; export O BELIEVE=10 TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net
declare -A net=([today]=$H/ten-candidate-1.bin [covered]=$O/net-918.bin [columns]=$H/ten-columns-1.bin [ending]=m:$H/ten-ending-4.bin)
[ -s $O/live.bin ] || python3 tools/tenblind.py boards $O $O/bank-*.bin
[ -s $O/near.bin ] || head -c $((116*${NEAR:-600})) $O/live.bin > $O/near.bin # boards for the spells: 116 bytes each
job(){ [ -e $O/$1.csv ] || { shift_=$1; shift; "$@" > $O/$shift_.part && mv $O/$shift_.part $O/$shift_.csv; }; }; export -f job
pass(){ # WHAT PASS MODE FILE plays: every network, in 4 parts
 for n in today covered columns ending; do file=$4; [ $2 = 1 ] || { [ $1 = detours ] && file=$O/detours-pick-$n.csv || export PICK=$O/$1-pick-$n.csv; }
  for i in 0 1 2 3; do PART=$i,4 job $1-$2-$n-$i $O/tenblind $3 $file ${net[$n]} & done; wait; done; unset PICK; echo "$1 $2 $(date -u +%H:%M)"; }
for i in 0 1 2 3; do for n in today covered; do PART=$i,4 job ends-$n-$i $O/tenblind detours $O/near.bin ${net[$n]}; done & done; wait
[ -s $O/ends.csv ] || cat $O/ends-today-?.csv $O/ends-covered-?.csv > $O/ends.csv; echo "ends $(wc -l < $O/ends.csv)"
for w in given live detours; do f=$O/$w.bin m=landings; [ $w = detours ] && f=$O/ends.csv m=ends
 SEED=1 GROUPS=4 EACH=${FIRST:-4} pass $w 1 $m $f; python3 tools/tenblind.py second $O $w; SEED=2 GROUPS=8 EACH=${SECOND:-50} pass $w 2 $m $f; python3 tools/tenblind.py read $O $w > $O/$w.txt; done; echo BLINDDONE
