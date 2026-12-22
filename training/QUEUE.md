# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 20:58. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

**Shared storage has reached its daily download limit (19:19).** Hand files between sessions through git instead, small ones only. Uploads for backup can continue. Download only what you need.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Item 16. Round 1's copy 1 is level with the record player with search (+0.04 ± 0.21); copies 2–4 about 23:00. Round 2 self-play to about 23:00 | Round 2 against each copy carrying on (Turbo6). Rewriting the lab repo waits for Andrew | after 23:30 |
| Turbo1 | Item 15. Trained to win, the student takes 26.2 ± 1.1% of 130-line games from the full record player without searching (21.4% playing for points). A forecast from the record player's own games is being made | Search while aiming to win, first results about 22:50; the one-time fresh test beside it; then rows-only with search | overnight |
| Turbo2 | Item 26, the centred well, started 20:46: first scores about 22:15, well movement from about 23:20. Two new steered seeds to about 22:30 | Two more centred-well seeds, if the first pair is worth it | about 01:10 |
| Turbo3 | Two copies planning 500 ahead, trained about 20:15, 10,000-piece races about 21:00 | One reserved confirmation of the 54,000 network's four fast settings, on hold until Turbo11's networks are scored with search | about 21:00 |
| Turbo6 | The control for the cohort's round 2: each round 1 copy carries on alone for 14,400 updates, about 22:30 | The two billion-piece survivor runs, paused | after 22:30 |
| Turbo4 | NES piece odds against even odds (Andrew): how much longer do players live? First direct numbers about 21:45, all about 23:15 | Strength .14, two networks left | after 23:15 |
| Turbo5 | The high dial's Tetrises a life with search, for the demo page: 60 and 64% about 22:00, 52 and 56% about 23:15. The longer V = 5M network's billion on two cores, 3 deaths in 520M | The rest of the billion; the 35% dial played directly | morning |
| Turbo8 | Building the playout-judged test set: 187,000 boards, about 23:15. Known races check it before anyone picks from it | Judging Turbo11's, Turbo9's and Turbo12's networks on it | after 23:15 |
| Turbo9 | Item 24, targets that reach further: races with search about 21:50 | Search timings at 4,000 weights; small networks started from a strong one. Then item 20 | about 22:00 |
| Turbo10 | Item 25. Following the pieces left, the high dial scores 64% over 10,000 pieces without search, 6 to 9 points above every race network. With search against the confirmed best, about 22:30–23:00 | 3,000 pieces, the 44–48% join, then a proposal for the fused network | late evening |
| Turbo11 | Item 21. At 24,000 updates the taught networks lead by 1.88 ± 0.13 without search and 0.49 ± 0.19 with it, but take about 18% longer. Races at equal time about 21:20. The demo page has the dial and NES timing | One confirmation, if the lead holds at equal time; self-play from a longer first fit; the demo's slider to 64% | about 21:30 |
| Turbo12 | Item 22. At 6,000 updates both ways of teaching from search trail ordinary training without search (−0.2 and −0.7). 12,000 updates about 22:30 | Races with search, the deciding ones | after 00:30 |
| Turbo13 | Item 10 at 13,342 and 1,003 weights, strengths .29, .41 and .58, trained about 23:45. Beside it, 13,342 weights with search played directly for 150M pieces a seed | 4,161 weights, if the cut depends on size | about 00:30 |
| Turbo14 | A 115,670-weight Tetris-only network makes 1.0–1.2M Tetrises a life at 40–41% without search (estimated), with an edge well. Is it the size or the well? 51,898 weights with an edge well about 23:00–00:15. The larger with search, estimated, about 21:10 | The larger played directly, about 03:00; the small network's second billion, paused | about 03:00 |
| Turbo15 | Several recipe parts dropped together, four seeds: A without the residual layer and survival output, B also with an empty board after topping out and Adam as published. [Rule](RECIPE.md#everything-droppable-together-the-rule-written-before-the-runs) | Four more seeds if either is unresolved | about 23:45 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 19 | Predicting the distribution of points still to come as an extra training goal, never used to choose moves (Andrew: it helped in earlier experiments). In place of the survival output, at weights .1 and 1 (.01 pulls too weakly to matter) | Could strengthen self-play at little cost | Turbo15 | **Closed: no gain at .1 or 1 on this recipe**, +0.05 ± 0.29 at weight 1 over four seeds |
| 20 | A player written by hand for points at 340 pieces (Andrew: "at some point"): fixed rules first, then hand-set weights, with automatically tuned weights as a separate entry. Timed the same way as the smallest networks | Could add fast points to the main frontier, where 238 weights already score 51.6% of max without search. Perhaps a cheap pruner too. The hand-made players so far only survive | Turbo9 | Low priority; after its small shapes |
| 21 | Large networks as teachers: a normal-sized network fitted to the average of the two 5 times networks, which scores 70.0% of max without search, then improved by self-play. Two seeds | Keeps strength that search can't use at the larger size | Turbo11 | Started 15:43 |
| 22 | Self-play that searches: targets one piece deeper, with and without searched moves, from the record network's state. Judged with search | The best player searches, but networks learn from play that doesn't | Turbo12 | Started 16:20 |
| 24 | Training targets that reach about 14 and 22 pieces ahead instead of 5, judged with search | What search leaves unfixed shows up 3 to 30 pieces later | Turbo9 | Running |
| 25 | One network for races and endless play (Andrew, 23 December Sydney). In a race, dying costs the points still to come, so a race is endless play with a shrinking value of a life. First check, no training: the high dial plays 1,000, 3,000 and 10,000 pieces with that value following the pieces left. If it comes close, train one network with pieces left and value of a life as inputs, and compare with separate and overlapping networks. Win share may be added later | Shows how the trade-off works between points and survival | Turbo10 | The high dial |
| 26 | A 340-piece player made to use a centred well (Andrew, 23 December Sydney): Tetrises outside columns 5 and 6 score 300 in training, then normal scoring. What does the middle cost, and does the well go back to an edge? | Andrew is curious | Turbo2 | Turbo2's falling pair |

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
