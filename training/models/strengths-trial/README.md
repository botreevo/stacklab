# Trials of one network for every strength

Two trials of [`src/strengths.c`](../../src/strengths.c), 450 updates each (about 2.5 minutes) at a tenth of the usual rate, seeds 20261228 (slow) and 20261230 (slow2). Not a finished network. WEIGHT.bin plays with [early90.bin](../opinions/early90.bin) at that weight: `strengths play FIRST GAMES GOAL WEIGHT WEIGHT.bin early90.bin`. Results: [strengths-confirm.csv](../../results/strengths-confirm.csv) and PLAN.md, "One network, many strengths".

**correction/** is a trial that failed its test (+0.9 points against +4.1 for the form above), of the other form (`CORRECT=1`, seed 20261231, 300 updates at weak settings): today's network plus a share of one learned correction. The files are already added up for their weight, and 0.bin is today's network. check-WEIGHT-games.csv and check-WEIGHT-landings.csv are six games each, goal 5, seeds 5,800,000 on, with the board after every landing, for checking another player of these files.
