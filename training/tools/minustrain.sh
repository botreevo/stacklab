#!/bin/bash
# Endless players trained at −5 luck (PLAN.md, "An endless player trained for −5 luck"). usage, from training/: tools/minustrain.sh OUT RUN...   RUN is A1, A2, B1 or B2: A's dealer judges by steady-value, B's by the
# network being trained; the number is the seed. All side by side, with JUDGES (2) threads each. Run again to carry on from OUT/runs/RUN/resume-SEED.bin, saved every two minutes; ends with final-SEED-PRICE.bin and third-SEED-final.bin
set -e; o=$(mkdir -p $1; cd $1; pwd); shift; [ -e $o/build/judge.so.3 ] || tools/luckytrain.sh $o/build
steady=$PWD/models/tetris-s16-24-16-64-steady40-61-further.bin
export LEVEL=-5 TABLE=$PWD/results/luck/budget/endless/table.txt JUDGE_LIB=$o/build/judge.so JUDGE_PRICE=1907694129.84 JUDGE_HEAD=$PWD/models/app/forecast-endless-further.bin JUDGES=${JUDGES:-2}
export LOSS=mean ADAPT=1 LEAST=100 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none RAMP=200
for r; do ( s=${r#?}; mkdir -p $o/runs/$r; cd $o/runs/$r; [ ${r%?} = B ] && export JUDGE=own || export JUDGE=$steady; [ -e third-$s-final.bin ] || $o/build/luck/selfprice run $s 24000 6000 3000 6e6 both:$steady >> out 2>&1 ) & done; wait; ls $o/runs/*/final-*
