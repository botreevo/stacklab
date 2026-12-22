# One network for races and endless play: the plan, fixed before training

Written 22 December 2026, before either arm was trained. Rewritten the same day, still before training, when Andrew made the number of Tetrises the score in races too. The first version had an arm with normal scoring; it's gone.

**Start:** the two high dials, `models/tetris-rc-high-dial-{1,2}.bin`. **Training:** 11,700 updates, the rate falling over the last 2,925, `LOSS=mean ADAPT=0`, no bank, only Tetrises score. Two seeds an arm.

- **B:** 22 of the 64 training boards carry a clock that runs from 500 pieces to none and starts again on the same board (`CLOCKED=500`). On the clock Tetrises aren't discounted and dying costs only the ones still to come.
- **C, the control:** the same extra training on the dial without a clock.

**Races:** no search, development blocks 0-3 at 340 and 1,000 pieces, 0-1 at 3,000, 0-3 at 10,000, 256 races a block, against the dial of the same seed, the other arm and the record network, `onephase-2469936583-27800-avg1000`, on the same pieces. B plays its last 500 pieces by its clock. Before that, and in every piece for C, a life is worth the dial's own moving V, from the dial's rate table for that seed, so that all of them play the same settings.

**The score is Tetrises a race.** NES score is reported beside it and decides nothing.

**B passes if, for the mean of its two seeds:**
1. at 340 and at 1,000 pieces it makes no fewer Tetrises than the record network, by more than two standard errors of the paired difference;
2. at 3,000 and at 10,000 pieces it makes no fewer than C, by the same measure;
3. in endless play at Tetris rates of 50% and 60% its Tetrises a life are not below C's by more than the two 95% intervals allow.

**B is worth having** only if it also beats C by more than two standard errors at 340 or 1,000 pieces. If it passes but doesn't, C is the simpler network and does the same job.

Two seeds are a first look. If B passes or comes close, two more seeds follow.
