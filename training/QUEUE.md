# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 02:00.

## Running

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Training branch | Refitting the pruner and adaptive table to Zen 3's student, due about 02:40. With run 1's pruner it leads the generator by 248 ± 128 at 5/3 | Refitted searches on blocks 4–7, about 03:10. Confirm about 03:45 if it leads | about 03:45 |
| Zen 1 | 5-row bands at width 16 with seven-piece targets, due about 03:00. Then width-32 bands given the same total time as rows and columns (97 minutes), due about 04:35 | Time per move for each shape. Then rows only (`COLF=0`) against rows and columns, from scratch, 4 seeds each | about 08:30 |
| Zen 2 | One-phase recipe, 8 seeds, with ordinary targets at equal time, due about 03:30 | The same recipe from random weights in the row-and-column shape, copies at 1, 2 and 4 hours | about 08:30 |
| Zen 3 | Student in self-play at 0.0001: the first run may be levelling off (27,437 ± 137 after 2.7 hours), next copy about 03:40. A second seed, comparable copy about 04:00. Self-play from boards spoiled by weakened play, first read about 03:05 | If the first run has levelled off, continue the student at a horizon of 500 | about 05:15 for weakened play |
| Strategy | Eight fits comparing losses for distilling search, on one set of 500,000 decisions, due about 02:55. The first arm, with a squared error on values, gained nothing (−151 ± 181). The 18-shape screen is done | Three fits of the best loss. Then deeper labels, starting from Zen 3's student. Then weakened-play boards | after 02:55, depending on the losses |
| Zen 4 | Horizon 340 against 500, due about 02:50. Then how long a player lasts when trained only to survive: Andrew suspects 1 million pieces or far more | The most points per piece while staying that safe, by adding points back gradually or training with a price on dying. Horizon 1,000 if there's time | to be estimated |
| Zen 5 | One extra residual convolution (`DEEP=1`, 54,218 weights) against row-and-column (51,898), from scratch, 2 seeds each. Lost 33 minutes to a restart. First look at 1 hour of training, about 03:20 | 2-hour decision about 04:50, then 4-hour copies about 07:15. 2 more deeper seeds if it earns them | 04:50 if deeper is clearly behind, else 07:15 or later |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 1 | Second round of distilling search: label each decision's best few landings two pieces deep, once, then fit several batch orders. The improved network becomes the teacher, with a new pruner | Most direct route to a stronger player at 340, if a first round works | Strategy, with Training branch for the pruner | A gain in round one, confirmed |
| 2 | Tune the one-phase recipe for the large shape: learning rate, batch, trace length | Its rate was chosen under ordinary targets | Zen 2 | The 1-hour copies |
| 3 | Remove parts of the winning recipe one at a time | Goal 2: keep only what earns its place | Zen 2 | A recipe near 27,000 |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Training branch | Items 1 and 2 |
| 5 | Time every player again on an idle machine | Times vary by up to 40% between runs | Any, 15 minutes | A quiet machine |
| 6 | Mirror boards at random during training | Andrew's idea. Small expected gain: symmetric training gave none | Zen 2 | Shape and targets settled |
| 7 | Adaptive dial with three pieces ahead | Fills the 2–20 ms range, but recorded positions suggest only about 130 points | Training branch | The student's search |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
