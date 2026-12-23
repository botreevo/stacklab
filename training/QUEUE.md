# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 23 Dec, 03:40. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Averaging four networks does not help once the player searches. Now the simple recipe without its residual layer and survival output, eight seeds, for Turbo15, about 03:40 | Judging them with Turbo15 | about 03:40 |
| Turbo1 | Playing to win, in Tetrises: a trained correction gains +3.0 ± 1.6 points of win share with search, not yet at equal time. Four corrections training on Turbo11's final network, first matches about 03:00 | The equal-time match | about 04:00 |
| Turbo2 | Middle wells are closed: the well never moves back and costs about 1.3 Tetrises with search. Now a finishing stage for the 340 record network on games played with search; the 4,000-update check is due about 03:00 | The controls, then the rest of the run if it passes | about 06:00 |
| Turbo3 | Its larger teacher adds nothing and is stopped. Now whether the four best networks together are a better player with search, which decides the next teacher, about 04:05 | Students from that teacher, beside Turbo11's | about 04:05 |
| Turbo6 | Both tables of what makes a match even, favour and luck, are done. Now Turbo8's better search at 1,000 pieces, at equal time, about 05:15 | A 1,000-piece confirmation if it leads, then the billion-piece survivors | about 05:15 |
| Turbo4 | NES odds: knowing the last piece shows no gain. Two last comparisons and the write-up, about 04:15 | Back to the 340 record | about 04:15 |
| Turbo5 | The 500,000 dial with search played directly on to a billion pieces (5 deaths in 400M). Why direct play dies less often than the estimates say | The best player at a 35% rate or more | about 05:00 |
| Turbo8 | **Item 30:** the better search gains +0.18 ± 0.03 Tetrises at equal time on development races; its check on blocks 24–31 is due about 03:05 | The same search built for the better Tetris-trained network, racing from about 04:30, then a confirmation plan for a new 340 record | about 06:00 |
| Turbo9 | Copies are worth 1.1 Tetrises at 13,342 weights. Now those copies with search against the record network at equal time, from 0.04 ms up, about 05:15. The hand-written player is being written up | To be decided | about 05:15 |
| Turbo10 | The dial with search is confirmed at 10,000 pieces: 658.6 Tetrises. Now the network trained for races and endless play together, with search, at 10,000, then at 1,000 and 340 | More training of it, by proposal | tonight |
| Turbo11 | Tetris-trained networks with search: +0.04 ± 0.04 Tetrises plain (the declared test), +0.13 ± 0.01 with luck out, both seeds. Now the two of them trained on, as the control for the next round of teaching | Students, once Turbo3's test picks the teacher | about 04:05 |
| Turbo12 | Networks trained on 100-piece games, with search: 6.67 Tetrises, 7.13 with a known I last, and the first two tens. Now deals with 10 or more I and an even number of T guaranteed | **Item 31**, a player trained to make ten | about 04:00 |
| Turbo13 | **Item 31, first half:** about 2.5% of 100-piece deals allow ten Tetrises, 17% with an I last, 35–37% with 10 or more I and an even number of T as well. Last checks running | Luck by the pieces for people; **item 32**; then the unlucky side of endless luck | about 04:00 |
| Turbo14 | The 115,670-weight dial with search against today's, about 04:15 (a restart cost time). The other large network played directly: 5 deaths in 345M pieces | The dial in the demo, if both seeds beat today's | about 04:15 |
| Turbo15 | The simple recipe paid for Tetrises only, after 1,000 updates on NES score, makes +0.17 ± 0.06 Tetrises a race over NES score throughout, four seeds. Now removing its residual layer and survival output, eight seeds, with Turbo7 ([rule](RECIPE.md#paid-for-tetrises-only)) | The recipe without whatever is level | about 05:00 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 20 | A player written by hand for points at 340 pieces (Andrew: "at some point"): fixed rules first, then hand-set weights, with automatically tuned weights as a separate entry. Timed the same way as the smallest networks | Could add fast points to the main frontier, where 238 weights already score 51.6% of max without search. Perhaps a cheap pruner too. The hand-made players so far only survive | Turbo9 | Low priority; after its small shapes |
| 21 | Large networks as teachers: a normal-sized network fitted to the average of the two 5 times networks, which scores 70.0% of max without search, then improved by self-play. Two seeds | Keeps strength that search can't use at the larger size | Turbo11 | **Confirmed: +0.60 ± 0.13, the new 340 record.** A second round from a stronger teacher, about 04:30 |
| 22 | Self-play that searches: targets one piece deeper, with and without searched moves, from the record network's state. Judged with search | The best player searches, but networks learn from play that doesn't | Turbo12 | Started 16:20 |
| 25 | One network for races and endless play (Andrew, 23 December Sydney). In a race, dying costs the points still to come, so a race is endless play with a shrinking value of a life. First check, no training: the high dial plays 1,000, 3,000 and 10,000 pieces with that value following the pieces left. If it comes close, train one network with pieces left and value of a life as inputs, and compare with separate and overlapping networks. Win share may be added later | Shows how the trade-off works between points and survival | Turbo10 | The high dial |
| 26 | A 340-piece player made to use a centred well (Andrew, 23 December Sydney): Tetrises outside columns 5 and 6 score 300 in training, then normal scoring. What does the middle cost, and does the well go back to an edge? | Andrew is curious | Turbo2 | Turbo2's falling pair |
| 27 | Trained for Tetrises only against trained for NES score, at 340 pieces: same start, same training, judged on both measures (Andrew's question) | Says whether the change of score changes the player | Turbo11 | The teacher measurements |
| 28 | Kind and unkind pieces: what each strength costs or gives players of every level, which setting evens a pair, and how well the judge ranks pieces (Andrew: central to the app). The odds rule is settled ([PLAN.md](PLAN.md)) | Handicaps and an easy mode | Turbo13, Turbo4 | Nothing |
| 31 | A network trained for one thing: ten Tetrises in 100 pieces, ending on an empty board, as often as possible (Andrew). Learn backwards from boards a few pieces from the end, then further back. First: how often a clean finish happens at 10, 20 and 30 pieces, and what share of deals allow it at all if every piece were known (at least 31% of guaranteed deals, by a first crude search) | Andrew's question, behind strong play | Turbo12 | The 100-piece runs |
| 32 | Share luck instead of pieces between two players (Andrew). One shared number per piece; each player's seven types are ranked by that player's own values, so both get equally lucky pieces at exactly even odds. How often pieces still match, how much luck is shared, how much noise it takes out of a race | Andrew's idea, behind strong play | Turbo13 | Luck by the pieces |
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
