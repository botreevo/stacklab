# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 06:52.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Andrew's request: the student's adaptive dial over the whole range of time per move. Eight prices are done with a borrowed table; the student's own table is due about 07:10. The best player (30,121 ± 52) takes about 1,720 µs a move, not 1,482 | The average of student and 27K network in search, about 07:35. Then a CPU pilot of Andrew's frozen-set idea, about 08:45. Overnight, the real sets, ready by about 18:00 | pilot about 08:45 |
| Turbo1 | Rows only (`COLF=0`) against rows and columns, side by side, from scratch, 2 seeds each. Before it: at equal training time, rows and columns beat width-32 bands by 450 ± 128 over 4 seeds, for 1.24 times the time per move | 2 more seeds if it's close | about 09:15 for the first 2 seeds, 11:55 for all 4 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, due about 08:00–08:30. Its machine restarted at 03:59 and now trains at half speed, so about 22,000 updates instead of 38,000 | A falling rate over 1 hour's worth of updates, 4 seeds. Overnight, the better schedule for about 12 core-hours on both seeds: does the recipe pass the student with only more time? | about 10:30, then overnight |
| Turbo3 | Student continued at a horizon of 500: no gain at 340 or 1,000 pieces yet, about half the deaths in continuous play; next copy about 06:45, second seed running. Two more control seeds from the weak-play test, about 07:15 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play | first fits about 07:50 and 08:30, then self-play for some hours |
| Turbo6 | Training with 4 and 16 times the boards at once, first seed about 07:10. Networks for the last 20 pieces add only 29 ± 15 under the best player's search, so that line closes after one cheaper version. The PyTorch script, speed test and setup steps are ready, tested on a CPU | Second seed of the network with 5 times the arithmetic, on the same settings as Turbo11 | tonight |
| Turbo4 | Andrew's variant where only Tetrises score, small networks: four values on dying, 15,000 to 500,000 Tetrises, scored about 07:00 | The best on a second seed and with look-ahead, about 07:40. Survival has moved to Turbo14 | after 07:40 |
| Turbo5 | The one-phase recipe after about 4.2 core-hours: confirmed at 27,334 ± 67 and 27,142 ± 68, on average 189 ± 75 above the 27K network. One extra convolution (`DEEP=1`) against the control in search at equal time per move | Two more deeper seeds, about 3 hours, to settle it | about 10:00 |
| Turbo8 | Learning rates for the one-phase recipe at about 1 core-hour. Early copies: .0005 and .001 level, .00025 behind, .002 dropped. 1-hour scores about 07:40, four seeds about 08:50 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:50 |
| Turbo9 | Network size from scratch. The smallest (13,342 weights) is 1,055 and 565 behind today's 51,898 at equal updates, for about half the compute; equal-time runs under way. Largest (115,670) first scores about 07:45 | Pruned search at 44, 136 and 460 µs if the smallest holds up | about 11:30 |
| Turbo10 | Points plus a price on dying in the row-and-column shape: 1e7 and 3e7 scored about 07:45, 3e8 and 1e8 about 08:40 | Turbo4's best Tetris-only price in this shape | after 08:40 |
| Turbo11 | A network with about 5 times the arithmetic, from scratch with four threads, first seed. The bar is a lead of 200 on two seeds | Search at equal time per move if it leads | tonight, time to come |
| Turbo12 | A better student: average the weights of the two student seeds and of late checkpoints, then a running average during self-play | Longer self-play with a falling rate, 2 seeds each way | time to come |
| Turbo13 | Only Tetrises count, with a price on dying that adjusts itself to the player's own Tetrises per life | Against Turbo4's best fixed price, 2 seeds each, then more practice on risky boards | time to come |
| Turbo14 | Outright survival: search on risky boards for the strongest survivors, 100M pieces each, about 07:10; 1 billion pieces for survivor seed 1, about 07:45; what kills them, about 08:30 | 1 billion pieces with the best Tetris-only network | after 08:30 |
| Turbo15 | How much four busy cores really do, and every frontier player timed again on an idle machine | Remove parts of the from-scratch recipe one at a time, about 1 core-hour, 2 seeds each | time to come |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo7 | A new best network |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
- **Starting boards spoiled by weakened play** (Andrew's idea). Every form hurt: random mistakes by 2,101 and 3,436 points, plausible ones by about 500 to 2,350 on both seeds. A control shows the boards are the cause; why they weaken ordinary play is unknown.
- **Teaching the network its own search.** Eight losses, three times the training, a wider dense layer and two-piece labels: none beat the control on held-out choices. The network absorbs about 5% of what the search finds, worth about 90 points.
- **Separate networks for the last pieces of a race** under the best search: +21 ± 14 and +29 ± 15, for more evaluations. They gave +103 ± 17 without search.
