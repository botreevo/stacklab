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

## Races: B fails, C is better than the dials it came from

23 December. [Every race](fused-races.csv), no search, mean of the two seeds, the same pieces. Differences are Tetrises a race, with NES score in points of the maximum in brackets.

| | 340 pieces | 1,000 | 3,000 | 10,000 |
|---|---:|---:|---:|---:|
| Races | 1,024 | 1,024 | 512 | 1,024 |
| B less the record network | −2.96 ± .14 (−8.06 ± .38) | −5.44 ± .38 (−4.71 ± .40) | | |
| C less the record network | +0.06 ± .13 (−0.19 ± .36) | +1.86 ± .39 (+1.63 ± .40) | | |
| B less C | −3.02 ± .11 (−7.87 ± .29) | −7.30 ± .25 (−6.34 ± .26) | −17.4 ± 1.3 (−4.90 ± .47) | −63.9 ± 3.1 (−5.59 ± .34) |
| C less the dials it came from | +0.57 ± .10 (+1.32 ± .28) | +1.29 ± .25 (+1.02 ± .25) | +1.4 ± 1.1 (+0.10 ± .40) | +14.6 ± 3.1 (+1.25 ± .34) |

- **B fails** parts 1 and 2 of its pass mark at every length, in both seeds. It gets no more seeds. The clock didn't just fail to help: the network plays worse with it than the dial does without.
- **B also loses before its clock starts.** At 10,000 pieces it is 64 Tetrises behind C, and the clock runs only for the last 500, which hold about 30. So sharing the network with the clock made its ordinary play worse too.
- **B's clock was trained on the wrong boards, so this isn't fair evidence against a clock and a dial sharing a network.** Found on 23 December by reading the code. A race network's training starts every race from an empty board. B's clock boards went on from whatever board the last race ended with, often tall, and had the random bad landings that teach survival. B was then tested on races from empty. How much of its loss comes from that isn't known.
- **C, meant as the control, is the useful one.** More training alone brought it level with the record network at 340 pieces and ahead at 1,000. That network was the record when this was planned and isn't now: C hasn't met [today's](../../RESULTS.md#best-player-at-340-pieces-confirmed) here.
- Endless play (part 3) is still running.
