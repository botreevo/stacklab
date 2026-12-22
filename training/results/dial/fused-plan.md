# One network for races and endless play: the plan, fixed before training

Written 22 December 2026, before either arm was trained.

**Start:** the two high dials, `models/tetris-rc-high-dial-{1,2}.bin`. **Training:** 11,700 updates, the rate falling over the last 2,925, `LOSS=mean ADAPT=0`, no bank. Two seeds an arm.

- **A:** the dial as it is, with normal scoring in place of Tetris-only. No clock.
- **B:** normal scoring, and 22 of the 64 training boards carry a clock that runs from 500 pieces to none and starts again on the same board (`CLOCKED=500`). On the clock points aren't discounted and dying costs only the points still to come.

**Scoring:** no search, normal scoring, the same development races as the high dial has already played (`races.csv`): blocks 0-3 at 340 and 1,000 pieces, 0-1 at 3,000, 0-3 at 10,000. Paired with the dial of the same seed. B plays its last 500 pieces by its clock. Before that (and in every piece for A) the worth of a life is the dial's own moving V, from the dial's rate table for that seed, so that all three play the same settings. Where the dial hasn't played a block yet, it plays it too.

**B passes if, for the mean of its two seeds:**
1. at 340 pieces it is no more than 0.5 points of max below the record network, `onephase-2469936583-27800-avg1000`;
2. at 3,000 and at 10,000 pieces it is not below the dial by more than two standard errors of the paired difference;
3. in endless play at Tetris rates of 50% and 60% its pieces a life are not below the dial's by more than the two 95% intervals allow.

**A** says whether small clears are worth having: if it gains nothing at 3,000 pieces, they aren't worth pursuing.

Two seeds are a first look. If B passes or comes close, two more seeds follow.
