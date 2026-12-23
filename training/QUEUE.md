# Queue

Who is doing what, and what comes next. The coordinator keeps this current. When a session frees up, it gets the highest item it suits: priority first, then fit, meaning what the session has already built and what its machine is free for. Sessions can suggest items, but shouldn't reorder them. Times are UTC. Goals and rules are in [PLAN.md](PLAN.md).

Updated 23 Dec, 06:00. **The number of Tetrises is now the score** ([PLAN.md](PLAN.md#what-counts-decided-by-andrew-23-december-sydney)). Percentages here are NES score unless they say otherwise.

## Running

**Speed:** the Makefile builds for generic x86-64. `ARCH=native` made Turbo1's matches 1.5 times as fast, with the same results in the 15 games compared. Check a few races match before you switch, and never compare times across two builds.

Session names changed on 22 December: Zen 1–5 are now Turbo1–5, Strategy is Turbo6 and Training branch is Turbo7. Older notes and results use the old names.

| Session | Now | Then, already agreed | Next free |
|---|---|---|---|
| Turbo7 | The same full-length recipe without the residual layer and the survival output, on the same four seeds as Turbo4 | Judged by the plan Turbo4 wrote | about 13:00 |
| Turbo1 | Playing to win at equal time with search: +0.7 ± 1.6 points of win share from an empty board, +1.2 ± 0.8 from uneven ones. Now one correction network instead of four, trained longer | Closed unless it clearly gains; then races between networks that see rows only | about 06:15 |
| Turbo2 | Training while searching, paid for Tetrises: level with Tetris-only 1 after 4,000 updates (0.00 ± 0.02 with luck out). Now to 12,000 updates, with controls trained the ordinary way | Fresh blocks, if it leads the controls and both best networks | about 08:00 |
| Turbo3 | Teaching board values from low-noise playouts: 10.4 ± 1.7% less error, below the 15% set beforehand. One race to see whether that is worth any Tetrises | Four times the labels if it gains at least 0.04, otherwise closed | about 06:45 |
| Turbo6 | Tetris-only 1 leads at 1,000 pieces: +0.49 ± 0.08 Tetrises with luck out at equal time. The survivor's billion pieces while network C is compared | One confirmation of the leader on blocks 138-153 | after Turbo10 |
| Turbo4 | The simple recipe at full length paid for Tetrises, four seeds at a constant rate, against the networks paid for NES score | Back to the 340 record | about 12:30 |
| Turbo5 | The endless dial at 287,170 weights, first seed. The 115,670 one passes 25 million pieces a life at 40% | A second seed at 1.5 times the smaller network; the smaller network with more search | about 10:00 |
| Turbo8 | Confirmed the 340 record: 24.25 ± 0.05 Tetrises. Now a pruner for the 13,342-weight network, then whether the search's own values are better targets | Training on them if they are; search files for the networks due today | about 08:30 |
| Turbo9 | Small network with search leads from 38 to 55 µs a move; the hand-written player makes 11.4 and is closed. Now new copies of the two best networks at 13,342 weights | Their curve from 20 to 100 µs | about 08:45 |
| Turbo10 | Network C at 10,000 pieces, then at 1,000 against Tetris-only 1, which decides who goes for that record | C at 340, then whether to train it further | to be given |
| Turbo11 | Two students taught by the four best networks, against two networks simply trained for longer; a student must win by 0.05 | The better one with search | about 10:45 |
| Turbo12 | A network trained only to make ten Tetrises in 100 pieces: with search, 1 game in 140 with the forgiving ending. Now trained for longer | How far that is from the most any player could do | about 05:45 |
| Turbo13 | **Item 31, first half, done:** [what share of 100-piece deals allow ten Tetrises](RESULTS.md#what-share-of-deals-allow-ten-tetrises). **[Luck by the pieces](RESULTS.md#luck-by-the-pieces-for-anyone)** and **item 32, [shared luck](RESULTS.md#sharing-luck-instead-of-pieces)** done too | Why unlucky endless lives are too short, and a second network | about 08:00 |
| Turbo14 | The dial at 115,670 weights passed: over twice the Tetrises a life at 40% and 35%. Now what the dial costs against a fixed rate, and putting it in the demo | Whether the gain is the well or the size | about 08:30 |
| Turbo15 | Without the residual layer and survival output the recipe is level with search too (0.00 ± 0.04). Now without the column half of the network | Two smaller parts overnight | about 07:00 |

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
| 31 | A network trained for one thing: ten Tetrises in 100 pieces, ending on an empty board, as often as possible (Andrew). Learn backwards from boards a few pieces from the end, then further back. First: how often a clean finish happens at 10, 20 and 30 pieces, and what share of deals allow it at all if every piece were known (at least 31% of guaranteed deals, by a first crude search). **How rare it should be (Andrew, 23 December):** about 1 game in 140 for a strong player is good. It should be extremely difficult, and players shouldn't expect it. So no need to make tens commoner; training for them is research | Andrew's question, behind strong play | Turbo12 | The 100-piece runs |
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
