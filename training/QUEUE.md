# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 05:57.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Andrew's request: the student's adaptive dial at eight prices, for the whole range of time per move. Before it: three pieces ahead confirmed at 30,121 ± 52, and the average of student and 27K network led the student by 248 ± 67 greedy on fresh blocks, too little to fit a same-size network to | The same average in search, at .001 and .002 | dial about 06:50, then the average |
| Turbo1 | Rows only (`COLF=0`) against rows and columns, side by side, from scratch, 2 seeds each. Before it: at equal training time, rows and columns beat width-32 bands by 450 ± 128 over 4 seeds, for 1.24 times the time per move | 2 more seeds if it's close | about 09:15 for the first 2 seeds, 11:55 for all 4 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, due about 08:00–08:30. Its machine restarted at 03:59 and now trains at half speed, so about 22,000 updates instead of 38,000 | A falling rate over 1 hour's worth of updates, 4 seeds | about 10:30 |
| Turbo3 | Student continued at a horizon of 500: no gain at 340 or 1,000 pieces yet, about half the deaths in continuous play; next copy about 06:45, second seed running. Two more control seeds from the weak-play test, about 07:15 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play | first fits about 07:50 and 08:30, then self-play for some hours |
| Turbo6 | Networks built depth by depth from the last pieces of a race, two at each depth: +103 ± 17 greedy over the last 20 pieces, nothing clear beyond. The last 20 pieces under the best player's search, about 06:25. Training with 4 and 16 times the boards at once, about 07:10 and 07:55 | Andrew's idea: freeze a big set of positions valued by our best players, and fit many networks to it at once. First a CPU pilot: how big must the set be? | about 08:00 |
| Turbo4 | One network for points and survival: 63.9 points a piece at 37,000 pieces per life down to 53.7 at 222,000, with 43% to 33% of lines still cleared as Tetrises. Four higher prices on dying, 1e8 to 3e9, about 06:12 | Both survival-only seeds on 100M fresh pieces about 06:45, then seed 1, searching when in danger, to 1 billion about 07:40 | about 07:40 |
| Turbo5 | Row-and-column from scratch, 2 seeds: 26,962 and 26,809 after 2 hours; 4-hour copies about 06:35. One extra convolution (`DEEP=1`): 26,961 and 26,991 at about equal computing, so level, at 2.7 times the time per move. Another copy about 06:15 | Both networks in search at equal time per move, which decides the deeper shape | about 07:00 |
| Turbo8 | Tuning the one-phase recipe for the row-and-column shape at about 1 core-hour. It reproduces exactly. Four rates, .00025 to .002, first look after 2,400 updates about 06:35, 1-hour scores about 08:20 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:20, times to come |
| Turbo9 | Row-and-column networks of 13,342 and 115,670 weights against today's 51,898, 2 seeds each, at equal updates and equal time. A move takes 0.70 and 1.38 times as long. First scores about 06:30 (smallest) and 07:20 (largest) | Middle sizes if the curve is interesting. Pruned search at 44, 136 and 460 µs if the smallest holds up | about 10:15 |
| Turbo10 | Points plus a price on dying, 1e7 and 3e7, in the row-and-column shape, about 06:50. Survival-only training carries on beside it: after a quarter of the updates it's level with the small bands (0 and 1 deaths in 4M pieces each) | 40M pieces for each survivor, then more prices | after 07:20 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 3 | Remove parts of the winning recipe one at a time | Goal 2: keep only what earns its place | Turbo2 | A recipe near 27,000 |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo7 | A new best network |
| 5 | Time every player again on an idle machine | Times vary by up to 40% between runs | Any, 15 minutes | A quiet machine |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
- **Starting boards spoiled by weakened play** (Andrew's idea). Every form hurt: random mistakes by 2,101 and 3,436 points, plausible ones by about 500 to 2,350 on both seeds. A control shows the boards are the cause; why they weaken ordinary play is unknown.
- **Teaching the network its own search.** Eight losses, three times the training, a wider dense layer and two-piece labels: none beat the control on held-out choices. The network absorbs about 5% of what the search finds, worth about 90 points.
