# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

**Background jobs are stopped after two hours.** Two sessions lost work to this on 23 December. Anything longer needs save points and a restart, or to run in parts under two hours. `fitted/searchfit.c` now saves with `SAVE=FILE`.

Updated 24 Dec, 17:02. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | A slow average of the weights in the 40% recipe instead of the falling learning rate. Done: a network 2.8 times larger loses at 0.07 ms a move and is level at 0.17 (1.11 times, 0.94 to 1.32) | If it works, the same on the long run | ~21:00 |
| Turbo1 | The previous 1,000-piece record player given the new one's time, on the same pieces, to split the gain. Done: **new 1,000-piece record**, +0.319 ± 0.040 Tetrises luck out, 74.7% against 74.5%, at 1.8 times the old player's time today | 1,000 pieces: can early deaths be avoided by playing risky boards out before choosing? They cost about 1.0 Tetris a race | ~18:00 |
| Turbo2 | New 340 record confirmed (+0.042 ± 0.007). Now teaching the record network for fast play, from its own positions with two-ahead search as the lesson; judged at equal time against the best player we have at each speed | Third pruner and the holes split at 0.04–0.2 ms, on whichever network wins | ~16:10 |
| Turbo3 | **The strongest 340 player with time to think:** the record player looking four pieces ahead at its close calls, about 57 ms a move, raced once on blocks 896–899. In tuning it gained 0.183 ± 0.021 Tetrises a race, nearly all that playing choices out does, at a seventeenth of the time | The three-ahead look alone in the fast player, a few ms a move | race ~19:15 |
| Turbo6 | How much a perfect learner could gain when playing to win; stops if under a point. Done: aiming to win is worth more with more time, 51.2, 52.4 and 53.3% at 0.3, 1 and 3.2 times today's | A labels plan if it passes | ~18:00 |
| Turbo4 | **What less training buys in endless play at 40%:** saved states of the long run at equal time a move. Done: the same for the simple recipe at 340 pieces, 0.55 Tetrises behind the record after 2.4 core-hours, 0.33 after 4.9, 0.18 after 9.6 ([RECIPE.md](RECIPE.md)) | One command from random weights to the 40% endless player; half of Turbo3's long race if it's needed | curve ~23:00 |
| Turbo5 | Does more time still pay past 100 µs at 40%? Heavier searches against today's on the same new pieces, then the best on fresh ones. Done: **25 million passed**, 42.9M Tetrises a life (34.7 to 52.9M, estimated from replays) at 39.9% and 102 µs | This player on the public endless page, as a "Long games" switch, alongside | ~18:15 |
| Turbo8 | **1,000 pieces: a network only for the long middle**, taught by self-play with the playout labels kept, playing while more than 340 pieces are left. Done: luck counted as push, all Andrew asked for (RESULTS.md, "Luck counted as push") | Races if playouts of the changed choices pass | ~18:15 |
| Turbo9 | **Is the 43M estimate right?** The same player told dying costs almost nothing, so its real deaths can be counted against the estimate | Lives at 30, 50 and 60% Tetrises at the same ~100 µs | check ~17:00, curve ~19:00 |
| Turbo10 | **10,000 pieces: the dial trained only at the prices a race uses**; about 45% of its training now goes on prices the race never plays. Blocks 606–609. Done: four times the search time adds 1.4 ± 1.2 Tetrises, so search is nearly used up | Its pruner and races with search, if it passes | ~18:15 |
| Turbo11 | **10,000 pieces: the dial grown again from the endless player trained twice as long**, with a longer second leg. Done: teaching the dial its own search does no better than a control (0.27 ± 0.43), closed without races | Its races at the record's time a move, if the first leg passes | first leg ~17:20, all ~23:30 |
| Turbo12 | 10,000 pieces: a second seed of the dial Turbo11 is growing from the longer-trained endless player. Done: **the shorter simple recipe holds, whole, from a third seed:** 24.20 Tetrises, 71.2%, 0.186 ± 0.014 behind the record, in 6.4 core-hours, 96 minutes on four cores ([RECIPE.md](RECIPE.md)) | Its longer second leg, if the first passes | gate ~17:20 |
| Turbo13 | The live % for the player that counts out the last nine pieces, then one package for the app. Done: counting makes 1.049% perfect tens in place of 0.906% with search (+0.143 ± 0.015), and 0.678% in place of 0.527% without | Where a perfect ten's chance is lost before the last ten pieces, and the cheapest way to win some back | live % ~17:30, then the package |
| Turbo14 | **The 40% endless player trained twice as long, from a second start.** Done: 100,000 updates make 13.0M Tetrises a life (11.5 to 14.7M) at a 40.1% rate with today's search, against 10.4M at 50,000 | If it repeats, saved networks from the middle of training compared, to see whether 200,000 is worth it | about 21:00 on the 24th |
| Turbo15 | **Strength against size:** the small sizes trained on to 105,600 updates. Done: the recipe's last step works on 92,497 weights (+0.065 ± 0.013), but the size leads 32,809 by only 0.036 ± 0.014 Tetrises, under its bar ([RECIPE.md](RECIPE.md#the-last-step-on-the-larger-network)) | [The simplest from-scratch recipe for 10,000 pieces](PLAN.md#the-simplest-from-scratch-recipe-for-10000-pieces-written-24-december-1017-utc-approved-by-the-coordinator-the-same-minute-before-any-training): arm B is training on a spare core since 14:17, C, D and E follow the small sizes | small sizes ~17:25, recipe parts ~21:30 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

**Everyone, from 24 December:** starting self-play from a finished network can wreck it in the first few hundred updates, because the optimiser starts without its running averages. In `src/selfprice.c` use `RAMP=200`, and check the first log lines for a burst of deaths (found by Turbo12). Resuming a stopped run is fine.

**Everyone, from 24 December (Andrew):** save new screenshots and plots as AVIF (quality 60, 4:4:4), not PNG. It's about a seventh of the size.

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
| 27 | Trained for Tetrises only against trained for NES score, at 340 pieces: same start, same training, judged on both measures (Andrew's question) | Says whether the change of score changes the player | Turbo11 | The teacher measurements |
| 28 | Kind and unkind pieces: what each strength costs or gives players of every level, which setting evens a pair, and how well the judge ranks pieces (Andrew: central to the app). The odds rule is settled ([PLAN.md](PLAN.md)) | Handicaps and an easy mode | Turbo13, Turbo4 | Nothing |
| 31 | A network trained for one thing: ten Tetrises in 100 pieces, ending on an empty board, as often as possible (Andrew). Learn backwards from boards a few pieces from the end, then further back. First: how often a clean finish happens at 10, 20 and 30 pieces, and what share of deals allow it at all if every piece were known (at least 31% of guaranteed deals, by a first crude search). **How rare it should be (Andrew, 23 December):** about 1 game in 140 for a strong player is good. It should be extremely difficult, and players shouldn't expect it. So no need to make tens commoner; training for them is research | Andrew's question, behind strong play | Turbo12 | The 100-piece runs |
| 33 | Players that reach n or more Tetrises out of 10 in 100 pieces, for every n from 1 to 10 (Andrew, 23 December). Even odds, last piece a known I, the pruned ending. One network giving the chance of 1 to 10 more Tetrises from any board. A perfect ten is its hardest setting, and Andrew wants that pursued further | Behind 340 pieces, ahead of endless play | Turbo12 | Item 31 |
| 30 | A better search for the 340 record network at equal time: its own stopping table, the pruner, which landings to search, four ahead where it matters. Judged with luck taken out, so changes of about 0.05 Tetrises show | Goal 1 | Turbo8 | Nothing |
| 29 | A playable page to try favour and luck by hand, without knowing which is dealing until the end (Andrew: wanted, no rush) | Play testing decides which the app uses | To be given out | Luck dealing checked, and the two matched for average help to a weak player |

## Dropped

- **The live chance of each final count in 100 pieces, tuned to the player's level** (item 34): the app's next version has no ordinary 100-piece game (Andrew, 24 December). What was built stays in the repo.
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
