# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

**Background jobs are stopped after two hours.** Two sessions lost work to this on 23 December. Anything longer needs save points and a restart, or to run in parts under two hours. `fitted/searchfit.c` now saves with `SAVE=FILE`.

Updated 30 Dec, 06:25. **Turbo1 to Turbo4 are paused and the coordinator does the work itself, one long job at a time** (Andrew, 30 December, Sydney). Their [handovers](handover/) say how to go on; they can be restarted, and get no work until Andrew says so. **New main targets (Andrew, 25 December): A, more perfect tens; B, the most from the same push.** C, a first part shared by all the networks, was tried and closed on 26 December. **New on 27 December (Andrew, Sydney): G, a guide that teaches people to play, first for endless survival at a 40% rate, from our own networks and reasoning only.** Everything else is second ([PLAN.md, point 18](PLAN.md)). **Turbo9 to Turbo15 have all stopped** (Andrew, 25 December) and get no new work until Andrew says so. **Turbo5 to Turbo8 have stopped too** (Andrew, 27 December); no new work for them either. **Luck (Andrew, 28 December, Sydney):** no game may get more push than another of its level, though it's fine for a game that dies early to get less, and how unlikely the pieces would be as real luck no longer counts for or against a rule. Luck should favour strong play, so a weaker player getting less push isn't a fault: push was never meant to move between games, so fixing only the average, as the approved design does, isn't enough. Andrew hasn't chosen what replaces it, and the app stays as it is until then. Turbo2 tests the candidates. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | **Stopped, nothing running.** The search lessons are confirmed on 40,000 fresh deals: 1.297 ± 0.005% perfect tens against 1.268 ± 0.006%, +0.029 ± 0.006, 4.5 errors, both seeds ahead (two seeds, ending not taught). Networks that now and then try another good landing are level with ordinary ones; closed | [Handover](PLAN.md#handover-from-turbo7-27-december) written, the next step [proposed](PLAN.md#proposal-the-searchs-lessons-for-longer-and-on-the-larger-network-turbo7-27-december-nothing-here-is-started-andrew-decides); nothing until Andrew says so | stopped |
| Coordinator | **A: the same lesson for 12 to 18 pieces to come,** each step taught from the one nearer the end, by two networks. Done: a new best player, [`ten-counted-1` with 11 or fewer to come](RESULTS.md#the-new-best-perfect-ten-player-asks-a-second-network-with-11-or-fewer-to-come-05-more-tens-in-the-same-time-about-1384), +0.49 ± 0.28% perfect tens on fresh deals | 19 to 25 to come, if that pays | - |
| Turbo1 | **Paused (Andrew, 30 December, Sydney).** Nothing running, everything pushed | Nothing, until Andrew says so. [Handover](handover/turbo1.md) | paused |
| Turbo2 | **Paused (Andrew, 30 December, Sydney).** Nothing running, everything pushed | Nothing, until Andrew says so. [Handover](handover/turbo2.md) | paused |
| Turbo3 | **Paused (Andrew, 30 December, Sydney).** Nothing running, everything pushed | Nothing, until Andrew says so. [Handover](handover/turbo3.md) | paused |
| Turbo6 | **Stopped (Andrew, 27 December).** Done: deep80-12 takes deep90's place, as many perfect tens in 0.48 of the time a move: 1.344 ± 0.012% v 1.337 ± 0.012% (95%) on 60,000 fresh deals. Boards made backwards from perfect tens show no route our networks miss | Nothing, until Andrew says so. Its handover in PLAN.md lists what is left for someone else | done |
| Turbo4 | **Paused (Andrew, 30 December, Sydney).** Nothing running, everything pushed | Nothing, until Andrew says so. [Handover](handover/turbo4.md) | paused |
| Turbo5 | **Stopped (Andrew, 27 December).** Done: one luck network from -10 to +20 spends the push on average, but misses its marks: a longer unlucky tail at +1 to +3, and at -10 a tenth of the hunts take 83% of the push | Nothing, until Andrew says so | done |
| Turbo8 | **Stopped (Andrew, 27 December).** Done: columns beat rows only, 1.273 ± 0.005% v 1.245 ± 0.005% at 20 core-hours; four columns seeds make 1.267 to 1.281%, a spread between seeds of 0.002 points (95% range 0 to 0.024) | Nothing, until Andrew says so. Its handover is at the end of PLAN.md | done |
| Turbo9 | **Stopped, waiting for word from Andrew.** Done: one endless network for 15 to 64% misses at 40%, 0.77 times the record's life (0.69 to 0.87) | The three short runs that would say why are ready, not started | done |
| Turbo10 | The real-deaths check with Turbo1. Done: **the simplest player for 1,000 pieces is the 340 recipe as it is,** 71.53 of 100 against the record's 72.23; practising at 1,000 pieces makes 70.37 | Stops when this is done | ~08:00 on the 25th |
| Turbo11 | Finished, stopped until Andrew says otherwise. The 10,000-piece curve: nothing gained past about 1 ms a move | - | - |
| Turbo12 | **Stopped, waiting for word from Andrew.** Done: a price of 30 on dying, +13.8 ± 7.4 Tetrises over three seeds at 10,000 pieces, not settled | Three more seeds of each would settle it, about 18 core-hours | done |
| Turbo13 | Finished and stopped: the new perfect-ten player, with a 3-second limit | Nothing, until Andrew says so | done |
| Turbo14 | **Stopped, waiting for word from Andrew.** Done: how small the 40% endless network can be. None shown to match 115,670 weights in equal time; 51,898 not settled, 0.79 times the life (0.58 to 1.07); 13,342 makes 7.0M Tetrises a life | Nothing queued. Unplayed: seeds 73 to 80 for 51,898, and a second network that size | Stopped, 25th |
| Turbo15 | **Stopped, waiting for word from Andrew.** Done: [where the simplest 10,000-piece recipe stands](RECIPE.md#where-the-simplest-10000-piece-recipe-stands): a plan of 500, 55 ± 7 Tetrises behind the older record player on three new seeds. Practising from empty doesn't help it (−9.9 ± 3.4, one seed) | Nothing queued. Not run: Turbo10's two plan-1,000 networks at 10,000 pieces | Stopped, 25th |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

**Everyone, from 24 December:** starting self-play from a finished network can wreck it in the first few hundred updates, because the optimiser starts without its running averages. In `src/selfprice.c` use `RAMP=200`, and check the first log lines for a burst of deaths (found by Turbo12). Resuming a stopped run is fine.

**10,000 pieces, from 24 December:** judge new networks with search, not without. Leads without search have shrunk by half or vanished with it, and the error is smaller with it: 0.8 against 1.3 Tetrises for 1,024 races (found by Turbo10).

**Everyone, from 28 December, made clearer on the 29th (Andrew):** don't make up new things about the product. What Andrew has asked for doesn't need asking about again, if the result reasonably satisfies it: say what was chosen. Ask, through the coordinator, about new ideas, or when a result does less than was asked or something different. Research, training and tests go on as before. Nothing is to be tuned to a weak or careless partner.

**Everyone, from 29 December (Andrew):** "I'm really bearish about your experiments with weakened players." No weakened, careless or slipping players as tests, marks, checks or reasons, in luck or anything else: use the app's own player and the strongest we have. Luck should favor strong play. Training lessons that hold spoiled boards are training, and go on. A luck budget may follow the game being played, but never looks at a player's earlier games.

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
