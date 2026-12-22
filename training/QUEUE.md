# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 17:58. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Item 16. The teacher takes the larger value over both orientations of each network, then averages: about 1.8 points above the average member without search. One round of distilling and self-play is running. Whole races of headroom at 340 about 16:00 | The round judged against one network with the same computing | about 20:00 |
| Turbo1 | Item 15. Two trained win networks take about 56% from uneven starts against the same network playing for points (53.3% untrained). 4,000 empty boards about 18:00 | One version confirmed on 4,000 fresh starts, then example boards | to come |
| Turbo2 | Seed 2469936583, the record network's own run, at 54,000 updates scores 69.2% without search, 1.1 above the record. Two new steered seeds to about 22:30; falling pair about 19:45 | Two more steered seeds to about 02:00 | about 02:00 |
| Turbo3 | Item 23, why gains disappear with search: do longer training and search fix the same mistakes, judged by playouts? Beside it, two copies from 54,000 planning 500 ahead, trained about 21:40 | The 54,000 network at fast settings. 10,000-piece races about 22:20 | about 22:30 |
| Turbo6 | A billion direct pieces each for two survivors estimated at 55M and 71M, to test the restart method, about 23:15. The billion-piece survivor lives about 1.53 billion pieces (1.47–1.59) | Gives way to 340 work if asked | about 23:15 |
| Turbo4 | A billion direct pieces of the longer-trained V = 1.5M network with search, estimated at 4.4M Tetrises a life: 500M about 18:15, all about 20:00. The game mode's cuts are final at .29, .41 and .58 | Strength .14 | after 20:00 |
| Turbo5 | Three longer-trained endless networks with search, about 18:50. The dial at V = 500k played directly for 400M pieces | A billion direct pieces of the best of the three | overnight |
| Turbo8 | Item 23: a price table refitted to each new network, about 18:50, then two ahead with nothing borrowed, about 20:45. The borrowed pruner isn't the cause. record-a and -b to 51,800, scored about 19:10 | Looking both ways against a lower search price | after 21:00 |
| Turbo9 | Item 24, targets that reach further, judged with search: four runs trained about 19:30, first search scores about 20:10. 4,161 weights reach 71.6 to 72.2% with search in a first look, 62.0% on average without | Search timings at 4,000 weights; small networks started from a strong one. Then item 20 | about 21:00 |
| Turbo10 | Item 17. The wide dial reaches 2 to 57% but lives half as long at 25 to 30%, so there will be two dials. Rate tables for the older pair (16 to 44%) are being measured; a new dial for higher rates is training | The older dials checked on fresh pieces; the high dial measured | times to come |
| Turbo11 | Item 21. Both 5 times networks are level with the record player at equal time. The two taught networks score 68.5 and 68.4% without search before self-play; first self-play scores about 17:30 | Self-play finishes about 19:45, search by 20:30 | about 20:30 |
| Turbo12 | Item 22, two arms on two sets of pieces. Its machine has slowed to half speed: first scores about 21:00, the deciding ones about 00:30 | | after 00:30 |
| Turbo13 | Endless Tetrises against size is done without search: about 2,100 a life at 1,003 weights, 3,800 to 16,000 at 4,161, 89,000 at 13,342 and 450,000 at 51,898. The same with search is running | To be chosen | times to come |
| Turbo14 | A 115,670-weight Tetris-only network, two seeds, against 51,898 at V = 1.5M, about 20:00. Beside it, item 12 from random weights, trained about 17:15 | The small network's second billion | after 20:00 |
| Turbo15 | Item 19. Predicting the spread of points: no gain at weight .1 or 1 on two seeds each, seeds 3 and 4 at weight 1 next. One pass costs 3.1 points of max. Plain clock and separate games are training | Everything droppable removed together, four seeds | late evening |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 12 | A larger survivor with the new loss and the near-death bank, two seeds, against the old loss. The new loss brings real deaths to about 1.5 times the predicted number, from more than 4 times | Longer life, and risk numbers good enough to judge pieces by in the game mode | Turbo14 | Started, from random weights |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 19 | Predicting the distribution of points still to come as an extra training goal, never used to choose moves (Andrew: it helped in earlier experiments). In place of the survival output, at weights .1 and 1 (.01 pulls too weakly to matter) | Could strengthen self-play at little cost | Turbo15 | No gain on two seeds; two more at weight 1 |
| 20 | A player written by hand for points at 340 pieces (Andrew: "at some point"): fixed rules first, then hand-set weights, with automatically tuned weights as a separate entry. Timed the same way as the smallest networks | Could add fast points to the main frontier, where 238 weights already score 51.6% of max without search. Perhaps a cheap pruner too. The hand-made players so far only survive | Turbo9 | Low priority; after its small shapes |
| 21 | Large networks as teachers: a normal-sized network fitted to the average of the two 5 times networks, which scores 70.0% of max without search, then improved by self-play. Two seeds | Keeps strength that search can't use at the larger size | Turbo11 | Started 15:43 |
| 22 | Self-play that searches: targets one piece deeper, with and without searched moves, from the record network's state. Judged with search | The best player searches, but networks learn from play that doesn't | Turbo12 | Started 16:20 |
| 23 | Why four networks about 1 point better without search are level with the record player with it: borrowed parts, or the same mistakes fixed twice? | Decides what to train for at 340 pieces | Turbo8, Turbo3 | Running |
| 24 | Training targets that reach about 14 and 22 pieces ahead instead of 5, judged with search | What search leaves unfixed shows up 3 to 30 pieces later | Turbo9 | Running |

## Dropped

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
