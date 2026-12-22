# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 07:58.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The CPU pilot of Andrew's frozen-set idea, about 09:15. The student's dial is confirmed on the reserved races: .1 is a new frontier point, 28,997 ± 58 at 85 µs, and the dial beats fixed search at all four confirmed prices | A three-ahead table fitted on the student, about 10:15: the best near-term shot at the record. Overnight, the real frozen sets, ready by about 18:00 | after 10:15 |
| Turbo1 | Andrew's request: the main players at 100 to 10,000 pieces. At 1,000 with price .01, early: horizon-500 seeds 87,531 and 87,423, the student 86,609, from scratch 86,272. Rest of 1,000 about 08:10, then 3,000, 100, 340 and 10,000 by about 09:00 | Back to rows only against rows and columns (76% done) | about 09:00 |
| Turbo2 | The one-phase recipe in the row-and-column shape, horizon 340: 2 seeds at a constant rate and the same 2 with a falling rate, 4 hours, due about 08:00–08:30. The machine runs at about half speed, so about 22,000 updates | A falling rate over 1 hour's worth of updates, 4 seeds, about 10:30. Overnight, both schedules to 54,000 updates, 2 seeds each: does the recipe pass the student with only more time? It starts by itself | about 23:00 |
| Turbo3 | Two horizon-500 students with search over 10,000 pieces, about 09:00. Greedy, horizon 500 averages 662,000 against 592,000 there (corrected from 485,000), and about 190 fewer points at 340 | A larger student, 115,670 weights, fitted to the average of student and 27K network, then self-play. The student continued at a horizon of 1,000 | fits about 10:00, then self-play for some hours |
| Turbo6 | The network with 5 times the arithmetic, second seed, same script as Turbo11, since 07:30. Training 256 or 1,024 boards at once is closed: −2,169 and −5,689 at equal decisions | - | after 11:30 |
| Turbo4 | Only Tetrises count, in the row-and-column shape: values on dying of 50,000, 150,000 and 500,000, greedy scores about 08:30. Best total so far: Turbo10's ordinary-points network at price 3e7 with search on risky boards, 189,000 Tetrises a life (103,000–395,000), 4.0M pieces at 47% | The quick lifetime estimate picks a search trigger for the best of those, then direct play confirms it | after 08:30 |
| Turbo5 | A pruner and dial table for the four-hour from-scratch network: development figures about 09:00, one confirmation about 09:45. How close does the simple recipe get to the best player? Beside it, does the student misjudge the boards search asks about, about 09:15 | If it does, fine-tune it there and judge it in search. Two paused control seeds | after 09:45 |
| Turbo8 | Learning rates at about 1 core-hour: .0005 leads on both seeds, .00025 is 176 and 238 behind and closing, .001 is dropped. Seeds 3 and 4 of the first two, about 08:55 | Smaller updates (32 boards, 500 decisions) about 10:05; 16 boards collapse. Trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the best rates at 2 hours | after 10:05 |
| Turbo9 | Network size from scratch at the control's 1-hour training time: the largest (115,670 weights) −4 and −616, the smallest (13,342) −255, second seed about 08:45 | Largest at 7,200 and 8,000 updates, smallest at 32,400. Time per move on a quiet machine. Pruned search if the smallest holds up | about 11:30 |
| Turbo10 | Look-ahead on risky boards for the row-and-column players at prices 3e7 and 1e7, about 08:10. Prices 1e8 and 3e8 trained about 08:30. Survivors against an adversary: tilted pieces (`TILT=.265`), a 10% filter and a control, 2 seeds each, about 10:00 | An adversary that fades to nothing, then a separate output for the adversary | after 10:00 |
| Turbo11 | A network with about 5 times the arithmetic (287,170 weights), first seed: 26,644 ± 52 at 2,400 updates, about 700 ahead at equal updates, 165 to 317 behind at equal core-hours. 7,200 updates about 08:50, the first to decide on. The replay page Andrew ordered is done | 15,000 updates about 10:20, 26,800 about 12:50, then search at equal time per move if it leads | after 12:50 |
| Turbo12 | A better student. Averaging weights is closed: between the two seeds it loses 510 to 1,038, within a run it gains nothing. Now both seeds continue, at a constant rate and with a falling rate and larger batches, keeping running averages. First answer on whether an average replaces the decayed finish about 08:45 | Greedy scores about 12:45, then search for anything leading by 150 | about 12:45 |
| Turbo13 | Only Tetrises count. The self-adjusting price is closed: it settles far too low (8,514 Tetrises a life at best, against 21,882 at a fixed 500,000), probably because risk is still underestimated. Now the new risk loss at a fixed 150,000, with and without targets that carry real deaths back about 10 pieces, 2 seeds each, scored about 08:25 | The winner in the row-and-column shape, then practice on risky boards | after 08:25 |
| Turbo14 | Outright survival. One billion pieces: 29 deaths, 34.5 million a life (24.0–51.5 million). Now training from their own near-death boards (Andrew's idea), and from boards an adversary finds, against today's trainer, 2 seeds each, about 08:25 | A fresh billion with an earlier search trigger, about 09:15, and a ranking of the training runs beside it. Later, a billion with the best Tetris player | after 09:15 |
| Turbo15 | The from-scratch recipe has 28 parts, listed in [RECIPE.md](RECIPE.md). Averaging against the decayed finish about 08:10, then nine removals one at a time at 7,200 updates, 2 seeds each: the first two about 09:30, all nine about 15:00–15:30. Four jobs a machine do 2.3 to 3.8 times one job's work, depending on the moment | Everything that looks droppable, dropped together, 4 seeds | after 15:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 3 | How much is left to gain at 340 pieces? Better networks keep helping greedy play and fading under full search: averaging, extra depth, separate endings. From boards the record player reaches, play its top few choices on many times with the same pieces, choose the best on half the games and measure it on the other half. The average gain per move, times 340, says how much better choices could add, and where they are (height, holes, pieces left). Start with a small pilot to see whether the noise allows a useful answer | Tells us whether to spend on networks, on search or on neither | Turbo7, or whoever is free first | A free machine |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo7 | A new best network |
| 9 | One endless network with a dial (Andrew's idea): give it a Tetris rate and it survives as long as it can at that rate. The price on dying becomes an input, drawn at random for each training game, and a measured table turns a wanted rate into a price. Judge it by how close it comes to the separate networks at each point of the frontier. If it's close, it becomes a single interactive HTML file with a slider that can move during play. The network plays live in the page, possibly in wac (its tensor library can use the GPU in a browser through WebGPU; the `wac` branch already has the rules, an evaluator and a playing page; the row-and-column network would need adding and checking against the C code, move for move) | One player that covers the whole trade-off | Turbo10 | A settled frontier: the row-and-column players at all prices, and the winning risk loss |
| 10 | How well do short games against an adversary predict endless play? For an app game mode (Andrew's idea): fixed difficulty, harder ones multiply your Tetrises, and the score estimates your total in normal endless play. Networks of very different skill at 4 or 5 strengths, one fixed judge choosing the tilt, a multiplier or curve tested on held-out players, against reweighting by the known chance of each piece | Lets a person measure ultra-long survival in one sitting | Turbo10 | Its adversary runs, about 10:00 |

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
