# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 11:58. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The real frozen sets, about 12:40. How much is left to gain at 340, first answer: perfect choices would add about 1 to 2.5 points of max, from better networks more than deeper search. The gain measured directly isn't clearly above zero yet | The same with 4 times the positions, played on for 30 and 100 pieces, about 16:00. The student's depth-3 table at .0002 | after 16:00 |
| Turbo1 | Item 15, playing to win: the predictor of points still to come, about 15:00. The 100- and 3,000-piece rows beside it. 1,000 pieces is confirmed: 74.27% of max at search depth 3 | The win player, then example boards | to come |
| Turbo2 | Overnight: constant and falling rates to 54,000 updates, 2 seeds each, with slow averages. Its machine was stopped 09:56–10:56; everything resumed from its saves. At 1 hour, 4 seeds, falling is 0.38 ± 0.36 points of max ahead: not established | Constant averages at 27,800 about 12:00, falling about 16:15, finished 21:30–23:00. Then perhaps one seed on to about 13 core-hours, to compare with the 5 times network at equal computing | about 23:00 |
| Turbo3 | Self-play from the fit to our two best networks averaged: 68.1% of max without search at 7,040 updates, 0.66 ± 0.40 ahead of the student. Horizon 1,000 is level with 500 at 10,000 pieces so far, and costs 2 points at 340 | Marks at 10,560 and 14,080, then a race with search against the student. A 10,000-piece confirmation proposed once both horizons are in | to come |
| Turbo6 | The network with 5 times the arithmetic, second seed. Staged restarts recover 16 known lifetimes within about 8% from 1.8M pieces each; a plain Markov chain between regions makes them 24 times too short | The staged estimator into tools/. 5 times seed: 15,000 about 12:15, 26,800 about 15:00 | after 15:00 |
| Turbo4 | Tetris players trained against the game mode's adversary at four strengths, first scores about 12:20 | A second round with the value adjusted, about 13:45. The million-Tetris player to 400M pieces, about 13:30 | to come |
| Turbo5 | The best Tetris-only endless player, combining what has worked: the larger shape, the new loss, the near-death bank, a value above 500,000 and search on risky boards. Two seeds. Looking for the value where Tetrises a life stop rising | Turbo2's 27,800-update averages with search, about 12:00–13:00, beside it. Then one endless player proposed for direct play | times to come |
| Turbo8 | Does keeping the well on the right cause higher scores? Networks mirrored partway through training, both ways, about 12:40 and 13:00. Over 18 runs right leads by 0.57 ± 0.28 points of max. Random mirroring (Andrew's idea) lost 1.60 and is dropped | The smallest networks, then trace length | times to come |
| Turbo9 | Strength against number of parameters at 340 pieces. With search, 13,342 weights beat 51,898 below about 60 µs a move, and trail by 0.25–0.4 above 300. Shape trials at 4,000 weights running | The 115,670 with search. Then proper training of the best small shapes | times to come |
| Turbo10 | The endless price scan: 1e10 is estimated at 1.40M Tetrises a life without search (1.11–1.78M), and still rising. 3e10 about 12:30, then both with search. Restarts against the adversary: a tie for short-lived players, much better for long-lived ones; parked until Andrew has seen it | Multipliers against strength, one curve for each network size | times to come |
| Turbo11 | The live demo's player picker about 12:30, then previews in "You pick" and a bigger board on desktops (Andrew). The network with 5 times the arithmetic, first seed | 26,800 about 13:45, with its running averages | after 14:00 |
| Turbo12 | The student's self-play has nearly levelled off: 0.09 ± 0.10 points of max from another 6,000 updates. Both runs end about 12:20 | Item 14 at 340 pieces, from about 12:20. The pruner is refitted only if a final clearly beats the student | times to come |
| Turbo13 | The larger shape with the new loss and near-death bank, estimated at 379,000 and 512,000 Tetrises a life without search; direct play after 13:00. Item 14 for endless play: correcting weights, first estimates about 13:00 | Direct play of the better weight about 14:00. Then endless Tetrises against number of parameters | times to come |
| Turbo14 | A billion pieces without search by the larger survivor: no deaths in 345M so far, so it passes the "safe" rule. All about 12:20 | Item 11. Then item 12. Beside them, 100M direct pieces for two short-trained networks. Last, the small network's second billion | after 16:00 |
| Turbo15 | Removals from [RECIPE.md](RECIPE.md): plain ReLU costs 1.25 ± 0.11 points of max, so the leak stays. No residual layer costs 0.21 ± 0.11, a candidate to drop. Seven to go | All about 16:30, then everything droppable together, 4 seeds | after 16:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 4 | Adaptive search and pruning for whichever network ends up best | Search should follow the best network | Turbo12 or Turbo7 | A new best network |
| 9 | One endless network with a dial (Andrew's idea): give it a Tetris rate and it survives as long as it can at that rate. The price on dying becomes an input, drawn at random for each training game, and a measured table turns a wanted rate into a price. Judge it by how close it comes to the separate networks at each point of the frontier. If it's close, it becomes a single interactive HTML file with a slider that can move during play. The network plays live in the page, possibly in wac (its tensor library can use the GPU in a browser through WebGPU; the `wac` branch already has the rules, an evaluator and a playing page; the row-and-column network would need adding and checking against the C code, move for move) | One player that covers the whole trade-off | Turbo10 | A settled frontier: the row-and-column players at all prices, and the winning risk loss |
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 11 | A larger survivor, or a larger player at a high price, trained against an adversary that picks bad pieces at the 10% filter setting (Andrew's idea), beside an equal control from the same start, two seeds each. On the small shape, one seed: about 1.5 times the control's estimated lifetime (1.2–2.0) | Could lengthen endless play at no cost in time per move. A hint so far, since seeds can differ by as much | Turbo14 | Turbo14's billion, about 12:20 |
| 12 | A larger survivor with the new loss and the near-death bank, two seeds, against the old loss. The new loss brings real deaths to about 1.5 times the predicted number, from more than 4 times | Longer life, and risk numbers good enough to judge pieces by in the game mode | Turbo14 | Item 11 |
| 14 | Train more on difficult positions, with weights that keep ordinary decisions as important as before (Andrew's idea). Full, half and no correction side by side. The near-death bank is the uncorrected version, for endless play only | Finer learning where the points are lost, without distorting the rest | Turbo12 (340 pieces), Turbo13 (endless) | Their runs, about 12:20 and 13:00 |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Random mirroring of the training boards (Andrew's idea): −1.60 ± 0.16 points of max on one seed. The network never settles its well on one side.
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
