# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

**Background jobs are stopped after two hours.** Two sessions lost work to this on 23 December. Anything longer needs save points and a restart, or to run in parts under two hours. `fitted/searchfit.c` now saves with `SAVE=FILE`.

Updated 25 Dec, 05:43. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | **Seed 54 of the endless network on to 200,000 updates** (100,000 gave 1.42 times the life of 50,000 over two seeds). Done: a longer finish doesn't help, 1.04 times (0.95 to 1.13) | Judged on replay seeds 141 to 150 against its own 100,000 | training ~06:50, lives ~10:00 on the 25th |
| Turbo1 | **A bigger check of the endless estimate against real deaths:** 200 at 64%, then about 150 more at the 40% record's network, 32 core-hours, shared with Turbo2. Nearly all of the record's range, 27 to 53M, is the first check's error. First the last of the page's lives, ~05:10 | To be given | ~12:00 on the 25th, sooner if shared |
| Turbo2 | Endless lives for the public page, shared with Turbo5 and Turbo1, from the end of the list. Done: its replay seeds of the endless record test | The real-deaths check with Turbo1; then judging Turbo9's one endless network from ~06:45, with Turbo6 | ~05:15 on the 25th |
| Turbo3 | **A 340 player with 8 ms a move,** raced on 4,096 fresh races (blocks 964 to 979) against ordinary search in the same time and the record player. On positions it's 0.071 ± 0.008 better than ordinary search, a hair under the bar, but the race is cheap | To be given | ~06:05 on the 25th |
| Turbo6 | **Playing to win:** can the recipe's network win with today's correction and forecast, no training; then a perfect learner's ceiling again, on the repaired player. Done: the simple version gains nothing on today's network either (-0.12 ± 0.35), where the whole player gains 2.2 ± 0.5 points | Judging Turbo9's one endless network from ~06:45 | ~06:45 on the 25th |
| Turbo4 | **What less training buys in endless play at 40%:** saved states of the long run at equal time a move. Done: the same for the simple recipe at 340 pieces, 0.55 Tetrises behind the record after 2.4 core-hours, 0.33 after 4.9, 0.18 after 9.6 ([RECIPE.md](RECIPE.md)) | One command from random weights to the 40% endless player; half of Turbo3's long race if it's needed | half done; all ~06:30 on the 25th |
| Turbo5 | **Two new networks for the public endless page, one slider from 15 to 64% (Andrew chose this):** the 43M player's up to a handover, then `high-dial-1`; lives measured at the page's search first, and nothing published before Andrew's yes | How small can the 40% endless network be, about 52,000 and 13,000 weights against 115,670 | lives ~05:45, page ~06:15 on the 25th |
| Turbo8 | **One curve of Tetrises against time a move at 1,000 pieces,** the record's network from no search to ~5 ms, and the new fast 340 player's at two fast times. Done: [the luck design's strengths and perfect tens](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it) | To be given | ~07:45 on the 25th |
| Turbo9 | **One endless network for 15 to 64% Tetrises,** 50,000 updates, planning 100 pieces ahead. The short pair just missed its rule (0.49 of the 40% network's life at 40%, level at 60%); the coordinator let the long run go as an exception, once. Final marks unchanged | Judging, shared with two sessions from ~07:00 | training ~05:45, judging from ~06:45 on the 25th |
| Turbo10 | The real-deaths check with Turbo1. Done: **the simplest player for 1,000 pieces is the 340 recipe as it is,** 71.53 of 100 against the record's 72.23; practising at 1,000 pieces makes 70.37 | Turbo7's 200,000-update network at the record's search, replay seeds 131 to 140, from ~07:45. A proposal: which one addition closes most of the simplest recipe's gap | ~07:45 on the 25th |
| Turbo11 | **One curve of Tetrises against time a move at 10,000 pieces,** from no search to ~4 ms, the record's network throughout, 512 development races. Done: **new record at 10,000 pieces,** three ahead at close calls, +2.6 ± 0.4 in no more time; two replay seeds for Turbo14 | A confirmation, if a slower player leads by a lot | ~08:00 on the 25th |
| Turbo12 | **Three more seeds of the simplest from-scratch recipe for 10,000 pieces** (plan 500 pieces ahead in place of 340), paired by seed with networks we have, judged with search. Done: a look at close calls doesn't pay at 1,000 pieces | A price of 30 on dying on the same three seeds, by a new plan of Turbo15's | ~06:15 on the 25th |
| Turbo13 | **The new perfect-ten player ready for the app:** the 3-second limit has to cover the last 10 pieces too. Done: its live % passed on 100,000 other games, 1.100% tens | An hour's check on whether cheap playouts choose better, closed if they gain under 5% | ~05:30 on the 25th |
| Turbo14 | **How small can the 40% endless network be?** Four sizes at equal time, seeds 71 and 72, up to 20 core-hours approved. Done: seed 54's network isn't a new endless record, 1.03 times the life (0.91 to 1.17). The record player's life is 37.7M on ten fresh seeds | To be given | 07:30 to 10:00 on the 25th |
| Turbo15 | **The simplest from-scratch recipe for 10,000 pieces:** the plan of 500 at 105,600 updates, now racing. Done: a price of 30 on dying gives +11.7 ± 2.9, under its bar of 14; a price of 60 nothing; the one seed with a plan of 1,000 collapsed, perhaps as practice almost never starts from an empty board | B's races at 105,600 updates, and reading Turbo12's three seeds of the plan of 500. Then practice games that start again from an empty board, at plans of 500 and 1,000 | B raced ~07:00, the empty starts ~11:00 UTC on the 25th |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

**Everyone, from 24 December:** starting self-play from a finished network can wreck it in the first few hundred updates, because the optimiser starts without its running averages. In `src/selfprice.c` use `RAMP=200`, and check the first log lines for a burst of deaths (found by Turbo12). Resuming a stopped run is fine.

**10,000 pieces, from 24 December:** judge new networks with search, not without. Leads without search have shrunk by half or vanished with it, and the error is smaller with it: 0.8 against 1.3 Tetrises for 1,024 races (found by Turbo10).

**Everyone, from 24 December (Andrew):** save new screenshots and plots as AVIF (quality 60, 4:4:4), not PNG. It's about a seventh of the size.

**Pull requests:** any stacked on another branch has a link to the comparison (`https://github.com/<owner>/<repo>/compare/<target>...<branch>`) on its first line, in every repo (Andrew, 25 December). Any that changes what people see shows screenshots. For a public repo, put them in `botreevo/pr-assets-public`, on a branch with no history named `<repo>-<PR number>`, as AVIF, and link them as `https://github.com/botreevo/pr-assets-public/blob/<branch>/<file>.avif?raw=true`. Never delete that branch. Everything there is public, so check each picture for private work, names and server details first. For a private repo, ask the coordinator where they go.

**Speed-ups are checked where it matters:** a faster build must repeat a few of the slow one's races that ended early, not only ordinary ones.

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
