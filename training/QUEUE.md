# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 05:30.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Confirming three pieces ahead at price .001, and averaging networks: student plus 27K network leads the student by 470 ± 170 on blocks 0–3, now eight combinations on 0–7, then the winner on 8–11. Both about 06:05 | If the average holds, fit one network to it, then Turbo3 continues it in self-play | about 06:05 |
| Turbo1 | Width-32 bands given the same work as rows and columns (108,184 updates, about 94 minutes at the old speed). Its machine now runs at half speed, so due about 06:25 | Time per move for each shape. Then rows only (`COLF=0`) against rows and columns, side by side, from scratch: 2 seeds each, then 2 more if it's close | about 09:15 for the first 2 seeds, 11:55 for all 4 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, due about 08:00–08:30. Its machine restarted at 03:59 and now trains at half speed, so about 22,000 updates instead of 38,000 | A falling rate over 1 hour's worth of updates, 4 seeds | about 10:30 |
| Turbo3 | Student continued at a horizon of 500: no gain at 340 or 1,000 pieces yet, about half the deaths in continuous play; next copy about 06:40, second seed started 05:26. The second student seed confirmed that self-play beats its teacher. Boards spoiled by weakened play hurt in every form; second seed about 06:05 | Self-play from a network fitted to the average, if it holds | about 06:40 |
| Turbo6 | Networks built depth by depth from the last pieces of a race, now with two at each depth, one to pick and one to judge. At 8 pieces that cures the overrating (+7.6 ± 5.1, was +63.3 ± 5.3) and gains 52.8 ± 7.6 greedy. With one-piece search on both it's 36.3 ± 6.0 ahead of the student | Score depth 20, where the single chain fell to −125 ± 21. If it still helps, test under two-piece search | about 06:05, stop about 06:30 |
| Turbo4 | Small survival networks: 69 minutes of training did no better than 25, about 13M pieces per life (3 deaths in 40M on each seed, 95% 4.6–65M). Searching only when log risk is above -6 made a weak network live 4.5 times as long for 1.4 times the time. Scoring points plus a price on dying at 4 prices | Both seeds on 100M fresh pieces, greedy and with search, then seed 1 with search to 1 billion | times to come |
| Turbo5 | Row-and-column from scratch, 2 seeds: 26,962 and 26,809 after 2 hours; 4-hour copies about 06:35. One extra convolution (`DEEP=1`): 26,961 and 26,991 at about equal computing, so level, at 2.7 times the time per move. Another copy about 06:15 | Both networks in search at equal time per move, which decides the deeper shape | about 07:00 |
| Turbo8 | Tuning the one-phase recipe for the row-and-column shape at about 1 core-hour. It reproduces exactly. Four rates, .00025 to .002, first look after 2,400 updates about 06:35, 1-hour scores about 08:20 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:20, times to come |
| Turbo9 | New. Row-and-column networks from about a quarter to double the current size, score against time per move | Small networks with search against the current size at equal time | to be confirmed |
| Turbo10 | Survival-only training in the row-and-column shape, 2 seeds, with one of Turbo4's small networks beside it. 25-minute copies about 06:05, equal updates (15,800) about 07:20 | Points plus a price on dying, as soon as a checkpoint lives about a million pieces | after 07:20 |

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
- **Teaching the network its own search.** Eight losses, three times the training, a wider dense layer and two-piece labels: none beat the control on held-out choices. The network absorbs about 5% of what the search finds, worth about 90 points.
