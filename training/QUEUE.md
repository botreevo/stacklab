# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 10:23. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Why frozen sets trail fresh boards by 0.66 points of max: a test of how the fit starts, about 10:20. The student's own three-ahead table is no clear gain (73.80% of max at .0005, against 73.54% for the record's settings, 0.25 ± 0.16 ahead) | How much is left to gain at 340 (below), pilot about 10:45. The real frozen sets about 13:00. The three-ahead table at .0002 about 13:30, with one confirmation if it clearly leads | after 13:30 |
| Turbo1 | Replaying the 1,000-piece searches of the newer networks after the pruner bug (fixed in 00101f7): blocks 0–3 about 10:00, then 4–7, with real timings | Choose the players again and confirm once on blocks 116–131. Then 3,000, 100, 340 and 10,000. Then rows only against rows and columns | to come |
| Turbo2 | Overnight since 09:49: constant and falling rates to 54,000 updates, 2 seeds each, with slow averages. At 1 hour, 4 seeds, falling is 0.38 ± 0.36 points of max ahead: not established, though its seeds land closer together | Early look about 12:00, finished about 23:00 | about 23:00 |
| Turbo3 | Self-play from the fit of today's shape to our two best networks averaged, 14,080 updates with slow averages. Beside it, the 10,000-piece replays after the pruner bug: block 1 about 12:00, block 0 about 14:00. The larger fit gave no gain (0.14 ± 0.39 points of max) | The best of the self-play against the student with search. A horizon of 1,000 | after 14:00 |
| Turbo6 | The network with 5 times the arithmetic, second seed. At 7,200 updates it leads by 1.08 points of max at equal updates over both seeds, and it is level with today's four-hour network for 50–75% more computing | 15,000 about 11:30–12:00, 26,800 about 14:00–15:00 | after 15:00 |
| Turbo4 | Tetris-only at a value of 500,000: 1.0 million Tetrises a life with search on risky boards (392,000–3.7 million) and 446,000 without (235,000–975,000), on the same 100M fresh pieces, at a 40.1% Tetris rate. 300M more with search, about 11:15 | Tetris players trained against the game mode's adversary at four strengths, for the multipliers. Then Turbo10's best endless player, confirmed | times to come |
| Turbo5 | The 5 times network against today's with search on both sides, at about 1.6 and 5 ms a move, about 12:00–13:00. At equal evaluations and equal time | Turbo2's 27,800-update running averages with search, against the confirmed from-scratch player. The largest network's pruner for Turbo9, if wanted. Two paused control seeds | after 13:00 |
| Turbo8 | How often fresh boards arrive, matched otherwise: 32 boards with 500 decisions about 10:30–10:45, then 64 with 500 and 2,000. The learning rate is settled at .0005 | Random mirroring (Andrew's idea). The smallest networks with Turbo9, then trace length | times to come |
| Turbo9 | Strength against number of parameters at 340 pieces (Andrew's goal, see [PLAN.md](PLAN.md)). First chart from existing results about 10:55. The largest from scratch: last marks about 10:20 | The 13,342-weight network with search. Then the best shape and training at about 250, 1,000 and 4,000 weights, shared with Turbo8 | times to come |
| Turbo10 | The game mode's second round: today's adversary, one judged by the larger survivor, players with human-like mistakes, and smaller networks as weaker players. Price 3e9 in training | Multipliers against strength, one curve for each network size. Price 3e8 trained as long as 1e9, to separate price from training. A second seed | times to come |
| Turbo11 | The network with 5 times the arithmetic, first seed, 15,000 about 10:45. The live endless demo is out at [stacklab](https://botreevo.github.io/stacklab/endless/) | 26,800 about 13:00. Difficulty presets and the new score unit on the demo | after 13:00 |
| Turbo12 | The student's self-play has nearly levelled off: 0.09 ± 0.10 points of max from another 6,000 updates. Both runs end about 12:20 | Final scores about 13:00, then pruner and dial refitted to the best and a race with search | after 14:00 |
| Turbo13 | The larger shape, Tetris-only at a value of 500,000: the new loss with the near-death bank, and a second seed of the old loss, estimates about 10:45. The same combination on the small shape, 100M direct pieces, about 10:45 | Endless Tetrises against number of parameters: about 1,000, 4,000, 13,342 and 51,898 weights | times to come |
| Turbo14 | A billion pieces without search by the larger survivor, estimated at 1.5 billion a life (0.99–2.3): first 200M about 10:25, all about 12:20 | Item 11: larger survivors trained against bad pieces, because Andrew wants better survival models before the game mode's difficulties are chosen. Beside it, 100M direct pieces each for two short-trained networks, to check the estimator. Last, the small network's second billion | after 14:00 |
| Turbo15 | A running average over 1,000 updates beats the decayed finish with search too, by 0.56 ± 0.16 points of max over two seeds, and replaces it in the recipe. Removals running | Nine removals from [RECIPE.md](RECIPE.md), first two about 10:40, all about 16:30, then everything droppable together, 4 seeds | after 16:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 3 | How much is left to gain at 340 pieces? Better networks keep helping greedy play and fading under full search: averaging, extra depth, separate endings. From boards the record player reaches, play its top few choices on many times with the same pieces, choose the best on half the games and measure it on the other half. The average gain per move, times 340, says how much better choices could add, and where they are (height, holes, pieces left). Start with a small pilot to see whether the noise allows a useful answer | Tells us whether to spend on networks, on search or on neither | Turbo7, or whoever is free first | A free machine |
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo12 or Turbo7 | A new best network |
| 9 | One endless network with a dial (Andrew's idea): give it a Tetris rate and it survives as long as it can at that rate. The price on dying becomes an input, drawn at random for each training game, and a measured table turns a wanted rate into a price. Judge it by how close it comes to the separate networks at each point of the frontier. If it's close, it becomes a single interactive HTML file with a slider that can move during play. The network plays live in the page, possibly in wac (its tensor library can use the GPU in a browser through WebGPU; the `wac` branch already has the rules, an evaluator and a playing page; the row-and-column network would need adding and checking against the C code, move for move) | One player that covers the whole trade-off | Turbo10 | A settled frontier: the row-and-column players at all prices, and the winning risk loss |
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 11 | A larger survivor, or a larger player at a high price, trained against an adversary that picks bad pieces at the 10% filter setting (Andrew's idea), beside an equal control from the same start, two seeds each. On the small shape, one seed: about 1.5 times the control's estimated lifetime (1.2–2.0) | Could lengthen endless play at no cost in time per move. A hint so far, since seeds can differ by as much | Turbo14 | Turbo14's billion, about 12:20 |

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
- **Retraining the student on the boards its search asks about.** On 9,482 boards played on, its values match real play within about 100 points on every kind of board, so there's no large misjudgement to fix. Small errors can't be ruled out.
