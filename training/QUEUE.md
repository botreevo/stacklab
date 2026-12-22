# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 07:45.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The student's own dial on the reserved races 100–115, at prices .1, .01 and .002. Averaging the student and 27K network gains nothing in deep search (+2 ± 110) | The CPU pilot of Andrew's frozen-set idea, about 09:00. A three-ahead table fitted on the student, about 10:00. Overnight, the real frozen sets, ready by about 18:00 | after 10:00 |
| Turbo1 | Andrew's request: the main players at 100 to 10,000 pieces. At 1,000, greedy: the student 79,856 ± 461, horizon-500 students level with it, the 27K network 1,038 behind. Dials at 1,000 about 07:42–08:05, 3,000 pieces about 08:20, 100, 340 and 10,000 about 08:50 | Back to rows only against rows and columns (76% done) | about 08:50 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a falling rate, 4 hours, due about 08:00–08:30. The machine runs at about half speed, so about 22,000 updates | A falling rate over 1 hour's worth of updates, 4 seeds, about 10:30. Overnight, both schedules to 54,000 updates, 2 seeds each: does the recipe pass the student with only more time? It starts by itself | about 23:00 |
| Turbo3 | Two horizon-500 students with search over 10,000 pieces, about 09:00. Greedy, horizon 500 averages 662,000 against 592,000 there (corrected from 485,000), and about 190 fewer points at 340 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play. The student continued at a horizon of 1,000 | fits about 10:00, then self-play for some hours |
| Turbo6 | The network with 5 times the arithmetic, second seed, same script as Turbo11, since 07:30. Training 256 or 1,024 boards at once is closed: −2,169 and −5,689 at equal decisions | - | after 11:30 |
| Turbo4 | Only Tetrises count. In small networks, looking ahead only on risky boards takes V = 150,000 from 16,443 to 108,352 Tetrises a life (100M fresh pieces, 24 deaths, 95% 73,000–169,000); an earlier 347,000 was luck. Now moving the rule to the row-and-column shape: values on dying of 50,000, 150,000 and 500,000 | Look-ahead for the best of those | times to come |
| Turbo5 | A pruner and dial table for the four-hour from-scratch network, then one confirmation with search: how close does the simple recipe get to the best player? The deeper network's 4-hour mark (about 08:35) and two more control seeds finish beside it | Does the student misjudge the boards the searching player reaches (the 340-piece version of Andrew's point about survivors)? If so, fine-tune it there and judge it in search | times to come |
| Turbo8 | Learning rates for the one-phase recipe at about 1 core-hour. Early copies: .0005 and .001 level, .00025 behind, .002 dropped. 1-hour scores about 07:40, four seeds about 08:50 | Batch, trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the winner at 2 hours | after 08:50 |
| Turbo9 | Network size from scratch. The smallest (13,342 weights) is 1,055 and 565 behind today's 51,898 at equal updates, for about half the compute; equal-time runs under way. Largest (115,670) first scores about 07:45 | Pruned search at 44, 136 and 460 µs if the smallest holds up | about 11:30 |
| Turbo10 | Look-ahead on risky boards for the row-and-column players at prices 3e7 and 1e7, about 08:10. Prices 1e8 and 3e8 trained about 08:30. Survivors against an adversary: tilted pieces (`TILT=.265`), a 10% filter and a control, 2 seeds each, about 10:00 | An adversary that fades to nothing, then a separate output for the adversary | after 10:00 |
| Turbo11 | A network with about 5 times the arithmetic (287,170 weights), first seed: 26,644 ± 52 at 2,400 updates, about 700 ahead at equal updates, 165 to 317 behind at equal core-hours. 7,200 updates about 08:40, the first to decide on. Also the replay page Andrew ordered, about 08:00 | 15,000 updates about 10:20, 26,800 about 12:50, then search at equal time per move if it leads | after 12:50 |
| Turbo12 | A better student. Averaging weights is closed: between the two seeds it loses 510 to 1,038, within a run it gains nothing. Now both seeds continue, at a constant rate and with a falling rate and larger batches, keeping running averages. First answer on whether an average replaces the decayed finish about 08:45 | Greedy scores about 12:45, then search for anything leading by 150 | about 12:45 |
| Turbo13 | Only Tetrises count. The self-adjusting price is closed: it settles far too low (8,514 Tetrises a life at best, against 21,882 at a fixed 500,000), probably because risk is still underestimated. Now the new risk loss at a fixed 150,000, with and without targets that carry real deaths back about 10 pieces, 2 seeds each, scored about 08:25 | The winner in the row-and-column shape, then practice on risky boards | after 08:25 |
| Turbo14 | Outright survival. 100M fresh pieces each: 7 and 7 deaths greedy (14 million a life), 4 and 0 when it searches on risky boards. 1 billion pieces for seed 1 with that search, about 08:15. The survivors judge the boards they train on well, but are 1.4 to 6 times too optimistic on their own dangerous boards | Training from their own near-death boards (Andrew's idea), and from boards an adversary finds, against today's trainer, 2 seeds each, about 08:55. An earlier trigger for search. 1 billion pieces with the best Tetris-only network | after 09:15 |
| Turbo15 | The from-scratch recipe has 28 parts, listed in [RECIPE.md](RECIPE.md). Removing nine of them one at a time at 7,200 updates, 2 seeds each: averaging against the decayed finish about 08:00, first two removals about 08:45, all nine about 12:45–13:30 | Everything that looks droppable, dropped together, 4 seeds | after 13:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo7 | A new best network |
| 9 | One endless network with a dial (Andrew's idea): give it a Tetris rate and it survives as long as it can at that rate. The price on dying becomes an input, drawn at random for each training game, and a measured table turns a wanted rate into a price. Judge it by how close it comes to the separate networks at each point of the frontier. If it's close, it becomes a single interactive HTML file with a slider that can move during play. The network plays live in the page, possibly in wac (its tensor library can use the GPU in a browser through WebGPU; the `wac` branch already has the rules, an evaluator and a playing page; the row-and-column network would need adding and checking against the C code, move for move) | One player that covers the whole trade-off | Turbo10 | A settled frontier: the row-and-column players at all prices, and the winning risk loss |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Learning-rate decay controls at width 16: decay is known to help.
- Symmetry measurements on the generator networks: low priority, no plan to act on them.
- **Starting boards spoiled by weakened play** (Andrew's idea). Every form hurt: random mistakes by 2,101 and 3,436 points, plausible ones by about 500 to 2,350 on both seeds. A control shows the boards are the cause; why they weaken ordinary play is unknown.
- **Teaching the network its own search.** Eight losses, three times the training, a wider dense layer and two-piece labels: none beat the control on held-out choices. The network absorbs about 5% of what the search finds, worth about 90 points.
- **Separate networks for the last pieces of a race** under the best search: +21 ± 14 and +29 ± 15, for more evaluations. They gave +103 ± 17 without search.
- **Averaging the weights of the two students**, or of decayed copies within a run: −510 to −1,038 between seeds, nothing clear within a run.
- **A price on dying that adjusts itself** to the player's own Tetrises per life. It settles far too low.
- **Averaging the outputs of the student and the 27K network** in deep search: +2 ± 110 at price .001. It does help weaker search (+218 ± 95 at best 3).
- **One extra convolution** (`DEEP=1`): level with the control in the same search (+48 ± 128), for 3 times the time per move. Greedy it was +297 ± 44 per training hour, over two seeds.
