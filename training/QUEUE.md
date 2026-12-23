# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 23 Dec, 14:37. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Rows only at full length without search: -0.16 ± 0.08 at equal updates, +0.13 ± 0.06 at equal training time. Races with search running | The simple recipe written down in its final form | about 14:55 |
| Turbo1 | Playing to win trained from the new record network, then a direct match against the record player | To be decided on the result; the close-calls fit is closed | about 16:15 |
| Turbo2 | **1,000 pieces:** the best of the playout-taught networks, the new 340 record among them, and its price, against Tetris-only 1. Done: a second network's own pruner added nothing (-0.021 ± 0.012), so no more refits for networks this close | A record attempt on reserved races, if it leads clearly | choice about 16:15; checked about 18:00 |
| Turbo3 | **New 340 record, confirmed: 24.51 ± 0.05 Tetrises, +0.127 ± 0.018 over the last one with luck out.** Its own pruner added nothing. Now half the labels for repeating the step from the new network, with Turbo11 | The full step, if the first look pays | about 17:30 |
| Turbo6 | **Step 1:** a second seed and a larger network with errors in chances counted evenly, and measuring for Turbo12 | Whatever step 1 or 2 needs | second seed's check 14:00, larger one's 15:20 |
| Turbo4 | **Are teachers needed for the record?** Its four networks from random weights, paid for Tetrises, train on for 24,000 updates as the record network did, then race it at equal time | The best one's own pruner and table, if it's within 0.10 | about 16:50 |
| Turbo5 | **40% rate, long lives:** a wider one-ahead search (best 6) gives 1.94 times the Tetrises a life on one dial, 5.42M (4.21 to 6.97M) against 2.79M, by replay; the second dial is at about 1.7 with a quarter to go. Two pieces ahead is dropped, as it's no better. Next, time a move and the Tetris rate with each search | Direct play of 500M pieces, if the second dial holds at 1.5 or more | second dial about 14:45, timings about 15:10 |
| Turbo8 | **340:** labelling with playouts the moves where the new record network and its near-equals disagree, tested on the same set as Turbo3 | Fit on those labels and race it | about 17:45, read together with Turbo3's |
| Turbo9 | How kind a deal is, for n or more Tetrises at every n below ten; started 14:19. Done: with search, the player's chance of a ten on a deal is 1.57 times the one without, slightly less on the kindest deals | The same with Turbo12's new pair | about 16:50 |
| Turbo10 | **10,000 pieces:** the larger dial (675) and the smaller one with its own pruner and best 3 two pieces ahead (678) are level, the larger taking twice the time. It now gets its own pruner and the same search, and 160 pairs decide which one to confirm | Confirmation on reserved races | about 16:15 |
| Turbo11 | **340:** the first look at repeating the playout step from the new record network, half the labels on close calls. Teaching from networks of our own strength is closed: +0.016 ± 0.013 | The full step, if it pays | about 17:30 |
| Turbo12 | **Item 33, step 1 of the forecast** ([PLAN.md](PLAN.md), point 11): settled as two networks, one for goals 1 to 9 and one for ten, as no single one kept both. The pair is built and its chances were honest in a rehearsal. Waiting for Turbo13's finished network, then the final test | Step 2, the network weakened by skill | about 17:15 |
| Turbo13 | **With Turbo12 on step 1:** the winning recipe trained on to 48,000 updates, and another from scratch. Step 2's trainer is built and tested | Step 2's training, 7 to 9 hours once step 1 is finished; then a player's level and the predictions | about 16:00; from scratch about 20:00 |
| Turbo14 | **40% rate, long lives:** an independent start for the 115,670-weight player in one stage from random weights, the price on dying adjusting itself to hold a 40% Tetris rate. Four short starts, then the first with an edge well goes on. Stops at the quarter mark if under 0.7M Tetrises a life | To be decided on the result | wells about 15:35, quarter mark 16:50, verdict 22:00 |
| Turbo15 | Strength against size with the simple recipe: 1,001, 4,245, 13,601, 32,809 and 92,497 weights from random weights, to 52,800 updates, without search and at 40 µs and 1 ms | What the simple recipe gives up against the best network of each size | first round 20:00, the largest size about 23:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 21 | Large networks as teachers: a normal-sized network fitted to the average of the two 5 times networks, which scores 70.0% of max without search, then improved by self-play. Two seeds | Keeps strength that search can't use at the larger size | Turbo11 | **Confirmed: +0.60 ± 0.13, the new 340 record.** A second round from a stronger teacher, about 04:30 |
| 22 | Self-play that searches: targets one piece deeper, with and without searched moves, from the record network's state. Judged with search | The best player searches, but networks learn from play that doesn't | Turbo12 | Started 16:20 |
| 25 | One network for races and endless play (Andrew, 23 December Sydney). In a race, dying costs the points still to come, so a race is endless play with a shrinking value of a life. First check, no training: the high dial plays 1,000, 3,000 and 10,000 pieces with that value following the pieces left. If it comes close, train one network with pieces left and value of a life as inputs, and compare with separate and overlapping networks. Win share may be added later | Shows how the trade-off works between points and survival | Turbo10 | The high dial |
| 26 | A 340-piece player made to use a centred well (Andrew, 23 December Sydney): Tetrises outside columns 5 and 6 score 300 in training, then normal scoring. What does the middle cost, and does the well go back to an edge? | Andrew is curious | Turbo2 | Turbo2's falling pair |
| 27 | Trained for Tetrises only against trained for NES score, at 340 pieces: same start, same training, judged on both measures (Andrew's question) | Says whether the change of score changes the player | Turbo11 | The teacher measurements |
| 28 | Kind and unkind pieces: what each strength costs or gives players of every level, which setting evens a pair, and how well the judge ranks pieces (Andrew: central to the app). The odds rule is settled ([PLAN.md](PLAN.md)) | Handicaps and an easy mode | Turbo13, Turbo4 | Nothing |
| 31 | A network trained for one thing: ten Tetrises in 100 pieces, ending on an empty board, as often as possible (Andrew). Learn backwards from boards a few pieces from the end, then further back. First: how often a clean finish happens at 10, 20 and 30 pieces, and what share of deals allow it at all if every piece were known (at least 31% of guaranteed deals, by a first crude search). **How rare it should be (Andrew, 23 December):** about 1 game in 140 for a strong player is good. It should be extremely difficult, and players shouldn't expect it. So no need to make tens commoner; training for them is research | Andrew's question, behind strong play | Turbo12 | The 100-piece runs |
| 33 | Players that reach n or more Tetrises out of 10 in 100 pieces, for every n from 1 to 10 (Andrew, 23 December). Even odds, last piece a known I, the pruned ending. One network giving the chance of 1 to 10 more Tetrises from any board. A perfect ten is its hardest setting, and Andrew wants that pursued further | Behind 340 pieces, ahead of endless play | Turbo12 | Item 31 |
| 34 | The chance of each final count, live, tuned to the player's level, with matching and beating their best and when to start again (Andrew, 23 December). Built in the order of [PLAN.md](PLAN.md), point 11. A player's level comes only from their best result, times achieved and pieces played | After item 33, each step finished before the next | Turbo12, Turbo13 | Item 33 |
| 35 | How kind is a sequence? A small model that reads the pieces of a 100-piece game and gives the chance that our strongest player makes ten Tetrises on it, or n or more (Andrew, 23 December: "it might be worth trying"). First, how much deals differ: do several players' chances agree on the same deals? If barely, stop. Learn from the player's own chance late in the game, as tens themselves are too rare. Checked for honesty: 1 in 20 must mean 1 in 20 | Behind items 33 and 34 | Turbo9 | Item 33's player, about 10:00 |
| 30 | A better search for the 340 record network at equal time: its own stopping table, the pruner, which landings to search, four ahead where it matters. Judged with luck taken out, so changes of about 0.05 Tetrises show | Goal 1 | Turbo8 | Nothing |
| 29 | A playable page to try favour and luck by hand, without knowing which is dealing until the end (Andrew: wanted, no rush) | Play testing decides which the app uses | To be given out | Luck dealing checked, and the two matched for average help to a weak player |

## Dropped

- **Further cohort-only rounds:** round 2 came out +0.05 ± 0.08 Tetrises against carrying on the first round's copies for the same cost, and its average is a worse teacher (−0.11 ± 0.05).
- **Training targets that reach further ahead** (item 24), in continued training: −0.23 ± 0.11 points of max at 14 pieces and −0.32 ± 0.13 at 22, with search. Not tested from random weights.
- **Predicting the distribution of points still to come as an extra goal** (item 19, Andrew's idea): +0.05 ± 0.29 over four seeds with the current recipe. It may still help a weaker one.
- A larger survivor with the new loss (item 12): no gain, from the bank or from random weights.
- **Refitting the search's prices, or replacing its borrowed pruner, for each new network** (item 23): nothing measurable. Search and longer training fix the same mistakes, so networks need better values beyond what search sees.
- Training more on difficult positions at 340 pieces (item 14): level without correcting weights, 0.2 to 1.0 points worse with them. The uncorrected version topped out less.
- Training survivors against pieces filtered at 10% (item 11): no longer life than an equal control, 1.03 billion pieces (0.76–1.38) against 1.54 (1.20–1.98).
- More training of the 27K network by its old method: +133 ± 177 and +200 ± 169 after 500 generations.
- Symmetric training (`SYM=2`): −94 ± 249, at 1.35 times the cost. Still used at play time.
- Random mirroring of the training boards (Andrew's idea): −1.60 ± 0.16 points of max on one seed. The network never settles its well on one side.
- **Weights that undo the near-death bank in endless play** (Andrew's idea): half and full correction both made fewer Tetrises, by quick estimates. Still to be tested at 340 pieces, as item 14.
- **Rates that fall during training:** the early lead was the well side. Corrected, −0.30 ± 0.28 points of max over four seeds. One overnight pair finishes.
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
