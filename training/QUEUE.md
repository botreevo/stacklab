# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 02:00.

## Running

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Training branch | Races at 1,000 and 10,000 pieces, due about 02:10. Search on the student that beats the 27K network, first with the existing pruner, due about 02:05 | Refit the pruner and adaptive table to the student, races about 03:10. Confirm about 03:45 if it leads | about 03:45 |
| Zen 1 | Bands with seven-piece targets, at equal time to the row-and-column runs (24,920 ± 134) | The row-and-column runs continued on ordinary targets, as a control | about 04:15, after timing each shape on idle cores |
| Zen 2 | One-phase recipe, 8 seeds, with ordinary targets at equal time, due about 03:30 | The same recipe from random weights in the row-and-column shape, copies at 1, 2 and 4 hours | about 08:30 |
| Zen 3 | Student in self-play at 0.0001: the first run continues, and a second seed checks the gain repeats. Self-play from boards spoiled by weakened play: none, 1 in 100 and 1 in 25 moves, 4 seeds each, first read about 03:05 | | about 05:15 |
| Strategy | 16-shape screen, second seed, due about 02:25. Seven fits comparing losses for distilling search, on one set of 500,000 decisions, due about 02:55. The first arm, with a squared error on values, gained nothing (−151 ± 181) | Three fits of the best loss. Then deeper labels, starting from Zen 3's student. Then weakened-play boards | after 02:55, depending on the losses |
| Zen 4 | Horizon 100 against 500 with seven-piece targets, from scratch, 4 seeds each, scored at 340 and 1,000 pieces and in continuous play, due about 02:15 | 4 more seeds each if 340 needs them. 10,000 pieces for the better arm. Work out what kills players, from the long races' survival curves | about 03:30 |
| Zen 5 | One extra residual convolution (`DEEP=1`, 54,218 weights) against row-and-column (51,898), from scratch, 2 seeds each. Lost 33 minutes to a restart. First look at 1 hour of training, about 03:20 | 2-hour decision about 04:50, then 4-hour copies about 07:15. 2 more deeper seeds if it earns them | 04:50 if deeper is clearly behind, else 07:15 or later |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 1 | Second round of distilling search: label each decision's best few landings two pieces deep, once, then fit several batch orders. The improved network becomes the teacher, with a new pruner | Most direct route to a stronger player at 340, if a first round works | Strategy, with Training branch for the pruner | A gain in round one, confirmed |
| 2 | Best screened shape, from scratch, one-phase recipe | A simple recipe at full strength | Zen 1 | Shape screen, Zen 1's comparison |
| 3 | Training for very long and endless games. Either plan 500, 1,000 or more pieces ahead, or drop the clock and charge a price for dying, set equal to the points a life is worth. Prototype on small networks, then continue Zen 3's student. Score at 1,000 and 10,000 pieces and by points per life | Andrew is very interested in ultra-long games, and asks whether Tetrises stop being worth it. No large network has trained beyond 340 pieces ahead | Zen 4 | Zen 4's horizon comparison and the first long races |
| 4 | Tune the one-phase recipe for the large shape: learning rate, batch, trace length | Its rate was chosen under ordinary targets | Zen 2 | The 1-hour copies |
| 5 | Remove parts of the winning recipe one at a time | Goal 2: keep only what earns its place | Zen 2 | A recipe near 27,000 |
| 6 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Training branch | Items 1 and 2 |
| 7 | Time every player again on an idle machine | Times vary by up to 40% between runs | Any, 15 minutes | A quiet machine |
| 8 | Mirror boards at random during training | Andrew's idea. Small expected gain: symmetric training gave none | Zen 2 | Shape and targets settled |
| 9 | Adaptive dial with three pieces ahead | Fills the 2–20 ms range, but recorded positions suggest only about 130 points | Training branch | The student's search |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
