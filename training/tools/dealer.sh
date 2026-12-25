#!/bin/bash
# Today's rule for luck with a worth that knows the luck still to come, for the 130-line game: trains the worth, then its strengths for each level and its games beside today's rule: PLAN.md, "A trained dealer for points games". Resumes.
#   tools/dealer.sh train OUT          games dealt by today's worth, a fit, then ROUNDS (3) times games by the dealer so far and a new fit: OUT/dealer.bin
#   tools/dealer.sh strengths OUT      its push at 16 strengths, and OUT/strengths.txt: a strength for each level
#   tools/dealer.sh play OUT [GAMES] [FIRST]     both at the levels, on the same draws. Read by tools/dealer.py
set -eo pipefail; what=$1; mkdir -p $2; export O=$(cd $2 && pwd) py=$(which ${PYTHON:-python3}); cd "$(dirname "$0")/.."; export NES=$PWD/app/nes-value.weights
[ -x $O/dealer ] || gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/dealer.c -lm -o $O/dealer
[ -x $O/pushapp ] || gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/pushapp.c -lm -o $O/pushapp
play(){ [ -s $1 ] && return; "${@:2}" > $1.tmp && mv $1.tmp $1; }; export -f play
games(){ seq 0 3 | xargs -P4 -I{} bash -c "play $O/$1.{}.rec $O/dealer games $2 \$(($3+{}*$4/4)) $(($4/4))"; } # NAME DEALER FIRST GAMES
all(){ (cd $O; ls $1.?.rec | paste -sd,); }
case $what in
train) R=${ROUNDS:-3} G=${GAMES:-3000}; mkdir -p $O
 games g0 - 10000000 $((G/2)); [ -s $O/d0.bin ] || (cd $O; PASSES=16 $py $OLDPWD/tools/dealertrain.py $(all g0) d0.tmp | tee d0.log; mv d0.tmp d0.bin);
 for r in $(seq 1 $R); do p=$((r-1)); games g$r $O/d$p.bin $((10000000+r*100000)) $G
  [ -s $O/d$r.bin ] || (cd $O; PASSES=12 RATE=.001 $py $OLDPWD/tools/dealertrain.py $(all g$r) d$r.tmp d$p.bin | tee d$r.log; mv d$r.tmp d$r.bin); done; cp $O/d$R.bin $O/dealer.bin;;
strengths) mkdir -p $O/cal; for s in 0.6 1.2 2.5 5 10 20 40 80 -0.4 -0.8 -1.5 -2.7 -4.5 -7 -10 -14; do for i in 0 75 150 225; do echo $s $((900000+i)); done; done | xargs -P4 -L1 bash -c 'play $O/cal/$0.$1.csv $O/dealer play $O/dealer.bin $0 $1 75'
 $py tools/dealer.py strengths $O | tee $O/strengths.txt;;
play) mkdir -p $O/test; while read level s old; do for i in $(seq ${4:-800000} 50 $((${4:-800000}+${3:-1000}-1))); do [ $level = 0 ] || echo new $level $s $i; echo old $level $old $i; done; done < $O/strengths.txt |
  xargs -P4 -L1 bash -c 'if [ $0 = new ]; then play $O/test/new.$1.$3.csv $O/dealer play $O/dealer.bin $2 $3 50; else play $O/test/old.$1.$3.csv $O/pushapp $2 0 $3 50; fi'; $py tools/dealer.py read $O;;
esac
