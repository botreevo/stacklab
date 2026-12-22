# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 12:57. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Item 16, the cohort loop: first compare ways of combining the from-scratch networks we already have; plan and times to come. Beside it, how much is left to gain at 340 with 4 times the positions, about 16:00. The frozen sets are made and stored | Distil the best combination, then self-play from copies | to come |
| Turbo1 | Item 15, playing to win: the predictor of points still to come, about 15:00. The 100- and 3,000-piece rows beside it. 1,000 pieces is confirmed: 74.27% of max at search depth 3 | The win player, then example boards | to come |
| Turbo2 | Overnight: constant and falling rates to 54,000 updates, 2 seeds each, with slow averages. The averages at 27,800 score 68.1% and 66.4% of max without search | Falling averages about 16:15, finished 21:30–23:00. Then perhaps one seed on to about 13 core-hours, to compare with the 5 times network at equal computing | about 23:00 |
| Turbo3 | Search depth 3 with horizon 500 at 10,000 pieces, about 14:30; then maybe one confirmation on blocks 132–135, not yet approved. Horizon 1,000 is level with 500 and has ended. Self-play from the average of our two best: +1.12 ± 0.41 points of max over the student without search at 10,560 updates, one seed | A race with search at 14,080, and a second seed | to come |
| Turbo6 | The network with 5 times the arithmetic, second seed: 26,800 about 15:00 | The staged estimator into tools/ | after 15:00 |
| Turbo4 | Tetris players trained against the game mode's adversary. Round 2 makes 103 Tetrises a life at .41, against 29 for the best normal network. Round 3 about 13:40 | The million-Tetris player to 400M pieces, ahead of any more rounds and of strength .14 | to come |
| Turbo5 | The combined Tetris-only endless player: new and old recipes compared at the same value, without search and with it, then value 5M | One endless player proposed for direct play | times to come |
| Turbo8 | The best 340-piece player mirrored, and using the better of both orientations (Andrew), with and without search, about 13:50. The well-side flip test about 13:10 | The smallest networks, then trace length | times to come |
| Turbo9 | Strength against number of parameters at 340 pieces. With search, 13,342 weights beat 51,898 below about 60 µs a move, and trail by 0.25–0.4 above 300. Shape trials at 4,000 weights running | The 115,670 with search. Then proper training of the best small shapes | times to come |
| Turbo10 | Item 9, the dial: two seeds training, first comparison about 14:00. Price 1e10 with search estimated beside it. Without search the price scan peaks near 1e10, at an estimated 1.40M Tetrises a life | Multipliers against strength, one curve for each network size | times to come |
| Turbo11 | The network with 5 times the arithmetic, first seed: 26,800 about 13:45, with its running averages | Item 4, search fitted to the new best 340-piece network. Then a small demo update: Tetrises by column for the current game | after 14:00 |
| Turbo12 | The student after 24,000 more updates of self-play: +1.25 ± 0.13 points of max without search, both seeds, still rising slowly. Both finals with search first | Item 14 at 340 pieces, two batches, paused for that | times to come |
| Turbo13 | Direct play of both larger networks with the new loss and near-death bank, about 13:00. Correcting weights made endless play worse and is dropped there | The 13,342 seeds, then endless Tetrises against number of parameters | times to come |
| Turbo14 | A billion pieces without search by the larger survivor: no deaths. Now item 11, two seeds, trained about 13:30, then estimates | Item 12. Last, the small network's second billion | after 16:00 |
| Turbo15 | Removals from [RECIPE.md](RECIPE.md): the leak and the slow copy stay. The residual layer and the copied restart are candidates to drop. Five to go | All about 16:30, then everything droppable together, 4 seeds | after 16:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 4 | Adaptive search and pruning for the new best network, which borrows both | Search should follow the best network | Turbo11 | Its 5 times network, about 13:45 |
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 11 | A larger survivor, or a larger player at a high price, trained against an adversary that picks bad pieces at the 10% filter setting (Andrew's idea), beside an equal control from the same start, two seeds each. On the small shape, one seed: about 1.5 times the control's estimated lifetime (1.2–2.0) | Could lengthen endless play at no cost in time per move. A hint so far, since seeds can differ by as much | Turbo14 | Turbo14's billion, about 12:20 |
| 12 | A larger survivor with the new loss and the near-death bank, two seeds, against the old loss. The new loss brings real deaths to about 1.5 times the predicted number, from more than 4 times | Longer life, and risk numbers good enough to judge pieces by in the game mode | Turbo14 | Item 11 |
| 14 | Train more on difficult positions, with weights that keep ordinary decisions as important as before (Andrew's idea). Full, half and no correction side by side, at 340 pieces | Finer learning where the points are lost, without distorting the rest | Turbo12 | Turbo12's races with search |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 18 | A tighter restart estimate for the billion-piece survivor: 30 times the play, then regions by height and by another network's risk, then a check on players that live about 60M pieces. Andrew wants the result mailed to him when it's done | It's 1.76 billion (1.39–2.23) from two minutes of play, and the method is untested beyond lives of 14M | Turbo6 | Started beside its 5 times network |

## Dropped

- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Random mirroring of the training boards (Andrew's idea): −1.60 ± 0.16 points of max on one seed. The network never settles its well on one side.
- **Weights that undo the near-death bank in endless play** (Andrew's idea): half and full correction both made fewer Tetrises, by quick estimates. Still to be tested at 340 pieces, as item 14.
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
