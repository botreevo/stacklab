# A larger high-rate dial, and a pruner of the dial's own: the plan

Fixed 23 December 2026, 07:50 UTC, before the network trains or either is raced. Asked for by the coordinator.

## 1. A dial of 115,670 weights for Tetris rates of 45–65%

**Is a larger dial better over 10,000 pieces and at the top of the rate slider?** The [115,670-weight dial](../../RESULTS.md#a-tetris-rate-dial-at-115670-weights) makes over twice the Tetrises a life of the 51,898 one at rates of 35–40%, but reaches only about 51%.

**Training,** seed 1. It starts from `models/tetris-s24-36-24-96-dial-1.bin`. The dial is refitted to a life worth 3–60,000 Tetrises, discount .997, a death followed by a new game, no bank: the settings of `tetris-rc-high-dial-1`. 11,700 updates, the rate falling over the last 2,925, then the same again, as the [longer-trained dials](fused-plan.md) had. Four threads. After the first 11,700 it stops if it is behind high dial 1 by more than 2 standard errors over 10,000 pieces without search (256 races, block 0, luck out).

**The comparison** is the longer-trained dial 1, which has had as many updates in this range.

1. **10,000 pieces at equal time a move.** The larger dial with its best 3 landings searched every move. The smaller with as many of its best as it takes to use at least the same time, measured on a quiet core. 160 races, block 3 races 96–255, luck out (judge: high dial 1). **Passes with a lead of at least 5 Tetrises that is also more than 2 standard errors.**
2. **Tetrises a life at 50% and 60%,** no search. **Passes at 1.5 times the smaller's, on average over the two, and at least 1.25 times at each.** The network costs about 1.7 times as much a move, so this is not at equal time.

**A second seed is worth it if either passes and the other isn't clearly worse:** a 10,000-piece lead not more than 2 standard errors below 0, and lives not below 0.8 times. Otherwise it's written up and closed.

## 2. A pruner and search table of the dial's own

**Can adaptive search beat best 3 for high dial 1 at equal time?** Development so far, block 3, less best 3 every move, luck out:

| Adaptive search, up to two ahead | Races | Tetrises | Time |
|---|---:|---:|---|
| The race student's pruner, kept to 80% | 160 | −35.1 ± 2.5 | about equal |
| The same, kept to 97% | 64 | −8.8 ± 3.0 | about 2 times |
| No pruner | 64 | **+14.2 ± 2.3** (plain +33.2 ± 12.5) | about 6 times |
| Best 3 with that pruner, kept to 80% | 64 | −30.7 ± 2.9 | about a fifth |

So the deeper search is worth having and the borrowed pruner is what loses. `tools/refit.sh` fits both to high dial 1's own values, playing 10,000 pieces with its price of a life moving as in races.

**The test:** block 3 races 96–255, up to two ahead. Prices and shares kept are chosen on block 2, at best 3's time or less. One setting is then raced on block 3. **It's worth confirming if it leads best 3 by at least 5 Tetrises and by more than 2 standard errors, luck out.** Reserved blocks only with the coordinator's yes.
