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

## Results so far (23 December, 11:10 UTC)

**The larger dial passed its gate after 11,700 updates.** No search, 10,000 pieces, 256 paired races, block 0 ([races](larger-high-gate.csv)):

| | Tetrises | less luck | topped out |
|---|---:|---:|---:|
| Larger dial, 11,700 updates | 623.0 ± 5.8 | 623.3 ± 2.0 | 15.6% |
| High dial 1 | 584.2 ± 6.8 | 590.2 ± 1.9 | 18.0% |
| Lead | +38.7 ± 7.6 | **+33.0 ± 2.8** | |

It costs about 1.7 times as much a move, so this isn't at equal time. The second 11,700 updates are training.

**The dial's own pruner is far better than the borrowed one, but adaptive search with it still trails best 3 at equal time.** It loses the dial's best reply 4.6% of the time when kept to 80%, against 19.8%. Block 2, races 0–63, luck out, all timed in the same runs:

| Adaptive, up to two ahead, own pruner | less best 3 | ms a move (best 3: 0.96) |
|---|---:|---:|
| kept to 80%, price .08 | −6.3 ± 2.3 | 0.89 |
| kept to 80%, price .12 | −14.1 ± 3.3 | 0.73 |
| kept to 80%, price .25 | −19.8 ± 2.4 | 0.42 |
| kept to 90%, price .12 | −11.9 ± 4.7 | 0.93 |
| kept to 90%, price .25 | −16.1 ± 2.7 | 0.55 |

None earns the block 3 race.

**A fixed search two ahead does better than the adaptive one.** Same races and judge:

| Every move, own pruner | less best 3 | ms a move (best 3: 0.96) |
|---|---:|---:|
| Best 3, one ahead, kept to 80% | −4.9 ± 2.8 | 0.22 |
| Best 3, one ahead, kept to 99% | −1.0 ± 2.2 | 0.33 |
| Best 8, one ahead, kept to 95% | −1.4 ± 3.1 | 0.60 |
| Best 3, two ahead with 2 replies, kept to 80% | **+11.3 ± 3.0** (plain +3.0 ± 7.7) | 1.43 |

So the pruner is sound, and the adaptive search spends its time badly for this player. The times are from different hours on a busy machine.

**Next, fixed at 11:45 UTC before these are raced:** four cheaper versions of the last row on the same 64 races: 1 reply kept to 80% and to 95%, best 2 with 2 replies kept to 80%, and 2 replies kept to 60%. The one with the most Tetrises, luck out, among those within best 3's time (timed in turn with it on block 60) is raced on block 3, races 96–255. The bar is the one above: at least 5 over best 3 and more than 2 standard errors.

**Results (12:55 UTC).** Block 2, races 0–63, luck out. Times are medians of five races each, taken in turn on block 60:

| Every move, own pruner | less best 3 | ms a move (best 3: 1.02) |
|---|---:|---:|
| Best 3, two ahead, 1 reply, kept to 80% | **+13.6 ± 2.8** | **0.92** |
| Best 3, two ahead, 1 reply, kept to 95% | +16.8 ± 2.7 | 1.28 |
| Best 2, two ahead, 2 replies, kept to 80% | +5.0 ± 3.0 | 0.91 |
| Best 3, two ahead, 2 replies, kept to 60% | +5.6 ± 2.5 | 0.99 |

The first was chosen by the rule and raced on fresh races, block 3, 96–255, 160 pairs. **It passes:**

| | Tetrises | less luck | NES score, % of max | topped out |
|---|---:|---:|---:|---:|
| High dial 1, best 3 two ahead, own pruner | **678.1 ± 2.5** | 672.3 ± 0.9 | 72.8% | 5.0% |
| High dial 1, best 3 one ahead (the confirmed player) | 655.6 ± 5.3 | 657.2 ± 1.4 | 70.7% | 7.5% |
| Lead | +22.5 ± 4.6 | **+15.1 ± 1.6** | +2.1 | |

It isn't confirmed yet: these are development races. ([Races](own-pruner-10000.csv); pruner: `models/pruner/high-dial-1.net`.)

## The larger dial, fully trained (14:20 UTC)

**It passes the 10,000-piece test.** Block 3, races 96–255, 160 pairs, best landings searched one ahead every move. No smaller number than 7 gave the smaller dial as much time, so it had about a third more ([times](larger-high-time.csv), on a busy machine; [races](larger-high-10000.csv)):

| | Tetrises | less luck | NES score, % of max | topped out | ms a move |
|---|---:|---:|---:|---:|---:|
| Larger high dial, best 3 | 675.0 ± 5.2 | 675.0 ± 1.6 | 72.4% | 6.9% | 2.16 |
| Longer-trained dial 1, best 7 | 667.1 ± 4.8 | 662.9 ± 1.7 | 71.7% | 6.3% | 2.92 |
| Lead | +7.9 ± 7.2 | **+12.0 ± 2.3** | | | |

**But the smaller dial with its own pruner, two ahead, is level with it for under half the time:** 672.3 ± 0.9 less luck at about 0.9 ms. The larger is 2.7 ± 1.9 ahead of it. So the larger one needs the same search before anything is confirmed.

**The 50% lives test can't be run.** With a life at the top of its range, 60,000 Tetrises, the larger dial still plays at 52.7%. Both dials are measured at 54% instead, and at 60% as planned. The bars stay.

**The next test, fixed at 14:25 UTC.** `tools/refit.sh` fits the larger dial a pruner. It then searches its best 3 landings two ahead with one reply, kept to 80%, every move. Against it: high dial 1 with its own pruner and at least as much time, using the setting that makes the most Tetrises, luck out, on block 2 races 0–63, from best 3 one reply at 95% and 99%, best 5 one reply at 90% and 97%, and best 3 two replies at 95%. The race is 160 pairs on block 1, races 0–159, which none of these searches has played. The larger dial is the player to confirm if it leads by at least 5 Tetrises and more than 2 standard errors, luck out. Otherwise the smaller is.

## The larger dial wins (16:35 UTC)

**It is the player to confirm.** Both dials search their best 3 landings two ahead with one reply, each with its own pruner. The smaller one's setting, kept to 99%, was the best on block 2 of those with enough time ([races](own-pruner-10000.csv)). Block 1, races 0–159, 160 pairs ([races](larger-high-10000.csv)):

| | Tetrises | less luck | NES score, % of max | topped out | ms a move, quiet |
|---|---:|---:|---:|---:|---:|
| Larger high dial, kept to 80% | 682.7 ± 5.9 | 682.9 ± 1.7 | 73.0% | 14.4% | 1.01 |
| High dial 1, kept to 99% | 670.3 ± 6.1 | 672.7 ± 1.5 | 71.9% | 13.1% | 1.35 |
| Lead | +12.4 ± 8.7 | **+10.2 ± 2.3** | +1.1 | | |

The smaller dial had a third more time ([five rounds each on a quiet machine](larger-high-quiet-time.csv)). Both topped out more on these pieces than on block 3.

**It passes on lives too,** without search:

| Tetrises a life | Larger high dial | Longer-trained dial 1 | times |
|---|---:|---:|---:|
| at 60%, 20 million pieces ([lives](high-dial-lives-60.csv)) | 60,000 ± 13,000 (20 deaths) | 15,400 ± 1,700 | 3.9 |
| at 54%, by replay ([lives](larger-high-lives-54.csv)) | 184,000 (165,000–206,000) | 83,000 (74,000–92,000) | 2.2 |

So both tests pass and a second seed is worth training.

## The second seed does the same (20:30 UTC)

**It passes both tests, by as much as the first seed did, so the recipe repeats.** `models/tetris-s24-36-24-96-high-dial-2.bin` had the same training with seed 2, from `models/tetris-s24-36-24-96-dial-2.bin`, by the same trainer (commit f330c17), without the gate between the two halves. Its pruner is `models/pruner/larger-high-dial-2.net`. The tests are [one script](../../tools/larger-high-test.sh), with the bars set for seed 1.

Block 1, races 0–159, 160 pairs, each with its own pruner, best 3 landings two ahead with one reply ([races](larger-high-10000.csv)):

| | Tetrises | less luck | NES score, % of max | topped out |
|---|---:|---:|---:|---:|
| Larger high dial 2, kept to 80% | 682.4 ± 6.7 | 684.9 ± 1.7 | 72.8% | 10.6% |
| less high dial 1, kept to 99% | +12.0 ± 9.2 | **+12.2 ± 2.3** | | |
| less larger high dial 1, kept to 80% | −0.4 ± 9.1 | +2.0 ± 2.4 | | |

The opponents' races are the stored ones, on the same pieces. The time a move wasn't measured again: the network and search have the same shape as seed 1's, which took 1.01 ms against high dial 1's 1.35.

Lives, without search:

| Tetrises a life | Larger high dial 2 | Larger high dial 1 | Longer-trained dial 1 | seed 2 over the last |
|---|---:|---:|---:|---:|
| at 60%, 20 million pieces ([lives](high-dial-lives-60.csv)) | 67,000 ± 16,000 (18 deaths) | 60,000 ± 13,000 (20 deaths) | 15,400 ± 1,700 | 4.3 times |
| at 54%, by replay ([lives](larger-high-lives-54.csv)) | 210,000 (187,000–236,000) | 184,000 (165,000–206,000) | 83,000 (74,000–92,000) | 2.5 times |

The two seeds are level within the errors on everything measured. At 60% they have 38 deaths in 40 million pieces between them, about 63,000 ± 10,000 Tetrises a life. ([Rate table](rate-table-larger-high-2.csv); training logs of the [first](log-larger-high-dial-2-stage1.csv) and [second](log-larger-high-dial-2-stage2.csv) half.)

## Longer training doesn't help (23:59 UTC)

**11,700 more updates, half as many again, didn't make either dial live longer.** Averaged over the two Tetris rates, seed 1 lives 0.96 times as long as before (95% 0.89–1.04) and seed 2 0.99 times (0.91–1.08). The [plan](../../PLAN.md#longer-training-for-the-larger-high-rate-dials-fixed-23-december-2033-utc-before-any-of-its-training-or-replays) was to stop here if neither gained, so the longer leg and the 10,000-piece races weren't run.

No search, by replay, two replay seeds together ([all 16](longer-high-lives.csv)). The last three columns are moved to exactly 54% or 60%, along each network's own line between its two points:

| Seed | Updates at high rates | Measured Tetrises a life, at rate | Rate compared at | Tetrises a life | Times the start (95%) |
|---|---:|---:|---:|---:|---:|
| 1 | 23,400 | 180,000 at 54.24% | 54% | 189,000 | |
| 1 | 35,100 | 165,000 at 54.12% | 54% | 168,000 | 0.89 (0.80–0.99) |
| 1 | 23,400 | 53,500 at 59.94% | 60% | 52,900 | |
| 1 | 35,100 | 54,300 at 60.01% | 60% | 54,400 | 1.03 (0.92–1.15) |
| 2 | 23,400 | 211,000 at 53.79% | 54% | 202,000 | |
| 2 | 35,100 | 187,000 at 54.09% | 54% | 190,000 | 0.94 (0.84–1.06) |
| 2 | 23,400 | 61,100 at 60.07% | 60% | 61,900 | |
| 2 | 35,100 | 68,500 at 59.63% | 60% | 64,000 | 1.03 (0.91–1.18) |

- **What it rules out:** a gain of more than about 8% from half as much training again, in this recipe, where each leg starts again at the full learning rate. It doesn't rule out a gain from one long stage, or from many times more.
- **Direct play agrees as far as it can:** 20M pieces at 60% had 20 deaths on seed 1 (20 before) and 11 on seed 2 (18 before), the last at a rate of 59.7%.
- **One fault on the way.** At 60% the replays of seed 2, before and after, never ended. The tool cuts play into risky spells that end when the risk has fallen 1 below a level, and it had picked a level this network's risk never falls 1 below. [`tools/raredeaths.py`](../../tools/raredeaths.py) now passes such a level over. Those four replays were run again. The other 12, already finished, were not affected.
- The longer-trained networks aren't published, as nothing goes on from them.
