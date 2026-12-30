#!/bin/bash
# covered-well training, by itself after the left-well run: two networks with one training game in eight from covered boards, two with half; then what they make of covered boards, then 20,000 whole games each
S=${S:?a work folder} T=$PWD; cd $S/cov; # from the training folder. Run as it stands in the work folder: covers.bin by tencovers.py, back/env.sh the settings, cover/ the program that plays from given boards, ref/games today's stored games
 HOURS=${HOURS:-5}
[ -n "$NOWAIT" ] || while ! grep -q "^LEFTDONE" $S/left/chain.log; do sleep 20; done
date -u; M=$T/models/hundred/ten-candidate-1.bin; export TEN_FROM=$PWD/covers.bin
for k in 8 2; do SHAPE="-DTENFROM=1 -DTENSHARE=$k" KINDS=lesson SEEDS="91$k 92$k" $T/tools/tenseek.sh $PWD/t$k $M $HOURS & done; wait; date -u; echo TRAINED
[ "$HOURS" = 5 ] || exit
for k in 8 2; do for s in 91$k 92$k; do cp $PWD/t$k/lesson-$s/$(cut -d' ' -f1 $PWD/t$k/lesson-$s/last) net-$s.bin; done; done
( . $S/back/env.sh; cd $S/cov; export SETTINGS=$S/cover/set.txt SPLIT="0:keep95,13:top12-85,26:g9.6-3.2-80" TABLE=10 LASTDEEP=1 SEED=9000000 MADE= FROM=$S/cover/pre.from EACH=350
for s in 918 928 912 922; do $S/cover/say net-$s.bin /dev/null < $S/cover/pre.txt > say-$s.txt & done; wait
for s in 918 928 912 922; do echo $s; done | xargs -P4 -I{} sh -c "$S/cover/tentime 0 11 net-{}.bin > covered-{}.csv" ); date -u; echo COVERED
cd $T; for s in 918 928 912 922; do sed "s/lesson-903/net-$s/" $S/cov/ref/games/lesson-903.txt > $S/cov/set-$s.txt; SETTINGS=$S/cov/set-$s.txt MODEL=$S/cov/net-$s.bin SCRATCH=columns BELIEVE=10 PRUNE=8,.90 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net tools/tentime.sh $S/cov/ref/games net-$s 50000000 20000; date -u; done; echo COVDONE
