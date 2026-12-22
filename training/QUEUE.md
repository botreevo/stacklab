# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 02:57.

## Running

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Training branch | Adaptive dial with three pieces ahead, on the student. A third piece now looks worth about 140 (+140 ± 117 over 5/3 at price .001). Ends about 04:25 | Search on Zen 5's one-phase from-scratch network: how close does the simplest recipe get to the frontier? Both 2-hour seeds, about 05:00. Then confirm the dial if it passes | about 05:30 |
| Zen 1 | Width-32 bands given the same work as rows and columns (108,184 updates, about 94 minutes at the old speed). Its machine now runs at half speed, so due about 06:25 | Time per move for each shape. Then rows only (`COLF=0`) against rows and columns, side by side, from scratch: 2 seeds each, then 2 more if it's close | about 09:15 for the first 2 seeds, 11:55 for all 4 |
| Zen 2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a rate falling over the whole run, 4 hours, due about 08:00–08:30. Its machine restarted at 03:59 and now trains at half speed, so about 22,000 updates instead of 38,000 | A falling rate over 1 hour's worth of updates, 4 seeds | about 10:30 |
| Zen 3 | The first student run levelled off (+1 ± 183 after 13,000 more updates) and was stopped. Continuing its best copy at a horizon of 500, first copy about 04:35. The second student seed only matched the 27K network (27,134 ± 143); stopping it about 05:00. Boards spoiled by weakened play hurt (−2,101 at 1 in 100, 2 seeds) and no fault was found; plausible mistakes cost about half as much (−1,719 ± 139 at 1 in 25, one seed). Control and second seed to come | Drop weakened play if two seeds of the gentler version also trail | about 05:30 for weakened play |
| Strategy | One last fit of the distilling line (everything wider), about 04:40. Starting networks built depth by depth from the last 4 pieces of a race towards 20, each labelled by one-piece search on the one before, against the student from the same boards | Stop if errors build up with depth. If it wins the ending, add it to the best player | about 06:30 |
| Zen 4 | Survival-only networks live 5.3M and 6.3M pieces (100M pieces each), above BCTS's 820,000 but not proven to pass the 10M rule. Now training from "very safe" instead of "certain death", 2 discounts, 2 seeds, lifetimes about 04:25 | 100M test for the better one, then a longer run. Then one network trained for points and survival together | about 04:25 |
| Zen 5 | Row-and-column from scratch, 2 seeds: 26,962 and 26,809 after 2 hours, up 377 and 60 on 1 hour. 4-hour copies to come. One extra convolution (`DEEP=1`), level after 1 hour: 2-hour copies about 05:15, a copy at matched cost about 06:20, because the machine has slowed | Decide on the deeper shape at matched cost. Then compare in search at equal time per move | about 06:20 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 2 | Tune the one-phase recipe for the large shape: learning rate, batch, trace length | Its rate was chosen under ordinary targets | Zen 2 | The 1-hour copies |
| 3 | Remove parts of the winning recipe one at a time | Goal 2: keep only what earns its place | Zen 2 | A recipe near 27,000 |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Training branch | A new best network |
| 5 | Time every player again on an idle machine | Times vary by up to 40% between runs | Any, 15 minutes | A quiet machine |
| 6 | Mirror boards at random during training | Andrew's idea. Small expected gain: symmetric training gave none | Zen 2 | Shape and targets settled |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
- **Teaching the network its own search.** Eight losses, three times the training, a wider dense layer and two-piece labels: none beat the control on held-out choices. The network absorbs about 5% of what the search finds, worth about 90 points.
