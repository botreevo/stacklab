#!/bin/bash
# The fits of PLAN.md's "One shared reading of the board, first check", with src/shared.c.
#   shared.sh WORK build               the three programs, and the table of exact endings that ten needs (about 7 minutes on four cores)
#   shared.sh WORK fit STEPS [SEED]    all 27, CORES at once (4). Rerun to resume: a finished fit isn't done again
#   shared.sh WORK play               how each finished fit plays, to WORK/play. Rerun to resume
#   shared.sh WORK joint STEPS [SEED]  (every 1,000 steps are kept, SAVE; rerun to go on from there) the second check: a first part trained by all three goals, by each two, and the third goal learned on those two's
#                                      ALL=64: only the one by all three, at that cut
#   shared.sh WORK alone STEPS [SEED]  each goal alone, nothing frozen
#   FOUR=1 before joint (at cut 64) or alone: 340, tens, endless and 10,000 pieces, from the players of PLAN.md's "The next shared network"
#   shared.sh WORK lost [DECISIONS]    what each fit's choices lose a move by its teacher's values, on fresh boards, to WORK/lost.csv
set -e; mkdir -p "$1"; export W=$(realpath "$1"); cd "$(dirname "$0")/.."; export M=$PWD/models TEN_TABLE=$W/table10.bin
declare -A net=([t340]=taught/tetris-only-1-24000-avg3000.bin [ten]=hundred/ten-18000-avg1000.bin [live]=survive-rc-1.bin)
[ -z "$FOUR" ] || net=([t340]=playouts/tetris-only-1-leaffit-then-playouts-1.bin [ten]=shared/teachers/ten-ending-4-mirrored.bin [live]=survive-rc-bank-1.bin [long]=shared/teachers/ten-thousand.bin)
goals="t340 ten live${FOUR:+ long}"
WIDE=${HID:+-DHID=$HID} # HID=96: wider hidden layers
case $2 in
build) B="gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=2 -DFAST=1 -DSURVIVAL=0 $WIDE"
 $B -DSWIFT=1 -DCAP=340 -DTETRIS_ONLY=1 src/shared.c -lm -o "$W/t340"; $B -DSWIFT=1 -DCAP=1 -DSTART=-10 src/shared.c -lm -o "$W/live"; $B -DCAP=100 -DCLOCK=340 -DTEN=1 -DRESTART=2 -DEXPECT=1 src/shared.c -lm -o "$W/ten"
 $B -DSWIFT=1 -DCAP=1 -DLONG=1 -DLONG_CYCLE=1 -DTETRIS_ONLY=1 -DDISCOUNT=.997 src/shared.c -lm -o "$W/long"
 [ -s "$TEN_TABLE" ] || { make -s ARCH=native BUILD="$W/make" "$W/make/table10.bin"; mv "$W/make/table10.bin" "$TEN_TABLE"; };;
fit) export STEPS=$3 SEED=${4:-1}
 one(){ # GOAL TEACHER CUT FROM FILE
  n=$1-$3-$4-s$SEED; [ -e "$W/$n.done" ] && return; [ -z "$5" ] || export FIRST=$M/$5
  CUT=$3 "$W/$1" $SEED $STEPS "$M/$2" "$W/$n" > "$W/$n.log" && touch "$W/$n.done"; }; export -f one
 { for g in t340 ten live; do echo "$g ${net[$g]} 0 none"; done # the ceiling, slowest, first
   for c in 592 64; do for g in t340 ten live; do echo "$g ${net[$g]} $c random"; for f in t340 ten live; do echo "$g ${net[$g]} $c $f ${net[$f]}"; done; done; done; } |
  xargs -P "${CORES:-4}" -L1 bash -c 'one "$@"' _;;
alone) export STEPS=$3 SEED=${4:-1} # each goal alone, nothing frozen, as the first of fit's
 for g in $goals; do echo "$g ${net[$g]}"; done | xargs -P "${CORES:-4}" -L1 bash -c 'o=$W/$1-0-none-s$SEED; [ -e "$o.done" ] || { CUT=0 "$W/$1" $SEED $STEPS "$M/$2" "$o" > "$o.log" && touch "$o.done"; }' _;;
joint) export STEPS=$3 SEED=${4:-1}
 joint(){ # CUT NAME GOAL TEACHER GOAL TEACHER...
  c=$1 n=$2; shift 2; [ -e "$W/$n-$c-s$SEED.done" ] && return; J=$W/$n-$c.meeting; rm -f "$J"; k=0 all=$(($#/2)) ids=
  export SAVE=${SAVE:-1000} RESUME=0; for f in "$W/$1-joint$c-$n-s$SEED".save-*[0-9]; do [ -e "$f" ] || continue; at=${f##*-}; [ $(ls "$W"/*-joint$c-$n-s$SEED.save-$at | wc -l) = $all ] && [ $at -gt $RESUME ] && RESUME=$at; done; [ $RESUME = 0 ] || echo "goes on from step $RESUME" 
  while [ $# -gt 0 ]; do o=$W/$1-joint$c-$n-s$SEED; JOINT=$J GOALS=$all GOAL=$k JOINTCUT=$c "$W/$1" $SEED $STEPS "$M/$2" "$o" >> "$o.log" & ids="$ids $!"; k=$((k+1)); shift 2; done
  bad=0; for i in $ids; do wait $i || bad=1; done; rm -f "$J"; [ $bad = 0 ] && touch "$W/$n-$c-s$SEED.done"; }; export -f joint
 third(){ # GOAL TEACHER CUT NAME FROM
  o=$W/$1-$3-from$4-s$SEED; [ -e "$o.done" ] && return; CUT=$3 FIRST=$W/$5-joint$3-$4-s$SEED-4.bin "$W/$1" $SEED $STEPS "$M/$2" "$o" > "$o.log" && touch "$o.done"; }; export -f third
 T="t340 ${net[t340]}" N="ten ${net[ten]}" L="live ${net[live]}"
 [ -z "$FOUR" ] || { joint 64 four $T $N $L long ${net[long]}; exit; }
 { for c in 592 64; do echo "$c all $T $N $L"; done; for c in 592 64; do echo "$c tenlive $N $L"; echo "$c t340live $T $L"; echo "$c t340ten $T $N"; done; } | { if [ -n "$ALL" ]; then grep "^$ALL all"; else cat; fi; } | xargs -P 2 -L1 bash -c 'joint "$@"' _
 [ -n "$ALL" ] || for c in 592 64; do echo "$T $c tenlive ten"; echo "$N $c t340live t340"; echo "$L $c t340ten t340"; done | xargs -P "${CORES:-4}" -L1 bash -c 'third "$@"' _;;
play) # every fit's last network and the three teachers, without search: 340 pieces on blocks 0-31, 100,000 hundred-piece games from 95,000,000, and lives
 F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -w -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 $WIDE"
 [ -x "$W/tenplay" ] || { gcc $F -DCAP=340 -DSWIFT=1 -DEXPECT=1 -DTETRIS_ONLY=1 -DRACE_H=340 src/race.c -lm -o "$W/race"; gcc $F -DCAP=340 -DSWIFT=1 -DTETRIS_ONLY=1 -DRACE_H=340 src/luck.c -lm -o "$W/luck"
  gcc ${F/-DFAST=1/} -DCAP=100 -DCLOCK=340 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tenplay.c -lm -o "$W/tenplay"; }
 export WIDE; mkdir -p "$W/play"; [ -n "$WIDE" ] || for g in t340 ten live; do cp "$M/${net[$g]}" "$W/$g-teacher-4.bin"; done
 export LAST=${LAST:-31} GAMES=${GAMES:-100000} PRUNER_NET=$M/pruner/tetris-only-1-24000-avg3000-medium.net
 play(){ n=$(basename $1 -4.bin) o=$W/play/$n.csv; [ -s "$o" ] && return
  case $n in t340*) TIMES="$o.moves" "$W/race" 0 $LAST "$1" > "$o.races" && "$W/luck" "$o.moves" "$1" > "$o.part"; rm -f "$o.moves";;
   ten*) "$W/tenplay" 95000000 $GAMES 0 "$1" > "$o.part";;
   live*) WORKERS=1 WIDTH=16 SPATIAL=1 DELTA=2 TAG=$n FLAGS="-DSTART=-10 -DFAST=1 -DSWIFT=1 $WIDE" python3 tools/raredeaths.py "$o.part" $n="$1" > "$o.log" 2>&1;; # one too frail for replays gives no result: play it directly with live play
  esac
  [ -s "$o.part" ] && mv "$o.part" "$o" || echo "no result for $n"; }; export -f play
 ls "$W"/${ONLY:-*}-4.bin | xargs -P "${CORES:-4}" -I{} bash -c 'play {}';;
lost) for g in t340 ten live; do echo "$g"; done | xargs -P 3 -I{} bash -c 'g={}; t='"'$(declare -p net)'"'; eval "$t"; "$W/$g" judge 9001 '"${3:-100000}"' "$M/${net[$g]}" $(ls "$W"/$g-*-[1-4].bin) > "$W/lost-$g.csv"'
 { echo net,decisions,lost,error,differs; cat "$W"/lost-*.csv | sed "s|$W/||"; } > "$W/lost.csv";;
esac
