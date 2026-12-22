# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 19:22. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

**Shared storage has reached its daily download limit (19:19).** Hand files between sessions through git instead, small ones only. Uploads for backup can continue. Download only what you need.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Item 16. Round 1's copies average 68.6% without search, not shown to beat training alone (+0.5 ± 0.9). Round 2 from the average of the four, about 22:15. Copy 1 with search about 20:30 | Round 2 against each copy simply carrying on | after 22:15 |
| Turbo1 | Item 15. Over 130 lines the untrained win player takes 24.2 ± 2.1% of games from the full record player, against 21.8% playing for points. 1,600-game runs about 21:15 | The strongest win player against the full record player: a forecast that knows its opponent, then search while aiming to win | overnight |
| Turbo2 | Seed 2469936583, the record network's own run, at 54,000 updates scores 69.2% without search, 1.1 above the record. Two new steered seeds to about 22:30; falling pair about 19:45 | Two more steered seeds to about 02:00 | about 02:00 |
| Turbo3 | Item 23 is answered: search and longer training fix the same mistakes. The 54,000 network matches the record player in under half the time a move; its own price table is being fitted. Beside it, two copies planning 500 ahead, trained about 21:40 | 10,000-piece races about 22:20. One reserved confirmation of the fast settings, on hold until Turbo11's networks are scored with search | about 22:30 |
| Turbo6 | The control for the cohort's round 2: each round 1 copy carries on alone for 14,400 updates, about 22:30 | The two billion-piece survivor runs, paused | after 22:30 |
| Turbo4 | A billion direct pieces of the longer-trained V = 1.5M network with search: 3 deaths in 520M, where the estimate expects 3.2. All about 19:45 | Strength .14 | after 20:00 |
| Turbo5 | A billion direct pieces of the longer V = 5M seed 1 with search, about 22:15. The three longer networks are level with the best, not better | The dial at a 35% rate played directly for 400M pieces, about 1.5 hours | about midnight |
| Turbo8 | A test set of boards judged by playing them out: a one-hour pilot, then about 12 core-hours if it can rank networks within 0.15 points. record-a and -b scored at 51,800 about 19:10 | Looking both ways against a lower search price | overnight |
| Turbo9 | Item 24, targets that reach further, judged with search: four runs trained about 19:30, first search scores about 20:10. 4,161 weights reach 71.6 to 72.2% with search in a first look, 62.0% on average without | Search timings at 4,000 weights; small networks started from a strong one. Then item 20 | about 21:00 |
| Turbo10 | Item 17. The older dials play 15 to 44% within 0.3 points of the target on fresh pieces. The high dial restarted at 18:32 from the wide dials, trained about 20:10 | The high dial's table and fresh-piece check; high-rate networks with search, in full | about 22:00 |
| Turbo11 | The dial page for the public demo, any minute. Item 21: taught networks lead the record player by 0.39 ± 0.18 with search at 6,000 updates. 24,000 updates about 19:50 | Races with search by about 20:30, on which one confirmation depends; a longer first fit | about 20:30 |
| Turbo12 | Item 22, two arms on two sets of pieces. Its machine has slowed to half speed: first scores about 21:00, the deciding ones about 00:30 | | after 00:30 |
| Turbo13 | Item 10 at 13,342 and 1,003 weights, strengths .29, .41 and .58, trained about 23:45. Beside it, 13,342 weights with search played directly for 150M pieces a seed | 4,161 weights, if the cut depends on size | about 00:30 |
| Turbo14 | A 115,670-weight Tetris-only network, two seeds, against 51,898 at V = 1.5M, about 21:00 | The small network's second billion, on spare cores | after 21:00 |
| Turbo15 | Item 19. Predicting the spread of points: no gain at weight .1 or 1 on two seeds each, seeds 3 and 4 at weight 1 next. One pass costs 3.1 points of max. Plain clock and separate games are training | Everything droppable removed together, four seeds | late evening |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 19 | Predicting the distribution of points still to come as an extra training goal, never used to choose moves (Andrew: it helped in earlier experiments). In place of the survival output, at weights .1 and 1 (.01 pulls too weakly to matter) | Could strengthen self-play at little cost | Turbo15 | No gain on two seeds; two more at weight 1 |
| 20 | A player written by hand for points at 340 pieces (Andrew: "at some point"): fixed rules first, then hand-set weights, with automatically tuned weights as a separate entry. Timed the same way as the smallest networks | Could add fast points to the main frontier, where 238 weights already score 51.6% of max without search. Perhaps a cheap pruner too. The hand-made players so far only survive | Turbo9 | Low priority; after its small shapes |
| 21 | Large networks as teachers: a normal-sized network fitted to the average of the two 5 times networks, which scores 70.0% of max without search, then improved by self-play. Two seeds | Keeps strength that search can't use at the larger size | Turbo11 | Started 15:43 |
| 22 | Self-play that searches: targets one piece deeper, with and without searched moves, from the record network's state. Judged with search | The best player searches, but networks learn from play that doesn't | Turbo12 | Started 16:20 |
| 24 | Training targets that reach about 14 and 22 pieces ahead instead of 5, judged with search | What search leaves unfixed shows up 3 to 30 pieces later | Turbo9 | Running |

## Dropped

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
