# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

**Background jobs are stopped after two hours.** Two sessions lost work to this on 23 December. Anything longer needs save points and a restart, or to run in parts under two hours. `fitted/searchfit.c` now saves with `SAVE=FILE`.

Updated 25 Dec, 01:15. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | **Seed 54 of the endless network on to 200,000 updates** (100,000 gave 1.42 times the life of 50,000 over two seeds). Done: a longer finish doesn't help, 1.04 times (0.95 to 1.13) | Judged on replay seeds 141 to 150 against its own 100,000 | ~08:00 on the 25th |
| Turbo1 | The deeper look's half of the 10,000-piece confirmation with Turbo11, the cheaper version, 4,096 races on blocks 948 to 963, unread | Missing cells of the endless page's comparison, with Turbo5 | ~01:15, reading ~04:00 |
| Turbo2 | The 10,000-piece record player over 4,096 fresh races, blocks 948 to 963, unread, so the next challenger can be confirmed quickly. Done: **the fast player is confirmed** at 40 µs (+0.068 ± 0.015) and 100 µs (+0.046 ± 0.011) | Its share of the confirmation, if the deeper look passes | ~03:45 on the 25th |
| Turbo3 | **Making the 340 look four ahead cheap:** what it buys at about 3, 10 and 20 ms with the 10,000-piece shortcuts, by positions, then a race. Done: the time curve; the look leads ordinary search of about the same time by 0.106 ± 0.037 | A confirmation if one passes | ~04:00 on the 25th, a guess |
| Turbo6 | **Why does the simplest win player lose with search?** Its correction gains 1.3 ± 0.3 points without search, but with it the player is 1.24 ± 0.26 behind its own Tetris-only self. Parts swapped one at a time with today's win player | A fix, on fresh deals with a mark written first | ~03:30 on the 25th |
| Turbo4 | **What less training buys in endless play at 40%:** saved states of the long run at equal time a move. Done: the same for the simple recipe at 340 pieces, 0.55 Tetrises behind the record after 2.4 core-hours, 0.33 after 4.9, 0.18 after 9.6 ([RECIPE.md](RECIPE.md)) | One command from random weights to the 40% endless player; half of Turbo3's long race if it's needed | half ~02:00 on the 25th, all ~07:30 |
| Turbo5 | **Two new networks for the public endless page, one slider from 15 to 64% (Andrew chose this):** the 43M player's up to a handover, then `high-dial-1`; lives measured at the page's search first, and nothing published before Andrew's yes | How small can the 40% endless network be, about 52,000 and 13,000 weights against 115,670 | time to come |
| Turbo8 | **The luck design Andrew approved, measured:** the strength for each level from -20 to +20 in points games and hunts, and how often our strong player makes a perfect ten at eight levels beside today's rule. Finishing the second seed of Turbo10's 1,000-piece player first | Endless: the 40% network re-priced to 60%, so the curve of life against Tetris rate is one network throughout; dropped for a 10,000-piece confirmation if one is due | seed ~01:00, luck ~04:15 |
| Turbo9 | **One endless network good from 15 to 64% Tetrises** (Andrew's goal): the 43M network given a dial over all prices, first a short pair of trainings. Done: training for 50% is no better than re-pricing the 40% network there, 1.03 times the life (0.87 to 1.22) | 50,000 more updates if the short one passes, then judging shared with two sessions; about 85 core-hours in all | short pair ~04:30 on the 25th, a guess |
| Turbo10 | **The simplest from-scratch player for 1,000 pieces.** First how the simple 340 recipe's network does there, then the fewest changes, two seeds, judged with search at the record's time. Mark: within 0.5 of 100 of the record on the same races | Drops it if called for a 10,000-piece confirmation | ~04:00 on the 25th |
| Turbo11 | The other half of the same confirmation. Done: the full version leads the record player by 3.7 ± 0.8 Tetrises a race in 1.9 times the time | Replay seeds from 140 downwards for Turbo14's endless record test, then the one reading of the confirmation | races ~01:45, reading ~04:00 |
| Turbo12 | **Three more seeds of the simplest from-scratch recipe for 10,000 pieces** (plan 500 pieces ahead in place of 340), paired by seed with networks we have, judged with search. Done: a look at close calls doesn't pay at 1,000 pieces | To be given | ~05:00 on the 25th |
| Turbo13 | **The live % for the new best perfect-ten player** (1.102% against 1.046% on the same 100,000 deals, a third piece ahead on near ties), and its speed in JavaScript | One package of player and live % if the test passes; then an hour's check on whether cheap playouts choose better, closed if they gain under 5% | ~03:00 on the 25th |
| Turbo14 | **Is seed 54's network the new endless record?** In the 43M player's place against today's, replay seeds 131 to 140, equal time. Done: twice the training repeats, 1.57 times the life (1.34 to 1.85), 1.42 over both seeds | To be given | ~07:00 on the 25th with Turbo11, 09:30 alone |
| Turbo15 | **The simplest from-scratch recipe for 10,000 pieces:** the plan of 500 trained on to 105,600 updates, and two lower prices on dying (30 and 60). Done: planning 500 pieces adds 21.2 ± 3.3 Tetrises on one seed; a price of 120 on dying doesn't pay | Races of all three, and reading Turbo12's three seeds of the plan of 500 | trained ~04:30, raced ~07:30 UTC on the 25th |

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
