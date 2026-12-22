# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 07:40.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The student's own dial on the reserved races 100–115, at prices .1, .01 and .002. Averaging the student and 27K network gains nothing in deep search (+2 ± 110) | The CPU pilot of Andrew's frozen-set idea, about 09:00. A three-ahead table fitted on the student, about 10:00. Overnight, the real frozen sets, ready by about 18:00 | after 10:00 |
| Turbo1 | Andrew's request: the main players at 100 to 10,000 pieces. At 1,000, greedy: the student 79,856 ± 461, horizon-500 students level with it, the 27K network 1,038 behind. Dials at 1,000 about 07:42–08:05, 3,000 pieces about 08:20, 100, 340 and 10,000 about 08:50 | Back to rows only against rows and columns (76% done) | about 08:50 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a falling rate, 4 hours, due about 08:00–08:30. The machine runs at about half speed, so about 22,000 updates | A falling rate over 1 hour's worth of updates, 4 seeds, about 10:30. Overnight, both schedules to 54,000 updates, 2 seeds each: does the recipe pass the student with only more time? It starts by itself | about 23:00 |
| Turbo3 | Two horizon-500 students with search over 10,000 pieces, about 09:00. Greedy, horizon 500 averages 662,000 against 485,000 there, and about 190 fewer points at 340 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play. The student continued at a horizon of 1,000 | fits about 10:00, then self-play for some hours |
| Turbo6 | Training with 4 and 16 times the boards at once, about 07:35. Networks for the last 20 pieces are closed: +33 ± 15 at most under the best player's search | Second seed of the network with 5 times the arithmetic, same script as Turbo11 | tonight, about 4 hours after it starts |
| Turbo4 | Only Tetrises count. In small networks, looking ahead only on risky boards takes V = 150,000 from 16,443 to 108,352 Tetrises a life (100M fresh pieces, 24 deaths, 95% 73,000–169,000); an earlier 347,000 was luck. Now moving the rule to the row-and-column shape: values on dying of 50,000, 150,000 and 500,000 | Look-ahead for the best of those | times to come |
| Turbo5 | A pruner and dial table for the four-hour from-scratch network, then one confirmation with search: how close does the simple recipe get to the best player? The deeper network's 4-hour mark (about 08:35) and two more control seeds finish beside it | Does the student misjudge the boards the searching player reaches (the 340-piece version of Andrew's point about survivors)? If so, fine-tune it there and judge it in search | times to come |
| Turbo8 | Learning rates for the one-phase recipe at about 1 core-hour. Early copies: .0005 and .001 level, .00025 behind, .002 dropped. 1-hour scores about 07:40, four seeds about 08:50 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:50 |
| Turbo9 | Network size from scratch. The smallest (13,342 weights) is 1,055 and 565 behind today's 51,898 at equal updates, for about half the compute; equal-time runs under way. Largest (115,670) first scores about 07:45 | Pruned search at 44, 136 and 460 µs if the smallest holds up | about 11:30 |
| Turbo10 | The row-and-column shape keeps Tetrises past a million pieces: at price 3e7, 47% of lines, about 55,000 Tetrises a life (95% 35,000–95,000), greedy. The same with look-ahead on risky boards is next; prices 1e8 and 3e8 scored about 08:40 | Survival trained against pieces chosen to hurt (Andrew's idea), at a set strength, from an existing survivor, 2 seeds each | times to come |
| Turbo11 | A network with about 5 times the arithmetic (40/56/32/160, 287,170 weights) from scratch with four threads, first seed. Scores at 2,400 updates about 07:35, 7,200 about 08:50 (the first to decide on), 15,000 about 10:35. The bar is a lead of 200 on two seeds | On to 26,800 updates, then search at equal time per move if it leads | after 10:35 |
| Turbo12 | A better student. Averaging weights is closed: between the two seeds it loses 510 to 1,038, within a run it gains nothing. Now both seeds continue, at a constant rate and with a falling rate and larger batches, keeping running averages. First answer on whether an average replaces the decayed finish about 08:45 | Greedy scores about 12:45, then search for anything leading by 150 | about 12:45 |
| Turbo13 | Only Tetrises count, with a price on dying that adjusts itself. It found real risk about 5 times the predicted risk, 13–15 times on ordinary boards, and is testing a loss meant to fix that. Four runs, scored about 07:45 | Second seeds and a fixed price with the new loss, about 08:35, then practice on risky boards the player reached itself | after 08:35 |
| Turbo14 | Outright survival. 100M fresh pieces each: 7 and 7 deaths greedy (14 million a life), 4 and 0 when it searches on risky boards. 1 billion pieces for seed 1 with that search, about 08:15. The survivors judge the boards they train on well, but are 1.4 to 6 times too optimistic on their own dangerous boards | Training from their own near-death boards (Andrew's idea), and from boards an adversary finds, against today's trainer, 2 seeds each, about 08:55. An earlier trigger for search. 1 billion pieces with the best Tetris-only network | after 09:15 |
| Turbo15 | The from-scratch recipe has 28 parts, listed in [RECIPE.md](RECIPE.md). Removing nine of them one at a time at 7,200 updates, 2 seeds each: averaging against the decayed finish about 08:00, first two removals about 08:45, all nine about 12:45–13:30 | Everything that looks droppable, dropped together, 4 seeds | after 13:30 |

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
- **Averaging the weights of the two students**, or of decayed copies within a run: −510 to −1,038 between seeds, nothing clear within a run.
- **One extra convolution** (`DEEP=1`): level with the control in the same search (+48 ± 128), for 3 times the time per move. Greedy it was +297 ± 44 per training hour, over two seeds.
