# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 09:21.

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The frozen-set pilot is done: storing positions once works, and reusing them 8 times costs nothing measurable. Frozen sets trail fresh boards by 271 ± 85, probably from how the fit starts, being tested, about 10:45. Beside it, a three-ahead table fitted on the student, about 10:20 | The real frozen sets (10M averaged decisions, 5M searched), about 15:00. How much is left to gain at 340 (below) | after 10:20 |
| Turbo1 | The main players at 100 to 10,000 pieces (Andrew's request). At 1,000: the student at price .002 leads with 87,994 ± 331 (70.9% Tetris rate), the 27K network within noise, horizon-500 students at .01 close behind in half the time. Now those at .002, three ahead, and blocks 4–7, about 09:00 | 3,000, 100, 340 and greedy 10,000 by about 10:15. Then rows only against rows and columns (76% done) | about 10:15 |
| Turbo2 | The falling rate at 1 hour, 4 paired seeds, about 10:30. At 4 hours falling averaged 192 ± 61 more on the reserved races over 2 seeds, all from the weaker seed, and matched the student greedy (−64 ± 72) | Overnight, both schedules to 54,000 updates, 2 seeds each, with slow running averages: early look about 11:30–12:00, finished about 23:00 | about 23:00 |
| Turbo3 | Horizon-500 students at price .01 over 10,000 pieces: about 800,000 on block 0 for both seeds, against 760,383. Fresh games on block 1, four players, about 14:00. Fits to the averaged targets, today's shape about 09:05, the larger one later | A horizon of 1,000. Slow averages of the horizon-500 students, seed 2 about 10:15–10:45. Self-play from the larger fit | about 14:00 |
| Turbo6 | The network with 5 times the arithmetic, second seed: +528 ± 63 at 2,400 updates, 7,200 about 09:45, the second half of the bar | 15,000 about 11:45, 26,800 about 14:30–15:00, scored as slow averages too | after 15:00 |
| Turbo4 | Only Tetrises count, row-and-column shape. Estimates with search on risky boards: 247,000 Tetrises a life at a value of 50,000, 674,000 at 150,000 and 1.1 million (0.66–1.9 million) at 500,000, which would also live 28 million pieces. Direct play of the last on 100M pieces: greedy about 09:50, with search about 10:35 | More pieces for that player until about 15 deaths or 400M pieces. Estimates at 1.5 and 5 million, trained about 10:00 | after the long run |
| Turbo5 | The four-hour from-scratch network with its own dial: 29,810 ± 79 on development races, one confirmation about 09:20. Beside it, the 5 times network against today's with search on both sides at about 1.5 and 6 ms a move, about 12:00–13:00 | Does the student misjudge the boards search asks about, on spare time. Two paused control seeds | after 13:00 |
| Turbo8 | Learning rates at about 1 core-hour: .0005 leads on both seeds, .00025 is 176 and 238 behind and closing, .001 is dropped. Seeds 3 and 4 of the first two, about 08:55 | Smaller updates (32 boards, 500 decisions) about 10:05; 16 boards collapse. Trace length, random mirroring (`MIRROR=1`, Andrew's idea), then the best rates at 2 hours | after 10:05 |
| Turbo9 | Network size from scratch at the control's 1-hour training time: the largest (115,670 weights) −4 and −616, the smallest (13,342) −255, second seed about 08:45 | Largest at 7,200 and 8,000 updates, smallest at 32,400. Time per move on a quiet machine. Pruned search if the smallest holds up | about 11:30 |
| Turbo10 | Endless play. Estimated without search: price 1e8 104,000 Tetrises a life, 3e8 214,000 (5.6M pieces, 38%); direct play about 09:30, with search after it. Price 1e9 in training from the 3e8 network. The game-mode study (below) since 08:51 | A second seed at the best price. The slider network once the frontier settles | times to come |
| Turbo11 | The network with 5 times the arithmetic, first seed: 27,121 ± 50 at 7,200 updates, 454 ahead at equal updates, level at equal core-hours, 5–6 times the time per move. 15,000 about 10:25. Beside it at low priority, Andrew's live demo of the endless player, with an adversary dial | 26,800 about 12:55 | after 12:55 |
| Turbo12 | A slow running average of the weights beats the decayed finish by 254 ± 49 greedy and the student by 370 ± 59, but is level with the student under full search (−19 ± 98). Both runs end about 12:00 | Pruner and dial refitted to the best of them, then a race with search on more blocks. Judge record candidates with search on | after 12:00 |
| Turbo13 | The new risk loss works from a network that already makes Tetrises: about 24,900 a life estimated for a small network at 150,000. Now the bank of near-death boards with the old loss, 2 seeds, about 09:15 | Direct play about 09:30, a second seed, then the winner in the row-and-column shape from Turbo10's points network | after 09:30 |
| Turbo14 | Outright survival. Near-death banks fix the risk estimates but not the lifetime. Larger survivors are estimated at 62–66 million pieces a life greedy, against 12–16 million. Finishing those now, choice about 09:50, 200M fresh pieces about 10:30 | A billion with search on risky boards. The small network's second billion is paused at 210M with no deaths | after 10:30 |
| Turbo15 | Slow averages from scratch against the decayed finish, 2 seeds, 2 lengths, about 09:40. A plain average of three late copies already matches it (+2 ± 45) | Nine removals from [RECIPE.md](RECIPE.md), the first two about 10:30, all about 16:00–16:30, then everything droppable together, 4 seeds | after 16:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 3 | How much is left to gain at 340 pieces? Better networks keep helping greedy play and fading under full search: averaging, extra depth, separate endings. From boards the record player reaches, play its top few choices on many times with the same pieces, choose the best on half the games and measure it on the other half. The average gain per move, times 340, says how much better choices could add, and where they are (height, holes, pieces left). Start with a small pilot to see whether the noise allows a useful answer | Tells us whether to spend on networks, on search or on neither | Turbo7, or whoever is free first | A free machine |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo7 | A new best network |
| 9 | One endless network with a dial (Andrew's idea): give it a Tetris rate and it survives as long as it can at that rate. The price on dying becomes an input, drawn at random for each training game, and a measured table turns a wanted rate into a price. Judge it by how close it comes to the separate networks at each point of the frontier. If it's close, it becomes a single interactive HTML file with a slider that can move during play. The network plays live in the page, possibly in wac (its tensor library can use the GPU in a browser through WebGPU; the `wac` branch already has the rules, an evaluator and a playing page; the row-and-column network would need adding and checking against the C code, move for move) | One player that covers the whole trade-off | Turbo10 | A settled frontier: the row-and-column players at all prices, and the winning risk loss |
| 10 | How well do short games against an adversary predict endless play? For an app game mode (Andrew's idea): fixed difficulty, harder ones multiply your Tetrises, and the score estimates your total in normal endless play. Networks of very different skill at 4 or 5 strengths, one fixed judge choosing the tilt, a multiplier or curve tested on held-out players, against reweighting by the known chance of each piece The multiplier stays flat, and strength comes from the top few scores per difficulty and how much was played (Andrew's choices) | Lets a person measure ultra-long survival in one sitting | Turbo10 | Running |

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
