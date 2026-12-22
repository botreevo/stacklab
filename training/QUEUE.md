# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 02:57.

## Running

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Training branch | The student in 1,000- and 10,000-piece races, restarted after its machine restarted at about 03:00. Due about 03:35 | Cheap end of the frontier: time the student greedy, and confirm it with best 3. Then the adaptive dial with three pieces ahead | about 05:00–06:00 for the dial, a rough guess |
| Zen 1 | Width-32 bands given the same total time as rows and columns (97 minutes), restarted after its machine restarted at 03:33, due about 05:10. Width-16 bands with averaged targets: 23,594 ± 192 in 46 minutes | Time per move for each shape. Then rows only (`COLF=0`) against rows and columns, from scratch, 4 seeds each | about 09:15 |
| Zen 2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, started 03:24, due about 08:00. Averaged targets from the start beat ordinary ones by 2,089 ± 164 at equal time (width 32, 8 seeds) | A 1-hour falling rate on 4 seeds | about 09:15 |
| Zen 3 | Student in self-play at 0.0001: the first run may be levelling off (27,437 ± 137 after 2.7 hours), next copy about 03:40. A second seed is level with the first or better so far (27,135 against 26,918 at 8,508 updates), comparable copy about 04:00. Boards spoiled by uniformly weakened play hurt (−2,101 at 1 in 100 after 30 minutes, 2 seeds), and they hurt recovery from bad boards too. Checking for a fault, and trying plausible mistakes instead | If the first student run has levelled off, continue it at a horizon of 500. Drop weakened play if two seeds of the gentler version also trail | about 05:10 for weakened play |
| Strategy | Distilling search. Eight losses compared, one fit each: none clearly better than the 27K network (best +229 ± 166). Now testing what limits it: three times the training, wider dense layers, everything wider, and two-piece labels. Due about 04:00 | Repeat whichever wins from the student, with labels from the student's own search. If none wins, stop this line | about 04:00 |
| Zen 4 | Survival-only networks, 25 minutes from scratch: 3 deaths and 0 deaths in 4M pieces at discount 0.99. Playing 100M fresh pieces each, due about 03:40. BCTS lasts 820,000 | Training that starts from "very safe". Then points per piece while staying safe | about 04:00 for the first trade-off |
| Zen 5 | Row-and-column from scratch, 2 seeds: 26,585 and 26,749 after 1 hour. 2-hour copies about 04:05, 4-hour about 06:20. One extra convolution (`DEEP=1`), 2 seeds, 1-hour copies about 03:40 after a restart | Decide on the deeper shape at 2 hours, about 05:05 | 05:05 if deeper is clearly behind, else 07:30 or later |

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

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
