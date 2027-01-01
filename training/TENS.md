# More perfect tens: where it stands and what to try

Notes to pick the work up from, 25 December, 07:00 UTC. A perfect ten is ten Tetrises in 100 pieces, the last one a perfect clear. Everything here is with even odds and the game's own ending: the last piece is an I, the second-last keeps the ten possible, and the third-last is an even draw from four types, the ones that keep it possible and others to make four, so it can still end it ([more](RESULTS.md#playing-for-a-perfect-ten)). With plain random pieces to the end, tens are 85.75 times rarer: 1.338% is about 0.0156%, 1 in 6,400.

**The strongest player, 1 January, 17:06 UTC: 1.393 ± 0.007% (95%), `ten-candidate-2` in place of `ten-candidate-1` in the one below, [0.88 ± 0.28% more tens](RESULTS.md#the-new-best-perfect-ten-player-has-a-fifth-of-its-small-mistakes-mended-09--03-more-tens) (one standard error) on the same 120,000 fresh deals.** The same search, and `ten-counted-1` with 11 or fewer to come.

**The one it replaces, 30 December, 06:20 UTC: about 1.384%, the one below with `ten-counted-1` asked instead with 11 or fewer to come, [0.49 ± 0.28% more tens](RESULTS.md#the-new-best-perfect-ten-player-asks-a-second-network-with-11-or-fewer-to-come-05-more-tens-in-the-same-time-about-1384) on fresh deals in the same time.** The rate is worked out from the gain, not measured on whole games.

**The strongest before it, 28 December, 22:47 UTC: 1.377 ± 0.010% (95%), `deep80-12-85-t80-last` with `LASTDEEP=1`, [0.39 ± 0.15% more tens](RESULTS.md#the-new-best-perfect-ten-player-searches-to-the-end-04-more-tens-in-about-the-same-time) than the one below on the same 60,000 deals, at 1.016 times its time a move.** Its own deep search now plays the last 12 pieces too, with more replies kept.

**The one it replaces, 28 December, 14:53 UTC: 1.370 ± 0.010% (95%), `ten-candidate-1` with `TABLE=10`, [0.7 ± 0.2% more tens](RESULTS.md#the-new-best-perfect-ten-player-looks-up-its-last-tetris-07-more-tens-for-nothing) than without it on the same 60,000 deals, in no more time.** Boards with one Tetris to make are looked up from 10 pieces to come, not 8. Otherwise it's the one below.

**The one it replaces, 28 December, 08:47 UTC: `ten-candidate-1`, 1.357 ± 0.010% (95%), [1.8 ± 1.1% more tens](RESULTS.md#the-new-best-perfect-ten-player-18-more-tens-in-no-more-time) than `ten-ending-4` with `deep80-12-85` on the same 60,000 deals, in no more time.** It's `deep80-12-85-t80` in [`tentime.txt`](tools/tentime.txt), with `BELIEVE=10`.

**The one it replaces, in half the time, 27 December, 11:35 UTC: 1.344 ± 0.012% (95%) at 7.8 ms a move, [level with `deep90`](RESULTS.md#as-many-perfect-tens-as-the-strongest-player-in-half-the-time-1344-at-78-ms-a-move), below (+0.007 ± 0.008 on the same 60,000 deals).** It's `deep80-12` in [`tentime.txt`](tools/tentime.txt). [How to play it](PLAN.md#handover-searching-for-perfect-tens-turbo6-27-december), with what's closed and what's open.

**The best way to train on, 27 December, 18:39 UTC: let the network learn the values its search works out.** From `ten-ending-4`, five core-hours of it make [2.8 ± 0.7% more tens than ordinary training](RESULTS.md#learning-from-the-search-helps-our-best-network-too-28-more-perfect-tens-on-two-new-seeds), which adds nothing there. [From another start it's 2.3 ± 0.5%](RESULTS.md#learning-from-what-the-search-works-out-2-more-perfect-tens-confirmed-on-fresh-deals), confirmed on fresh deals. [Ten hours are no better than five](RESULTS.md#twice-as-long-adds-nothing-we-can-see). One of the five-hour networks, `ten-candidate-1`, makes [2.1 ± 0.5% more tens than `ten-ending-4`](RESULTS.md#a-lessons-network-against-our-best-21-more-perfect-tens-on-fresh-deals-but-10-slower-so-not-a-new-best-yet) on fresh deals but takes 1.10 times as long a move. With its search trimmed to equal time it's the best player, above. Play them with `BELIEVE=10`. [A deeper lesson isn't worth its time](RESULTS.md#would-a-deeper-lesson-teach-it-more-nearer-the-truth-but-not-by-enough-to-train-on) (Turbo3, 28 December).

**The one before that, 26 December, 20:59 UTC: 1.338 ± 0.015% (95%) at 17 ms a move, [4.0 ± 1.3% more tens](RESULTS.md#the-strongest-perfect-ten-player-1338-at-17-ms-a-move) than `taught90`, below.** It's `deep90` in [`tentime.txt`](tools/tentime.txt), the same network and pruner with a deeper search.

**The best quick player, 27 December, 01:47 UTC: 1.319 ± 0.012% (95%) at 4.4 ms a move, [3.0 ± 0.8% more tens](RESULTS.md#the-best-quick-player-1319-at-44-ms-a-move) than the one below on the same deals.** It's `late50`: `taught90` until 50 pieces are left, then a deeper search.

**The best under 3 ms, 26 December, 12:34 UTC: 1.272 ± 0.012% (95%) at 2.65 ms a move, [4.4 ± 1.2% more tens](RESULTS.md#a-pruner-that-knows-tens-44-more-perfect-tens-in-the-same-time-or-a-little-more-in-half) than the one below on the same deals.** It's the same network with a pruner taught on its own chances, `taught90` in [`tentime.txt`](tools/tentime.txt). **`taught50` takes half the time** and is at least as good as the one below. Both need `BELIEVE=1.5`. **Not for every network:** that setting throws away the good boards of a network whose values run high. If it calls the empty board over 0.77%, [check first](PLAN.md#the-one-setting-for-reading-perfect-ten-networks-with-search-26-december-1830-utc). One such network made 0.12% with it and 1.23% without.

**The one before it, 26 December, 05:10 UTC: 1.216 ± 0.014% (95%) at 2.6 ms a move, [6.7 ± 1.6% more tens](RESULTS.md#the-best-perfect-ten-player-now-comes-from-random-weights-67-more-tens) than `ten-ending-3` with the same kind of search.** The network is [`ten-ending-4.bin`](models/hundred/ten-ending-4.bin), trained from random weights. It needs its own build and a mirrored board, as its results section says. **With the wider search, `fourth40`, it was the strongest until 20:59 UTC: [1.272 ± 0.015%](RESULTS.md#the-strongest-perfect-ten-player-1272-at-22-ms-a-move) at 22 ms a move** (12:05 UTC). The two paragraphs that follow are about the network before it.

**The strongest player makes [1.184 ± 0.006%](RESULTS.md#the-strongest-perfect-ten-player-1184-at-34-ms-a-move)** (25 December, 19:25 UTC), at 22 ms a move with [the fast program](RESULTS.md#the-same-perfect-ten-players-in-about-07-of-the-time), 34 with the ordinary one: `fourth40` in [`tentime.txt`](tools/tentime.txt) with the network below.

**The best at about 3 ms a move (3.2 with the fast program, 4.4 with the ordinary one) makes 1.139 ± 0.005%, [3.6 ± 0.7% more tens](RESULTS.md#the-best-perfect-ten-player-confirmed-36-more-tens) than the one before, 1.101% on the same deals** (25 December, 15:48 UTC). The network is [`ten-ending-3.bin`](models/hundred/ten-ending-3.bin). "Today's player" below is the one before, with [`ten-ending-2.bin`](models/hundred/ten-ending-2.bin) and otherwise the same. It looks two pieces ahead, a third on near ties, and counts the end exactly from 9 to come. In files where it matters:

| | |
|---|---|
| Results | [RESULTS.md](RESULTS.md#where-the-rest-of-the-perfect-tens-are-lost) and the sections around it |
| Plans and rules | [PLAN.md](PLAN.md#where-the-rest-of-the-perfect-tens-are-lost-fixed-24-december-1630-utc-before-any-position-was-scored) |
| Player in C, whole games | [`src/tenplay.c`](src/tenplay.c), its options at the top |
| Player in JavaScript, for the app | [`app-luck/`](app-luck/README.md#the-best-players-landing), checked by `ten-check.js` |
| Two choices judged against each other | [`src/tenmore.c`](src/tenmore.c), [`tools/tenmore.py`](tools/tenmore.py) |
| The live % for a new player | [`tools/tensearched.py`](tools/tensearched.py), with [`tools/tensahead.js`](tools/tensahead.js) |

## Play it

In `training/`. This gave the first 200 games of the stored block again, byte for byte (seeds 42,000,000 to 42,000,199):

```sh
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1"
gcc $F src/tenplay.c -lm -o build/tenplay
export TEN_TABLE=build/table10.bin PRUNER_NET=models/pruner/tetris-only-1-24000-avg3000-medium.net DEPTH=8 MARGIN=1 PRUNE=8,.95 REPLIES=3 KIND=1 SAYS=8 COUNT=20000
DEEP=.03 build/tenplay 42000000 1000 3 models/hundred/ten-ending-2.bin > games.csv
```

- **Without `DEEP`** it's the counting player before it, 1.046%.
- **`build/table10.bin`** (241 MB) comes from [`tools/finishall.cpp`](tools/finishall.cpp), and is in the shared store as `turbo13/table10.bin.gz`.
- **Output:** a line a game, with `chance` the exact chance once the end is counted. **Average `chance` x 12.25, not `ten`.** `chance` is without the ending. The error is then 0.010 points for 100,000 games, against 0.033 from counting tens.
- **Time:** about 0.64 s a game on one core with four running. 100,000 games take 4.3 hours on four cores.

## Compare two players

Play the same deals and take the difference of `chance`, game by game.

- On the 100,000 deals from 42,000,000, 14,463 games were better with the third piece, 13,633 worse, and 69,843 were lost both ways. By the tens as dealt it's 902 only with it, 953 only without: noise, which is why the chance is used.
- **The spread of a game's difference is 0.0357.** So the error is 0.0113 points for 100,000 games and 0.0080 for 200,000. A gain of 5% is 0.055 points.
- Single blocks of 25,000 ran from +0.03 to +0.10. Don't stop early on one.
- **Positions are cheaper for sizing up, games decide.** [`src/tenmore.c`](src/tenmore.c) took 2 hours for an error of 1.4% of all tens on 19,576 positions.

## What to try, in this order

1. **Short cheap playouts on near ties: closed.** [8.9% more tens on paper](RESULTS.md#could-cheap-playouts-choose-better-still) became [2.3 ± 2.7% on ordinary near ties](RESULTS.md#short-playouts-on-near-ties-too-little-to-be-worth-the-games), so no games were played.
2. **Better values from 12 pieces to come on.** Perfect choices would add 20 to 35% by a rough estimate, and most of that sits at 50 or more to come. A landing's error is about 4.5% after search. Teaching the network from full playouts gained nothing, as those are mostly noise. A six-piece playout is about six times less noisy than a full one, so the average of six-piece playouts, or the third piece's own value, may be a better teacher. Untested.
3. **The network's shape and size for this task.** It has 52,000 weights and hasn't been scaled up for tens. A bigger one pays twice, in values and in fewer near ties, but costs time on a phone.
4. **More time for what's there.** At a 3 second limit on a slow phone, 1.8% of the tens go with 10 pieces left, because the count isn't finished. The next piece is known as soon as it's dealt, so counting could begin while the last move is still being shown.

## The cheap playouts, in detail

- **What:** when two or more landings are within 3% of the best by the two-ahead value, play each on 24 times for six pieces. The network alone chooses, by the best value, with no search, and the same pieces go to every landing. It ends in the network's value. The luck of the pieces is taken out: add up, a step, the best value for the piece dealt less the mean of the best values over all seven, and subtract that times its fitted slope. `quick` in [`src/tenquick.c`](src/tenquick.c) plays one, and `judged` there has the slope.
- **Weights:** fitted on the judge's difference between two landings over their mean: 0.645 x the playouts' difference over their mean + 0.205 x the difference of ln(value three pieces ahead). Both were clipped at 0.5 either way. So score a landing by 0.645 x its playout mean over the mean of all near ties' + 0.205 x ln(its value three ahead), and play the best.
- **Those are fitted on places where two searches disagreed,** so the search's weight is too low for near ties in general: there it was picked to disagree. Take 0.645 and 1 as the other end, and settle it on positions before the games.
- **By stretch,** weight of the playouts: 12 to 24 to come 0.56 ± 0.06, 25 to 49 0.90 ± 0.09, 50 to 100 0.48 ± 0.25. They're surest late, but most of the tens to win are early. This split was made after the result.
- **How many:** only 24 were tried for six pieces. With K, the noise is about 1.8% x √(24 / K) of a landing, against an error of about 4.5% to put right. So 6 to 12 may do nearly as well, on paper. Twelve pieces 200 times gave 11.0%, so more time adds little.
- **Time:** near ties come 12.1 times a game with 2.3 landings each: 8% of moves from 12 to 24 to come, 13% from 25 to 49, 21% before that. A playout takes 1.98 ms with the luck out and 0.37 without. 24 of them add about 1.3 s a game, so 100,000 games would take about 14 hours on four cores. With 8 it's about 7.
- **A phone** slowed 6 times has time for about three in 3 seconds.
- **Then** the live % has to be fitted and tested again, as for the third piece, about 4 hours of fresh games.

## Ruled out, or not worth it

- **Playouts to the end,** four that fit the time: weight 0.00 ± 0.02. Even 200 of them gave less than 200 of twelve pieces.
- **Teaching the network from full playouts:** [nothing gained](RESULTS.md#perfect-tens-teaching-it-from-playouts-gained-nothing).
- **A wider search:** 3.4 ± 1.1% on positions against 5.4 ± 1.4% for the third piece, for the same time. Not tried together.
- **Never giving a game up in training (`TENQUIT=0`),** going on from `d1`: [+0.003 ± 0.006 points with search](PLAN.md#perfect-tens-ordinary-training-that-never-gives-a-game-up-fixed-26-december-0005-utc-before-any-of-its-networks-has-played), four runs against four. [From random weights too](RESULTS.md#perfect-tens-from-random-weights-never-giving-up-isnt-why-theyre-better-and-starting-part-way-makes-them-worse) it makes no difference after the first 3,000 updates: +0.002 ± 0.009 with giving up. Before that a run can die of giving up.
- **Training games whose moves are searched, by themselves:** [+0.007 ± 0.010 points with search](RESULTS.md#training-games-that-search-no-clear-gain-by-themselves) for equal computing, two seeds. Learning the search's deeper values as well is ahead, and being confirmed. Mixing in unsearched games isn't worth a run either.
- **Starting half the training games part-way** (`TENFROM=1`): [2.9 ± 0.8% fewer tens](RESULTS.md#perfect-tens-from-random-weights-never-giving-up-isnt-why-theyre-better-and-starting-part-way-makes-them-worse) from random weights, two seeds.
- **Starting some games from covered wells,** going on from the best player: [1.1 ± 1.3% fewer tens with one game in eight, 2.5 ± 1.5% with half](RESULTS.md#taught-that-covered-wells-can-be-opened-the-perfect-ten-player-makes-three-times-as-many-tens-there-but-no-more-from-an-empty-board-31-december). It does learn to open them.
- **Teaching 12 to 18 to come backwards from the counted end:** [+0.04 ± 0.50%](RESULTS.md#teaching-12-to-18-pieces-to-come-from-the-end-backwards-better-forecasts-no-more-perfect-tens) over today's best player, though the networks' error there fell by a third or more.
- **Looking for good boards the networks never see,** made backwards from finished tens: [none worth reaching](RESULTS.md#boards-made-backwards-no-route-to-a-perfect-ten-that-our-networks-miss).
- **Playing with restarts in mind, and a better rule for giving up:** [both under 3% on paper](RESULTS.md#a-player-that-knows-it-may-start-again-little-to-gain-for-perfect-tens), so nothing was trained. The best rule is very flat: dropping hunts after 33 pieces or 58 costs the same a ten.
- **A third piece on every move:** no more than on near ties, for ten times the time.
- **Counting faster in JavaScript:** a board takes 27 µs, most of it for seven pieces' landings and their checks. Skipping landings that can't be best hardly helps, as the bounds are too loose. I didn't find a way that keeps the answers.
- **Little is left at the end.** With 10 pieces left, the one in play included, the player loses 1.1 ± 0.3% of the tens where 20,000 boards aren't enough, and nothing with 100,000. With 11 left, where it searches, it loses about 2.2 ± 0.4%, but counting there takes far more boards.

## Traps

- **A training log that collapses for a few hundred updates isn't worth chasing.** Runs that go on from `d1` do it now and then: live endings (the `tetrises` column) fall to as little as a twentieth, then recover by themselves. `TENQUIT=0`, never giving a game up, stopped it entirely in four runs. With search those four made 0.003 ± 0.006 points more perfect tens than four that did collapse ([how it was read](PLAN.md#perfect-tens-ordinary-training-that-never-gives-a-game-up-fixed-26-december-0005-utc-before-any-of-its-networks-has-played)). It's harmless, for 4% more time. Do check that the run has recovered at the update you keep.
- **`chance` in the output is for even odds with a known last I.** x 12.25 gives the game's ending. Forgetting it is the easiest mistake.
- **Values are x 100,000** (`TENPAY`) in C, and the network's output is ln(chance) + 10.
- **S, Z and I aren't mirror images in this game.** Don't flip boards to save work, or to make more of them.
- **`CACHES=3`, and no `SWIFT` or `TETRIS_ONLY`,** as above. The endless and points players are built otherwise.
- **Check a new network's well side before any game with search.** The pruner was taught on right wells. A left-well network searched with it made [0.351% perfect tens, and 1.135% mirrored](PLAN.md#what-predicts-a-networks-perfect-tens-with-search-fixed-25-december-2034-utc-before-any-of-the-scores-below-was-worked-out), on the same 20,000 deals. Networks from random weights pick a side by chance. [`src/orientation.c`](src/orientation.c) tells in a second: 100 of the network's own games, and the last two figures are the % of boards with the lowest column at the left edge and at the right. Seven checked so far gave 82 to 85 on the right, and the left one gave 100 on the left. If it's left, put `m:` before the model's file name, so that the network alone sees the board mirrored.

  ```sh
  U="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DTEN=1 -DPLAY_H=100 -DCACHES=3"
  gcc $U -DCLOCK=340 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 src/orientation.c -lm -o build/side   # today's family
  gcc $U -DCLOCK=100 -DEXPECT=1 -DSURVIVAL=0 src/orientation.c -lm -o build/side            # from scratch, columns; rows only adds -DCOLF=0 -DRESIDUAL=0
  TEN_TABLE=build/table10.bin build/side 100 MODEL
  ```
- **A network needs the build it was trained with.** The wrong one runs without complaint and plays badly.
- **The pruner thinks in the 130-line game.** `lines = max(1, (cells + 4n - 60) / 10)`.
- **The near-tie width of 3%** was picked from ten on the same positions that showed its gain.
- **A live % belongs to one player.** Change how it plays and it has to be fitted and tested again.
- **The fast program is the default** in [`tools/tentime.sh`](tools/tentime.sh) from 25 December, 22:55 UTC. It needs AVX-512, and without it the ordinary one is built by itself. It repeats the ordinary one's games exactly (1,000 of today's search, 250 of `fourth40`) in 0.71 and 0.65 of the time. `SWIFT=0` asks for the ordinary one. A folder keeps the program it began with, so runs under way don't change. **Times a move from before that are the ordinary program's:** today's search is 4.4 ms there and 3.2 in the fast one, so never compare across the two.
- **Large memory pages speed play up only a little:** `fourth40` 21.4 ms a move against 22.5, about 5%, and today's search about 2%, which is within the noise. That's three rounds each way, one job at a time on an idle machine, and the games are the same ([figures](results/tens/time/large-pages.csv)). For training it depends on the machine: one went from 0.42 s an update to 0.21, another didn't change. Look at `/sys/kernel/mm/transparent_hugepage/enabled` if a run seems slow. It acts on programs started after the change.
- **Two lines of networks can play differently, not just better or worse.** The networks from random weights roof a tall gap beside the well over and later slide an I under it: 30% of their tens pass through that, and none of `d1`'s or `ten-ending-3`'s ([how it was found](PLAN.md#perfect-tens-is-the-slide-under-a-roof-why-starting-over-works-fixed-26-december-0745-utc-before-any-count-or-game)). So anything taught on one line's play, the pruner for one, can be blind to the other's. [`src/tenroofs.c`](src/tenroofs.c) replays stored games from their traces without search, about a minute for 20,000, so other habits can be counted the same way.
- **A judge that ends in the player's own network flatters deeper searches with it.** On the same 90,949 boards it gave `fourth40` 3.35% on paper where one ending in three unrelated networks gave 2.44%, and small changes 1.5 to 2.0% where the other gave 0.2 to 1.4%. End it in other networks' values: `tentime judge`, built with `-DGUESTS=2` ([how it was found](RESULTS.md#perfect-tens-the-free-time-spent-late-in-the-game-promises-14-just-under-the-mark)). Promises on paper from before 26 December mostly used the first kind.
- **A judge that plays on from a landing favours its own line.** On 1,286 positions, four networks from random weights came out 1.5 to 3.1 squared % worse than `d1` when `d1` played on, and 0.5 to 1.8 better when one of them did. Yet with search all four make more tens than `d1`. Only whole games compare two lines. A judge will do for a network and its own pupil ([how it was found](RESULTS.md#why-do-the-networks-from-random-weights-make-more-perfect-tens-not-from-truer-values-among-good-landings)).
- **After a change to the player, first check** that 200 games without the new option are byte for byte the same.

## Seeds of deals

| From | Used for |
|---|---|
| 5,000,000 to 12,400,000, 20,000,000, 30,000,000, 40,000,000, 60,000,000, 80,000,000, 81,000,000, 89,000,000 | earlier players, goals, levels and labels. PLAN.md says which |
| 38,000,000 | the counting player without search, 100,000 games |
| 39,000,000 | the counting player with search, 100,000: positions for the third piece, the paper estimate and the cheap playouts |
| 42,000,000 | counting and third-piece players, 100,000 each, paired. The third piece's live % is fitted on them |
| 45,000,000 | the third-piece player, 100,000: the test of its live %, and the late positions for the time limit |
| 46,000,000 | networks without search: 400,000 (Turbo7, and Turbo8's averages) and 100,000 (Turbo4), development only |
| 46,400,000 | Turbo6: restarts without search, 400,000, development only |
| 47,000,000 | Turbo6: what predicts the rate with search, 30,000, development only, to 47,029,999 |
| 48,000,000 | Turbo7: the long run's networks without search, 400,000 fresh deals, read once |
| 48,400,000 | Turbo7: ordinary training twice as long, without search, 400,000 fresh deals, read once |
| 50,000,000 | Turbo7: networks with search and the luck out, 20,000 whole games each, development |
| 50,020,000 | Turbo6: a second development block with search and the luck out, 20,000 whole games each, to 50,039,999, for close calls on the one above |
| 52,000,000 | Turbo3: tens against time a move, 20,000. 56,000,000 is kept for its confirmation, 40,000 |
| 54,000,000 | Turbo5: the average d1+d2+L2+R8 against d1 without search, 400,000 fresh deals, read once. Played |
| 55,000,000 | Turbo2: fresh games to test the app's shown chance on, by `tools/tenhonest.sh`: a strong player's, 36,000 played, kept to 55,099,999, 80,000 on untidy boards from 55,100,000, and lucky starts from 55,300,000, to 55,399,999. Read once |
| 57,000,000 | Turbo2: today's best against the next one, 60,000 whole games each, luck out, to 57,059,999 |
| 57,000,000 | Turbo4: a network from random weights against `ten-ending-3`'s stored games there, 60,000, read once. Played |
| 58,900,000 | Turbo7: 200 deals, played on from chosen boards (the slide under a roof) |
| 59,000,000 | Turbo2: 2,000 for development |
| 59,200,000 | Turbo8: 12,000 games of `ten-ending-3` with today's search, only for the boards they pass through (sharing the search time), to 59,211,999. No result of theirs is read |
| 59,300,000 | Turbo8: 24,000 games of `ten-ending-3` with today's search, only for the boards they pass through (search time by pieces to come), to 59,323,999. No result of theirs is read |
| 61,000,000 | Turbo4: the same network against `ten-ending-3`, 40,000 whole games each, to 61,039,999, read once. Played |
| 61,000,000 | Turbo8: columns 7 at 20 core-hours with the ending, against `ten-ending-4`'s stored games there, to 61,039,999. Development. Played |
| 61,000,000 | Turbo3 for Turbo8: columns 8 at 30 core-hours with the ending, against `ten-ending-4`, both by the one setting, to 61,039,999. Development, read once. Played |
| 62,000,000 | Turbo2: untidy boards for the live % of `ten-ending-4`, 100,000 games to 62,099,999, the first 10 to 60 pieces placed carelessly |
| 63,000,000 | Turbo6: the player with the pruner taught by chance against the old one, 60,000 whole games each, to 63,059,999, read once. Played |
| 64,000,000 | Turbo6: `deep90` against `taught90`, 40,000 whole games each, to 64,039,999, read once. Played |
| 64,900,000 | Turbo6: timing, 200 games |
| 64,910,000 | Turbo6: boards for picking that player's search, 10,000 |
| 64,920,000 | Turbo6: boards for where a deeper search gains, 30,000 |
| 65,000,000 | Turbo6: `late50` against `taught90`, 60,000 whole games each, to 65,059,999, read once. Played |
| 66,000,000 | Turbo2: the app's network against the new one, choosing landings without a search, 100,000 deals, to 66,099,999. Read once |
| 67,000,000 | Turbo2: the shared network for four goals against `ten-ending-4`, 40,000 whole games each, to 67,039,999. Read once |
| 68,000,000 | Turbo2: which way round the app should ask its new network, to 69,099,999 |
| 70,000,000 | Turbo5: wrecked boards and hunts for choosing among networks trained on bad boards, to 70,199,999. Development |
| 72,000,000 | Turbo2: averages of the newest networks against `ten-ending-4`, 20,000 whole games each, to 72,019,999, development. Timing and trials from 72,900,000 |
| 73,000,000 | Turbo2: kept for the confirmation of one of those averages, 40,000 whole games each, to 73,039,999 |
| 75,000,000 | Turbo7: is `ten-ending-4` alone worse early on? Hunts at luck 0 without search, to 75,079,999 |
| 76,000,000 | Turbo7: early landings where `ten-ending-4` and the present network differ, hunts to 76,029,999. A pilot from 76,900,000 to 76,901,999 |
| 77,000,000 | Turbo7: the careless network in the app's pair against the present pair, 60,000 whole games each, to 77,059,999. Also hunts from 75,100,000 to 75,179,999 and, in Turbo2's row, wrecks from 69,050,000 to 69,093,999 |
| 78,000,000 | Turbo7: the confirmation of search lessons against ordinary training, 40,000 to 78,039,999, [read once 27 December, 17:31 UTC](RESULTS.md#learning-from-what-the-search-works-out-2-more-perfect-tens-confirmed-on-fresh-deals). 78,040,000 to 78,059,999 is unread and free |
| 79,000,000 | Turbo6: `deep80-12` against `deep90`, 60,000 whole games each, to 79,059,999, read once. Played |
| 83,000,000 | Turbo7: untidy, lucky and wrecked starts for the shown chance of `deep90`, to 83,319,999, and `ten-careless-1`'s games for it, 83,400,000 to 83,403,999 |
| 84,000,000 | Turbo7: no-search games of the candidates for the app's networks, to 84,039,999 |
| 90,000,000 | Kept for the next candidate for best player against `ten-ending-4`, 60,000 whole games each with `deep80-12-85`'s search and `BELIEVE=10`, to 90,059,999. Played and read 28 December: `ten-candidate-1` against `ten-ending-4`. Used |
| 84,210,000 | Turbo7: 139 landings the app's candidates call likely, 800 games each, to 84,210,138 |
| 91,000,000 | Turbo2: the re-match at equal time, 60,000 whole games each, to 91,059,999. `ten-ending-4` with `deep80-12-85` first, kept unread, then `ten-candidate-1` with its search trimmed. Played and read 28 December. Used |
| 92,000,000 | Turbo4: `ten-candidate-1` with boards with one Tetris to make looked up from 10 to come against the same player as it is, 60,000 whole games each, to 92,059,999. Played, read once at 14:53 UTC on 28 December. Since then lessons for new networks come from these games, so no player is to be compared here again |
| 84,500,000 | Turbo2: no-search games of the retaught pair and `ten-candidate-1`'s for the app, to 84,619,999. Read once 28 December, 20:00 UTC. Used |
| 93,000,000 | Turbo2: hunts with no search for the app's pairs, 24,000 from here, 48,000 from 93,100,000 and 48,000 from 93,200,000. The pilot was 92,800,000 to 92,804,799. Read 28 December. Used |
| 94,000,000 | Turbo6: games played on from boards made backwards, to 95,999,999 |
| 96,000,000 | Turbo3: the best player against itself with better endings from 11 to come, 60,000 whole games each, to 96,059,999. Played, read once at 22:47 UTC on 28 December |
| 97,000,000 | Turbo3: boards for judging deeper lessons, 8,000 games with the training's search, to 97,007,999 |
| 98,000,000 | Turbo4: 4,000 games each of `ten-candidate-1` and `ten-ending-4` with search, to 98,003,999, only for the boards they pass through (are the ending and the pruner stale?). No result of theirs is read |
| 98,100,000 | Coordinator: 8,000 games of `ten-candidate-1`, to 98,107,999, only for the boards they pass through (covered wells). No result of theirs is read |
| 99,000,000 | Turbo2: hunts with no search for the app's pairs with the careless lessons networks. 24,000 each from 99,000,000, 99,100,000, 99,300,000 and 99,400,000, 12,000 each from 99,200,000 and 99,500,000. Read 28 December, 23:44 UTC. Used |
| 83,500,000 | Turbo4: untidy and lucky starts for the second test of the taught app's pair, 18,000 untidy from here and 6,000 lucky from 83,600,000, played on from by `deep90`. Wrecked ones are `tenrival`'s boards from 7,100,000 and 7,200,000. Its strong games are `deep90`'s stored ones from 79,000,000 to 79,029,999, read before only for how many tens they make |
| 84,100,000 | Turbo4: no-search games of the taught app's pair and today's, to 84,139,999. Read 29 December, 05:37 UTC. Used |
| 1,286,000 | Turbo2: lucky hunts (`src/pushten.c`, whose deals aren't the ones above) for the luck solver with three kinds of player, to 1,287,999. Read 29 December, 02:19 UTC. Used |
| 46,800,000 | Turbo4: `ten-candidate-1` and the mended networks at a quick setting, 20,000 whole games each, to 46,819,999. Read once 29 December, 07:08 UTC. Then Turbo1: Turbo4's faster-lessons networks there, read 10:33 and 11:21 UTC. Used. 46,900,000 to 46,901,999 only for the time a move |
| 100,000,000 | Turbo1: Turbo4's faster-lessons networks against `ten-candidate-1` at the best player's setting, 40,000 whole games each, to 100,039,999. 100,040,000 to 100,079,999: the same at the quick setting, 2.8 ms. The rest, to 100,099,999, is unplayed. Both read once 29 December, 17:19 and 18:40 UTC. Used. From 31 December w5 plays a two-sided player on the first 20,000 against the stored games |
| 101,000,000 | Turbo3: 18,000 games of Turbo4's twice-through network at the best player's setting, to 101,017,999, only for the boards they pass through (a second round of played-out lessons), and 1,000 for practice from 101,900,000. No result of theirs is read. No player is to be compared there |
| 102,000,000 | Turbo4: 4,000 games of the best player, to 102,003,999, saved at 25 to come and played on from there with other searches. Every player that uses them is compared on the same boards |
| 103,000,000 | Turbo1: twice through Turbo4's faster lessons, both seeds, against `ten-candidate-1` at the quick setting, 120,000 whole games each, to 103,119,999, read once 29 December, 23:57 UTC. Used |
| 104,000,000 | Coordinator: 8,000 games of the best player, to 104,007,999, saved at 25 to come, to confirm the networks taught from exact counts. Played on by them and by the best player with five sets of pieces, read once. Then by the networks taught 12 to 18 to come, the same sets |
| 105,000,000 | w2: 3,000 games of the best player, to 105,002,999, every board on the way saved, for the hunt for blind spots (PLAN.md) |
| 46,950,000 | w5: `ten-candidate-1` asked both ways round against itself, no search, 40,000 to 46,989,999. Practice from 46,990,000 to 46,990,499 |
| 106,000,000 | w5: `ten-candidate-1` against twice through the played-out lessons, seed 2, at the best player's search, 240,000 whole games each, to 106,239,999. Read at half and at the end (PLAN.md, "Are small mistakes worth tens?"). The whole-games network plays the first 60,000 too. All read 1 January. Used |
| 107,000,000 | w12: the title match, `ten-candidate-1` against twice through the played-out lessons, seed 2, both with `ten-counted-1` for the last 11 pieces, 240,000 whole games each, to 107,239,999. Stopped at half, read 1 January. From 107,120,000 never played (PLAN.md, "The title match") |
| 108,000,000 | w12: the recipe in one command and its ordinary twins, seeds 135 to 138, and `ten-candidate-2` alone, 20,000 whole games each, to 108,019,999. Read once (PLAN.md, "Perfect tens in one command"). The parts put back or taken out play here too |

**The free list was 46,000,000 to 59,999,999, less the rows above and anything PLAN.md names. Add a row here before using a range.** For a new player, pair on 42,000,000 first, as today's 100,000 games are there already, then confirm on fresh deals.

**In the shared store:** `turbo13/tens-parked.tgz` has the judged positions, the playouts on them, the scripts and all games' results. `turbo13/tens-games.tgz` has the boards.
