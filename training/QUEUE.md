# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 05:57.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Andrew's request: the student's adaptive dial at eight prices, for the whole range of time per move. Before it: three pieces ahead confirmed at 30,121 ± 52, and the average of student and 27K network led the student by 248 ± 67 greedy on fresh blocks, too little to fit a same-size network to | The same average in search, at .001 and .002, about 07:10. Then a CPU pilot of Andrew's frozen-set idea: how big must the set be? Overnight, the real sets, ready by about 18:00 | pilot 08:15–08:30 |
| Turbo1 | Rows only (`COLF=0`) against rows and columns, side by side, from scratch, 2 seeds each. Before it: at equal training time, rows and columns beat width-32 bands by 450 ± 128 over 4 seeds, for 1.24 times the time per move | 2 more seeds if it's close | about 09:15 for the first 2 seeds, 11:55 for all 4 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, due about 08:00–08:30. Its machine restarted at 03:59 and now trains at half speed, so about 22,000 updates instead of 38,000 | A falling rate over 1 hour's worth of updates, 4 seeds | about 10:30 |
| Turbo3 | Student continued at a horizon of 500: no gain at 340 or 1,000 pieces yet, about half the deaths in continuous play; next copy about 06:45, second seed running. Two more control seeds from the weak-play test, about 07:15 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play | first fits about 07:50 and 08:30, then self-play for some hours |
| Turbo6 | The last 20 pieces, played by networks built backwards from the end, under the best player's search. Training with 4 and 16 times the boards at once, first seed about 07:10. The trainer can now use four threads | A network with 5 times the arithmetic from scratch, about 3 hours at the new speed, then a second seed if it looks good. A PyTorch fitting script, a speed test and setup steps, ready by about 18:00 | about 10:30 |
| Turbo4 | Andrew's variant where only Tetrises score: four values on dying, 15,000 to 500,000 Tetrises, scored about 07:00 | The best on a second seed and with search on risky boards, about 07:40. Then search on the normal-score networks, 5e8 and second seeds, 100M pieces for the survivors, and 1 billion for seed 1 | after 07:40 |
| Turbo5 | One extra convolution (`DEEP=1`) against the control after about 2 hours: 26,965 and 27,399 against 26,962 and 26,809, so ahead on average but resting on one seed. Control 4-hour scores about 06:35, then both in search at equal time per move | Two more deeper seeds, about 3 hours, to settle it | about 10:00 |
| Turbo8 | Tuning the one-phase recipe for the row-and-column shape at about 1 core-hour. It reproduces exactly. Four rates, .00025 to .002, first look after 2,400 updates about 06:35, 1-hour scores about 08:20 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:20, times to come |
| Turbo9 | Row-and-column networks of 13,342 and 115,670 weights against today's 51,898, 2 seeds each, at equal updates and equal time. A move takes 0.70 and 1.38 times as long. First scores about 06:30 (smallest) and 07:20 (largest) | Middle sizes if the curve is interesting. Pruned search at 44, 136 and 460 µs if the smallest holds up | about 10:15 |
| Turbo10 | Points plus a price on dying, 1e7 and 3e7, in the row-and-column shape, about 06:50. Survival-only training carries on beside it: after a quarter of the updates it's level with the small bands (0 and 1 deaths in 4M pieces each) | 40M pieces for each survivor, then 3e8 and 1e8, and the Tetris-only reward once Turbo4 has it | after 07:20 |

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
