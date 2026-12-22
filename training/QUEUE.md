# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 22 Dec, 14:58. Scores are a percentage of the maximum possible, as in [PLAN.md](PLAN.md).

## Running

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | Item 16, the cohort loop: comparing ways of combining four networks. Turned to the same well side and averaged, the four-hour cohort plays at about 68.7% of max without search. All about 14:45. Beside it, how much is left to gain at 340, about 16:00 | One full round: distil, then self-play from four copies, about 20:00 | about 20:00 |
| Turbo1 | Item 15, playing to win: a network that learns its chance of scoring a given number of points, two seeds, trained about 15:10, then tested at 70 to 110% of the usual score. Final fit of the points forecast about 15:35. 3,000 pieces is done: a tie at 72.3% of max | A player that plays to win against any opponent state, then example boards | to come |
| Turbo2 | Constant rates to 54,000 updates about 16:30, one of them the record network's own run; falling rates about 20:00, then no more of those | Four new seeds of the unchanged recipe with a running average, steered to a right well: two from 16:45 to about 22:30, two from 20:15 to about 02:00 | about 02:00 |
| Turbo3 | The 10,000-piece confirmation on blocks 132–135, four players, about 16:45. Self-play from the average of two networks reached 73.97% of max with search, short of the record player; its second seed is training | The second seed's race with search | about 18:00 |
| Turbo6 | The network with 5 times the arithmetic, second seed: scores 14:45–15:30. Item 18 beside it, about 16:00 | The method checked on players that live about 60M pieces | after 16:00 |
| Turbo4 | Game mode: round 4 at .29, and near-death practice at .41, scored about 15:40. The million-Tetris player is done: 1.78M Tetrises a life (0.94–3.90M), 9 deaths in 400M pieces | Strength .14 on 25 lives, then direct play of Turbo5's choice | about 17:00 |
| Turbo5 | Endless players with search, estimated: values 1.5M, 5M and 1e10, then the dial networks. At an equal value the new recipe shows no advantage over the old | One or two proposed for direct play | times to come |
| Turbo8 | The record network continued at rate .0001, four copies, two without the survival loss. Marks about 15:10, 16:15, 17:20 and 18:20, each scored about 30 minutes later | Races with search at two marks. Then looking both ways against a lower search price | after 20:00 |
| Turbo9 | Strength against number of parameters at 340 pieces. With search, 13,342 weights beat 51,898 below about 60 µs a move, and trail by 0.25–0.4 above 300. Shape trials at 4,000 weights running | The 115,670 with search. Then proper training of the best small shapes | times to come |
| Turbo10 | Tetris rates above 50%: networks started from the student that plan about 330 pieces ahead, about 15:10. Rewarding death taught quick deaths and is dropped; burned lines are charged instead | Item 17, with one planning distance chosen about 15:15. Equal-training control for the dial about 15:30 | times to come |
| Turbo11 | The first 5 times network with search, at the record player's time per move and at about 5 ms, about 16:15. The borrowed pruner is nearly as good as the record network's own, so item 4 is done | Free after that | after 16:15 |
| Turbo12 | Item 14, second batch, about 15:35, including practice on close calls. In the first, nothing beat the ordinary recipe | Ends there if nothing beats it | after 16:00 |
| Turbo13 | Endless Tetrises against number of parameters. At a 36–38% Tetris rate: about 2,100 a life for 1,003 weights, 89,000 for 13,342 and 450,000 for 51,898. A 4,000-weight size is training | The same with search | times to come |
| Turbo14 | Item 11, trained; estimates due. 100M direct pieces for two short-trained networks beside it | Item 12. Last, the small network's second billion | after 16:00 |
| Turbo15 | Item 19. Removals from [RECIPE.md](RECIPE.md), now all steered to a right well: no survival output on four seeds about 16:20. The residual layer is the other candidate to drop | The distribution test, 16:55 and 17:45. Then the last three removals, and everything droppable together | after 20:00 |

The older Turbostack session, now labelled (old), stays idle by Andrew's choice. It can answer questions about the earlier training.

## Waiting

| | Item | Why it matters | Best fit | Waits for |
|---|---|---|---|---|
| 10 | The game mode: how much does each adversary strength cut the best network's Tetrises, and the best small network's? The first round found that a player's normal lifetime and Tetrises together predict the cut within 1.2–1.4 times. Andrew wants a flat multiplier from the best networks, then people matched to network sizes | Lets a person measure ultra-long survival in one sitting | Turbo10, Turbo4, Turbo13 | Running |
| 11 | A larger survivor, or a larger player at a high price, trained against an adversary that picks bad pieces at the 10% filter setting (Andrew's idea), beside an equal control from the same start, two seeds each. On the small shape, one seed: about 1.5 times the control's estimated lifetime (1.2–2.0) | Could lengthen endless play at no cost in time per move. A hint so far, since seeds can differ by as much | Turbo14 | Turbo14's billion, about 12:20 |
| 12 | A larger survivor with the new loss and the near-death bank, two seeds, against the old loss. The new loss brings real deaths to about 1.5 times the predicted number, from more than 4 times | Longer life, and risk numbers good enough to judge pieces by in the game mode | Turbo14 | Item 11 |
| 14 | Train more on difficult positions, with weights that keep ordinary decisions as important as before (Andrew's idea). Full, half and no correction side by side, at 340 pieces | Finer learning where the points are lost, without distorting the rest | Turbo12 | Turbo12's races with search |
| 15 | Networks that play to win a 130-line game against an opponent in any state (Andrew, 22 December). First a predictor of the whole distribution of points still to come, useful for the app too. Then a win player, and example boards it plays differently ahead and behind | Andrew's priority after 340 pieces and Tetrises a life | Turbo1 | The 1,000-piece confirmation |
| 16 | The cohort loop (Andrew's idea): train several networks from scratch, combine their values, distil one network, copy it back to a cohort, continue self-play, and repeat while it improves. Judged against one network given the same total computing. Symmetry is measured each round, not imposed | Stops a network getting stuck in the first way of playing it finds | Turbo7 | Started |
| 17 | A dial whose input is the target Tetris rate, giving the longest life at that rate (Andrew). During training the value of a life for each target is adjusted until the measured rate matches. First a cheap check of separate networks at much lower values (1,000 down to 0), to see how high the rate goes; charging for burned lines may be needed only near 100%. Judged by life at the achieved rate, and by how far that is from the target | The dial Andrew wants, over the whole range | Turbo10 | The present dial's first comparison, about 14:00 |
| 18 | A tighter restart estimate for the billion-piece survivor: 30 times the play, then regions by height and by another network's risk, then a check on players that live about 60M pieces. Andrew wants the result mailed to him when it's done | It's 1.76 billion (1.39–2.23) from two minutes of play, and the method is untested beyond lives of 14M | Turbo6 | Started beside its 5 times network |
| 19 | Predicting the distribution of points still to come as an extra training goal, never used to choose moves (Andrew: it helped in earlier experiments). In place of the survival output, at weights .1 and .01, two seeds each | Could strengthen self-play at little cost | Turbo15 | The no-survival runs, about 16:20 |
| 20 | A player written by hand for points at 340 pieces (Andrew: "at some point"): fixed rules first, then hand-set weights, with automatically tuned weights as a separate entry. Timed the same way as the smallest networks | Could add fast points to the main frontier, where 238 weights already score 51.6% of max without search. Perhaps a cheap pruner too. The hand-made players so far only survive | Turbo9 | Low priority; after its small shapes |

## Dropped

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
