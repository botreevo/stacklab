# Experiment record

The primary metric is the percentage of the maximum possible score, 120 points for every piece in the race, including races that topped out early. Results before 22 December 2026, 10:00 UTC, are in points or points per piece. Some older tables give points per 100 pieces. Always specify the horizon schedule, starting distribution, survivor replacement and score unit. Fixed 130-line historical games have a different objective.

## Best player at 340 pieces, confirmed

**The best player makes 24.44 ± 0.01 Tetrises a race, of at most 34, with the luck of the pieces taken out, and a Tetris rate of 76.6%.** That's 0.042 ± 0.007 more than the previous best on the same 24,576 races, in the same time a move. It's the previous best's network with [a newer pruner and more replies kept on boards with holes](#two-small-gains-together-0034-tetrises-at-340-pieces-in-the-records-time). Confirmed on blocks 800–895 on 24 December at 13:59 UTC. Plain, it makes 24.45 ± 0.02 there and the previous best 24.38. The 24.51 below is the previous best on other blocks, with other pieces, so the two can't be compared. NES score: 75.3% of the maximum. To run it, source [`tools/recordplayer.env`](tools/recordplayer.env), then [`tools/together.env`](tools/together.env), and build with `MORE_ON_HOLES=1`.

**With time to think: 0.174 ± 0.039 Tetrises more, at about 64 times the time a move** (90 ms against 1.4 in the same races). It's the player above, [looking four pieces ahead at close calls](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time): 24.61 ± 0.03 on blocks 896–899, where the player above makes 24.44 ± 0.03. Tetris rate 77.3%. Confirmed on 24 December at 19:14 UTC, played once. The two aren't equal in time, so the player above stays the best in its own.

**With about 8 ms a move: 0.149 ± 0.019 Tetrises more than the first player here, for about nine times its time.** It's the same player with [a cheaper look four ahead](#the-best-player-at-about-8-ms-a-move-the-cheap-look-raced), 24.59 ± 0.02 on blocks 964–979 where the first makes 24.44, and 0.066 ± 0.018 ahead of ordinary search in the same time. All with the luck out; plain, these 4,096 races show no difference. Confirmed on 25 December at 05:56 UTC, played once.

**With 40 or 100 µs a move:** the same network [taught to play fast](#the-fast-player-confirmed) is the best, 23.57 and 24.04 Tetrises a race with the luck out, at Tetris rates of 74.3 and 75.5%. It leads the best of the others by 0.068 ± 0.015 and 0.046 ± 0.011. Confirmed on blocks 900–947 on 24 December at 22:49 UTC.

**The previous best makes 24.51 ± 0.05 on blocks 100–115, with a Tetris rate of 76.7%.** That's 0.127 ± 0.018 more than the previous best with the luck of the pieces taken out, the test fixed beforehand, on the same 4,096 races and with about as many network evaluations a move. Plain, the lead is 0.257 ± 0.056, but it had the better luck, so expect about the smaller figure. It's the previous best's network [taught by its search's opinion and then by playouts](#taught-by-both-the-searchs-opinion-and-playouts), [`tetris-only-1-leaffit-then-playouts-1.bin`](models/playouts/tetris-only-1-leaffit-then-playouts-1.bin). Confirmed on blocks 100–115 on 23 December at 13:48 UTC ([the record](#a-second-record-in-tetrises)). NES score: 75.51 ± 0.13% of the maximum.

**The one before that makes 24.25 ± 0.05, with a Tetris rate of 76.1%.** That's 0.228 ± 0.057 more than the previous best on the same 4,096 races, in the same time per move (0.999 ± 0.017 times). With the luck of the pieces taken out, the lead is 0.322 ± 0.018. It's the [Tetris-trained network](#training-for-tetrises-against-training-for-nes-score) [`tetris-only-1-24000-avg3000.bin`](models/taught/tetris-only-1-24000-avg3000.bin) with [a search fitted to it](#better-search-with-the-same-network), up to three pieces ahead at price .0002. [The confirmation](#a-new-record-in-tetrises). Confirmed on 23 December at 05:34 UTC, on blocks 100–115, played once. **By NES score it ties the previous best,** at 74.84 ± 0.15% of the maximum (30,537 ± 60). It tops out in 15.4% of races against 3.4%, mostly in the last 20 pieces.

Results below written before then mean an earlier best when they say "best player" or "record player". The number of Tetrises has been the score since 22 December, and the rest of this section is in NES score.

**Before that, the best scored 74.96 ± 0.13% of the maximum (30,584 ± 53 points), with a Tetris rate of 73.7%.** It's a normal-sized network [taught by the two 5x networks and then improved by self-play](#taught-by-the-two-5x-networks), [`five-pair-1-24000-avg3000.bin`](models/taught/five-pair-1-24000-avg3000.bin), with adaptive search up to three pieces ahead at price .00115. That is 0.60 ± 0.15 points of max above the previous best on the same races, in about the same time per move (1.03 ± 0.02 times). Confirmed on 22 December at 21:40 UTC.

The one before that scores 74.36 ± 0.13% (30,338 ± 55 points), with a Tetris rate of 73.2%. It's a [from-scratch network kept as a running average](#averaged-from-scratch-networks-with-search), with the same search at price .001, in about 1.8 ms a move. That is 0.53 ± 0.16 points of max above the student with the same search (73.83%), in the same time.

The row-and-column student averages **30,121 ± 52** points that way, or **29,836 ± 59** in about 0.5 ms looking two ahead. The [confirmed from-scratch network with a decayed finish](#the-first-confirmed-from-scratch-player) averages **30,049 ± 54**, 72 ± 62 below the student.

These are 4,096 races on blocks 100–115. Each player and its settings were fixed beforehand from development blocks, then run once. The student is [`student-selfplay-14596.bin`](models/student-selfplay-14596.bin): fitted to run 1's values, then about two hours of seven-piece self-play. All players allow every landing and prune to 80% probability. The Tetris rate is the share of all lines that went in Tetrises, pooled over the races, with standard errors of 0.1–0.2.

| network | search | points | over generator, greedy | Tetrises | Tetris rate | topped out | mean µs a move |
|---|---|---:|---:|---:|---:|---:|---:|
| generator, run 1 | greedy | 27,050 ± 68 | | 20.64 | 64.7% | 9.2% | 44 |
| generator, run 1 | best 3, one piece ahead | 28,975 ± 59 | +1,925 ± 78 | 22.47 | 69.5% | 4.3% | 136 |
| generator, run 1 | adaptive, price 0.004 | 29,643 ± 52 | +2,594 ± 73 | 23.11 | 71.2% | 3.5% | 644 |
| generator, run 1 | best 5 then best 3, two ahead | 29,732 ± 54 | +2,682 ± 76 | 23.20 | 71.5% | 3.6% | 1,645 |
| student | greedy | 27,447 ± 68 | +397 ± 86 | 21.05 | 65.9% | 12.4% | 44 * |
| student | best 3, one piece ahead | 29,368 ± 56 | +2,318 ± 77 | 22.87 | 70.6% | 6.4% | 138 * |
| student | adaptive, price 0.004 | 29,836 ± 59 | +2,786 ± 77 | 23.35 | 72.2% | 5.6% | 458 |
| student | best 5 then best 3, two ahead | 29,977 ± 56 | +2,927 ± 76 | 23.47 | 72.4% | 5.7% | 1,626 |
| student | adaptive, price 0.001, up to three ahead | 30,121 ± 52 | +3,071 ± 75 | 23.60 | 72.6% | 4.8% | 1,720 * |
| averaged from-scratch | adaptive, price 0.001, up to three ahead | 30,338 ± 55 | +3,288 ± 76 | 23.80 | 73.2% | 4.3% | 1,710 † |
| taught by the 5x pair, seed 1 | adaptive, price 0.00115, up to three ahead | 30,584 ± 53 | +3,535 ± 74 | 24.03 | 73.7% | 3.4% | about 1,760 ‡ |
| Tetris-trained, seed 1 | its own pruner and table, price 0.0002, up to three ahead | 30,537 ± 60 | +3,487 | 24.25 | 76.1% | 15.4% | the same as the row above |
| **the same, then taught by its search and by playouts** | the same, price 0.00028 | 30,810 ± 55 | +3,760 | **24.51** | 76.7% | 17.3% | not timed; as many network evaluations |

- **Student over generator, same search:** +397 ± 86 greedy, +393 ± 69 with the best 3, +192 ± 65 with the adaptive dial and +245 ± 64 at 5/3.
- **A third piece is worth a little at the same cost:** +144 ± 61 over the student's 5/3, for about 6% more time, and +285 ± 63 over its adaptive search two ahead. It was the best of three settings on blocks 4–7, where it led 5/3 by 140 ± 117.
- **All five student players are new points on the frontier** of score against time, by [`tools/frontier.py`](tools/frontier.py).
- **The student tops out more often, mostly at the end, where it costs little.** Of its 5.7% at 5/3, 3.3% come in the last 20 pieces. The table below splits them.
- **Fixed 5/3 is ahead of the adaptive player** by 141 ± 48 with the student and 88 ± 40 with the generator, for about three times the time.
- **Two pieces ahead beats one:** with the generator, adaptive is +668 ± 64 over the best 3 at one piece.
- † Timed beside the student's three-ahead player on one otherwise quiet core, six rounds: 1,887 µs against 1,896, scaled to the student's figure. Rounds ranged from 1,440 to 2,317, so the two could differ by 10% or so.
- ‡ 1.03 ± 0.02 times the row above, timed beside it over 24 rounds. [Every race](results/confirmation-340-taught.csv).
- Times are one core of a 2.1 GHz AVX-512 Xeon with four jobs running. The three marked * were measured on a slower machine beside the generator's matching player, two of each at once for three rounds, and converted: greedy 138.4 µs against 137.3 (44 on the old machine), best 3 401.7 against 395.8 (136). Three ahead was first timed over 30 races a round at 1,482, too low; over 80 races, two of each at once, it took 4,475 µs beside the student's 5/3 at 4,230 (1,626), which gives 1,720. [Every race](results/confirmation-340.csv), and [the student's greedy ones](results/confirmation-340-student.csv).

### The first confirmed from-scratch player

**About 4.2 core-hours of one-phase self-play from random weights, plus search, scores 30,049 ± 54.** That is 318 ± 63 above the generator's best player, whose network took about 22 core-hours, and 72 ± 62 below the student's. The network is [seed 642556484 of the one-phase recipe](#rows-and-columns-from-random-weights-in-one-phase) after 26,800 + 1,000 updates, [the weights](models/onephase-642556484-27800.bin). Settings were fixed from blocks 0–7, then run once on blocks 100–115, 4,096 races each ([every race](results/confirmation-340-onephase-search.csv)).

| search | points | over the generator's 5/3 (29,732) | over the student's three ahead (30,121) | Tetrises | Tetris rate | topped out | network evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| adaptive, price 0.002, two ahead | 29,844 ± 54 | +112 ± 65 | −277 ± 62 | 23.34 | 72.1% | 5.1% | 298 |
| adaptive, price 0.001, up to three ahead | 30,049 ± 54 | +318 ± 63 | −72 ± 62 | 23.53 | 72.6% | 5.1% | 767 |

- **The third piece adds 206 ± 58 here,** for 2.6 times the evaluations. Development races had it at +16 ± 85.
- **One seed.** It was chosen for being the better of two in greedy races. Four seeds of the recipe [spread by about 300 points](#rows-and-columns-from-random-weights-in-one-phase) without search; how they spread with it is not known.
- **Time per move isn't measured well yet:** the machine's speed was swinging too much. The student's three-ahead player makes 833 evaluations a move in 1.7 ms, so about 1.6 ms for this one, and roughly 0.6 ms for two ahead.
- **Its own pruner wasn't needed.** Best 3 with [its pruner](models/pruner/onephase-642556484-27800-medium.net) to 80% is +5 ± 127 against unpruned (512 races) and +126 ± 106 against run 1's pruner (1,024). The [two-ahead table](models/adaptive/onephase-642556484-27800-two-ahead.txt) is its own, the three-ahead one is the generator's. Both fits came from `tools/refit.sh`. [Pruner quality](results/onephase-pruner-screen.csv).

Development, blocks 0–7, 2,048 races each ([every race](results/onephase-search-4h.csv)):

| search | points | Tetris rate | topped out |
|---|---:|---:|---:|
| greedy | 27,062 ± 100 | 65.0% | 13.6% |
| best 3 | 29,285 ± 78 | 70.4% | 8.1% |
| adaptive 0.002, two ahead | 29,810 ± 79 | 71.9% | 4.9% |
| adaptive 0.001, three ahead | 29,826 ± 82 | 72.0% | 5.1% |

### What topping out costs

Both networks at 5/3, on the same 4,096 races. A race that ends with pieces left is charged those pieces at the average rate of races that finish, 89.5 points a piece for the student and 88.3 for the generator. Losses are averaged over all races.

| pieces placed when it topped out | student, share | student, points lost | generator, share | generator, points lost |
|---|---:|---:|---:|---:|
| under 100 | 0.20% | 48 | 0.24% | 58 |
| 100–199 | 0.81% | 134 | 0.42% | 67 |
| 200–289 | 0.68% | 56 | 0.78% | 61 |
| 290–319 | 0.66% | 21 | 0.34% | 10 |
| 320–340 | 3.34% | 19 | 1.81% | 5 |
| all | 5.7% | 278 | 3.6% | 201 |

The late deaths cost the student about 19 points a race and may be gambles worth taking. Never topping out would be worth about 280 points at most, and only if the safer play cost nothing. The student's extra cost over the generator is about 80, mostly from 33 deaths against 17 between pieces 100 and 199, too few to be sure of.

### Refitting the pruner and the dial to the student

`tools/refit.sh` fits both to the student's own values in about 35 minutes. That gives [its pruner](models/pruner/student-medium.net) and [its search table](models/adaptive/student-two-ahead.txt). Development races on blocks 4–7, 1,024 per player:

| search | generator | student, run 1's pruner | student, its own | own, over generator |
|---|---:|---:|---:|---:|
| greedy | 27,031 ± 136 | | 27,570 ± 133 | +539 ± 169 |
| best 3 | 28,824 ± 118 | 29,084 ± 126 | 29,052 ± 133 | +228 ± 148 |
| 5/3 | 29,622 ± 111 | 29,871 ± 110 | 29,952 ± 104 | +329 ± 126 |
| adaptive, 0.004 | 29,615 ± 109 | | 29,933 ± 105 | +318 ± 123 |

- **The new pruner makes no measurable difference:** +81 ± 113 at 5/3 and −32 ± 117 at best 3 over run 1's. A pruner can be borrowed between networks this similar, but [not always](#pruning-the-searchs-replies).
- Pruning costs the student nothing measurable either: best 3 is −132 ± 108 against unpruned best 3 (29,184 ± 121), in a fifth of the time.
- [Every race](results/student-search.csv), [pruner quality on held-out boards](results/student-pruner-screen.csv).


### Averaged from-scratch networks, with search

**One of two averaged networks is now the [best confirmed player](#best-player-at-340-pieces-confirmed), and the other trails.** Both had 27,800 updates at a constant rate from random weights, kept as a running average over about 1,000 updates in place of the decayed finish ([from another session](models/)). 2,048 races each on blocks 0–7. Differences are paired, in points of max, and ± is race luck only.

| Network | Search | % of max | Tetris rate | Topped out | Against 642556484, decayed |
|---|---|---:|---:|---:|---:|
| 1717972484, averaged | .002, two ahead | 72.41 ± 0.22 | 71.6% | 8.2% | −0.66 ± 0.24 |
| 2469936583, averaged | .002, two ahead | 73.76 ± 0.18 | 72.5% | 4.3% | +0.70 ± 0.22 |
| 2469936583, averaged | .001, three ahead | 74.28 ± 0.19 | 73.0% | 3.5% | +1.18 ± 0.23 |

- The last row is also +0.48 ± 0.22 over the student's record settings on the same races. It is the better of two seeds, picked on these races.
- **Confirmed on fresh races, planned beforehand and run once** (4,096 on blocks 100–115, 22 December): 74.36 ± 0.13% of max (30,338 ± 55), Tetris rate 73.2%, topped out 4.3%.
  - Main test, against the student's record (73.83%): **+0.53 ± 0.16**.
  - Second test, against the decayed from-scratch player (73.65%): **+0.71 ± 0.16**.
  - Settings: `onephase-2469936583-27800-avg1000`, adaptive search at .001 up to three ahead, `models/adaptive/run1-three-ahead.txt`, pruner `models/pruner/five-642556484-8200-medium.net` at `PRUNE=99,.8`. [Every race](results/confirmation-340-averaged.csv).
- **This doesn't show that averaging beats decay.** The two average +0.02 ± 0.19 against the decayed network, which is a third seed. The seeds come in the same order [without search and with decay](#rows-and-columns-from-random-weights-in-one-phase), so much of the gap is the seed.
- Both settings were fixed beforehand, and only the better network went on to the second.
- Each uses a pruner made for [its well side](#pruning-the-searchs-replies): today's for the left (4.9% of best replies lost), the 5x network's for the right (4.8%). The search tables are the confirmed player's. [Every race](results/averaged-search-races.csv).
- **The best player's borrowed pruner is nearly as good as its own.** On 60,000 held-out boards of its own games, at 80%, the borrowed one loses 4.9% of best replies and keeps 1.87. Its own, fitted by the same recipe, loses 4.6% and keeps 1.80. Twice the labels and fitting time give 3.9% and 1.72. A pruner for the wrong side loses 18.8%. None has been raced, and one fit of each doesn't say how much is luck. [Every rule](results/averaged-pruner-screen.csv).

## Races of 100 pieces

**At 100 pieces the best player makes 6.57 of 10 possible Tetrises with search, or 6.99 if the last piece is always a known I. In 49,152 games with either deal, nobody made 10.** [Training for this length](#training-for-100-pieces) takes those to 6.66 and 7.13, with the first two tens. These are facts for deciding whether 100 pieces should be the standard race.

Each player had 4,096 games from an empty board on the same deals (the first 100 pieces of blocks 0–15). Best is [taught seed 1](models/taught/five-pair-1-24000-avg3000.bin), previous is the [old record player](models/onephase-2469936583-27800-avg1000.bin) and small has [13,342 weights](results/size/xs-1103189712-16000.bin). All were trained for 340 pieces and NES score. Search is up to three ahead at the 340-piece settings: price .00115 for best and .001 for the others, one table and one pruner. [Every game](results/hundred.csv.gz), with the piece number of each Tetris.

| Search | Last piece | Player | Tetrises | NES score, % of max | Topped out | Tetris rate |
|---|---|---|---:|---:|---:|---:|
| Three ahead | Even odds | best | 6.57 ± 0.02 | 69.5 | 2.6% | 75.1% |
| | | previous | 6.48 ± 0.02 | 68.8 | 3.6% | 74.4% |
| | | small | 6.32 ± 0.02 | 67.3 | 3.4% | 72.3% |
| | A known I | best | 6.99 ± 0.02 | 73.8 | 1.5% | 76.7% |
| | | previous | 6.90 ± 0.02 | 73.0 | 2.5% | 75.7% |
| | | small | 6.73 ± 0.02 | 71.6 | 3.1% | 73.8% |
| None | Even odds | best | 6.10 ± 0.02 | 65.3 | 7.6% | 71.5% |
| | | previous | 5.89 ± 0.03 | 63.4 | 9.9% | 69.4% |
| | | small | 5.55 ± 0.03 | 60.5 | 9.5% | 65.3% |
| | A known I | best | 6.46 ± 0.02 | 69.0 | 5.1% | 72.3% |
| | | previous | 6.25 ± 0.03 | 67.3 | 7.1% | 70.1% |
| | | small | 5.91 ± 0.03 | 64.3 | 8.4% | 66.4% |

Games out of 4,096 with each number of Tetrises:

| Search | Last piece | Player | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Three ahead | Even odds | best | 4 | 15 | 25 | 66 | 216 | 488 | 933 | 1,235 | 933 | 181 | 0 |
| | | previous | 6 | 13 | 31 | 95 | 217 | 490 | 983 | 1,253 | 869 | 139 | 0 |
| | | small | 7 | 13 | 33 | 110 | 256 | 606 | 966 | 1,324 | 691 | 90 | 0 |
| | A known I | best | 4 | 9 | 25 | 38 | 114 | 347 | 711 | 1,202 | 1,211 | 435 | 0 |
| | | previous | 4 | 13 | 26 | 50 | 142 | 347 | 727 | 1,256 | 1,191 | 340 | 0 |
| | | small | 7 | 12 | 22 | 71 | 148 | 412 | 832 | 1,296 | 1,086 | 210 | 0 |
| None | Even odds | best | 10 | 35 | 66 | 127 | 357 | 627 | 1,041 | 1,105 | 652 | 76 | 0 |
| | | previous | 21 | 41 | 92 | 174 | 403 | 711 | 1,009 | 1,069 | 517 | 59 | 0 |
| | | small | 27 | 69 | 121 | 251 | 483 | 800 | 1,070 | 928 | 324 | 23 | 0 |
| | A known I | best | 9 | 30 | 47 | 107 | 242 | 505 | 876 | 1,171 | 923 | 186 | 0 |
| | | previous | 20 | 34 | 80 | 134 | 283 | 575 | 869 | 1,146 | 822 | 133 | 0 |
| | | small | 26 | 59 | 99 | 193 | 363 | 649 | 986 | 1,085 | 571 | 65 | 0 |

- **Ten needs the deal as well as the player.** All 400 cells must go in Tetrises, so the last piece has to be an I, with at least 10 I pieces and an even number of T. That is 282 of these deals (6.9%), and 2,004 (48.9%) when the last piece is always an I. It's necessary, not sufficient. On those deals best with search made 9 in 32 and 236 games.
- **What the player knows about the last I** (`-DLASTI=1`): with one piece left, a board is worth its best I landing. Before that the network still expects an even deal, though search that reaches the last piece deals it as an I. A player trained for this game should do at least as well. Without search, working out the last two pieces exactly adds only 0.02 to 0.03 Tetrises.
- **Luck.** [The luck tool](#taking-the-luck-out), with best as the judge, saves about 7 times the races in a paired comparison with search and 5 to 6 times without, on Tetrises. With luck out and even odds, best leads previous by 0.082 ± 0.008 and small by 0.229 ± 0.008 with search, and by 0.210 ± 0.011 and 0.566 ± 0.012 without.

**Ties.** A first tie-break is "whoever made their last Tetris earlier wins". The second goes back to the Tetris before when those are level, and so on. % of games, even odds / known I:

| Search | Deals | Players | Level on Tetrises | Drawn after the first rule | Drawn after the second |
|---|---|---|---:|---:|---:|
| Three ahead | Same | best, previous | 34.7 / 32.8 | 21.2 / 20.4 | 6.0 / 4.7 |
| | | best, small | 31.6 / 30.1 | 18.7 / 16.9 | 3.3 / 2.4 |
| | | previous, small | 34.3 / 31.9 | 19.8 / 18.4 | 3.7 / 3.1 |
| | Different | any two | 21–22 / 22–23 | 1.2 / 6.4–6.8 | 0.0 / 0.0 |
| None | Same | best, previous | 26.2 / 25.7 | 13.7 / 12.4 | 1.5 / 1.0 |
| | | best, small | 24.0 / 24.0 | 11.8 / 11.0 | 1.2 / 0.9 |
| | | previous, small | 24.2 / 22.7 | 12.0 / 10.5 | 1.1 / 0.7 |
| | Different | any two | 18–20 / 18–20 | 0.9–1.0 / 4.2–4.8 | 0.0 / 0.0 |

- **On the same deal the first rule settles only 38 to 54% of the ties,** as both players often finish on the same I. A known last I makes that common on different deals too: about half of all games then end on a Tetris.
- **Stronger players draw more.** What the second rule leaves are games where both made every Tetris on the same pieces, so no rule about when Tetrises came can split them.
- **Small leads win games.** Under the second rule, with search and even odds, best beats previous in 49.7% of games and loses 44.3%, on a lead of 0.09 Tetrises. Against small it's 56.6% and 40.1%.

### Training for 100 pieces

**Practising on 100-piece games adds 0.07 Tetrises a race with search, over the same training on 340-piece games. Two games made the first perfect tens, both with a known last I.**

Four runs carried on from [taught seed 1](models/taught/five-pair-1-24000-avg3000.bin) for 6,000 updates at a rate of .0001, paid for Tetrises only: two on even deals of 100 pieces and two on deals whose last piece is an I that the player knows about ([networks](models/hundred)). The control is the [same training on 340-piece games](models/taught/tetris-only-1-6000-avg3000.bin), from the same start, at the same rate, for as long; there is one such run. Its [24,000-update network](models/taught/tetris-only-1-24000-avg3000.bin) has had four times the training. All play their running average over 3,000 updates. The start was paid for NES score, so it plays for NES score. Each had 4,096 games on blocks 16–31, not used for this question before, with the search settings above. [Every game](results/hundred-trained.csv.gz).

| Search | Last piece | Player | Tetrises | NES score, % of max | Topped out | Made 9 | Made 10 |
|---|---|---|---:|---:|---:|---:|---:|
| Three ahead | Even odds | even, run 1 / run 2 | 6.67 / 6.66 | 69.0 / 69.0 | 17.7 / 17.2% | 5.9 / 6.2% | 0 |
| | | known I, run 1 / run 2 | 6.64 / 6.65 | 68.9 / 69.0 | 15.0 / 14.8% | 6.1 / 5.9% | 0 |
| | | 340-piece games, 6,000 / 24,000 | 6.62 / 6.64 | 68.7 / 68.8 | 13.2 / 12.8% | 5.1 / 5.4% | 0 |
| | | start | 6.57 | 69.4 | 3.6% | 4.8% | 0 |
| | A known I | even, run 1 / run 2 | 7.11 / 7.09 | 73.4 / 73.3 | 7.8 / 8.4% | 13.1 / 12.6% | 1 / 0 |
| | | known I, run 1 / run 2 | **7.12 / 7.14** | 73.7 / 73.9 | 6.1 / 5.9% | 13.2 / 13.4% | 1 / 0 |
| | | 340-piece games, 6,000 / 24,000 | 7.06 / 7.06 | 73.1 / 73.1 | 6.6 / 6.8% | 11.2 / 11.6% | 0 |
| | | start | 7.00 | 73.8 | 2.2% | 10.5% | 0 |
| None | Even odds | even, run 1 / run 2 | 6.28 / 6.31 | 65.6 / 65.9 | 22.9 / 21.4% | 3.4 / 3.8% | 0 |
| | | known I, run 1 / run 2 | 6.27 / 6.24 | 65.6 / 65.3 | 16.3 / 15.6% | 3.1 / 3.0% | 0 |
| | | 340-piece games, 6,000 / 24,000 | 6.12 / 6.18 | 64.3 / 64.6 | 16.4 / 21.6% | 2.7 / 2.6% | 0 |
| | | start | 6.09 | 65.1 | 9.1% | 2.4% | 0 |
| | A known I | even, run 1 / run 2 | 6.67 / 6.69 | 69.4 / 69.7 | 14.7 / 14.3% | 8.0 / 8.3% | 0 |
| | | known I, run 1 / run 2 | 6.74 / 6.73 | 70.3 / 70.2 | 11.3 / 10.4% | 8.6 / 8.6% | 0 |
| | | 340-piece games, 6,000 / 24,000 | 6.47 / 6.53 | 67.8 / 68.1 | 12.9 / 15.9% | 5.3 / 6.1% | 0 |
| | | start | 6.44 | 68.8 | 6.1% | 5.5% | 0 |

Each average has an error of about ± 0.02. Paired differences in Tetrises a race, each pair of runs averaged race by race:

| Deals and trained pair | Less | Search | Search, luck out | No search | No search, luck out |
|---|---|---:|---:|---:|---:|
| Even odds, even pair | 340-piece games, 6,000 | +0.05 ± 0.02 | **+0.073 ± 0.007** | +0.18 ± 0.02 | +0.153 ± 0.010 |
| | 340-piece games, 24,000 | +0.03 ± 0.02 | +0.052 ± 0.007 | +0.12 ± 0.02 | +0.106 ± 0.009 |
| | start | +0.09 ± 0.02 | +0.091 ± 0.007 | +0.21 ± 0.02 | +0.176 ± 0.009 |
| A known I, known-I pair | 340-piece games, 6,000 | **+0.08 ± 0.02** | | +0.27 ± 0.03 | |
| | 340-piece games, 24,000 | +0.07 ± 0.02 | | +0.21 ± 0.03 | |
| | start | +0.13 ± 0.02 | | +0.30 ± 0.03 | |
| | even pair | +0.03 ± 0.01 | | +0.06 ± 0.02 | |

- **What was fixed beforehand:** the two bold differences, but not how long the 340-piece run should be. The 6,000-update network was chosen, to match, after seeing races without search and before any with it. The gains hold against either. The luck of each player averaged within 1.3 standard errors of 0. Luck isn't taken out of known-I deals, as their last piece isn't dealt evenly.
- **Search makes up about half or more of the gain,** as it sees some of the end coming by itself.
- **The errors are for the deals, not the training.** The two runs of each pair are within 0.03 of each other, but the 340-piece side has one run, and all share one start.
- **More games top out,** as these players take risks for a Tetris that a player paid for every line wouldn't. On NES score the even pair is a little behind the start with search, 69.0 against 69.4% of max.
- **The first tens.** One game each by a known-I run and an even run, in 28,672 searched games with a known I. Both deals had 17 I pieces and an even number of T. That's 1 in about 14,000, too few to rank players by.
- **Ties, with search:** two runs of the same training draw on Tetrises in 64–66% of games on the same deal, and 42–49% are still drawn under the second rule. Against the 340-piece network it's 40–43%, and 11–15% under the second rule. On different deals it's 21% (even odds) and 23% (known I), then 1.2% and 8–12% after the first rule, and none after the second.

### Deals where ten is always possible by count

**Guaranteeing at least 10 I pieces, a known last I and an even number of T adds only 0.07 Tetrises for the best player, and nobody made ten in 40,960 such games.** The guarantee rules out hopeless deals, but the players aren't told of it, and a perfect game is still very hard.

These deals (`-DLASTI=1 -DPROMISE=10`) are spread as ordinary ones with the rest thrown away. Each player had 4,096 of them, on the seeds of blocks 0–15. Those give different pieces from the deals above, so a comparison across tables isn't paired. The known-I networks play for Tetrises only and the others for NES score, as each was trained. The games are in [the same file](results/hundred.csv.gz) as the first table's.

| Search | Player | Tetrises | NES score, % of max | Topped out | 7 | 8 | 9 | 10 |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Three ahead | known I, run 1 / run 2 | **7.20 / 7.21** | 72.0 / 72.1 | 6.1 / 5.4% | 28.6 / 28.4% | 33.1 / 33.5% | 14.1 / 14.3% | 0 |
| | best | 7.06 | 74.4 | 1.7% | 30.1% | 31.0% | 10.7% | 0 |
| | previous | 7.01 | 74.0 | 2.0% | 32.5% | 29.8% | 8.6% | 0 |
| | small | 6.83 | 72.4 | 2.6% | 34.4% | 27.3% | 5.3% | 0 |
| None | known I, run 1 / run 2 | 6.80 / 6.80 | 68.0 / 68.0 | 9.8 / 9.8% | 28.0 / 27.4% | 28.9 / 28.4% | 9.0 / 9.2% | 0 |
| | best | 6.55 | 69.8 | 5.2% | 28.7% | 24.7% | 4.9% | 0 |
| | previous | 6.34 | 68.0 | 6.7% | 29.5% | 20.8% | 3.5% | 0 |
| | small | 6.01 | 65.2 | 8.1% | 27.7% | 15.2% | 1.6% | 0 |

- Averages have errors of 0.02 to 0.03. The known-I pair leads best by 0.14 ± 0.02 with search and 0.25 ± 0.03 without.
- **Spread:** with search a game's Tetrises have a standard deviation of 1.3 to 1.4, against 1.4 to 1.5 on ordinary known-I deals.
- **Ties hardly change.** With search, best and previous are level on Tetrises in 32.9% of games on the same deal, 19.1% are drawn after the first rule and 4.2% after the second. On different deals it's 24%, 7% and none.

### What share of deals allow ten Tetrises

**If every piece were known in advance, about 2.5% of ordinary 100-piece deals would allow ten Tetrises: 17 to 18% when the last piece is an I, and 35 to 37% when there are also at least 10 I and an even number of T. Barring S and Z from piece 99 as well takes that to 50 to 53%.** The best players never made ten in 40,960 games on the third kind, so the deals aren't what stops them.

| Deal | Deals | Ruled out by counting | Ruled out from the end | Solved | Open | At least | At most | With sampling error (95%) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Any | 40,000 | 38,434 | 540 | 981 | 45 | 2.45% | 2.56% | 2.3–2.7% |
| Last piece I | 4,000 | 2,930 | 362 | 678 | 30 | 16.9% | 17.7% | 15.8–18.9% |
| Also 10 or more I, even T | 4,000 | 1,760 | 772 | 1,402 | 66 | 35.0% | 36.7% | 33.6–38.2% |
| Also no S or Z at piece 99 | 4,000 | 1,699 | 182 | 2,016 | 103 | 50.4% | 53.0% | 48.9–54.5% |

All 400 cells have to go in ten four-line clears. The board is empty at the end, and it may never be over 15 rows after a landing.

- **More search has nearly stopped helping.** For the third kind the solved share was 26.1% keeping 100 boards a step, 32.7% at 500, 34.6% at 3,000 and 35.0% at 20,000. For the fourth it was 37.5, 47.5, 49.9 and 50.4%. At 100,000, one of the first 35 open deals was solved before I stopped it. So the truth is probably nearer the lower figure.
- **S or Z at piece 99 makes ten impossible,** by proof: no board left for it can be finished, with real turning and sliding.
- **More I pieces help a lot.** For the third kind it's 5 to 6% with 10 or 11 I, 34 to 36% with 14 or 15, and 61 to 62% with 20 or 21.
- **Counting rules out most deals.** T has to be even, because on a chessboard colouring only T covers three squares of one colour. The last piece has to be an I. And at every point there must have been enough I for the Tetrises that the height limit already forces.
- **The rest are ruled out from the end.** Every board from which the last pieces could still finish is listed backwards. When the list runs out, the deal is impossible.

**Checks.** Every solution was replayed by the game's own rules. The landings agree with the game's on 200,000 random boards. A separately written solver, [`tools/tens.cpp`](tools/tens.cpp), set to the 15-row limit and 10,000 boards a step, solved **none of 582 deals ruled out above**, and 163 of 180 that had been solved ([its results](results/tens/check.csv)).

[Shares by effort](results/tens/share.csv), [every deal not ruled out by counting, with its solution](results/tens/deals.csv.gz). [`tools/tenshare.cpp`](tools/tenshare.cpp), [`tools/tenscheck.c`](tools/tenscheck.c), [`tools/tenshare.py`](tools/tenshare.py). [`tools/tenfinish.cpp`](tools/tenfinish.cpp) is the other side, for a player that doesn't know what's coming: with the last piece a known I, the best board has a 14.3% chance of finishing with 2 pieces left, 8.2% with 3 and 6.1% with 4. That agrees with [`tools/finish.cpp`](tools/finish.cpp).

### What share of deals allow ten, with the kinder ending

![Share of piece sequences with a perfect ten found, by boards looked at](results/tens/guided.png)

**If the first 97 pieces were known in advance, at least 73.3 ± 0.7% of deals would let some play reach a board that can still make ten Tetrises, and at most 80.9%.** That's any random 97 pieces, followed by the kinder ending and a last I. The perfect-ten player, who doesn't know what's coming, gets that far in 1.1% of deals and makes ten in [0.53%](#how-kind-is-a-deal-the-chance-of-ten-from-the-pieces-alone).

| 4,000 deals | Share |
|---|---:|
| A board that can still make ten found | 73.3% |
| Not settled | 7.6% |
| Proved impossible by counting: too few I pieces, or too late | 18.2% |
| Proved impossible by working back from the end, or by looking at everything | 0.9% |

| I pieces in the first 97 | Found | Not settled | Proved impossible |
|---:|---:|---:|---:|
| 8 or fewer | 8% | 10% | 83% |
| 9–10 | 37% | 16% | 48% |
| 11–12 | 64% | 9% | 26% |
| 13–14 | 80% | 8% | 12% |
| 15–16 | 87% | 6% | 7% |
| 17–18 | 94% | 3% | 3% |
| 19 or more | 98% | 2% | 1% |

**How it was searched.** The first search always opens the board that the [perfect-ten player](#playing-for-a-perfect-ten) gives the best chance of ten, wherever it is in the game. Its chance knows nothing of the pieces to come. Equal boards are opened once. A board is dropped if the pieces left can't fit the count: enough I at the right times, and enough T to balance a chessboard colouring.

| Boards looked at for each deal | 10,000 | 30,000 | 100,000 | 300,000 | 1 million |
|---|---:|---:|---:|---:|---:|
| First 97 pieces, kinder ending | 30.6% | 44.5% | 51.4% | 55.0% | 58.0% |
| All 100 fixed, the last an I | 6.4% | 10.7% | 12.6% | 13.2% | 13.9% |

- **The player's guide alone finds 58%, and was still climbing.** The [earlier wide search](#what-share-of-deals-allow-ten-tetrises), which keeps the tidiest 1,000 boards after each piece, then solved 600 of the 925 left over, in about a second each. Keeping 10,000 added only 10 of the last 316. So the truth is probably nearer 73% than 81%.
- **Still possible isn't certain.** On 400 deals the player's search went on for the best such board, up to a million boards. It found one in 233. The kinder ending makes ten for certain from 68 of those, three times in four from 2, half the time from 154 and one time in four from 9. Counting the rest as nothing, that is a ten in at least 37% of all deals for someone who knows the 97 pieces and not the last three. With an odd number of T among the 97, no board gave better than half.
- **All 100 fixed, on the same 4,000 deals as before:** the player's guide found 573, 14.3%, with up to 3 million boards. One of them is a deal the wide search had left open, so the bracket there goes from 16.9–17.7% to 17.0–17.7%. It missed 106 that the wide search had. The 29 left are still open after 20 million boards each.
- **For speed the two are about level at first, and the wide one is better for more.** On 400 deals, with the same lists from the end: 46 solved in 9 seconds with the player and 6 with the wide search, then 61 in 31 seconds against 68 in 47.

**Checks.** Every ten found was replayed by the game's own rules, by [`src/tensettled.c`](src/tensettled.c): each landing is a legal one, only four lines clear at once, and the last board has a chance of ten above zero by adding up every ending. No deal solved here was among those proved impossible before.

[Every settled deal with its moves](results/tens/settled.csv.gz), [the best boards](results/tens/settled-best.csv), [share by budget](results/tens/guided.csv). The search is [`tools/tenshare.cpp`](tools/tenshare.cpp) built with `-DGUIDE` and [`src/tenguide.c`](src/tenguide.c).

### Playing for a perfect ten

**A player trained only for this makes ten Tetrises in 100 pieces in 1 game in 1,400 with search, when the last piece is a known I. With a kinder ending that is 1 in 116.** The best players trained for the most Tetrises made 2 in 28,672 with a known I.

| 100 pieces, chance of ten | Games | Last piece a known I | × 12.25, with the kinder ending | Tens made |
|---|---:|---:|---:|---:|
| **18,000 updates, search** | 40,000 | **0.070 ± 0.002%** | **0.86 ± 0.03%**, 1 in 116 | 24 |
| 6,000 updates, search | 10,000 | 0.064 ± 0.004% | 0.78 ± 0.05%, 1 in 128 | 7 |
| 18,000 updates, no search | 400,000 | 0.0432 ± 0.0005% | 0.530 ± 0.006%, 1 in 189 | 182 |
| 6,000 updates, no search | 400,000 | 0.0387 ± 0.0005% | 0.474 ± 0.007%, 1 in 211 | 158 |

These games were used for nothing else. The players had the same deals, starting from the same first game. Each game counts with its exact chance of a ten once that's known, which has far less noise than counting tens. Search gives the best four landings a look one piece further, for about 26 times the time a game.

- **The kinder ending is a proposal, not part of any game yet.** It removes six piece types that don't work from the last and second-last pieces, and three from the third-last. The known last I already does the first of those. The other two multiply every live board's chance by the same 7 × 7/4 = 12.25, so the ending never changes the best move, and one player serves both games. The last column is that sum, not games played with the ending.
- **What has to hold for it, checked exactly:** on all 603 live boards with 2 pieces left one type works, and with 3 left at most four do. That's with up to three Tetrises still to make.
- **The game:** clearing one, two or three lines loses at once, since every one of the 400 cells is needed. A board's value is its chance of ten. With one Tetris to make, at most ten pieces from the end, that chance comes from [an exact table](tools/finishall.cpp) and no network is asked. From an empty board with ten pieces left, the last a known I, it's 2.09%.
- **Training:** from the [known-I networks](models/hundred), with half the games starting at 100 pieces and the rest from an empty board with 20 to 90. The first 6,000 updates were at .001, and 12,000 more fell to .00005. A shorter trace, .5 for .875, was a little better: +0.004 ± 0.001 points over two runs each.
- **The network was picked from 12**, four runs with three networks each, on 20,000 [other games](results/ten-development.csv).
- **It was still improving slowly.** Without search, one line of training on 40,000 development games went 0.032, 0.037, 0.041, 0.042, 0.046 and 0.048%, at 3,000 to 18,000 updates, each ± 0.0015. Those are the picking games, so the last is flattered.
- **Where a ten is lost, with search:** 14% of games with 60 or more pieces left, 28% with 40–59, 21% with 20–39, 7% with 11–19 and 27% in the last ten, or on reaching them. The other 4% still have a chance at their first exact value.

[Every live game](results/ten.csv.gz), [where the others were lost](results/ten-lost.csv), [the networks](models/hundred). `make test-ten` makes the table (about 7 minutes on 4 cores) and checks it against play. The code is [`src/ten.h`](src/ten.h) and [`src/tenplay.c`](src/tenplay.c).

### One network that knows the ending

**Taught the last ten pieces as well, the perfect-ten network makes 0.49% on its own, up from 0.36%. With the last Tetris solved exactly, which takes no table, it makes 0.51%, no better than the old network's 0.52%.** Its gain there is that its draws and its chance make sense with 9 and 10 to come, where the old one was blind.

| Luck 0, the game's own ending, 400,000 fresh games | Old network | New network | New less old, same games |
|---|---:|---:|---:|
| On its own, exact only in the last three pieces | 0.361 ± 0.007% | 0.486 ± 0.008% | +0.125 ± 0.010 |
| **Exact from 8 to come, solved on the spot** | 0.524 ± 0.006% | **0.508 ± 0.006%** | -0.016 ± 0.009 |
| Exact from 10 to come, by the table | 0.533 ± 0.006% | 0.508 ± 0.006% | -0.025 ± 0.009 |

- **It didn't pass the mark set for it,** 0.52% on its own and nothing lost with the table. It went to the app all the same, because the app always has the solver.
- **The two pull against each other.** The network has 51,898 weights, and the more closely it learns the ending the more it moves elsewhere. Pushed hardest it fits held-out late boards with half the error of a separate small network, and makes 0.44 to 0.46% on its own. The one kept had a last stage with the late boards counting for less.
- **Solving beats storing.** With one Tetris to make, no row can clear before the last I. So some column stays empty and every gap beside it must be a multiple of four cells. That drops nearly every hopeless board without a search. A board with 8 to come takes 20 ms in plain JavaScript ([`tensolve.js`](tools/tensolve.js)), and matches the table on about 900 boards.
- **The table could be small, but isn't needed.** 240 MB is its working form. Live boards only, sorted, with a byte a chance, it's [about 12 MB](results/tens/table-sizes.csv) to download for 5 to 10 to come, and 55 KB for the layer with 9 to come. With this network that layer adds nothing.
- **Mirror images can't halve it.** S, Z and I don't turn in mirror-image ways. With 9 to come, 45% of boards differ from their mirror image by more than 4%.
- **Levels:** 1.3, 2.0, 4.2, 6.2, 14, 24, 39, 62, 72 and 90% for luck 1 to 10, as before within the errors.

[Every network played](results/tens/one-network.csv), [levels](results/tens/levels-one.csv), [the plan](PLAN.md#one-network-for-perfect-tens-to-the-last-piece-fixed-24-december-0639-utc-before-any-network-was-played). The network is [`ten-ending-1.bin`](models/hundred/ten-ending-1.bin), from [`src/endfit.c`](src/endfit.c) in three stages with `NEAR=1`: `TRAIN_RATE=.001` for 12,000 updates, then `SHARE=.7 TRAIN_RATE=.002` for 16,000, then `SHARE=.3 WEIGHT=.8 TRAIN_RATE=.001` for 16,000, each from the one before.

**A second version, the same day: 0.53% with the solver, and right with 9 and 10 to come.** Taught hard, the last pieces had cost it play elsewhere. So `ten-ending-2.bin` starts again from the old network and learns 9 and 10 to come first (a tenth of each batch), then all ten with a fifth of each batch.

| Luck 0, 800,000 games | Alone | Solver from 8 to come |
|---|---:|---:|
| First version | 0.492 ± 0.006% | 0.514 ± 0.004% |
| Only 9 and 10 to come | 0.353 ± 0.005% | 0.534 ± 0.004% |
| **Second version** | 0.464 ± 0.006% | **0.530 ± 0.005%** |

- On the same games it makes 0.016 ± 0.006 points more than the first with the solver, and 0.007 ± 0.008 more than the old network on the 400,000 both played. So the cost of knowing the ending is gone, and nothing more.
- An empty board with 10 to come is worth 25.60%. The old network said 3.6%, the first version 18.7%, this one 25.6%.
- The one that learned only 9 and 10 plays as well, but its chances with 8 or fewer to come are far off, where the app may need them before the solver is done.
- **The chance of the searching player** is fitted to it, and [`rate`](app-luck/README.md#warning-about-a-landing) says what a landing keeps, counted out where that's quick.

[`ten-ending-2.bin`](models/hundred/ten-ending-2.bin), by [`src/endfit.c`](src/endfit.c): `NINE=1 NEAR=1 SHARE=.1 WEIGHT=1 TRAIN_RATE=.0005` from the old network, seed 6, then `NINE=2 NEAR=1 SHARE=.2 WEIGHT=1.5 TRAIN_RATE=.0004` from that, seed 7, 12,000 updates each. It's the average of that one's 8,000, 10,000 and 12,000. All on the same late boards as before. [Levels](results/tens/levels-two.csv).

### A perfect-ten player that counts out the end

**Counting out the last nine pieces makes 16% more perfect tens with search, 1.05% against 0.91%, and 28% more without, 0.68% against 0.53%.** It's the largest step since search itself, and it takes no training. The same network, the same deals, luck 0 and the game's own ending.

| 100,000 games each | As before | Counting from 9 to come | Gain, same games |
|---|---:|---:|---:|
| With search | 0.906 ± 0.017% | **1.049 ± 0.010%** | +0.143 ± 0.015 |
| Without | 0.527 ± 0.013% | **0.678 ± 0.008%** | +0.150 ± 0.011 |

- **The trick is to see dead boards at once.** Each Tetris still to make needs an I standing in four rows that touch by then. Whatever the choice of rows and columns, every other empty area must be a multiple of four cells, because a piece lies within one. That takes about 40 times fewer boards for the same answers: no difference on 1,671 boards.
- **All landings are counted or none,** within 20,000 boards. In plain JavaScript that takes about 10 ms with 8 pieces left, the one in play included, typically 50 to 100 with 9 and 350 with 10. It's all of the positions at 8, nearly all at 9 and, with 10 left, about 40% of those with two Tetrises to make and 90% of those with three.
- **Little is left just before that.** With 10 to come after the landing, the searching player's choice loses 2.2 ± 0.4% of the chance on average and the network's 3.4 ± 0.5%, against the exact best of its eight favourites (400 positions). With 11 to come it's 0.9 ± 0.5 and 1.4 ± 0.6% (60 positions). [Each position](results/tens/counting-regret.csv).
- **The chance shown for this player is right.** Tested once on 100,000 new games, which made 1.046 ± 0.009% perfect tens. What was shown and what happened agree within 1.6% in every range of pieces to come, and 2 of 51 finer bands are off by more than three errors. Both show too much for a board that's nearly lost: 0.066% where 0.040% happened, with 66 to 85 to come, and 0.63% where 0.50% did, with 12 to 16. [By range](results/tens/chance-counting-bands.csv), [near the end](results/tens/chance-counting-near.csv).
- **On a slow phone the count can take seconds** with 10 pieces left, and there it's given up on half the positions. [Times, and what the player does then](app-luck/README.md#warning-about-a-landing).
- **"As before"** is `ten-ending-2.bin`, exact with one Tetris to make from 8 to come.

[By quarter](results/tens/counting-player.csv), [the plan](PLAN.md#a-perfect-ten-player-that-counts-out-the-end-fixed-24-december-1354-utc-before-any-test-game). Code: `COUNT` in [`src/tenplay.c`](src/tenplay.c), [`src/counted.h`](src/counted.h), [`src/tenregret.c`](src/tenregret.c), and `rate` in [`app-luck/ten-luck.js`](app-luck/ten-luck.js).

### Where the rest of the perfect tens are lost

**Not in one place, and only a little of it to the search. Looking a third piece ahead on near ties makes 5% more perfect tens, 1.102% against 1.046%.** That's from whole games, 100,000 deals played by both.

| The same 100,000 deals | Perfect tens | Time a move: typical | 1 in 10 takes over | 1 in 100 | Longest |
|---|---:|---:|---:|---:|---:|
| Counting player | 1.046 ± 0.009% | 1.3 ms | 1.9 ms | 4 ms | 0.38 s |
| **With a third piece ahead on near ties** | **1.102 ± 0.010%** | 2.3 ms | 15 ms | 46 ms | 0.40 s |
| Gain | **+0.056 ± 0.011** | | | | |

Times are for one server core in C, over 600 games. The longest moves are counts with 10 pieces left or fewer, the same for both. Before that the longest is 14 ms against 249. [By quarter](results/tens/third-piece.csv), [times](results/tens/third-piece-times.csv).

- **The chance shown for this player is right.** Tested once on 100,000 other games, which made 1.100 ± 0.010%. Every range of pieces to come is within 1.7%, and 2 of 50 finer bands are off by more than three errors, both showing too much for a board that's nearly lost. [By range](results/tens/chance-third-piece-bands.csv), [near the end](results/tens/chance-third-piece-near.csv).
- **A slow phone needs a time limit.** In plain JavaScript slowed 6 times, a move typically takes 0.8 s, but 1 in 8 takes over 3 s and the longest took 9.6. Stopping at 3 s, the count at the end included, costs about 3.1 ± 0.7% of the perfect tens there, and leaves it about 2% ahead of the counting player without a limit, or 4% with the same one. A fast computer loses nothing. [The tables](app-luck/README.md#the-best-players-landing).

**Where it gains,** move by move, from 19,576 positions. It added up to 5.4 ± 1.4% before the games were played:

| Pieces to come | A third piece ahead changes | and gains, % of all tens | A wider search gains |
|---|---:|---:|---:|
| 50 to 100 | 4.4% of moves | 3.4 ± 1.3 | 2.4 ± 1.1 |
| 25 to 49 | 2.8% | 1.0 ± 0.4 | 0.8 ± 0.4 |
| 12 to 24 | 3.5% | 1.1 ± 0.2 | 0.3 ± 0.1 |
| **All** | | **5.4 ± 1.4** | 3.4 ± 1.1 |

- **How:** 19,576 positions from the counting player's games. Where a stronger search chose differently, both choices were played on 100 times by today's player with the same pieces.
- **A few lucky boards don't decide it:** the ten largest moves hold 41% of the variance over all three stretches. In single stretches it's 40 to 63%.
- **Stronger with more time, not shown to be a better use of it.** The new player takes 5.7 ms a move on average against 1.8. What today's search would make of 5.7 ms hasn't been measured. The nearest is on the positions, where the wider search and the full third piece take about the same time, some 40 ms: 3.4 ± 1.1 against 5.4 ± 1.4% more tens, too close to call.
- **The gain sits in near ties.** Looking further only at landings within 3% of the best keeps it all, 5.4 ± 1.2, for 3 ms a move instead of 35. [By width](results/tens/more-search-widths.csv).
- **Perfect choices would now add about 20 to 35%, not double, by a rough estimate on paper.** Where two searches disagreed, the playouts put a landing's error at 4 to 5% after looking two pieces ahead, against 9% for the network alone. With made-up errors of that size on the same positions, perfect choices from 12 to come on gain 20 to 35%, and with 9% they gain 95%, as the section below found. Choices where the searches disagree may not be typical, so take it as a guide. [By size of error and noise](results/tens/playout-choices-on-paper.csv).
- **It's a floor for what's lost.** Moves that every one of these searches gets wrong don't show. The section below puts perfect choices at about twice as many tens, by a model of the errors.

[By stretch](results/tens/more-search.csv), [the plan](PLAN.md#where-the-rest-of-the-perfect-tens-are-lost-fixed-24-december-1630-utc-before-any-position-was-scored). Code: `DEEP` in [`src/tenplay.c`](src/tenplay.c), [`src/tenmore.c`](src/tenmore.c), [`tools/tenmore.py`](tools/tenmore.py), [`tools/tenpaper.py`](tools/tenpaper.py).

### Could cheap playouts choose better still?

**Perhaps: many short ones, about 9% more tens on paper. Not tried in games.** Where searches had disagreed, a judge had already played each choice on 100 times. Playouts by the network alone, with no search, were asked to foresee what it said, beyond what looking three pieces ahead sees.

| Playouts of each near tie | Their weight beside the search | They'd gain, on paper, % of all tens |
|---|---:|---:|
| **6 pieces, 24 times** | 0.65 ± 0.11 | **8.9 (3.8 to 15.7)** |
| 12 pieces, 12 times | 0.21 ± 0.12 | 2.8 (0 to 10.5) |
| To 10 to come, 4 times | 0.00 ± 0.02 | 0 (0 to 0.6) |
| 12 pieces, 200 times | 0.64 ± 0.15 | 11.0 (2.6 to 20.7) |
| To 10 to come, 200 times | 0.25 ± 0.08 | 4.1 (0.7 to 9.4) |

- **The first three take the same time,** about 105 ms here for the usual two or three near ties, which would be 3 s in plain JavaScript on a fast computer. The last two show what more time would give.
- **Going on to the end is mostly noise.** One full playout varies by half its answer even with the luck of the pieces taken out, one of six pieces by a tenth. [Noise and time](results/tens/cheap-playout-noise.csv).
- **A guide, not a gain:** 925 pairs of choices from 892 positions, the best of three kinds, and positions where searches had disagreed may not be typical. A phone would have time for about three playouts, not 24.

[Figures](results/tens/cheap-playouts.csv), [the plan](PLAN.md#could-cheap-playouts-choose-better-still-fixed-25-december-0429-utc-before-any-of-them-is-timed-or-played). Code: [`src/tenquick.c`](src/tenquick.c), [`tools/tenquick.py`](tools/tenquick.py).

### Perfect tens: how much is left to teach

**Perfect choices would make roughly twice as many tens, by one estimate. [Teaching it from playouts has gained nothing](#perfect-tens-teaching-it-from-playouts-gained-nothing) so far.** On 3,000 boards from the ten player's own games, up to four landings each were played on by the same player with a cheap search. The network's opinion of a landing is typically off by about 9% of the board's chance. Choosing without those errors would add 99 ± 11% more tens by one estimate. A second one saw only 4 ± 11%, but [it can hardly see a gain at all with this much noise](results/ten-headroom-check.csv). [The plan](PLAN.md#perfect-tens-is-there-anything-left-to-teach-fixed-23-december-2055-utc-before-any-of-its-numbers) set the bar at 20%.

| Pieces to come | What happens / what search says | Perfect choices add, % of all tens, by the size of the errors |
|---|---:|---:|
| 1-10 | 1.30 ± 0.04 | 12 ± 3 |
| 11-20 | 1.39 ± 0.02 | 10 ± 2 |
| 21-30 | 1.51 ± 0.01 | 14 ± 3 |
| 31-40 | 1.60 ± 0.01 | 8 ± 4 |
| 41-50 | 1.65 ± 0.01 | 16 ± 4 |
| 51-60 | 1.70 ± 0.01 | 14 ± 4 |
| 61-70 | 1.77 ± 0.01 | 12 ± 5 |
| 71-80 | 1.81 ± 0.01 | 9 ± 4 |
| 81-90 | 1.87 ± 0.01 | 5 ± 3 |
| 91-100 | 1.93 ± 0.01 | 0 ± 3 |

- **The two estimates, checked after seeing them disagree:** I gave the same boards made-up errors of a known size, with the real noise. When perfect choices would really add 97%, the second estimate (pick by half the playouts, score by the other half) shows 12 ± 11% and the first 96 ± 19%. When they'd add 31%, the first shows 38 ± 11%. So what was seen fits a gain near 100%, and hardly one of 31%. The plan's rule used the mean of the two, 51 ± 9%. That passes too, but it isn't a good estimate of anything.
- **The first estimate leans on a model:** bell-shaped errors, separate for each landing, of the same typical size on every board within ten pieces. If the errors sit on a few boards, the gain is different. With 91 to 100 pieces to come their estimated square came out below zero, so they count as none.
- **The player does better than its search says, by more the earlier it is:** 1.3 times at the end, 1.9 at the start. An error shared by all landings changes no choice.
- **Not counted:** later moves getting better too, and landings outside the best four.
- **This is a ceiling.** At 340 pieces, teaching from playouts got about a quarter of what perfect choices would have.

[By pieces to come](results/ten-headroom.csv), [the check](results/ten-headroom-check.csv). Code: [`src/tenheadroom.c`](src/tenheadroom.c), [`tools/ten_headroom.py`](tools/ten_headroom.py). Boards from 10,000 games, seeds 11,510,000 on, 3.5 million playouts.

### Perfect tens: teaching it from playouts gained nothing

**The fitted networks make fewer tens than today's, by 4.8 and 5.3 ± 2.6%, though their values are much nearer the playouts.** 60,000 boards from 40,000 games, about 206,000 landings, were played on, and four fits learned from them through the search. The two best on 3,000 boards they'd never seen played 100,000 development games each on the same deals as today's network, with the .1 ms search. [The final test](PLAN.md#perfect-tens-is-there-anything-left-to-teach-fixed-23-december-2055-utc-before-any-of-its-numbers) was not run: a network that's behind shouldn't use its 400,000 deals.

| Network | Chance of ten | Tens played | Against today's |
|---|---:|---:|---:|
| Today's | 0.0644% | 70 | |
| Best fit | 0.0613% | 67 | -4.8 ± 2.6% |
| Second | 0.0609% | 65 | -5.3 ± 2.6% |

- **Why it looked good:** the fits were picked by how much of the gaps between landings they miss, squared. That fell from .046 to .018. But today's chances are all too low, by 1.7 times on average, and multiplying them by 1.5 takes the misses to .024 without changing a move. **About four fifths of the improvement was scale.**
- **What it did to play:** with search, the best fit lands elsewhere on 4.3% of the checking boards. By the playouts those changes are worth -0.8 ± 2.0% of the board's chance, so nothing. Only 0.1% go to landings that had no label, so that isn't the reason.
- **The estimate of what's left to teach allowed for scale,** so this doesn't show it was wrong. It does show that a tenth of its playouts a landing and 20 times the boards don't teach it. Its other estimate, 4 ± 11%, fits what happened better.
- **For another try:** correct the scale first, and pick by what the changed moves are worth and not by the misses.
- **A fault on the way:** the first four fits were spoiled by a few boards where ten was already lost, and were [run again](PLAN.md#perfect-tens-is-there-anything-left-to-teach-fixed-23-december-2055-utc-before-any-of-its-numbers).

[Development games](results/tens-fit-development.csv), [every fit](results/tens-fits.csv). Picked from 20 networks. Code: [`fitted/tenfit.c`](fitted/tenfit.c), [`src/tenspick.c`](src/tenspick.c), [`tools/tens_picks.py`](tools/tens_picks.py), [`tools/tens_test.sh`](tools/tens_test.sh).

## Playing to win, 130 lines

**Aiming to win beats aiming for Tetrises with the same search in the same time per move: 2 to 3 points more games won, on fresh starts.** It gained in [a first test](#aiming-to-win-at-equal-time-confirmed-on-fresh-starts) and again [with the newest best player's better search](#aiming-to-win-with-the-newest-best-players-search), where it also beats that player itself. It beats [the new best network](#playing-to-win-with-the-new-best-network) in the same way. [The edge comes from playing behind and level, not ahead](#where-playing-to-win-gets-its-edge). All three tests were fixed beforehand and played once. The sections before it are in NES score, and lead up to it.

Two players have a board each and the same pieces, and the higher score after 130 lines wins, with a tie half. The aim is a player that wins from any state, taking risks when behind and playing safe when ahead. Networks trained against each other in lock step had learnt only the states they met. Here the rival is reduced to one thing, how many points it's likely to finish on, so nothing has to be learnt about rivals.

### A player for n or more Tetrises, finished

**Two networks make n or more Tetrises more often than the ordinary player at every n, and the chances they state come true from the first piece to the last.** This is step 1 of the [live forecast](PLAN.md#what-counts-decided-by-andrew-23-december-sydney). It passed every check of a [finish line](PLAN.md) fixed beforehand, on deals that no network, fit or choice had seen. 100 pieces, even odds, the last piece a known I and the kinder ending. No search.

| Goal, or more | Makes it | Ordinary player, same deals | Difference, points | It says, before the first piece | With 41 to 50 pieces left: says / happens | Furthest its mean claim is off in any ten pieces, points |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | **99.91%** | 99.58% | +0.33 ± 0.02 | 99.93% | 99.5% / 99.5% | −0.4 |
| 2 | **99.82%** | 98.90% | +0.92 ± 0.02 | 99.82% | 99.6% / 99.6% | −0.1 |
| 3 | **99.54%** | 97.86% | +1.68 ± 0.07 | 99.58% | 99.3% / 99.4% | −0.4 |
| 4 | **98.5%** | 95.7% | +2.8 ± 0.10 | 98.4% | 98.3% / 98.5% | −0.2 |
| 5 | **95.2%** | 91.2% | +4.0 ± 0.14 | 95.2% | 95.2% / 95.3% | −0.2 |
| 6 | **86.9%** | 81.6% | +5.3 ± 0.20 | 86.5% | 87.1% / 87.4% | −0.4 |
| 7 | **70.7%** | 64.0% | +6.7 ± 0.25 | 70.1% | 71.8% / 72.3% | −0.7 |
| 8 | **45.4%** | 36.0% | +9.5 ± 0.26 | 45.3% | 48.9% / 49.1% | −0.3 |
| 9 | **18.2%** | 8.4% | +9.7 ± 0.19 | 17.4% | 22.0% / 22.6% | −0.9 |
| 10 | **0.550 ± 0.017%** | 1 game in 200,000 | | 0.54% | 0.95% / 0.96% | −0.1 |

50,000 games a goal, 200,000 for goals 1, 2 and 10.

- **Goals 1 to 9** are played by one network that goes for exactly the goal it's given: [`goals-known-evenly-48000-avg3000.bin`](models/hundred/goals-known-evenly-48000-avg3000.bin), whose errors are [counted evenly](#counting-errors-in-chances-evenly).
- **Ten** is played by the [separate ten player](models/hundred/ten-18000-avg1000.bin) until ten is lost, then by the first network. Without the kinder ending it makes ten in 0.0446 ± 0.0005% of 400,000 games, by exact chance. [One network couldn't do both](#one-network-for-all-ten-goals-with-the-ten-player-as-a-teacher).
- **The chances come from a second set of outputs,** [`goals-pair-chances.f32`](models/hundred/goals-pair-chances.f32), fitted to how other games ended. They're only read, and never choose a move. The networks' own claims are up to 2.1 points too high at goals 5 to 8. The ten player's own is for the plain ending, so it says 0.033%.
- **They also give the chance of every final count while going for any goal.** The furthest off is 1.4 ± 0.5 points, over 1,000 comparisons.
- **470 checks of the chances, no miss.** For each goal and every ten pieces, the mean claim had to be within 2 points, and within 3 in each tenth of the scale with 1,000 boards or more, with twice the error allowed on top. One band used that allowance: with 1 to 10 pieces left going for 6, claims of 50 to 60% came true 4.0 ± 1.5 points more often.
- **The last pieces of a ten are exact.** From about ten pieces to come, with one Tetris to make, the chance of ten is known from a table for the plain ending. The kinder ending multiplies it by 12.25 with three or more pieces to come, by 7 with two, and by 1 with one. [`tests/kinder.c`](tests/kinder.c) checks that on all 10,451 boards that can still make the last Tetris in one to three pieces, and on the ones with two or three Tetrises to make. In 200,000 more games (seeds 8,700,000 on) it said 0.566% and 0.568% happened, a difference of 0.001 ± 0.013 points, and it holds in five bands of chance. The fitted outputs don't cover those boards and don't need to.
- After the goal is made the player goes for one more. Once it's lost, it goes for the most Tetrises that still have an even chance, or one. That second rule is ours, and open for Andrew. It changes the final counts and not the chance of the goal.

Goals 5 to 9 gain the most: 9 or more comes 2.2 times as often. The network was picked from five on development games. It's one training; a [second seed](#counting-errors-in-chances-evenly) matched it at 24,000 updates.

[Strength](results/goals-final-strength.csv), [chances](results/goals-final-chances.csv), [final counts](results/goals-final-counts.csv). [`src/goals.c`](src/goals.c) with `TENPLAYER`, [`tools/ending_head.py`](tools/ending_head.py), [`tools/goals_final.sh`](tools/goals_final.sh).

### Goals with search

**Search makes every hard goal clearly more often, and most of the gain comes at 0.1 ms a move.** At 9 or more that takes the [finished pair](#a-player-for-n-or-more-tetrises-finished) from 17.6% of games to 23.4%, and at ten from 1 game in 191 to 1 in 128. At 1.5 ms it's 25.5% and 1 in 107. No new training. The settings were [fixed first](PLAN.md#how-much-search-adds-to-the-players-for-n-or-more-fixed-23-december-1640-utc-before-any-development-or-test-game), and these deals were used once.

| Goal, or more | No search, 0.04 ms | 0.1 ms | 0.5 ms | 1.5 ms | Gain at 0.1 ms, points | At 0.5 ms | At 1.5 ms |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 99.92% | 99.96% | 99.99% | 100.00% | +0.04 ± 0.03 | +0.07 ± 0.03 | +0.08 ± 0.03 |
| 2 | 99.84% | 99.96% | 99.99% | 99.99% | +0.12 ± 0.04 | +0.15 ± 0.04 | +0.15 ± 0.04 |
| 3 | 99.50% | 99.88% | 99.89% | 99.86% | +0.38 ± 0.08 | +0.39 ± 0.08 | +0.36 ± 0.08 |
| 4 | 98.4% | 99.4% | 99.5% | 99.6% | +1.0 ± 0.1 | +1.1 ± 0.1 | +1.2 ± 0.1 |
| 5 | 95.3% | 97.3% | 97.5% | 97.8% | +2.0 ± 0.2 | +2.2 ± 0.2 | +2.5 ± 0.2 |
| 6 | 87.2% | 91.3% | 92.2% | 92.7% | +4.1 ± 0.3 | +5.0 ± 0.3 | +5.5 ± 0.3 |
| 7 | 70.9% | 76.7% | 78.7% | 79.7% | +5.8 ± 0.4 | +7.8 ± 0.4 | +8.8 ± 0.4 |
| 8 | 45.9% | 53.1% | 54.8% | 56.1% | +7.2 ± 0.4 | +8.9 ± 0.4 | +10.2 ± 0.4 |
| 9 | 17.6% | 23.4% | 24.8% | 25.5% | +5.8 ± 0.3 | +7.2 ± 0.4 | +7.9 ± 0.4 |
| 10 | 0.524% | 0.780% | 0.847% | 0.937% | +0.256 ± 0.030 | +0.324 ± 0.032 | +0.413 ± 0.033 |

Last piece a known I, kinder ending, the same deals in each row: 20,000 games a goal for 5 to 9, 10,000 for 1 to 4. Ten: 40,000, by exact chance times 12.25.

- **More time keeps helping, but slowly.** Averaged over 5 to 9, 0.1 ms gains 4.98 ± 0.15 points, 0.5 ms another 1.26 ± 0.13 and 1.5 ms another 0.74 ± 0.10. So 0.1 ms has 71% of what 1.5 ms gets.
- **Ten gains most for its size:** 1.5, 1.6 and 1.8 times as many tens. The steps from 0.1 to 0.5 ms and on to 1.5 ms are each only 2 to 3 times their error.
- **How it searches:** the best 3 landings, if they're close, are valued again by the mean over the next piece of the best reply. At 0.5 and 1.5 ms the best 2 or 3 replies are looked at one piece further too. The replies come from Tetris-only 1's pruning network, which saves most of the time.
- **Time** is for one core of this machine. In turns on seeds 5,300,000 on, going for 5 and 8, the settings took 0.11 to 0.12, 0.44 to 0.65 and 1.5 to 1.8 ms a move. The plan's 1.4 ms is the slowest one's fastest run. No phone has been timed.
- **The [fitted chances](models/hundred/goals-pair-chances.f32) were made without search,** so they should read too low for these players. That needs a new fit before they're shown beside a searching player.

**Search also saves pieces when games can be given up.** Pieces for each goal made: every game kept until the goal is made or lost → the best rule for starting again.

| Goal, or more | No search | 0.1 ms | 0.5 ms | 1.5 ms |
|---:|---:|---:|---:|---:|
| 5 | 86.3 → 85.9 ± 0.2 | 83.4 → 83.3 ± 0.2 | 83.0 → 82.9 ± 0.2 | 82.3 → 82.3 ± 0.2 |
| 6 | 101.0 → 99.6 ± 0.4 | 95.8 → 95.2 ± 0.3 | 94.7 → 94.3 ± 0.3 | 94.0 → 93.7 ± 0.3 |
| 7 | 127.8 → 123.5 ± 0.7 | 118.4 → 116.0 ± 0.6 | 115.6 → 113.7 ± 0.5 | 114.0 → 112.3 ± 0.5 |
| 8 | 192.1 → 176.0 ± 1.7 | 168.2 → 158.9 ± 1.3 | 161.4 → 154.2 ± 1.2 | 159.6 → 152.3 ± 1.2 |
| 9 | 444 → 379 ± 8 | 344 → 306 ± 5 | 326 → 291 ± 5 | 320 → 288 ± 5 |
| 10 | 12,670 → 11,365 ± 644 | 9,123 → 8,397 ± 386 | 7,859 → 7,036 ± 315 | 7,191 → 6,630 ± 284 |

- **At 9, search at 0.1 ms saves more pieces than the best rule does,** 100 against 65, and together they take 444 to 306. Below 7 the rule hardly matters.
- The rule was found on the first half of the games and scored on the second, by [`tools/newgame.py`](tools/newgame.py). It uses the network's own chance, not the search's. Every piece counts, also in games given up. Going on to piece 100 after the goal is lost would cost more: about 19,100 pieces for a ten without search, and 10,700 at 1.5 ms.

[Every number](results/goals-search/test.csv), [all restart rules](results/goals-search/restarts.csv), [the 22 settings tried](results/goals-search/settings.csv), [`src/goalsearch.h`](src/goalsearch.h).

### Two ways to weaken it

**Weakened by the logarithm of the odds, the player slips when the goal is in the balance and concentrates when it's safe. Weakened by the plain chance, it's careless when the goal is safe and plays nearly at random when it's hopeless.** For step 2's design, which Andrew hasn't settled. It's only a stand-in: the finished network's chances assume best play afterwards, and step 2's won't. Each landing is played with odds in proportion to exp(skill x worth).

![How the two weakened players end their games, when they make mistakes, and three example boards](results/goals-weakened.png)

| | Skill | Goal | Makes it | Average | Tops out | Tetris rate |
|---|---:|---:|---:|---:|---:|---:|
| Plain chance | 100 | 5 | 59.0% | 3.91 | 44% | 55% |
| Log of the odds | 9.5 | 5 | 55.1% | 3.98 | 41% | 56% |
| Plain chance | 100 | 8 | 27.7% | 4.28 | 67% | 84% |
| Log of the odds | 20 | 8 | 28.5% | 4.85 | 56% | 79% |
| Log of the odds | 9.5 | 8 | 5.8% | 2.78 | 82% | 64% |
| Best play | | 5 | 95.3% | 5.87 | 6% | 69% |
| Best play | | 8 | 47.2% | 5.96 | 39% | 85% |

- **The log-odds player looks more like a person to me,** because a person who's nearly out of the running still stacks sensibly, and doesn't relax while there's a Tetris to build. That's a judgement. No human games were compared.
- **For the plain-chance player,** being a little careless when safe is human too. And it needs one skill for both goals, where log odds needs 9.5 to make 5 as often and 20 to make 8 as often. Which of these fits real players isn't known.
- **What it does once the goal is lost hardly matters.** In the games where it was lost, on the same deals, the three rules average: the most with at least an even chance 4.03, the best average 4.00, the next goal down 3.93, each ± 0.04, for best play going for 8. Going for 5 at log odds 9.5 they average 2.05, 2.04 and 2.00, each ± 0.03. The next goal down tops out most often. "Lost" means that it can't be reached by count. A goal with a tiny chance is still chased.

5,000 games a row. [Final counts](results/goals-weakened-counts.csv), [mistakes](results/goals-weakened-mistakes.csv), [after the goal is lost](results/goals-weakened-after.csv), [`src/weakplay.c`](src/weakplay.c), [`tools/weak_picture.py`](tools/weak_picture.py).


### A weak player who aims high makes less of everything

**A weakened player who goes for 2, then one more each time, can make 4 or more far more often than the same player going for 4 from the start.** It's in the design, not in unfinished training. The two provisional runs that were checked (a third is training) aren't step 2; they had 12,000 of 48,000 updates. 1,000 games for each skill and goal on the same deals, worth as the logarithm of the odds, plain ending:

| The player judges landings by | Skill t | Makes 4 or more, going for 4 | Going for 2 | Gap |
|---|---:|---:|---:|---:|
| Its chances at its own weak play, even counting | .4 | 29% | 59% | +30 ± 2 |
| | .5 | 77% | 85% | +9 ± 2 |
| The same, power .5 | .4 | 26% | 47% | +21 ± 2 |
| | .5 | 81% | 84% | +3 ± 2 |
| Step 1's chances, which assume best play | .3 | 6% | 18% | +12 ± 1 |
| | .35 | 28% | 40% | +13 ± 2 |
| | .4 | 62% | 56% | −5 ± 2 |

- **The network knows it.** At t = .4 the first run claims 62% for 4 or more going for 2, and 38% going for 4. 59% and 29% happen. Its claims of each final count are off by 0.7 points on average at these three skills, the other run's by 1.0.
- **Part of it feeds on itself.** With its own weak play ahead, a far goal seems to depend less on this landing, so the player is looser, so the goal is further still. Judged by step 1's chances instead, the gap is about half as large for players who make 4 equally often.
- **The rest comes from the logarithm of the odds,** which makes a player careful when its goal looks safe and looser when it doesn't. Plain chance isn't the way out, though: there the gap turns round and is larger (next table).
- **Who it touches:** players who make their goal in fewer than about 8 games in 10, or 6 in 10 when judging by step 1's chances. At 6 and above from t = .5 up, going for n is best.

**With plain chance as the worth, aiming too high is best, for weak and strong players alike.** Step 1's network weakened both ways and judging by its own chances, 2,000 games each on the same deals, errors 1 point or less:

| Worth | Skill | 2 or more: going for 2 | for 4 | for 6 | 4 or more: going for 2 | for 4 | for 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Chance | 60 | 38% | 57% | **72%** | 0% | 32% | **52%** |
| | 100 | 60% | 80% | **89%** | 0% | 58% | **76%** |
| | 150 | 72% | 89% | **94%** | 1% | 71% | **86%** |
| Logarithm of the odds | 5 | **42%** | 16% | 13% | **14%** | 4% | 1% |
| | 6.5 | **81%** | 55% | 38% | **38%** | 31% | 12% |
| | 8 | **95%** | 80% | 61% | 59% | **60%** | 32% |
| | 12 | **99%** | 97% | 86% | 74% | **91%** | 69% |

The plain-chance player gets careless as soon as its goal looks safe, so a goal that's too far keeps it awake. With the logarithm of the odds the odd range is only the weak end, and by skill 8 (t = .4) it's gone.

Numbers: [results/goals-weak-aims.csv](results/goals-weak-aims.csv) and [results/goals-worth-aims.csv](results/goals-worth-aims.csv), the second by [`src/skillplay.c`](src/skillplay.c).

### A player weakened by dropping units

**Andrew looked at the example boards below and turned this player down as too blunt** (24 December). So the live forecast won't use it. The measurements stand.

**Dropping a share of step 1's network makes a smooth slider from full strength down to a tenth of a Tetris a game, and its mistakes looked to me like ones a person could make.** One thing isn't as hoped: weak players make 2 or 3 more often by aiming one or two higher than by aiming for it, by up to 10 points. This was meant as the player of step 2 of the [live forecast](PLAN.md#a-player-weakened-by-dropping-units-fixed-23-december-2250-utc-after-a-first-look-and-before-any-curve-was-read). The tests and their order were fixed beforehand.

**The player** ([`src/dropplay.c`](src/dropplay.c), with `UNITS=features EXACT=0`): before each piece, each of the 592 row and column units is dropped with a chance equal to the share. The rest play as they are, for every landing of that piece. It knows no endings for certain. Once its goal is made it goes for one more. Once its goal is impossible it goes for the most that still is possible (Andrew, 23 December).

**How often it makes n or more, going for n**, 4,000 games a cell on the same deals, errors 0.8 points or less. 100 pieces, even odds, the last piece a known I:

| Units dropped | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | Tetrises, going for 5 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 99.8% | 99.5% | 98.3% | 95.0% | 86.4% | 69.2% | 45.5% | 16.5% | 5.85 |
| .05 | 99.6% | 99.0% | 97.0% | 92.5% | 83.8% | 64.8% | 38.7% | 13.7% | 5.63 |
| .1 | 99.0% | 98.1% | 95.4% | 88.3% | 77.0% | 55.8% | 32.0% | 8.9% | 5.39 |
| .15 | 97.8% | 95.9% | 91.5% | 83.7% | 68.4% | 46.7% | 23.0% | 5.0% | 5.12 |
| .2 | 94.5% | 90.8% | 84.6% | 72.5% | 54.6% | 32.9% | 13.4% | 2.2% | 4.66 |
| .25 | 88.8% | 83.2% | 71.5% | 58.3% | 37.9% | 21.4% | 6.5% | 0.9% | 4.12 |
| .3 | 77.9% | 66.7% | 53.8% | 39.6% | 21.6% | 9.8% | 2.3% | 0.1% | 3.40 |
| .35 | 58.7% | 47.2% | 32.6% | 19.5% | 8.9% | 4.2% | 0.5% | 0.1% | 2.46 |
| .4 | 38.8% | 25.6% | 16.0% | 8.1% | 2.6% | 0.9% | 0.1% | 0.0% | 1.66 |
| .45 | 20.0% | 10.6% | 5.8% | 1.9% | 0.7% | 0.1% | 0.0% | 0.0% | 0.97 |
| .5 | 7.3% | 2.8% | 1.2% | 0.3% | 0.0% | 0.0% | 0.0% | 0.0% | 0.54 |
| .55 | 2.5% | 0.6% | 0.2% | 0.0% | 0.0% | 0.0% | 0.0% | 0.0% | 0.23 |
| .6 | 0.6% | 0.1% | 0.0% | 0.0% | 0.0% | 0.0% | 0.0% | 0.0% | 0.10 |

- **Dropping more never made a goal likelier:** in all 96 steps between neighbouring shares the smaller share was as good or better, on the same games.
- **At share 0 it's within 0.5 points of [step 1's player](#a-player-for-n-or-more-tetrises-finished) up to a goal of 6, and at 8,** without the endings that player knows for certain. At 7 it's 1.5 lower and at 9 it's 1.7 lower, on other deals.
- **Weak players usually top out:** 47% of games at .3 and 81% at .4, going for 5. A player whose goal is gone takes any risk for the most that's left, as Andrew wants.

**Going for n isn't always the best way to make n.** This was a check to report, not one it had to pass. For goals of 4 and up, going for n was best or level at every share. For 2 and 3 it wasn't:

| Units dropped | 2 or more: going for 2 | for 3 | for 4 | 3 or more: going for 3 | for 4 |
|---:|---:|---:|---:|---:|---:|
| .1 | 99.0% | 99.2% (+0.2 ± 0.2) | 98.9% (0.0 ± 0.2) | 98.1% | 97.2% (-1.0 ± 0.3) |
| .2 | 94.5% | 95.8% (+1.3 ± 0.5) | 95.6% (+1.1 ± 0.5) | 90.8% | 91.2% (+0.5 ± 0.6) |
| .3 | 77.9% | 83.0% (+5.1 ± 0.8) | 81.9% (+4.0 ± 0.9) | 66.7% | 70.2% (+3.5 ± 0.9) |
| .35 | 58.7% | 68.8% (+10.2 ± 1.0) | 66.1% (+7.4 ± 1.0) | 47.2% | 49.9% (+2.7 ± 1.0) |
| .4 | 38.8% | 46.8% (+8.0 ± 1.0) | 48.6% (+9.8 ± 1.1) | 25.6% | 30.0% (+4.4 ± 0.9) |
| .5 | 7.3% | 11.3% (+4.0 ± 0.6) | 12.8% (+5.5 ± 0.7) | 2.8% | 4.7% (+1.9 ± 0.4) |

My guess at why, not tested: the network is nearly sure of an easy goal wherever it lands, so the differences between landings are small and dropping units drowns them. The network that predicts this player is told what it's going for, so a forecast can ask about several aims and take the best.

**Which units.** The row and column units, not the 128 hidden ones or both. All six versions fall to nothing, but these fall most gently: at most 41 points for each further tenth dropped, against 55 for the hidden units and 77 for both, over goals 3, 5 and 7. My rule asked for the smallest jump after stretching each version over its own range. That can be made as small as you like by choosing shares, so I compared the slopes instead. Scaling up what's left changed nothing clear, so it isn't done. 400 games a setting.

**When to draw them again.** For each piece, once for all its landings.

- **Again for every landing** is far too harsh: 12% make 5 with a tenth dropped, and 1 game in 800 with a fifth.
- **Once a game** is as strong on average, but then a share doesn't mean one strength. 40 players with a fifth dropped, 200 games each, made 5 in anything from 29% to 90.5% of games, a spread of 14.6 points beyond chance. I allowed 5. The first 15 players at three tenths spread by 15.8, so I stopped there.

**Its mistakes** beside our two smallest networks, at about the same Tetrises, 400 games each. Lost is measured by step 1's own chances: the Tetrises it expects after the best landing, less those after the one chosen. The dropped players go for 5, and the small networks for as many points as they can.

| Player | Tetrises | Lost a game | Moves that lose over .2 | Over .5 | Holes made in 100 moves |
|---|---:|---:|---:|---:|---:|
| All units | 5.82 ± .05 | 1.16 ± .02 | 1.2% | 0.05% | 23 |
| 16% dropped | 4.92 ± .07 | 1.97 ± .03 | 2.8% | 0.22% | 32 |
| 1,003 weights | 4.95 ± .10 | 2.78 ± .07 | 4.2% | 0.71% | 16 |
| 22% dropped | 4.48 ± .08 | 2.54 ± .04 | 3.8% | 0.48% | 37 |
| 238 weights | 4.41 ± .10 | 3.99 ± .06 | 6.9% | 1.06% | 15 |
| 40% dropped | 1.59 ± .08 | 5.54 ± .07 | 12.1% | 2.7% | 57 |

- **Its mistakes are milder than a small network's, not wilder.** The judge may lean towards a weakened copy of itself, so I wouldn't read much into the size of the gap.
- **It leaves about twice the holes,** and stacks to about 10 rows at the end against 7. Much of that is going for 5: full strength does it too, and loses little by it.
- **Full strength loses something here** because the measure adds up the chances of all ten goals, and it's only after one.

![Four boards, with where full strength lands the piece and the weakened player's two commonest mistakes](results/weakened/boards.png)

2,000 draws a board. I chose these four because the mistakes are easy to see. On 345 boards from four games it lands where full strength does 86% of the time with a tenth dropped, 72% with three tenths and 58% with half.

Tables: [strength](results/weakened/strength.csv), [aims](results/weakened/aims.csv), [units](results/weakened/units.csv), [drawing](results/weakened/drawing.csv), [fixed players](results/weakened/fixed-players.csv), [mistakes](results/weakened/mistakes.csv), [boards](results/weakened/boards.txt), and 5,000 games each by our networks of [238](results/weakened/games-238.csv), [1,003](results/weakened/games-1003.csv) and [13,342 weights](results/weakened/games-13342.csv). Made by [`tools/weakened.py`](tools/weakened.py), [`tools/weakened_boards.py`](tools/weakened_boards.py) and [`src/dropjudge.c`](src/dropjudge.c). Seeds 5,020,000 to 5,030,000, so these are development games. The final test is Turbo12's.

### Which kind of weak play looks right?

Three ways to be weak, at two strengths, so that people can look and choose. This follows Andrew's view that [dropout](#a-player-weakened-by-dropping-units) may be too blunt. Nothing was trained for it.

| Player | Tetrises | Topped out | Covered holes after 50 pieces | Games without any then |
|---|---:|---:|---:|---:|
| Full strength | 5.86 | 7% | 0.9 | 67% |
| Dropout, 20% | 4.58 | 25% | 2.2 | 44% |
| Small network, 238 weights | 4.44 | 16% | 1.8 | 66% |
| Early version, 8,000 updates | 4.37 | 23% | 1.4 | 65% |
| Dropout, 35% | 2.53 | 66% | 5.9 | 15% |
| Small network, 9% slips | 2.65 | 46% | 3.3 | 44% |
| Early version, 2,000 updates | 2.43 | 42% | 22.9 | 0% |

400 games each on the same deals, 100 pieces, the last a known I. Tetrises are within 0.1 and holes within 0.3 (standard errors). Holes count only games still going.

- **Dropout varies from try to try.** On most boards its commonest move is the right one, and now and then it does something else. The other two make the same choice every time, apart from the slips.
- **A very early network fumbles the opening, then plays fairly cleanly on top of the mess.** That isn't this one run: all eight runs at 2,000 updates bury 3 to 23 holes in their first 20 pieces, and few more later. By 8,000 updates it's under one, in all eight.
- **No small network we have is as weak as 2.5 by itself,** so there the smallest one slips: on 9% of moves it takes its own 2nd, 3rd or 4th choice.
- **They don't want the same thing.** Dropout and full strength go for 5 or more, then one more. The small and early networks go for points over the pieces left.

**Moves on the same eight boards.** The boards are random moments from the games of all six weak players in turn. A board was left out only if all six agreed with full strength, which happened on 7 of the first 15.

| 4.5 Tetrises | 2.5 Tetrises |
|---|---|
| ![Moves 1 to 4 at 4.5](results/weakened/looks/look-moves-4.5-1.png) | ![Moves 1 to 4 at 2.5](results/weakened/looks/look-moves-2.5-1.png) |
| ![Moves 5 to 8 at 4.5](results/weakened/looks/look-moves-4.5-2.png) | ![Moves 5 to 8 at 2.5](results/weakened/looks/look-moves-2.5-2.png) |

**One game each on the same pieces,** the first deal in which all three end within one Tetris of their own average.

| 4.5 Tetrises | 2.5 Tetrises |
|---|---|
| ![First half at 4.5](results/weakened/looks/look-game-4.5-1.png) | ![First half at 2.5](results/weakened/looks/look-game-2.5-1.png) |
| ![Second half at 4.5](results/weakened/looks/look-game-4.5-2.png) | ![Second half at 2.5](results/weakened/looks/look-game-2.5-2.png) |

Made by [`tools/looks.sh`](tools/looks.sh), [`tools/looks.py`](tools/looks.py) and [`src/looks.c`](src/looks.c). [The table](results/weakened/looks/look-typical.csv).

### One network with units switched on

A 27-minute sample of [one network whose units switch on in a fixed order](PLAN.md#one-network-many-strengths-units-switched-on-in-a-fixed-order-sample-written-24-december-0049-utc-before-any-of-its-numbers), measured at 20 settings. 400 games of 100 pieces each, the same deals throughout, going for 5 or more Tetrises. It says how this sample plays, not how a finished network would.

![Tetrises, topping out and covered holes by units switched on](results/weakened/units/units-strength.png)

| Units on | Tetrises | Topped out | Covered holes after 50 pieces |
|---:|---:|---:|---:|
| 0 | 0.00 | 100% | none got that far |
| 1 | 3.51 | 28% | 2.3 |
| 4 | 3.59 | 30% | 2.6 |
| 5 | 4.56 | 15% | 1.7 |
| 8 | 4.44 | 14% | 2.4 |
| 16 | 5.09 | 25% | 1.5 |
| 32 | 5.45 | 28% | 0.9 |
| 64 | 5.66 | 9% | 1.0 |

Tetrises are within about 0.1 (standard error). Full strength, step 1's network, makes 5.86 on these deals. [All 20 settings](results/weakened/units/units-strength.csv).

- **Strength falls off a cliff.** The first unit alone is worth 3.5 Tetrises. After it there's a jump between 4 and 5 units, then a slow rise. **No setting plays between 0 and 3.5, so there's no beginner in it yet.**
- **Topping out doesn't fall steadily.** It's 14 to 15% at 5 to 8 units, 21 to 29% from 10 to 32, and 9% with all on.
- **A setting keeps its kinds of mistake.** Between two halves of its games no kind's share moves by more than 4.2 points. At 1 to 4 units about 30% of mistakes bury holes and 13% fill the well. With all units on, 25% and 40%.
- **Neighbours make the very same mistakes, in groups.** On the same 9,000 boards, 2 units repeats 98% of the mistakes of 1 unit, 4 repeats 74%, 8 repeats 46% and 64 repeats 12%. Settings 1 and 2 are nearly one player, and so are 3 and 4, and 5 and 8. [The table](results/weakened/units/same-mistakes.csv), [the kinds](results/weakened/units/units-mistakes.csv).

A mistake here costs at least .05 Tetrises by full strength's judgement.

**Moves on the same eight boards,** random moments from the games of the four weak players in turn. 8 of the first 16 were left out because all four agreed with full strength. The small network is the 238-weight one. At 3.5 it slips on 4% of moves, to its own 2nd, 3rd or 4th choice.

| 3.5 Tetrises: 1 unit | 4.5 Tetrises: 8 units |
|---|---|
| ![Moves 1 to 4 at 3.5](results/weakened/units/units-moves-3.5-1.png) | ![Moves 1 to 4 at 4.5](results/weakened/units/units-moves-4.5-1.png) |
| ![Moves 5 to 8 at 3.5](results/weakened/units/units-moves-3.5-2.png) | ![Moves 5 to 8 at 4.5](results/weakened/units/units-moves-4.5-2.png) |

**One game each on the same pieces,** the first deal in which all three end within one Tetris of their own average.

| 3.5 Tetrises: 1 unit | 4.5 Tetrises: 8 units |
|---|---|
| ![First half at 3.5](results/weakened/units/units-game-3.5-1.png) | ![First half at 4.5](results/weakened/units/units-game-4.5-1.png) |
| ![Second half at 3.5](results/weakened/units/units-game-3.5-2.png) | ![Second half at 4.5](results/weakened/units/units-game-4.5-2.png) |

Made by [`tools/units.py`](tools/units.py), [`tools/units_same.py`](tools/units_same.py), [`tools/looks.py`](tools/looks.py) and [`src/looks.c`](src/looks.c). [The pictures' table](results/weakened/units/units-typical.csv).

### A fixed opinion

[Turbo12's second way to be weak](PLAN.md#one-network-many-strengths-units-switched-on-in-a-fixed-order-sample-written-24-december-0049-utc-before-any-of-its-numbers): a good network, plus a random one that always says the same of the same board. The random one's weight is the slider. Nothing was trained. 400 games of 100 pieces at each weight, on the same deals as above, going for 5 or more Tetrises.

![Tetrises, topping out and covered holes by weight](results/weakened/opinion/opinion-strength.png)

- **Strength falls evenly, with no cliff,** from 5.45 Tetrises to 0.10. Five random networks out of five do this, at [different speeds](results/weakened/opinion/five-networks.csv): 2 Tetrises takes a weight of 12 to 21.
- **It moves smoothly.** Two weights apart, a player repeats 91 to 98% of its mistakes from weight 8 up. At weight 32 it still repeats 67% of the mistakes of weight 8. [Units](#one-network-with-units-switched-on) went in jumps. [The table](results/weakened/opinion/opinion-same-mistakes.csv).
- **It keeps its kinds of mistake.** Between two halves of its games no more than 3.6 points of them change kind. As it gets weaker, buried holes go from 26% of mistakes to 44%, and filling the well from 30% to 10%. [The kinds](results/weakened/opinion/opinion-mistakes.csv).
- **It tops out a lot:** 75% of games at 2 Tetrises, against 60% for the small network with slips and 72% for dropout.

**Do different random networks play like different people?** Yes, by the numbers. Tuned to 2 Tetrises each, five of them share [26 to 40% of their mistakes](results/weakened/opinion/people-same-mistakes.csv) on the same boards. Each builds its own shape, and it's the same in both halves of its games: the right-hand column is 2.0 rows high on average for one and 6.1 for another ([all columns](results/weakened/opinion/people-heights.csv), after 21, 31 and 41 pieces). Their kinds of mistake are much alike, though.

**Does it do things no person would?** Partly. A needless hole here is one that another landing would have avoided, and that costs at least .05 Tetrises by full strength's judgement.

| Player | Tetrises | Topped out | Moves that cover a hole needlessly | In the first 20 pieces |
|---|---:|---:|---:|---:|
| Fixed opinion, weight 12 | 3.38 | 52% | 7.8% | 7.7% |
| Small network, 4% slips | 3.54 | 30% | 4.7% | 2.9% |
| Dropout, 28% | 3.58 | 42% | 10.3% | 10.4% |
| Fixed opinion, five networks | 1.94 to 2.10 | 71 to 78% | 10.4 to 12.0% | 7.9 to 12.6% |
| Small network, 12% slips | 2.05 | 60% | 7.4% | 5.0% |
| Dropout, 37% | 2.05 | 72% | 15.1% | 17.2% |
| Early version, 400 updates | 2.02 | 73% | 15.2% | 43.2% |
| Fixed opinion, weight 21 | 0.94 | 91% | 15.8% | 17.2% |
| Small network, 20% slips | 1.03 | 85% | 9.9% | 7.5% |
| Dropout, 44% | 1.07 | 90% | 19.7% | 22.3% |
| Full strength | 5.86 | 7% | 2.1% | 0.2% |

It lies between dropout and the small network. Unlike dropout it never changes its mind about a board, so its odd moves are steady ones. They're still odd: it has no reason for them. [All the numbers](results/weakened/opinion/opinion-needless.csv).

**Moves on the same eight boards,** random moments from the games of the six weak players in turn. 7 of the first 15 were left out because all six agreed with full strength.

| 3.5 Tetrises | 2 Tetrises | 1 Tetris |
|---|---|---|
| ![Moves 1 to 4 at 3.5](results/weakened/opinion/opinion-moves-3.5-1.png) | ![Moves 1 to 4 at 2](results/weakened/opinion/opinion-moves-2-1.png) | ![Moves 1 to 4 at 1](results/weakened/opinion/opinion-moves-1-1.png) |
| ![Moves 5 to 8 at 3.5](results/weakened/opinion/opinion-moves-3.5-2.png) | ![Moves 5 to 8 at 2](results/weakened/opinion/opinion-moves-2-2.png) | ![Moves 5 to 8 at 1](results/weakened/opinion/opinion-moves-1-2.png) |

**One game each on the same pieces,** the first deal in which all three end within one Tetris of their own average.

| 3.5 Tetrises | 2 Tetrises | 1 Tetris |
|---|---|---|
| ![First half at 3.5](results/weakened/opinion/opinion-game-3.5-1.png) | ![First half at 2](results/weakened/opinion/opinion-game-2-1.png) | ![First half at 1](results/weakened/opinion/opinion-game-1-1.png) |
| ![Second half at 3.5](results/weakened/opinion/opinion-game-3.5-2.png) | ![Second half at 2](results/weakened/opinion/opinion-game-2-2.png) | ![Second half at 1](results/weakened/opinion/opinion-game-1-2.png) |

**Three random networks at 2 Tetrises,** chosen by the same rules:

| Moves | One game |
|---|---|
| ![Moves 1 to 4](results/weakened/opinion/people-moves-1.png) | ![First half](results/weakened/opinion/people-game-1.png) |
| ![Moves 5 to 8](results/weakened/opinion/people-moves-2.png) | ![Second half](results/weakened/opinion/people-game-2.png) |

Made by [`tools/opinion.py`](tools/opinion.py), [`tools/units.py`](tools/units.py), [`tools/units_same.py`](tools/units_same.py), [`tools/needless.py`](tools/needless.py) and [`tools/looks.py`](tools/looks.py). The random networks are seeds 1 to 5, at weights 17, 19, 12, 14 and 21 for 2 Tetrises.

### A learned opinion

[A fixed opinion](#a-fixed-opinion) that is learned instead of random: a network stopped very early in its training. The strong player is mixed with it, and its share of the say is the slider. Nothing about its mistakes is made up, and it always thinks the same of the same board. 400 games of 100 pieces a setting, the same deals as above, going for 5 or more Tetrises.

This is the best one, a [238-weight network](models/early/README.md) after 50 updates, about a second of training:

![Tetrises, topping out and covered holes by the early network say](results/weakened/learned/learned-strength.png)

| Opinion | Tetrises | Topped out | Moves that cover a hole needlessly |
|---|---:|---:|---:|
| **238 weights, 50 updates** | 3.48 | 22% | 1.3% |
| Goals network, 204 updates | 3.49 | 21% | 6.6% |
| Random | 3.38 | 52% | 7.8% |
| **238 weights, 50 updates** | 2.01 | 32% | 2.4% |
| The same with four other seeds | 1.98 to 2.22 | 39 to 64% | 2.6 to 8.4% |
| Goals network, 204 updates | 1.98 | 30% | 9.1% |
| Goals network, 36 to 320 updates | 2.00 to 2.17 | 47 to 80% | 10.8 to 12.1% |
| Points network, 50 or 200 updates | 1.89 to 2.08 | 46 to 63% | 10.1 to 12.4% |
| Random, five networks | 1.94 to 2.10 | 71 to 78% | 10.4 to 12.0% |
| **238 weights, 50 updates** | 1.07 | 22% | 2.7% |
| Goals network, 204 updates | 1.01 | 38% | 12.2% |
| Random | 0.94 | 91% | 15.8% |

- **Strength falls evenly to nothing** with every opinion that can hardly play by itself, all five small seeds at 50 updates among them. After 100 or 200 updates some small networks are too good: by themselves they still make 1 to 3 Tetrises. [Every setting played](results/weakened/learned/all-opinions.csv).
- **It plays like a beginner who clears lines too soon.** Of its mistakes at 2 Tetrises, 10% bury a hole, 27% fill the well, 9% clear one to three lines and 45% leave a rougher top. With the random opinion 32% bury a hole. [The kinds](results/weakened/learned/learned-mistakes.csv).
- **It slides smoothly.** One step of 10 points up, it repeats 86 to 94% of its mistakes. [The table](results/weakened/learned/learned-same-mistakes.csv). Two halves of its games differ by 4.4 points of mistakes at most.
- **Different seeds are different people, but less so.** Five of them at 2 Tetrises share [28 to 53% of their mistakes](results/weakened/learned/five-same-mistakes.csv), against 26 to 40% for random ones.
- **The catch: the small network doesn't see the board, only 14 totals of it that we chose,** holes and heights among them. That's probably why it buries so few. The goals and points networks see the board itself, and bury as many as a random opinion, or nearly.
- **The best was picked after looking,** as seed 2 of five. The other four are in the table.

[The needless holes of every opinion](results/weakened/learned/learned-needless.csv), at about 3.5, 2 and 1 Tetrises. The goals networks at 36, 79 and 204 updates are [Turbo12's](models/opinions/).

**Moves on the same eight boards,** random moments from the games of the nine weak players in turn. 1 of the first 9 was left out because all nine agreed with full strength.

| 3.5 Tetrises | 2 Tetrises | 1 Tetris |
|---|---|---|
| ![Moves 1 to 4 at 3.5](results/weakened/learned/learned-moves-3.5-1.png) | ![Moves 1 to 4 at 2](results/weakened/learned/learned-moves-2-1.png) | ![Moves 1 to 4 at 1](results/weakened/learned/learned-moves-1-1.png) |
| ![Moves 5 to 8 at 3.5](results/weakened/learned/learned-moves-3.5-2.png) | ![Moves 5 to 8 at 2](results/weakened/learned/learned-moves-2-2.png) | ![Moves 5 to 8 at 1](results/weakened/learned/learned-moves-1-2.png) |

**One game each on the same pieces,** the first deal in which all three end within one Tetris of their own average.

| 3.5 Tetrises | 2 Tetrises | 1 Tetris |
|---|---|---|
| ![First half at 3.5](results/weakened/learned/learned-game-3.5-1.png) | ![First half at 2](results/weakened/learned/learned-game-2-1.png) | ![First half at 1](results/weakened/learned/learned-game-1-1.png) |
| ![Second half at 3.5](results/weakened/learned/learned-game-3.5-2.png) | ![Second half at 2](results/weakened/learned/learned-game-2-2.png) | ![Second half at 1](results/weakened/learned/learned-game-1-2.png) |

**All five seeds at about 1 Tetris,** each on the same pieces: the deal above, and the next one.

| Seed | Tetrises | Topped out | Moves that cover a hole needlessly |
|---:|---:|---:|---:|
| 1 | 1.05 | 65% | 4.9% |
| 2 | 1.07 | 22% | 2.7% |
| 3 | 1.12 | 53% | 13.2% |
| 4 | 1.04 | 42% | 9.2% |
| 5 | 1.00 | 80% | 5.0% |

So the look belongs partly to the seed. All five top out less than the random opinion did (91%) and make fewer needless holes (15.8%), but only seed 2 does both well. Seeds 1 and 5 build towers and top out. Seed 3 buries nearly as much as the random one. Seed 4 often stays low as seed 2 does, with more holes.

| Deal 1 | Deal 2 |
|---|---|
| ![Five seeds on deal 1](results/weakened/learned/five-game-deal1.png) | ![Five seeds on deal 2](results/weakened/learned/five-game-deal2.png) |

Made by [`src/looks.c`](src/looks.c) with [`src/opinion.c`](src/opinion.c), and the tools of the sections above.

### Less than one unit

[Turbo12's finer steps](models/tiny/) below [one unit switched on](#one-network-with-units-switched-on): only some of that unit's 109 weights are on, and each sample was trained that way for 100 seconds. These are seed 1. On my 400 deals, beside the [learned opinions](#a-learned-opinion):

| Player | Tetrises | Topped out | Needless holes, % of moves | In the first 20 pieces | Covered holes after 50 pieces |
|---|---:|---:|---:|---:|---:|
| One unit, 92 weights | 1.12 | 54% | 10.3% | 19.5% | 9.3 |
| Small early network's opinion | 1.07 | 22% | 2.7% | 1.8% | 2.2 |
| Large early network's opinion | 1.01 | 38% | 12.2% | 12.1% | 5.3 |
| One unit, 94 weights | 1.58 | 46% | 9.7% | 15.6% | 6.6 |
| Small early network's opinion | 2.01 | 32% | 2.4% | 1.0% | 0.8 |
| Large early network's opinion | 1.98 | 30% | 9.1% | 5.6% | 3.4 |

- **It reaches a beginner's strength with nothing made up,** but the way there is steep: 92 weights make 1.12, 94 make 1.58 and 96 make 3.37. Turbo12's second seed lands in the same places, so it's stairs, with nothing between about 1.6 and 3.4.
- **It fumbles the opening,** then plays fairly tidily on top of the mess, as [very early networks](#which-kind-of-weak-play-looks-right) do. Hardly a game gets to 50 pieces without a covered hole.

[Every sample](results/weakened/tiny/tiny-needless.csv). The boards and games below were chosen by the rules above. No sample makes 2 Tetrises, so 94 weights stands there with its 1.6.

| About 1 Tetris | About 2 Tetrises |
|---|---|
| ![game part 1, about 1](results/weakened/tiny/tiny-game-1-1.png) | ![game part 1, about 2](results/weakened/tiny/tiny-game-2-1.png) |
| ![game part 2, about 1](results/weakened/tiny/tiny-game-1-2.png) | ![game part 2, about 2](results/weakened/tiny/tiny-game-2-2.png) |
| ![moves part 1, about 1](results/weakened/tiny/tiny-moves-1-1.png) | ![moves part 1, about 2](results/weakened/tiny/tiny-moves-2-1.png) |
| ![moves part 2, about 1](results/weakened/tiny/tiny-moves-1-2.png) | ![moves part 2, about 2](results/weakened/tiny/tiny-moves-2-2.png) |

### Predicting a weakened player: the rehearsal

By Turbo9, 24 December, by [rules fixed before its games](PLAN.md#the-rehearsal-rules-written-24-december-0215-utc-before-any-of-its-games). The player drops 0 to 60% of its units and is a stand-in: nobody has picked it. The networks are thrown away.

**More games help little.** Log loss a board on 20,000 other games, mean of two seeds, the better of two lengths of training:

| Games | Loss | Gain on the size before | Of it, on the first board |
|---:|---:|---:|---:|
| 100,000 | 1.0009 | | |
| 200,000 | .9991 | .0018 ± .0002 | .0005 ± .0002 |
| 400,000 | .9970 | .0020 ± .0002 | .0005 ± .0002 |
| 600,000 | .9961 | .0009 ± .0002 | .0002 ± .0002 |

The first board's column is its own loss, not a share of the total. A doubling gains about .002, the mark the plan set for stopping, from 100,000 games on. Played on 500 times, boards show what's left to gain: about .008, all else being the pieces' luck. [By size](results/predictor-rehearsal/sizes.csv).

**The five tests,** once, on 40,000 other games, by the better of the two networks from 600,000:

| Test | Network | Smoothed table | Step 1 corrected |
|---|---:|---:|---:|
| 1. Log loss a board | **1.002** | 1.116 | 1.049 |
| 2. Gap between said and happened, 1,000 games a bin or more (luck alone .4 points) | .4 | .3 | .8 |
| 3. First board, chance of its goal: average gap (luck alone .8 points, bar 1.5) | 1.0 | .9 | 2.1 |
| 4. 200 boards played on 500 times: how far off, less luck | **2.8 points** | 11.8 | 5.9 |

The network beats both at every stage from 90 pieces left down, by more than twice the error. A table does as well for a new game, as there's no board to see. [Loss](results/predictor-rehearsal/loss.csv), [bins](results/predictor-rehearsal/true-summary.csv), [first boards](results/predictor-rehearsal/first.csv), [played on](results/predictor-rehearsal/onwards.csv).

**5. The highest of ten chances isn't too high.** 10,000 games on the same pieces, trying to make n:

| The player goes for | Said at the start | Happened | Too high by |
|---|---:|---:|---:|
| n itself | 41.3% | 41.2% | .1 ± .4 points |
| The best goal at the start, kept | 44.7% | 44.7% | .0 ± .4 |
| The best goal anew before every piece | 44.7% | 45.5% | -.8 ± .4 |

So choosing the goal makes n 3.5 ± .3 points more often than going for n itself, and choosing anew 4.3 ± .4. The forecast is slightly low there, not high, since it assumes one goal is kept. That's inside the bar of 2 points. [All](results/predictor-rehearsal/best.csv).

**One of my rules was wrong.** Test 2 was to count each game once a bin, by a random one of its boards there. By that rule the network failed: 1.6 points on average against a bar of 1, with one bin over the limit. But games that linger in a bin then weigh too little, and how long they linger depends on how they end. On 40,000 made-up games whose chances are exactly right, the rule still finds 1.1 points, where luck alone gives .25. Counting a game by its first board in the bin finds .28 there, and .44 for the network. I changed the rule after seeing the result, for that reason, and the table above uses the new one.

**What it says about the real run:** the player is another one, so the size of these gains is a guide, not a promise. This one's weakness is drawn anew for every piece, which may make its games noisier.

### The goals networks in 16 and 8 bits

**With 8 bits for most weights and 16 for the rest, the [finished networks](#a-player-for-n-or-more-tetrises-finished) are under a third of their size, with no loss that shows.** A browser plays them as fast as before. All 8 bits is 14% smaller again and costs .6 points on average. Set out [before any of its games](PLAN.md#goals-networks-for-a-phone-plan-23-december-1810-utc-no-training-until-step-2s-design-is-settled), nothing trained.

| Goal | 32 bits, makes it | 16 bits | Mixed, 8 and 16 | 8 bits |
|---|---:|---:|---:|---:|
| 5 or more | 95.2% | −.02 ± .03 | +.04 ± .15 | −.35 ± .18 |
| 6 or more | 87.1% | .00 ± .05 | +.07 ± .21 | −.16 ± .26 |
| 7 or more | 70.1% | −.01 ± .05 | +.61 ± .29 | −.07 ± .36 |
| 8 or more | 45.3% | +.08 ± .09 | +.50 ± .29 | **−1.51 ± .37** |
| 9 or more | 17.8% | +.01 ± .05 | −.37 ± .24 | **−1.10 ± .32** |
| 5 to 9, average | | +.01 ± .02 | +.17 ± .11 | **−.64 ± .14** |
| Ten, its own network | .560% | −.005 ± .004 | −.025 ± .016 | −.006 ± .018 |
| Shown chances move by, typically (99 boards in 100) | | .04 (.1) | .2 (.7) | 1.2 (3.8) |
| KB: goals network | 205 | 102 | 57 | 53 |
| KB: with its chances and the network for ten | 461 | 230 | 139 | 120 |

Differences are in points, on the same deals: 20,000 games a goal, 100,000 for ten, which is counted by its exact chance at the end ([CSV](results/goals-rounded.csv)). How far the chances move is from 16,769 development boards. Mixed keeps 16 bits for the last sums, the outputs and the chances, picked on those boards.

- **8 bits loses 9% of the lead over the ordinary player** (.64 of 7.0 points, ± 2%). The bar was a tenth, so it passes on average, but only just, and at 8 and 9 it loses 16% and 11%.
- **The chances still come true in every form:** none of the 281 to 283 checks a form misses, by the finished network's limits ([CSV](results/goals-rounded-chances.csv)). But 8 bits comes close: at 7 or more it says 72.6% over the first ten pieces, and 70.0% make it. Unrounded, that gap is under half a point.
- **Speed:** .86 ms a move in Chromium, rounded or not, on an otherwise idle server core. The page unpacks the small file into ordinary 32-bit numbers once, in about half a millisecond. A phone will be slower.
- **What it can't rule out:** a loss of about .05 points with mixed, on average over 5 to 9. For ten, the mixed form could lose a tenth of its .56%.

### Playing for restarts, without training for them

If a game may be given up for a new one, what counts is pieces played for each goal made. The [finished network](#a-player-for-n-or-more-tetrises-finished) plays for the chance alone, and a rule on top gives up. Would play that knows about restarts do better? This check came before any training for it ([plan](PLAN.md#training-for-restarts-set-out-again-23-december-1648-utc-before-any-game-or-training-for-it)).

**At 7, 8 and 9 or more it gains nothing. At 5 or more it saves 5% of the pieces, and at 6 or more 1%.** So the networks for 8 and 9 weren't trained: the bar was 2% saved at either.

| Goal | Every game played out | Best rule | Play that knows, two steps | Saved against the best rule | Goal made a game: best rule / knows |
|---|---|---|---|---|---|
| 5 or more | 86.7 | 86.3 | **81.7** | 5.3 ± 0.2% | 94.2 / 89.4% |
| 6 or more | 101.4 | 100.1 | **99.0** | 1.1 ± 0.2% | 85.1 / 82.0% |
| 7 or more | 128.7 | **124.1** | 124.6 | −0.4 ± 0.3% | 66.1 / 62.2% |
| 8 or more | 195.2 | 180.2 | 180.1 | 0.0 ± 0.5% | 40.3 / 38.2% |
| 9 or more | 441.1 | **379.7** | 383.8 | −1.1 ± 0.8% | 15.7 / 14.1% |

Pieces for each goal made, 40,000 games a goal on the same deals, every piece counted ([CSV](results/restarts-check.csv)). Games end once the goal is made or lost.

- **How it plays:** each board's worth is the chance, less the price of the pieces still to come and of the hits lost by giving up, fitted on 40,000 games ([`tools/quit_worth.py`](tools/quit_worth.py), [`src/quitplay.c`](src/quitplay.c)). Landings are chosen by the chance plus a part of the correction. The part is the best of four on 20,000 other games, for each goal and step ([all of them](results/restarts-check-parts.csv)). The second step is fitted on the first step's own games.
- **The gain at 5** goes with shorter games: 73 pieces against 81. The network was never told to hurry, and at 5 there's time to spare.
- **Most of what restarts give is in the rule.** At 9 it saves 14% of the pieces against playing every game out, and 8% at 8.
- **This was the second attempt.** In the first, landings were chosen by the whole correction, and it needed up to 34% more pieces ([CSV](results/restarts-check-first.csv)). The fit is too rough to tell close landings apart, so [a part of it](results/restarts-check-scales.csv) does better.
- **What it can't rule out:** the correction is a simple sum over the network's last layer. A network trained for restarts could learn more than that. The check says there's no easy gain at 7 to 9, not that there's none.

### Playing for n or more Tetrises, first round

**A player that aims for n or more gets 9 or more in 13.8% of games against the ordinary player's 8.4%, and is no better at 6 or 7 or more. It was still improving when training stopped.** One network for each game, ten outputs ([`src/goals.c`](src/goals.c)), 12,000 updates from the [100-piece networks](models/hundred). A second round is running. No search, 20,000 fresh games a goal, both players on the same deals. [Every number](results/goals-round1.csv).

| n or more | Known last I: aiming for it | Ordinary player | Difference | Even odds: aiming for it | Ordinary player | Difference |
|---|---|---|---|---|---|---|
| 1 | 99.9% | 99.6% | +0.3 ± 0.0 | 99.9% | 99.5% | +0.4 ± 0.1 |
| 2 | 99.7% | 98.9% | +0.8 ± 0.1 | 99.4% | 98.6% | +0.8 ± 0.1 |
| 3 | 98.9% | 97.7% | +1.2 ± 0.1 | 98.2% | 97.2% | +1.0 ± 0.1 |
| 4 | 97.0% | 95.5% | +1.5 ± 0.2 | 94.7% | 94.1% | +0.6 ± 0.2 |
| 5 | 92.2% | 91.0% | +1.2 ± 0.3 | 87.2% | 87.2% | +0.0 ± 0.3 |
| 6 | 81.9% | 81.3% | +0.6 ± 0.3 | 72.1% | 73.8% | -1.7 ± 0.4 |
| 7 | 62.9% | 63.4% | -0.6 ± 0.4 | 50.0% | 51.0% | -1.0 ± 0.4 |
| 8 | 37.9% | 35.8% | +2.1 ± 0.4 | 26.1% | 23.4% | +2.7 ± 0.4 |
| 9 | 13.8% | 8.4% | +5.4 ± 0.3 | 6.6% | 3.4% | +3.2 ± 0.2 |

- **Picked** from six candidates a game (two runs, three averages) on 4,000 other games a goal: the runs with a trace of .5, averaged over 3,000 updates ([known I](models/hundred/goals-known-12000-avg3000.bin), [even odds](models/hundred/goals-even-12000-avg3000.bin)).
- **A player aiming for n should never do worse than one that isn't,** so 6 and 7 with even odds (-1.7 ± 0.4 and -1.0 ± 0.4 points) are faults of the network. On the development games all goals together were still gaining at the last mark.
- **Ten:** 0.0180 ± 0.0006% with a known last I (400,000 games), less than half of what the [player made for ten alone](#playing-for-a-perfect-ten) gets, 0.0432 ± 0.0005%. With even odds 0.0030 ± 0.0001%.
- **The kinder ending** gave ten in 0.221 ± 0.007% of 400,000 games. The exact chances on the same deals say 12.25 × 0.0180 = 0.221%. For players aiming for 9 or fewer it changed the result of none of 180,000 games, so there's nothing in it to tempt them.

**Its chances lean optimistic at the start and are roughly right from halfway.** With a known last I it says 46% for 8 or more before the first piece and gets 38%; for 7 or more 69% and 63%. With 50 to 30 pieces to come, all goals together, a claim of 45% came true 44% of the time, 85% came true 84%, and 15% came true 18%. [By goal, pieces left and band](results/goals-round1-chances.csv).

**Restarting saves pieces only for the harder goals.** Pieces played for each n-or-better, every piece counted, also in games given up. A won game stops there. The best rule is worked out by [`tools/newgame.py`](tools/newgame.py) on half of the games and scored on the other half. [All rules](results/goals-round1-restarts.csv).

| n or more, known last I | Every lost game played to 100 | New game once it's impossible | Best rule | Games it gives up |
|---|---|---|---|---|
| 5 | 91.5 ± 0.3 | 90.5 ± 0.3 | 89.8 ± 0.3 | 7% |
| 6 | 111.5 ± 0.6 | 108.7 ± 0.5 | 106.4 ± 0.5 | 17% |
| 7 | 152.1 ± 1.2 | 142.8 ± 1.0 | 136.8 ± 0.9 | 35% |
| 8 | 261.1 ± 3.4 | 224.6 ± 2.7 | 204.7 ± 2.4 | 59% |
| 9 | 719.9 ± 18.0 | 531.6 ± 12.6 | 448.3 ± 11.0 | 81% |

### Perfect tens against luck

**Luck can make perfect tens common for a player who already plays for them, and next to nothing for a weak one.** Luck that leans on the chance of a ten takes the perfect-ten player from 0.6% of games to 90%, with a deal that still looks ordinary. The two weak mixes made none at any level that still looks like a normal deal, and at most 3% however hard luck pulled. Barred from every landing that provably rules out ten, the better one gets to 14% at level 15 and 45% at its best. They lose the game with ordinary-looking landings after 12 to 17 pieces and play on for about 20 more without knowing it.

100 pieces, ten Tetrises, nothing trained. A game stops at the first clear of one to three lines, on topping out or after 100 pieces. **Two dealers:** *ten-chance*, odds by the chance of a ten after each piece ([its levels](app-luck/README.md#luck-for-a-perfect-ten)), and *worth*, the points luck of [app-luck](app-luck/README.md) at its levels. Share of games with a perfect ten:

**Ten-chance luck**

| Player | 0 | 3 | 5 | 6 | 7 | 8 | 9 | 10 | 12 | 15 | 20 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| strong | 0.6% | 4.1% | 15% | 25% | 38% | 59% | 74% | 90% | 97% | 99% | 100% |
| strong, wobbles | 0 | 0 | 0.8% | 2.9% | 9.5% | 21% | 38% | 63% | 81% | 91% | 95% |
| strong, shaky |  | 0 | 0 | 0.1% | 0.9% | 5.0% | 11% | 28% | 48% | 62% | 71% |
| strong, plays for score | 0.1% | 0 | 0.8% | 2.0% | 3.3% | 5.4% | 7.1% | 10% | 17% | 27% | 39% |
| middling mix, warned |  | 0 | 0 | 0.3% | 0 | 0 | 0.3% | 1.3% | 3.4% | 14% | 25% |
| middling mix |  | 0 | 0 | 0 | 0 | 0 | 0 | 0.3% | 0.2% | 0.7% | 2.2% |
| weak mix, warned |  | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0.2% | 2.3% | 4.3% |
| weak mix |  | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

**Worth luck**

| Player | +4 | +6 | +8 | +10 | +12 | +15 | +20 |
|---|---:|---:|---:|---:|---:|---:|---:|
| strong | 9.7% | 8.7% | 11% | 13% | 17% | 22% | 30% |
| strong, wobbles | 1.7% | 4.7% | 6.7% | 11% | 16% | 16% | 20% |
| strong, shaky | 0 | 0.3% | 0.7% | 3.1% | 6.0% | 6.3% | 12% |
| strong, plays for score | 0 | 1.0% | 0 | 1.0% | 3.3% | 3.3% | 4.7% |
| middling mix, warned | 0 | 0 | 0.3% | 0.3% | 1.0% | 0 | 0.7% |
| middling mix | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| weak mix, warned | 0 | 0 | 0 | 0 | 0 | 0 | 0.3% |
| weak mix | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

- **The players.** *Strong* is the [perfect-ten player](#playing-for-a-perfect-ten), thinking no piece ahead. *Wobbles* and *shaky* are the same with random noise of .2 and .4 on the logarithm of each landing's chance. *Plays for score* is `nes-value`. The *mixes* are the goals network plus 45 or 92 times its early copy's opinion; when they go for five they make 3.0 and 1.0 Tetrises. All but the first three were told never to clear one to three lines if they could help it. *Warned* means never making a landing that provably rules out ten.
- **Without that rule the mixes fail at once:** in 96 to 100% of games at levels up to 10 they clear one to three lines after about 20 pieces.
- **For the same departure from even odds, ten-chance luck does far more.** At about .075 nats a piece the strong player makes 99% (level 15) against 13% (worth, +10). Wobbling, at about .12: 63% (level 10) against 2% (+4). Playing for score, at about .085: 27% (level 15) against 1% (+10).
- **Worth luck runs out.** It keeps the stack low and Tetrises coming, but doesn't care about ending on an empty board. From +4 to +20 the strong player goes only from 10% to 30%.
- **Pulling as hard as possible isn't best for weak players.** With the best piece all but certain, the weak mix makes none even when warned, and 42% of its pieces repeat the one before.
- **Does the deal look normal?** For the strong player up to level 10, yes: 14% repeats and a longest wait for an I of 15 or 16 pieces, as with even odds, and I is 14 to 18% of the pieces. For the shaky one at 15 it's 17% and 11, with 25% I pieces.
- **Can a game be called lost early?** Not from a low chance alone, as luck brings many back: of 86 tens by the shaky player at level 10, 52 had been under 3 in a million, a hundredth of the start. Under 1 in 10 million it's nearly safe: 17 of 1,594 tens had been there. Stopping then would save the weak mix 37 to 56% of its pieces, the middling one 19 to 43%, the strong one under 6%.

**A warning helps a weak player far more than extra luck.** From level 12 to 30 the weak mix makes 4 tens in 6,480 games, and the middling one levels off under 3%. Now let the game step in when a landing would leave less than a given share of the best landing's chance of ten, by the strong player's network, and let them choose again by their own lights:

| Warned when the chance left is under | Weak, level 10 | Level 12 | Level 20 | Warnings a game | Middling, level 10 | Level 12 | Level 20 | Warnings a game |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| never | 0 | 0 | 0 | | 0.3% | 0.2% | 2.2% | |
| 1 in 50 of the best | 6.4% | 21% | | 3 to 4 | 16% | 37% | | 4 |
| a tenth | 22% | 45% | 75% | 8 to 9 | 35% | 54% | 84% | 5 to 7 |
| half | 59% | 79% | | 22 | 63% | 81% | | 14 |

It needs both: with the warning at half but no luck neither made a ten in 1,000 games, and at level 5 under 1% did. The deal stays ordinary up to level 12, 14 to 17% repeats, while at 20 it's 29 to 36% with runs of 7 or 8 of one piece. The player always heeds the warning, which people may not. 1,000 games a cell. [Every cell](results/tens/warned.csv).

**Pieces for each perfect ten**, games that fail included:

| Ten-chance level | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| strong | 110 | 130 | 160 | 230 | 340 | 550 | 990 | 1,710 | 2,820 | 4,150 |
| strong, wobbles | 140 | 210 | 340 | 650 | 1,840 | about 14,000 | | | | |
| strong, shaky | 240 | 500 | 990 | 4,630 | about 37,000 | | | | | |

**One ladder does for all three: each level costs the strong player about 1.5 times the one before.** Only the place to start and to stop differs. The weaker the player, the sooner it gets steep.

**Weak points.** 300 to 1,040 games a cell, 1,000 for the first four at most levels from 6 to 15 and at worth +10 and +20, 2,000 for the strong player with ten-chance luck, 8,000 at 0 for it and 4,000 for the wobbling one and the one playing for score: 0 of 300 can still be 1%. No people. Every ten-chance figure uses the strong player's own network to deal. The strong player with search wasn't run.

[Every cell](results/tens/luck.csv), with errors, ways of losing, repeats and droughts. [Levels](results/tens/drop-in-levels.csv), [lost games](results/tens/lost.csv). [`src/tenluck.c`](src/tenluck.c).

### A dealer that knows how steady the player is: no better

**Dealing by a shaky player's own chance of a ten, in place of a strong player's, doesn't move the wall.** At the same departure from even odds it makes no more tens than today's ten-chance luck, and usually fewer. It missed the [pass mark](PLAN.md#a-dealer-that-knows-how-steady-the-player-is-fixed-24-december-before-any-network-was-scored), so there's no longer training and no shared network.

Two networks for each player learned its own chance from its own play: *logarithm* is right on the chance's logarithm, *mean* on the chance itself. 1,000 games a setting, the same seeds for every dealer.

| Player | Departure, nats a piece | Today's dealer | Own chance, logarithm | Own chance, mean | Needed |
|---|---:|---:|---:|---:|---:|
| shaky | .096 (about level 8) | 4.9% | 2.6% | 2.8% | 10% |
| shaky | .166 (about level 10) | 27% | 23% | 21% | |
| shaky | .200 | 38% | 37% | 39% | |
| wobbles | .054 (about level 7) | 9.5% | 6.4% | 4.6% | 14% |
| wobbles | .096 (about level 9) | 42% | 32% | 28% | |
| wobbles | .125 | 76% | 71% | 73% | |

- **Both pass marks are missed by a long way,** and at those two marks the new dealers are behind by more than two standard errors (shaky -2.2 ± 0.8 and -2.1 ± 0.8 points, wobbles -3.2 ± 1.1 and -5.0 ± 1.0). Counted in nats a game, the gaps are smaller for the shaky player and much the same for the wobbling one.
- **The networks aren't good enough where it matters.** With the true chance, power 1 would make every game a ten. They make 44% and 47% for the shaky player and 76% and 81% for the wobbling one, about what today's dealer makes at that departure. Yet the mean network is about right on an empty board: 1 in 1.6 billion for the shaky player, against a rough 1 in a billion measured. (The logarithm one says 1 in 15 billion, as that fitting comes out low.) So the error is probably in boards further on. That wasn't checked directly.
- **The deal looks ordinary for all of them:** 14 to 15% repeats and a longest wait for an I of 11 to 14 pieces.
- **What this doesn't say:** that no such dealer could work. It's one training seed and 3,000 to 4,000 updates for each network. An exact chance might do better, but nothing here points to longer training as the way there.
- **What does help a shaky or weak player** is the [warning above](#perfect-tens-against-luck), not cleverer luck.

[Every setting](results/tens/steady.csv), worked out by [`tools/steadysum.py`](tools/steadysum.py), errors from resampling games. [`src/steady.c`](src/steady.c).

### Pieces for a perfect ten, with restarts

**With search a perfect ten costs about 93,000 pieces if hopeless and poor games are given up, against 151,000 when every game is played out.** That's for the [make-ten player](#playing-for-a-perfect-ten), no new training, even odds and a known last I. The [kinder ending](#playing-for-a-perfect-ten) makes tens 12.25 times as common: about 7,600 pieces against 12,400. Every piece played counts, also in games given up.

| Pieces for each ten | Every game to 100 | New game once it's impossible | Best rule | Games it gives up |
|---|---|---|---|---|
| Without search | 223,600 ± 3,100 | 142,200 ± 1,900 | 127,800 ± 1,800 | 78% |
| With search | 151,400 ± 4,600 | 102,300 ± 3,100 | 92,700 ± 2,900 | 71% |

- **Most of the saving is in noticing that ten is gone.** The best rule takes off another 10% (the first is 1.103 ± 0.009 times the second on the same games with search).
- **Giving up starts late and loosely.** Go on while the chance is above half of what it was at the start with 90 pieces to come, a quarter with 80, an eighth with 70 and a twentieth with 30. A stricter rule, chance over starting chance at least the share of pieces left, gives up 98% of games and needs 1.49 ± 0.09 times as many pieces as the best rule.
- **When:** with search, half of the games given up go by piece 41 and a quarter by piece 26. [The same for 8 and 9 or more](results/restarts-when.csv).
- **Counting:** 600,000 games without search and 40,000 with, seeds 8,000,000 on. The rule comes from 300,000 of those without search and is scored on the others. Tens are counted by the exact chance once it's known, and the player's chance is held there from then on. The kinder figures are calculated. The factor itself was [checked by play](#playing-for-n-or-more-tetrises-first-round). [All rules](results/ten-restarts.csv).

### How kind is a deal? The chance of ten from the pieces alone

![Chance of ten by the number of I pieces, for an even and an odd number of T](results/kind/i-and-t.png)

**Deals differ enormously, and the first 97 pieces show it. The kindest tenth of deals give the perfect-ten player a ten 2.96% of the time, 1 in 34, and hold 56% of all its tens. The unkindest half gives 0.03%, 1 in 3,800.** A network of 14,273 weights reads the pieces in order and says how likely a ten is, with no board and no play. On 800,000 deals it had never seen, what it says is what happens.

The player is the [perfect-ten player](#playing-for-a-perfect-ten) without search. The last piece is a known I and the ending is the kinder one. It makes ten in 0.529 ± 0.006% of these deals, 1 in 189. The last three pieces aren't in the input, because the kinder ending chooses them by the player's board. Instead, the player's chance with three pieces to come is worked out exactly over every ending. So each deal counts with one exact chance, and "tens" below are sums of those.

**By number of I pieces in the first 97:**

| I pieces | Share of deals | Chance of ten | With an even number of T | With an odd number of T |
|---:|---:|---:|---:|---:|
| 8 or fewer | 5.3% | 0.001% | 0.001% | 0 |
| 9–10 | 11.2% | 0.04 ± 0.00% | 0.06 ± 0.01% | 0.02 ± 0.00% |
| 11–12 | 19.2% | 0.15 ± 0.01% | 0.23 ± 0.01% | 0.08 ± 0.01% |
| 13–14 | 22.8% | 0.38 ± 0.01% | 0.56 ± 0.02% | 0.21 ± 0.01% |
| 15–16 | 19.6% | 0.67 ± 0.02% | 0.97 ± 0.03% | 0.37 ± 0.02% |
| 17–18 | 12.5% | 1.03 ± 0.02% | 1.45 ± 0.04% | 0.60 ± 0.02% |
| 19–20 | 6.1% | 1.41 ± 0.04% | 2.06 ± 0.07% | 0.77 ± 0.04% |
| 21–22 | 2.3% | 1.81 ± 0.07% | 2.61 ± 0.13% | 1.00 ± 0.07% |
| 23 or more | 0.9% | 2.12 ± 0.13% | 3.12 ± 0.23% | 1.18 ± 0.12% |

- **T has to come out even.** An even number of T among the 97 makes a ten 2.6 times as likely as an odd number. On a chessboard colouring only a T covers three squares of one colour, so ten Tetrises need an even number, and with an odd one a T has to be one of the two before the last I. No other piece's odd or even matters.
- **S and Z hurt, J and L help, O hurts a little.** At the same number of I, the third of deals with the most S has 0.76 of the average chance, and the third with the fewest 1.21. Z is the same. For J and L it's 1.17 to 1.19 with the most and 0.85 with the fewest. For O it's 0.88 and 1.09.
- **A long wait for an I hurts, even with the same number of them.** With 14 I pieces a ten comes 0.69% of the time if the longest wait is 16 pieces or fewer, and 0.23% if it's 23 to 30. After a wait of 37 or more there was none in 25,185 deals.
- **I pieces are worth more late.** At the same total, many in the last quarter give 1.24 times the average chance, and many in the first quarter 0.81. S and Z do most harm in the last quarter too, and next to none in the first.

**How much does each step add?** Each was fitted on 3 million other deals, with settings chosen on 200,000 more, and tested once.

| What it reads | Log loss | Better than a constant guess by | Added by this step | Variance between games explained | Honest in |
|---|---:|---:|---:|---:|---:|
| Seven counts, and whether each is odd | 0.029888 | 9.4% | 9.4 ± 0.2 | 1.41 ± 0.05% | 18 of 20 groups, worst 3.0 errors |
| Also counts by quarter, waits for I, repeats | 0.028144 | 14.7% | 5.3 ± 0.2 | 2.49 ± 0.08% | 16 of 20, worst 4.8 |
| **All 97 pieces in order** | **0.027273** | **17.3%** | **2.6 ± 0.1** | **3.34 ± 0.11%** | **19 of 20, worst 2.5** |

- **Counts alone don't do nearly as well.** They already say all that counts can: 2,000 deals, each shuffled 50 times and played, put that limit at 1.43 ± 0.22%. The order of the pieces adds more than that again.
- **Most of it stays unknown.** Even the network explains only 3.3% of the difference between games. That is partly because a rare event is mostly chance, and partly because the player can't see what's coming. I haven't measured how much more a better reader could find.

**Is it honest, at the top too?** Test deals by what the network says:

| It says | Deals | On average it says | What happens | Tens behind it |
|---|---:|---:|---:|---:|
| 0 to 0.01% | 216,796 | 0.0017% | 0.0015 ± 0.0005% | 3 |
| 0.01 to 0.1% | 167,019 | 0.0446% | 0.0486 ± 0.004% | 81 |
| 0.1 to 0.5% | 196,255 | 0.257% | 0.265 ± 0.008% | 519 |
| 0.5 to 1% | 92,109 | 0.718% | 0.725 ± 0.02% | 668 |
| 1 to 2% | 72,970 | 1.41% | 1.42 ± 0.03% | 1036 |
| 2 to 4% | 39,272 | 2.76% | 2.74 ± 0.06% | 1078 |
| 4 to 6% | 10,768 | 4.82% | 4.58 ± 0.2% | 493 |
| 6 to 8% | 3,372 | 6.82% | 6.72 ± 0.3% | 226 |
| 8 to 10% | 1,062 | 8.79% | 7.67 ± 0.7% | 82 |
| 10 to 13% | 329 | 11% | 11.2 ± 1% | 37 |
| more than 13% | 48 | 14.5% | 14.6 ± 4% | 7 |

It meets the rule set beforehand: at least 18 of 20 equal groups within two errors, and none further than four. Above 10% there are only 44 tens behind it, so it's right to within about 1.5 points there, not better. Its highest word on any of these deals is 19.9%.

**Are they kind to every player?** Test deals in tenths by what the network says, unkindest first:

| Tenth | It says | Without search | With search, 4,000 deals a tenth | An earlier network, 400,000 deals | Ordinary player: Tetrises | 9 or more |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 0.00% | 0.00% | 0.00 ± 0.00% | 0.00% | 4.9 | 0.0% |
| 2 | 0.00% | 0.00% | 0.00 ± 0.00% | 0.00% | 5.8 | 0.3% |
| 3 | 0.01% | 0.01% | 0.01 ± 0.01% | 0.01% | 6.3 | 1.1% |
| 4 | 0.03% | 0.03% | 0.04 ± 0.02% | 0.03% | 6.6 | 2.9% |
| 5 | 0.08% | 0.09% | 0.11 ± 0.04% | 0.07% | 6.9 | 5.1% |
| 6 | 0.17% | 0.18% | 0.37 ± 0.07% | 0.15% | 7.0 | 7.6% |
| 7 | 0.32% | 0.31% | 0.56 ± 0.08% | 0.29% | 7.2 | 10.5% |
| 8 | 0.59% | 0.62% | 0.96 ± 0.11% | 0.49% | 7.3 | 14.0% |
| 9 | 1.09% | 1.09% | 1.53 ± 0.14% | 0.98% | 7.5 | 17.9% |
| 10 | 3.01% | 2.96% | 4.69 ± 0.26% | 2.69% | 7.7 | 23.7% |

- **With search the same deals are kind,** in the same order. Search makes 1.6 times as many tens on these 40,000 deals. The network's number is for the player without search, so with search a deal's chance is about 1.6 times what it says, [tested below](#and-for-the-player-with-search).
- **The ordinary known-I player,** which wants the most Tetrises, not ten, also does better on them, 7.7 against 4.9 on average. The earlier network is the same player after 6,000 updates, so that isn't an independent check.

**To use it:** [`browser/kind.js`](browser/kind.js) with [`browser/kind.bin`](browser/kind.bin), 57 KB. It takes 97 pieces as numbers 0 to 6 for I O J L S Z T and gives one chance between 0 and 1, in 4 ms here. It agrees with the C to 5 parts in a million on 300 deals. It says nothing useful before 97 pieces are known, and it's about this player, not a person.

[By count of every piece](results/kind/counts.csv), [I with even and odd T](results/kind/i-and-t.csv), [by what it says](results/kind/top.csv), [twenty groups for each step](results/kind/groups.csv), [tenths](results/kind/tenths.csv), [every test deal still alive after 97](results/kind/alive.csv.gz). The network is [`models/hundred/kind-ten.net`](models/hundred/kind-ten.net), by [`src/kind.c`](src/kind.c), [`tools/kind.py`](tools/kind.py) and [`tools/kindmore.py`](tools/kindmore.py). The rule is in [PLAN.md](PLAN.md). One detail was settled on the setting-choosing deals, before the test: a group with no ten at all takes its error from the predicted chance, as its own would be zero.

#### And for the player with search

**Multiply by 1.57. One factor passes the test set beforehand, but on the kindest deals it says about a tenth too much.** The network's number is for the player without search. Search (the best four landings) makes more tens on every kind of deal.

I played 175,740 new deals with search, 5,990 tens in all, with kind deals drawn far more often so that there are tens to count. 105,444 were used to fit, 17,574 to choose settings and 52,722 to test once. In the table each deal is weighted back, so the shares are for ordinary deals.

| The network says | Test deals | Times 1.57 | What happens with search | Tens behind it | Errors apart |
|---|---:|---:|---:|---:|---:|
| below 0.3% | 4,826 | 0.095% | 0.082 ± 0.02% | 8 | −0.6 |
| 0.3 to 0.75% | 7,857 | 0.77% | 0.85 ± 0.07% | 68 | 1.0 |
| 0.75 to 1.5% | 11,628 | 1.67% | 1.65 ± 0.09% | 200 | −0.2 |
| 1.5 to 2.5% | 10,610 | 3.01% | 3.08 ± 0.12% | 333 | 0.5 |
| 2.5 to 4% | 9,517 | 4.90% | 4.60 ± 0.16% | 446 | −1.8 |
| 4 to 6% | 5,649 | 7.57% | 7.09 ± 0.27% | 400 | −1.8 |
| 6 to 9% | 2,238 | 11.2% | 10.4 ± 0.5% | 232 | −1.5 |
| more than 9% | 397 | 16.3% | 13.3 ± 1.4% | 53 | −2.2 |

- **The rule:** at least seven of the eight bands within two errors and all within three, and a line in the log odds no better by more than two errors. Seven are, the worst is 2.2, and the line is no better (0.6 errors worse on ordinary deals, 0.8 better counting each deal once).
- **It isn't quite constant, though.** The top four bands all came out below what it says. That made me look at all 175,740 deals together, after the test and so not part of it: search multiplies the tens by 1.63 ± 0.03 where the network says less than 2.5%, 1.54 ± 0.02 from 2.5 to 6%, and 1.41 ± 0.04 above that. Kind deals leave search less to add.
- **Training the network further on these games** did no better than the line by the rule: 1.5 errors ahead on ordinary deals. It was the most honest of the three, 20 of 20 equal groups within two errors, against 19 for the line and 17 for one factor. I haven't put it in the browser.
- **To use it:** take `kind.js`'s number times 1.57. Where `kind.js` says more than 6%, expect the real chance to be about a tenth lower than that gives.

[Bands for all three corrections](results/kind/search-bands.csv). [Rule](PLAN.md#how-kind-is-a-sequence-item-35-rule-fixed-23-december-before-the-players-network-existed).

#### And for n or more, every n below ten

![How often each goal is made, by the number of I pieces](results/kind/goals-by-i.png)

**The same kind of network says how likely each goal from 1 to 9 is on a deal, and it's honest for all nine. The pieces decide far more here than for ten: on the kindest tenth of deals the player makes 9 or more half the time, on the unkindest tenth 1 time in 4,000.**

The player is the [finished one for n or more](#a-player-for-n-or-more-tetrises-finished), going for exactly that goal, without search, with the last piece a known I. One network of the same shape gives all nine chances from the first 97 pieces. Tested once, on 200,000 deals it had never seen, each played nine times:

| Goal, or more | Made | It says | Unkindest tenth: made | Kindest tenth: made | Better than a constant guess by | Variance between games explained | Honest in |
|---:|---:|---:|---:|---:|---:|---:|---|
| 1 | 99.90% | 99.91% | 99.6% | 100.0% | 6.7 ± 1.3% | 0.2% | 20 of 20 groups |
| 2 | 99.84% | 99.82% | 99.1% | 100.0% | 11.6 ± 1.3% | 0.4% | 20 |
| 3 | 99.51% | 99.53% | 97.2% | 100.0% | 17.5 ± 1.0% | 4.4% | 20 |
| 4 | 98.46% | 98.43% | 91.1% | 99.9% | 21.4 ± 0.6% | 9.7% | 20 |
| 5 | 95.20% | 95.18% | 75.3% | 99.7% | 23.4 ± 0.4% | 17.1% | 20 |
| 6 | 87.05% | 87.09% | 46.5% | 99.2% | 24.0 ± 0.3% | 23.6% | 20 |
| 7 | 70.72% | 70.82% | 16.3% | 95.5% | 23.0 ± 0.2% | 27.1% | 18, worst 2.9 errors |
| 8 | 45.62% | 45.78% | 2.0% | 83.4% | 22.4 ± 0.2% | 26.6% | 19, worst 3.4 |
| 9 | 17.68% | 17.88% | 0.025% | 50.6% | 20.7 ± 0.2% | 18.0% | 19, worst 2.3 |

- **It passes the rule at every goal:** at least 18 of 20 equal groups within two errors and none further than four. With this many deals that's a fine sieve. For 7, 8 and 9 it says 0.1 to 0.2 points too much on average.
- **Order still matters.** The seven counts alone remove 13.2, 12.6 and 11.5% of the log loss for 7, 8 and 9. Counts by quarter and waits for I bring that to 21.0, 20.5 and 18.5%, and the network to 23.0, 22.4 and 20.7%. Each step is more than 30 errors. The two simpler ones learned from 200,000 deals, the network from those and 200,000 played by an earlier version of the player.
- **T doesn't have to come out even here.** 9 or more is made in 17.7% of deals with an even number of T and 17.6% with an odd one. For ten it's 2.6 to 1.
- **A deal that's kind for one goal is kind for another.** Ranked by its chances of 9 and of ten, the order is nearly the same (rank correlation 0.91), and for 7 and ten 0.87.
- **Chances out of order:** on 9.4% of deals it gives 2 or more a higher chance than 1 or more, both of them near 100%. It's never by more than 0.7 points, and by more than a tenth of a point on 0.03% of deals. No other neighbours are ever out of order. Against [ten's own network](#how-kind-is-a-deal-the-chance-of-ten-from-the-pieces-alone), 92 deals of the 200,000 have ten above nine. Taking the smaller of the two mends both.
- **How often 9 is made:** 17.7 ± 0.1% here, against 18.2 ± 0.2% on the 50,000 deals of the player's own final test. I checked that the kinder ending isn't the reason: on 10,000 deals it changed no game. The rest of the goals agree within 0.3 points.
- **Its last chance as the lesson:** the network learned from the player's own chance after 97 pieces, which was honest on 50,000 other deals (9 or 10 of 10 groups for every goal). The test counts goals really made.

**To use it:** [`browser/kind-goals.bin`](browser/kind-goals.bin), 59 KB, with the same [`kind.js`](browser/README.md#how-kind-a-deal-was-for-a-browser). There's no factor for search here, as I haven't measured one.

[Twenty groups a goal](results/kind/goals-groups.csv), [by number of I pieces](results/kind/goals-by-i.csv). Network: [`models/hundred/kind-goals.net`](models/hundred/kind-goals.net), by [`src/kind.c`](src/kind.c) and [`tools/kindgoals.py`](tools/kindgoals.py). The rule, and the change of player before the test, are in [PLAN.md](PLAN.md).

#### Is a kind deal kind to weak players?

**Mostly, but a weak player's own choices matter far more than the deal.** By [the rule fixed before](PLAN.md#how-kind-is-a-sequence-item-35-rule-fixed-23-december-before-the-players-network-existed), what the network says shouldn't be shown to a weak player as how kind their deal was. By Turbo9, 24 December: 400 new deals, each played 50 times by five players who vary their choices a little.

| Player | Tetrises | Spread between games | Between deals | By chance | The deal explains |
|---|---:|---:|---:|---:|---:|
| 3% of units dropped, goal 7 | 6.12 | 2.04 | 1.29 | 1.59 | 39.6 ± 2.3% |
| 21% dropped, goal 5 | 4.59 | 1.55 | .65 | 1.41 | 17.7 ± 1.4% |
| Mixed with an early network, goal 4 | 3.79 | 1.36 | .62 | 1.21 | 20.7 ± 1.5% |
| The same, more of it, goal 3 | 2.13 | 1.26 | .48 | 1.16 | 14.3 ± 1.0% |
| 36% dropped, goal 3 | 2.06 | 1.33 | .30 | 1.29 | **5.2 ± 0.5%** |

Chance here is the same player on the same pieces choosing a little differently. For the strongest the deal explains 35% of whether it makes 7 or more and 22% of 8 or more.

- **The bar was 10% for every player, and one gets 5.** The other bar was agreement of .7 between every two players, and two pairs of ten miss it, at .64 and .68. The other eight are .72 to .95. Both misses are between the weakest mixed player and one with dropped units. [Every pair](results/kind/weak-agree.csv).
- **All five together:** 56% of the spread is who plays, 6% the deal, 4% a deal that suits one player only, and 34% chance.
- **The network already knows most of what a deal does.** What it says goes with each player's average on a deal at .86 to .94, and .67 for the weakest mixed player. The number of I pieces alone manages .51 to .70. So another model would gain little.
- **What the deal is worth to each:** from the unkindest fifth of deals to the kindest, the strongest goes from 4.3 to 7.3 Tetrises, and the two weakest from 1.6 to 2.4 and 2.6. [By fifths](results/kind/weak-read.csv).
- **What this can't tell.** These are five programs built on the same strong network, not people. The mixed ones had 6% of their units dropped to make them vary, and that amount sets how much counts as chance.

[The split](results/kind/weak-split.csv). By [`tools/kindweak.py`](tools/kindweak.py) and [`src/listplay.c`](src/listplay.c).

### A forecast of the points still to come

**The network gives a chance to each of 64 bands of points still to come, and those chances are right.** It's fitted to 600,000 finished games of the 27K network playing greedily, half of them starting from spoiled boards, and judged on 30,000 others:

| positions | topped out later | ended below its 10% mark | below its 50% mark | below its 90% mark | error (CRPS) | error of a table by lines and height |
|---|---:|---:|---:|---:|---:|---:|
| all | 22.4% | 10.3% | 50.3% | 90.1% | 1,346 | 1,562 |
| 1–4 lines left | 17.1% | 10.4% | 50.3% | 90.4% | 134 | 222 |
| 31–60 lines left | 22.2% | 10.3% | 50.2% | 90.1% | 1,204 | 1,422 |
| 101–130 lines left | 24.2% | 10.4% | 50.6% | 90.4% | 2,519 | 2,767 |
| 12–15 rows high | 28.8% | 10.1% | 50.0% | 90.0% | 1,264 | 1,807 |
| 10 holes or more | 60.4% | 10.2% | 50.8% | 90.2% | 1,389 | 3,566 |

![Calibration and two games](results/win/forecast.png)

- It holds within 0.8 points in every group by lines left, height and holes. [All groups](results/win/forecast.csv).
- It's for that player. A stronger or weaker one needs its own fit, or a check.
- Two fifths of the games gave nearly the same error (1,349), so more games won't help.
- Weights: `models/win/forecast-130.pt`, and `.bin` for the C code. Games come from `src/total.c`, the fit and the judging from `win/total.py`.

### Choosing moves by the chance to win

**What failed: choosing by the forecast itself.** Taking the landing with the best chance to win, from the forecasts of both players, lost about 11 points of win share against playing for points. Landings differ little and the errors in their forecast spreads are larger, so the choice mostly finds errors. A forecast can be well calibrated and still too rough to rank landings.

**What failed: training a network that sees the rival and gives points, spread and a win correction at once.** Its points output collapsed within 50 to 300 updates, even with the other two losses at 1% strength in the shared layers. The rival's inputs weren't the cause.

**What works: the chance of reaching a score.** `src/goal.c` starts from the student's forecast of average points P. The log odds of still scoring a need N are 1.7 (P − N) / S + C, where S is the usual miss at that point in the game and C is a trained correction that begins at zero. Against a rival, that chance is averaged over 32 evenly likely final scores from the forecast above.

Even with C = 0 it beats playing for points, only because it knows that some needs are out of reach with the lines left and that points past the need are worth nothing. Of 2,000 games from empty for each need, on the same pieces:

| need (100% is 27,500) | playing for points reached it | C = 0 | difference |
|---|---:|---:|---:|
| 70% | 96.0% | 96.2% | +0.2 ± 0.1 |
| 80% | 93.3% | 93.8% | +0.5 ± 0.2 |
| 90% | 83.0% | 84.1% | +1.1 ± 0.3 |
| 100% | 58.7% | 61.9% | +3.2 ± 0.5 |
| 110% | 27.2% | 31.5% | +4.3 ± 0.5 |
| 120% | 4.6% | 5.4% | +0.8 ± 0.2 |

**In matches, C = 0 wins 53.3 ± 0.4% from 2,000 uneven starts**, against the student playing for points, each start from both sides, while scoring 217 fewer points a game. The starts are pairs of fresh boards within ten lines of each other, half of them spoiled, with a lead that makes the forecast's chance to win anything from 5% to 95%.

**From empty boards, never test against the same network.** Both sides then play the very same game until the first move that differs. C = 0 wins 56.7% that way, with 27% exact ties and 59% of games within 500 points, only by a small edge at the end. Against [another network](models/onephase-2469936583-27800-avg1000.bin) of the same strength the gain is +2.5 ± 0.9 points of win share (50.6% against 48.1% playing for points, 400 games).

**Training C adds much more.** Two networks of 4,500 updates (rates .0002 and .0005), their C averaged, against the second student playing for points. Gains are paired with playing for points against the same rival. Development starts:

| player, no search | 2,000 uneven starts | gain | 4,000 empty boards | gain |
|---|---:|---:|---:|---:|
| playing for points | 50.9 ± 0.6% | | 52.4 ± 0.8% | |
| C = 0 | 53.8 ± 0.6% | +3.0 ± 0.4 | 53.0 ± 0.8% | +0.6 ± 0.4 |
| C trained, last 60 lines only | 57.8 ± 0.6% | +6.9 ± 0.6 | 54.5 ± 0.8% | +2.1 ± 0.7 |
| C trained | 58.5 ± 0.6% | +7.6 ± 0.7 | 56.5 ± 0.8% | +4.1 ± 0.9 |

Either network alone is about 1 to 1.5 points weaker than the average of the two on uneven starts, against the student. Weights: `models/win/goal-32.bin` and `goal-35.bin`.

**It places pieces differently ahead and behind.** The same 3,000 boards were given a lead that makes the forecast 85% sure of winning, then the same deficit. The piece goes elsewhere on 309 (10.3%). Among those it clears one to three lines only when ahead on 90 and only when behind on 28, and the stack is 0.4 ± 0.1 rows higher when behind. The picture shows the first six in file order where only one of the two clears one to three lines. [Every board](results/win/ahead-behind.csv).

![Six boards, ahead and behind](results/win/ahead-behind.png)

S must go by pieces left, not lines left. By lines, a player who is behind hoards lines to keep its S wide.

**Against a player with search, C still helps, but the search is worth far more.** 1,600 games from empty boards against `onephase-2469936583-27800-avg1000.bin` with its full search, about three pieces ahead. The player here has no search:

| player, no search | win share | gain, paired |
|---|---:|---:|
| student, playing for points | 21.4 ± 1.0% | |
| student, C = 0 | 22.7 ± 1.0% | +1.3 ± 0.5 |
| student, C trained | 26.2 ± 1.1% | +4.8 ± 1.3 |

**Searching while aiming to win beats the same search aiming for points**, even with C = 0. That rival's own network, looking two ahead (the best 5 landings, then the best 3 replies), 1,200 games against the full player: 53.0 ± 1.4% aiming to win and 48.6 ± 1.4% for points, paired +4.3 ± 1.3. It scores 200 fewer points and tops out in 14% of games instead of 8%.

### When Tetrises decide the game

Everything above goes by NES score. Since 23 December the winner is whoever makes more Tetrises, and with equal counts whoever made their last one earlier. "Earlier" is counted in pieces placed. The same piece, or no Tetris on either side, is a draw.

- Counts are equal in 10 to 14% of games between level players, so the tie rule matters. It leaves 4 to 7% of games drawn.
- The forecast fits again: of 9,499 fresh positions of the 340 record player, 10.8%, 49.7% and 89.1% end below its 10%, 50% and 90% marks. It needed 6,400 games and 1.5 minutes of fitting, starting from the forecast above. The unit is now Tetrises, so there are 34 counts instead of 64 bands.

**With C = 0, aiming to win is no longer shown to help.** Player: a network that plays only for Tetrises, stopped early (6,000 of 24,000 updates). Development starts from empty boards:

| player | rival | games | aiming for Tetrises | aiming to win | gain, paired |
|---|---|---:|---:|---:|---:|
| no search | another such network, no search | 4,000 | 50.0 ± 0.8% | 50.1 ± 0.8% | +0.1 ± 0.3 |
| two ahead (5, then 3) | 340 record player, full search | 1,200 | 51.3 ± 1.4% | 52.3 ± 1.4% | +1.0 ± 1.1 |

Measuring S on the player's own games instead of the rival's makes no difference (+1.1 ± 1.2).

**The finished network and a trained C.** The player is `models/taught/tetris-only-1-24000-avg3000.bin`, with two C networks averaged (4,000 updates). The search is now the record player's own, up to three pieces ahead, but adds up the chance to win, scaled so that the price of time keeps its meaning. The rival is the full 340 record player. Development starts, gains paired with aiming for Tetrises:

| time per move | starts | aiming for Tetrises | C = 0 | C trained |
|---|---|---:|---:|---:|
| equal to the rival's | 1,200 empty | 53.0 ± 1.4% | +2.3 ± 1.4 | +0.7 ± 1.6 |
| equal to the rival's | 1,000 uneven, both sides | 52.5 ± 1.1% | +0.1 ± 0.6 | +1.2 ± 0.8 |
| 3 to 4 times | 1,200 empty | 54.9 ± 1.4% | | +0.9 ± 1.6 |
| no search, against the second such network | 4,000 empty | 51.0 ± 0.8% | +0.3 ± 0.4 | +2.7 ± 0.9 |

- **C helps without search, but with search these first C networks cost as much as they gained.** At equal time two of them leave room for much less looking ahead (price .01 instead of .00115). One network trained for longer [did gain](#aiming-to-win-at-equal-time-confirmed-on-fresh-starts).
- Aiming for Tetrises, this player tops out in 22% of games and the record player in 6%, yet it's no worse at winning.

### Aiming to win, at equal time: confirmed on fresh starts

**One C network trained for 9,000 updates wins more games than the same search aiming for Tetrises, in the same time.** The version, the starts and the measure were fixed before any of these games, and they were played once. The rival is the best player until 23 December (`five-pair-1-24000-avg3000`, price .00115, up to three ahead, playing for NES score). Both versions of the player use `tetris-only-1-24000-avg3000`:

| fresh starts | aiming for Tetrises, price .00115 | aiming to win, price .005 | gain, luck out (fixed as the measure) | gain, plain |
|---|---:|---:|---:|---:|
| 2,000 uneven, from both sides | 51.4 ± 0.5% | 53.3 ± 0.5% | **+3.4 ± 0.5** | +2.0 ± 0.6 |
| 4,000 empty | 53.8 ± 0.8% | 55.9 ± 0.8% | **+2.3 ± 0.6** | +2.1 ± 0.9 |

- **Time per move:** 2.50 ms against 2.53 on uneven starts and 1.84 against 1.90 on empty ones.
- **It wins more with fewer Tetrises:** 23.86 a game from empty against 24.46, and it tops out in 32% of games, not 23%. The rival makes 24.29 and tops out in 6%.
- **Most of the gain is when behind or close.** With luck out it's +4.0 ± 0.8 two or more Tetrises behind, +4.0 ± 0.8 within one, and +1.5 ± 0.9 two or more ahead.
- **Next:** it [gains on top of the newest best player's search too](#aiming-to-win-with-the-newest-best-players-search).
- [Every game](results/win/playing-to-win-fresh.csv.gz). Weights: `models/win/goal-tetris-65.bin` (rate .0005), rival's forecast `forecast-130-tetris-record.bin`.

**It still places pieces differently ahead and behind.** The same 3,000 boards from the rival's games were given a lead that makes the forecast 85% sure of winning, then the same deficit. Without search, the piece goes elsewhere on 350 (11.7%). Among those it clears one to three lines only when ahead on 65 and only when behind on 24, and the stack is 0.2 ± 0.1 rows higher when behind. The picture shows the first six in file order where only one of the two clears one to three lines. [Every board](results/win/ahead-behind-tetrises.csv.gz).

![Six boards, ahead and behind in Tetrises](results/win/ahead-behind-tetrises.png)

**Taking the luck out.** With `LUCK=1` a game adds up how lucky each piece was: the chance to win after both sides place it, less the average of that chance over all seven pieces. It averages to nothing, changes no moves, and is worth about twice as many games for about 10% more time. In the uneven games above, the player aiming to win had bad luck, −1.6 ± 0.7, which is why the plain gain is smaller. Over four sets of games its luck was −1.6, +0.1, +1.2 and −1.3, so that is chance.

**What didn't gain at equal time.** Development starts, against the same baseline, luck out. The winner was the best of these, which is why it needed fresh starts:

| version | price | 1,000 uneven | 1,200 empty |
|---|---:|---:|---:|
| one C, 9,000 updates | .005 | +1.2 ± 0.7 | +3.8 ± 1.1 |
| two C averaged, 9,000 updates | .01 | +0.4 ± 0.6 | +2.6 ± 1.1 |
| C = 0 | .0022 | −0.1 ± 0.5 | +0.9 ± 0.9 |
| C only for the player's own landing, not in the look ahead (`AT_ROOT=1`) | .0018 | +0.3 ± 0.7 | +1.0 ± 1.1 |

### Aiming to win with the newest best player's search

**The same C network, unchanged, still gains on top of the better search, and beats the newest best player itself 52 to 48.** That player (`tetris-only-1-24000-avg3000`, price .0002) has a pruner and search table fitted to its own network. Here both versions use them. [The plan](PLAN.md#does-aiming-to-win-still-gain-with-the-newest-best-players-search-fixed-23-december-before-any-game) was fixed before any game, and the starts are all new:

| starts | rival | aiming for Tetrises, price .0002 | aiming to win, price .0018 | gain, luck out (fixed as the measure) | gain, plain |
|---|---|---:|---:|---:|---:|
| 2,000 uneven, from both sides | older best player | 51.7 ± 0.5% | 53.9 ± 0.5% | **+2.2 ± 0.5** | +2.7 ± 0.6 |
| 4,000 empty | older best player | 55.1 ± 0.6% | 58.1 ± 0.6% | **+3.0 ± 0.6** | +3.3 ± 0.9 |
| 2,000 uneven, from both sides | newest best player itself | 50%, by symmetry | 52.1 ± 0.5% | **+2.1 ± 0.5** | +2.7 ± 0.5 |

The win shares have luck out too.

- **Time wasn't quite equal on each kind of start.** The price was set for equal time over both kinds together. Aiming to win took 2.83 ms a move against 2.58 on uneven starts (10% more), 2.08 against 2.34 on empty ones (11% less), and 2.95 against its rival's 2.65 in the direct match.
- **More time isn't the reason.** As a check added after seeing those times, the newest best player got 21% more time (price .00014) in the direct match. It won 50.1 ± 0.2% plain and 50.4 ± 0.4% with luck out. Aiming to win is still 1.7 ± 0.4 points above that.
- **It gains about the same from any lead** on these uneven starts, luck out: +2.6 ± 0.8 two or more Tetrises behind, +2.0 ± 0.8 within one, +2.1 ± 0.9 two or more ahead. The smaller gain when ahead in the first test didn't repeat.
- **It still wins with fewer Tetrises:** 24.07 a game from empty against 24.57, topping out in 29% of games, not 23%.
- **Its forecast is of the older best player's games,** in the direct match too. One made from the newest player's own games [did no better](#refitting-its-forecasts-to-the-newest-best-player-no-gain).
- [Every game](results/win/playing-to-win-newest-search.csv.gz).

### Refitting its forecasts to the newest best player: no gain

**The player that aims to win leans on two older measurements, and redoing them for the newest best player doesn't help.** Development starts: 1,000 uneven, both seats, against the newest best player itself, price .0021, which takes about equal time here (2.62 ms a move against 2.55). Gains are against the version as it was, which wins 51.3 ± 0.7% with luck out:

| change | gain, luck out | gain, plain |
|---|---:|---:|
| the rival's forecast fitted to 6,400 of the newest player's own games | −0.5 ± 0.5 | +0.6 ± 0.5 |
| its own misses measured on its games with search, not without | 0.0 ± 0.4 | −0.1 ± 0.5 |
| the same, with the average miss added to its forecasts | −1.2 ± 0.7 | −0.5 ± 0.8 |

- **The old forecast was already nearly right.** On 800 held-out games of the newest player its average error (CRPS) is 1.068 Tetrises, against 1.058 for the new one. Knowing only the lines left and the height gives 1.383. Fitting for 1.5 minutes instead of 0.6 overfits, 1.084.
- **Correcting a real bias didn't help either.** With search the player makes 24.4 Tetrises from empty and without it 22.2, and its forecasts are of play without search. Yet adding the difference looks worse, if anything.
- So nothing here went to a fresh test, and the version confirmed above stands. [Every game](results/win/playing-to-win-refits.csv.gz).

### Playing to win with the new best network

**It holds for the new best network too: aiming to win beats that player itself 52 to 48, in the same time per move. With search, on uneven starts, the correction trained for the network before does as well.** The network is `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`. The rival is the same network, pruner and table aiming for Tetrises at price .00028, the best player at 340 pieces. [The plan](PLAN.md#playing-to-win-with-the-new-best-network-fixed-23-december-1405-utc-before-its-correction-was-trained-and-before-any-of-these-starts) was fixed first. 2,000 new uneven starts, played once from both sides, price .0028 to aim to win:

| correction (C) trained on games of | games won, luck out (fixed as the measure) | games won, plain | ms a move, against its rival's | Tetrises, against its rival's |
|---|---:|---:|---:|---:|
| this network (the test) | **52.1 ± 0.5%** | 52.0 ± 0.5% | 2.42 v 2.47 | 11.46 v 11.79 |
| the network before it (beside the test, deciding nothing) | 52.8 ± 0.5% | 52.9 ± 0.5% | 2.63 v 2.62 | 11.41 v 11.79 |

- **The new correction is no better than the old one:** 0.7 ± 0.5 points behind it on the same starts, luck out, and 0.9 ± 0.6 plain. That's too little to call it worse. The old one also gained 1.7 ± 0.7 on 1,000 development starts against this rival.
- **But the old correction doesn't carry over without search.** From empty boards, 6,000 games each on the same pieces against the same network aiming for Tetrises, neither searching: the new correction wins 52.5 ± 0.6% and the old one 48.7 ± 0.6%, worse than not aiming to win at all. The new one is 3.8 ± 0.8 points better. (Checked after the test, 16:16 UTC, plain shares. [Every game](results/win/playing-to-win-corrections-no-search.csv.gz).)
- **So a new network needs its own correction for play without search.** With search the old one has done as well on uneven starts and [from empty boards](#handicapped-games-first-round), and skipping the training saves an hour and a quarter of the script below. Both networks are from one line, so one from elsewhere may still need its own.
- **Empty boards** weren't part of this test. The gain there was +3.0 ± 0.6 [with the player before](#aiming-to-win-with-the-newest-best-players-search), and only +0.9 ± 1.1 [with this one](#handicapped-games-first-round). [8,000 more deals](#where-playing-to-win-gets-its-edge) then made it +2.5 ± 0.4.
- [Every game](results/win/playing-to-win-new-best-network.csv.gz). The new correction is `models/win/goal-tetris-leaffit-65.bin`.

### Handicapped games, first round

**A tiny handicap cancels playing to win. Two of the best 340 network, one aiming to win and one for Tetrises, are even at a favour of 0 to the rival, 0.02 at most (95%), while a favour of .25 is worth 20 points of win share. Whether the edge grows or shrinks with the handicap stays open.** From empty boards the edge is so small here that this round couldn't measure how it changes. [The plan](PLAN.md#handicapped-games-first-round-fixed-23-december-1620-utc-before-any-scored-game) was fixed first. Favour is kinder pieces for one side. 130 lines, search up to three ahead, about equal time, price .0017 to aim to win, 1,200 games at favour 0 and 900 at each other setting, once. Games won, luck out, then plain:

| favour | who has it | aiming for Tetrises | aiming to win | edge, luck out | edge, plain |
|---|---|---:|---:|---:|---:|
| 0 | nobody | 50%, by symmetry | 50.9 ± 1.1%, 50.8 | +0.9 ± 1.1 | +0.8 ± 1.4 |
| .25 | the rival | 29.4 ± 1.2%, 29.6 | 31.6 ± 1.2%, 33.4 | +2.3 ± 1.3 | +3.8 ± 1.8 |
| .25 | the player itself | 70.6 ± 1.2%, 70.4 | 71.1 ± 1.3%, 71.2 | +0.5 ± 1.8 | +0.8 ± 1.7 |
| .75 | the rival | 12.3 ± 0.9%, 13.1 | 14.5 ± 1.0%, 13.7 | +2.2 ± 1.0 | +0.6 ± 1.3 |
| .75 | the player itself | 87.7 ± 0.9%, 86.9 | 86.8 ± 1.2%, 88.7 | −1.0 ± 1.5 | +1.8 ± 1.2 |

- **Grow or shrink: no change seen.** The mean edge over both ways is +1.4 ± 1.0 at .25 and +0.6 ± 0.8 at .75. At .75 it's 0.2 ± 1.4 less than at 0, so a change of 2 or 3 points either way isn't ruled out.
- **From empty boards, the edge isn't shown for this network by these games.** ([It is now](#where-playing-to-win-gets-its-edge), +2.5 ± 0.4.) +0.9 ± 1.1 fits both nothing and the 2 points confirmed [on uneven starts](#playing-to-win-with-the-new-best-network). The network before it gained [+3.0 ± 0.6 from empty](#aiming-to-win-with-the-newest-best-players-search), against an older rival.
- **The older correction isn't worse here:** 51.5 ± 1.1%, 0.6 ± 1.1 more than the new one on the same games (plain 3.2 ± 1.6 more). So what hurt it without search was the lack of search, not the empty boards.
- **A hint, looked for afterwards:** the gain may come from the side that's behind. With luck out it's a little over 2 points at both handicaps when the rival is favoured, and about 0 when the player is. Plain shares don't show it at .75. It needs new games before anyone relies on it.
- **Limits:** neither player is told of the favour, and the forecast of the rival is of even pieces. A player that knew it was outmatched might gain more.
- About 98% of turns deal both sides the same piece at .25, and 94% at .75. [Every game](results/win/handicap-1.csv.gz), [`tools/handicap.sh`](tools/handicap.sh).

### Where playing to win gets its edge

**There is an edge from empty boards: 52.5 ± 0.4% of games won against the best 340 player itself, at equal time in the ordinary build ([the faster one](#the-win-player-in-the-faster-build) is still 10% short of that). It arises about equally when behind and when level, and none is seen when ahead.** [The plan](PLAN.md#where-does-playing-to-win-get-its-edge-fixed-23-december-2100-utc-before-any-of-its-test-games) was fixed first. 8,000 new deals from empty boards, 130 lines, search up to three ahead, played once.

| win share over 50, points | luck out, with the twin's too (fixed as the measure) | luck out | plain |
|---|---:|---:|---:|
| the whole edge | **+2.5 ± 0.4** | +3.0 ± 0.4 | +2.4 ± 0.5 |

On each deal the Tetris player also takes over from the one aiming to win after 0, 50, 100, ... pieces. The difference between two neighbouring takeovers is what those 50 pieces of aiming to win were worth, and the parts add up to the whole exactly:

| in Tetrises made, at the start of the 50 pieces | share of the game | part of the edge | plain | each 50 pieces there: edge | Tetrises | topping out by the end of the game, points |
|---|---:|---:|---:|---:|---:|---:|
| behind | 27% | **+1.3 ± 0.3** | +1.2 ± 0.4 | +0.7 ± 0.1 | −0.10 ± 0.02 | +2.5 ± 0.3 |
| level | 41% | **+1.4 ± 0.4** | +1.2 ± 0.6 | +0.5 ± 0.1 | −0.06 ± 0.02 | +0.5 ± 0.2 |
| ahead | 32% | −0.2 ± 0.3 | 0.0 ± 0.4 | −0.1 ± 0.1 | −0.07 ± 0.01 | −0.9 ± 0.2 |

- **No one place has most of it.** The plan called the edge mostly from a place holding over half. Behind has 53% and level 56%, as ahead is a little under nothing, so that rule picks both and settles nothing. For each 50 pieces, behind and level aren't told apart either.
- **It pays for the edge in Tetrises:** 24.16 a game against 24.69, topping out in 31.7% of games against 27.9%. Of the 0.53, it gives up 0.19 ± 0.03 when behind, 0.18 ± 0.05 when level and 0.15 ± 0.03 when ahead, where it gains nothing by it.
- **It does take risks when behind and play safe when ahead, but only the risks pay.** Behind, it tops out more and wins more. Ahead, it tops out less and gives up about as many Tetrises, which cancels. Most it could be gaining there is about 0.4 points in all.
- **One Tetris behind is where it gains fastest:** +1.0 ± 0.3 for each 50 pieces, and +1.0 of the whole. Further behind there's little: +0.3 ± 0.1 at two, about nothing beyond. (By lead, deciding nothing.)
- **By the forecast chance of winning** it's the same picture: +1.2 ± 0.2 from under 40%, +0.9 ± 0.4 between, +0.4 ± 0.3 from over 60%.
- **The earlier +0.9 ± 1.1** from [1,200 games](#handicapped-games-first-round) was the same edge measured too coarsely: 1.4 standard errors lower.
- **Time:** 3.23 ms a move against 3.24.
- **Limits:** the rival is a copy of the same network, so both start alike. A part is what 50 pieces of aiming to win are worth when the Tetris player finishes the game.
- [Every takeover](results/win/where-the-edge-is.csv.gz), [`tools/win_split.sh`](tools/win_split.sh) to play them and [`tools/win_split.py`](tools/win_split.py) to read them.

**What it does differently.** In the first 1,200 of these games, the Tetris player was asked for its landing on every board the one playing to win met, about 400,000 of them. They agree on 93%. Where they don't:

| for every 1,000 pieces, on the same boards | behind | level | ahead |
|---|---:|---:|---:|
| landings that differ | 78 | 57 | 63 |
| clears of one to three lines among those: playing to win / Tetris player | **5.8 / 14.4** | 4.5 / 5.2 | **9.3 / 3.2** |
| top of the stack, rows, playing to win less Tetris player, on the landings that differ | +0.17 ± 0.02 | −0.21 ± 0.02 | −0.22 ± 0.02 |
| holes, the same way | −0.42 ± 0.03 | −0.47 ± 0.02 | −0.11 ± 0.02 |

- **Behind, it won't spend lines on small clears.** Lines are limited to 130 and only four at a time make a Tetris, so a small clear gives one away for a lower, safer stack. Behind, it keeps the lines, keeps stacking high and waits for the I. Sometimes that kills it, but it would mostly have lost anyway.
- **Ahead, it's the other way round:** it clears a line or two to bring the stack down, three times as often as the Tetris player.
- **Level, it's tidier:** about as many small clears, a lower top and fewer holes.
- These describe what it does and don't prove which habit earns the points. The boards are those the one playing to win gets into.

![The same board and piece, played both ways: twice when one Tetris behind, once level, once two ahead](results/win/where-the-edge-is.png)

These were picked from the boards where its own forecast sees the most to gain, so they're clearer than most. Made with `goal differ`, [`tools/win_moves.py`](tools/win_moves.py) and [`tools/win_moves_draw.py`](tools/win_moves_draw.py).

**Ordinary boards** are less dramatic. The rule: take the test deals in order, and from each deal the middle one of the landings that differ, while the rival is still playing. Five deals at one Tetris behind, where it gains fastest, then three level and three at one ahead. Most differences are worth a few tenths of a point by its own forecast, and now and then one is worth ten.

![Five ordinary boards with one Tetris behind, played both ways](results/win/edge-boards-behind.png)

Three each [when level](results/win/edge-boards-level.png) and [one ahead](results/win/edge-boards-ahead.png).

### How much more there is in playing to win

**About 4.6 ± 0.5 more points of win share a game, by playing its close calls out: nearly twice the edge it has now.** So 52.5% isn't the limit, though a network will hold only part of this. [The plan](PLAN.md#how-much-more-is-there-in-playing-to-win-fixed-24-december-0105-utc-before-any-of-its-test-games) was fixed first, and asked for 1.5. 360 new deals from empty boards, 130 lines, the player that aims to win against the best 340 player, played once.

At 12,050 of its moves, its own landing and up to three others within 1 point of it were each played on for 10 pieces, 128 times on the same pieces. The best was then scored on 128 new playouts. *Room* is the mean gain at a move times the moves in a game.

| room, points of win share a game | share of moves | after 10 pieces | after 30 pieces | landings changed a game |
|---|---:|---:|---:|---:|
| **whole game** | | **+4.6 ± 0.5** | **+5.0 ± 0.8** | 22.7 of 337 |
| behind | 28% | +1.6 ± 0.3 | +1.9 ± 0.5 | 6.7 |
| level | 36% | +1.8 ± 0.3 | +2.1 ± 0.5 | 8.3 |
| ahead | 36% | +1.2 ± 0.2 | +1.0 ± 0.4 | 7.7 |
| 100 to 130 lines left | 28% | +1.0 ± 0.2 | +0.8 ± 0.2 | 6.1 |
| 60 to 99 | 30% | +1.1 ± 0.2 | +1.2 ± 0.3 | 6.2 |
| 30 to 59 | 21% | +1.1 ± 0.2 | +1.2 ± 0.4 | 4.7 |
| 1 to 29 | 20% | +1.4 ± 0.3 | +1.7 ± 0.6 | 5.8 |

- **It's spread over the game.** Behind, level and ahead all have some, and so does every stage. For each move it's a little richer when behind and in the last 30 lines.
- **Ahead has room too,** though [aiming to win gains nothing there today](#where-playing-to-win-gets-its-edge).
- **Half of it is in about two landings a game.** The tenth of the changes with the largest lead when they were chosen gain 1.0 point each on new playouts, +2.3 a game. The half with the smallest lead gain 0.04 each.
- **None of it is in the very end, so an exact count of the ending isn't worth building.** The last 10 pieces hold +0.02 ± 0.06 points, where 0.5 was asked, and the last 15 hold +0.09 ± 0.09. The last 30 hold +0.7 ± 0.3. This was read later from the same positions, with the 10 pieces and the 0.5 set first. The last 30 weren't tested.

| last pieces of the player's game | positions | after 10 pieces | after 30 pieces |
|---:|---:|---:|---:|
| 3 | 106 | +0.02 ± 0.02 | +0.02 ± 0.02 |
| 6 | 217 | +0.05 ± 0.04 | +0.03 ± 0.04 |
| **10** | 361 | **+0.02 ± 0.06** | −0.04 ± 0.06 |
| 15 | 522 | +0.09 ± 0.09 | +0.03 ± 0.10 |
| 20 | 692 | +0.48 ± 0.28 | +0.67 ± 0.36 |
| 30 | 1,033 | +0.69 ± 0.29 | +0.94 ± 0.47 |
| 50 | 1,718 | +0.97 ± 0.30 | +1.38 ± 0.55 |

- **The network isn't just agreeing with itself:** 30 pieces on, where it has less say, the gain is no smaller (+0.3 ± 0.5).
- **The check on the measure is only a rough one.** The Tetris player's own landings should cost about 2.5 points a game, from whole games. They cost 2.7 ± 1.0 after 10 pieces and 1.2 ± 1.0 after 30: both fit, neither pins it down.
- **Limits:** it's the gain of changing one landing and then playing as now, added up over the game. The players that play on don't search. It's room for this way of choosing: perfect choices would find more. At 340 pieces a network fitted to playouts kept [about a sixth](#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly) of what they knew, which here would be under a point.
- [Every candidate](results/win/room.csv.gz), [`tools/winroom.sh`](tools/winroom.sh) to make them and [`tools/winroom.py`](tools/winroom.py) to read them.

### Can the win network learn from its close calls? Not at this size

**No gain: −0.2 ± 0.3 points of win share a game, so there was no race.** The network was shown the lines left, then taught by playouts of 313,591 close calls. [The plan](PLAN.md#can-the-win-network-learn-from-its-close-calls-or-from-seeing-the-lines-left-fixed-24-december-0338-utc-before-any-fresh-deal-is-read) was fixed first, and asked for at least 1.0 before a race.

The check: on 240 new deals, today's player that aims to win plays its games against the best 340 player. Wherever the new one would land elsewhere, both landings are played on 128 times on the same pieces.

| points of win share a game, new less today's | |
|---|---:|
| **after 30 pieces** | **−0.23 ± 0.31** |
| after 10 pieces | −0.22 ± 0.22 |
| behind / level / ahead, after 30 | −0.23 ± 0.18 / −0.18 ± 0.19 / +0.18 ± 0.13 |
| landings changed a game | 10.0 |

- **It rules out the point we were after:** two standard errors up is +0.4, of [4.6 to 5.0 points of room](#how-much-more-there-is-in-playing-to-win).
- **It did learn something, but that didn't reach its play.** On 300 deals it hadn't seen, its error on the gaps between landings fell by 0.018 ± 0.008, from 0.558 (points squared), and choosing one piece ahead it gained 0.42 ± 0.13 points a deal on the sampled moves. It was the best of four on those deals, so both flatter it. The player in the check looks up to three ahead, which may already find what the network learned. That wasn't tested.
- **Four times the labels helped little:** the error was 0.542 after 80,291 positions and 0.539 after 313,591.
- **Seeing the lines left, alone,** gave +0.2 ± 0.3 and +0.3 ± 0.3 on 120 development deals for two seeds. That's no clear gain either way.
- **So 52.5%, at equal time in the ordinary build, stands** for this size and search. The room is real, but playouts found it with 128 games a landing, and this network couldn't hold it. [A few playouts during play](#a-few-playouts-during-play-at-the-closest-calls-no-better-than-more-search) do no better than more search. A larger network hasn't been tried.
- **Limits:** today's network plays on after each landing, which leans a little to today's player. A difference of a few tenths either way can't be seen here.
- [Every changed landing](results/win/close-calls-gate.csv.gz), read by [`tools/wingate.py`](tools/wingate.py); [`src/winfit.c`](src/winfit.c) makes the labels, the fit and the check.

### Aiming to win is worth more with more time

**Given ten times the time a move, both sides alike, the edge of aiming to win grows from 1.2 to 3.3 points of win share.** The change, +2.1 ± 0.5, is over four errors, by the reading [fixed beforehand](PLAN.md#does-aiming-to-win-gain-more-with-more-time-fixed-24-december-1053-utc-before-any-of-its-games). I expected about the same at every speed, and was wrong.

The same 12,000 new deals at each speed, 130 lines from empty boards, against the best Tetris player with the same network. Win share over 50%:

| time a move, today's = 1 | luck out | plain | Tetrises, to win v rival | topped out, to win v rival |
|---|---:|---:|---:|---:|
| 0.3 | +1.2 ± 0.35 | +1.4 ± 0.4 | 23.89 v 24.54 | 34% v 29% |
| 1 | +2.4 ± 0.35 | +3.0 ± 0.4 | 24.15 v 24.64 | 32% v 28% |
| 3.2 | +3.3 ± 0.35 | +3.4 ± 0.4 | 24.22 v 24.71 | 31% v 26% |

- **Where the rise is:** 0.3 to 1 gives +1.2 ± 0.5, and 1 to 3.2 gives +0.9 ± 0.4 (plain +0.4 ± 0.6). Each is just over two errors, so whether it's levelling off isn't known.
- **At today's speed** it agrees with the 52.5 ± 0.4% [found before](#where-playing-to-win-gets-its-edge), on new deals.
- **Not simply "less search, less edge":** with [no search at all](#playing-to-win-with-the-new-best-network) the edge was 2.5 ± 0.6. So the low figure at 0.3 may be partly about how short searches suit each player: the pruner and table were fitted for the usual speed. That wasn't tested.
- **Whose clock:** equal time holds in the ordinary build, where the prices were set. The games ran in the faster build before [its correction was sped up](#the-win-player-in-the-faster-build). There the player aiming to win took 1.38, 1.36 and 1.26 times its rival's time, from fast to slow. Its extra time shrinks as its edge grows, so that doesn't explain the rise.
- **Limits:** one network, at most three ahead.

[Every game](results/win/three-speeds.csv.gz), read by [`tools/win_speeds.py`](tools/win_speeds.py).

### With today's parts lent to it, the recipe's network does gain from aiming to win

**+1.4 ± 0.5 points at about equal time, over the +1 [asked beforehand](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games).** So the network made from random weights can play to win. It lacked the parts. Its own correction with the formula had [lost 1.2](#the-simplest-way-to-a-win-player-failed-the-recipes-network-gains-nothing-from-aiming-to-win).

6,000 new deals of 130 lines, up to three ahead, `simple-20261226` on both sides. One aims to win with today's correction and forecast of the rival, neither trained on this network's games:

| | aiming to win | for Tetrises |
|---|---:|---:|
| win share over 50, luck out (the measure) | **+1.37 ± 0.48** | |
| plain | +0.93 ± 0.62 | |
| Tetrises | 23.54 | 24.44 |
| topped out | 31.9% | 22.8% |
| ms a move | 2.05 | 2.12 |

- **It had 3.4% less time than its rival,** just over the 3% I'd allowed. If anything that hides a little of the gain.
- **It's 2.9 errors from nothing, but under one from the +1 asked,** so it could really be less than 1.
- **It pays more than today's player does:** 0.9 Tetrises a race and 9 points more topping out, against 0.5 and 4 for a gain of [+2.2 ± 0.5](#the-simple-version-fails-on-a-good-network-too-playing-to-win-needs-its-other-parts). The two gains, on different deals, aren't told apart.
- **Not shown:** that parts of its own would do as well or better, or which of the two matters.
- Both sides play in the full build, which is slower for this network than its own.
- [Every game](results/win/win-parts-recipe.csv.gz), made by [`tools/win_parts.sh`](tools/win_parts.sh) with `KINDS=whole`.

### The simple version fails on a good network too: playing to win needs its other parts

**With today's network, no correction and a formula for the rival's count, aiming to win gains nothing at equal time: −0.1 ± 0.35 points. With the correction and the forecast network it gains +2.2 ± 0.5.** So the recipe's network wasn't the only thing wrong with [the simplest version](#the-simplest-way-to-a-win-player-failed-the-recipes-network-gains-nothing-from-aiming-to-win): a good network doesn't rescue it. [The plan](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games) said beforehand what each outcome would mean, and this is its second.

Each plays the same network's Tetris-only self on the same 6,000 new deals of 130 lines, up to three ahead:

| | simple | its rival | whole | its rival |
|---|---:|---:|---:|---:|
| win share over 50, luck out (the measure) | **−0.12 ± 0.35** | | **+2.18 ± 0.49** | |
| plain | +0.28 ± 0.62 | | +1.98 ± 0.62 | |
| Tetrises | 24.56 | 24.65 | 24.14 | 24.65 |
| topped out | 31.6% | 28.5% | 32.2% | 28.5% |
| time a move, its rival's = 1 | 0.993 | | 0.980 | |

- **The other parts are worth 2.3 ± 0.6 points,** paired by deal (plain 1.7 ± 0.7).
- **Which of the two, this doesn't say.** The correction and the forecast were added together. Nor does it clear the recipe's network, where today's correction with the formula got only +0.7 ± 0.45 in 2.3 times the time.
- **Prices for equal time in this build,** from times alone on 320 other deals: .00103 simple, .00205 whole.
- **Today's edge holds with the repaired forecast,** at equal time and on new deals.
- **The fast build is now checked as it's made.** `make goal` with `SWIFT=2` compares its forecast of the rival's count with a plain build's on 400 boards, and leaves no program if any is over .05 Tetrises out. The repaired build is .004 out at most. With the fault put back it's 8.2 out, and the build stops.
- [Every game](results/win/win-parts.csv.gz), made by [`tools/win_parts.sh`](tools/win_parts.sh).

### The simplest way to a win player: failed, the recipe's network gains nothing from aiming to win

**Aiming to win costs the [recipe's](RECIPE.md) network 1.2 ± 0.3 points of win share, where today's player gains over 2.** It needed +1.5. [The plan](PLAN.md#from-random-weights-to-a-player-that-plays-to-win-as-simply-as-possible-fixed-24-december-2204-utc-before-any-game-is-scored) was fixed first. The player is `simple-20261226` with a correction of its own (9,000 updates, 55 minutes with four fits at once) and a formula for the rival's final count, against its own Tetris-only self. 12,000 new deals, 130 lines, empty boards, up to three ahead, once:

| | aiming to win | for Tetrises |
|---|---:|---:|
| win share over 50, luck out (the measure) | **−1.24 ± 0.26** | |
| plain | −1.36 ± 0.44 | |
| Tetrises | 24.08 | 24.53 |
| topped out | 28.6% | 23.2% |
| ms a move | 1.99 | 2.24 |

Its price left it 11% short of its rival's time, a fault of the test. The match with today's best win player, the shorter trainings and the repeat weren't run.

**Then I swapped parts to find the cause, and no single one explains it.** This is diagnosis on deals already used, the first 4,000 of the same. Each row is against the same network playing for Tetrises:

| network | correction | price to aim to win | time, against its rival's | win share over 50, luck out | plain |
|---|---|---:|---:|---:|---:|
| recipe's | its own | .00116 | 0.89 | −1.3 ± 0.4 | −1.7 ± 0.8 |
| recipe's | none | .00116 | 0.66 | −0.8 ± 0.4 | −1.2 ± 0.8 |
| recipe's | none | .0005 | 1.56 | 0.0 ± 0.45 | −0.3 ± 0.7 |
| recipe's | today's | .0005 | 2.34 | +0.7 ± 0.45 | +0.7 ± 0.8 |
| today's | today's, and its forecast of the rival (then faulty) | .0017 | 1.15 | +2.2 ± 0.8 | +1.6 ± 0.8 |

- **Not the fast build:** the ordinary one plays the same 40 games.
- **Time matters but isn't enough.** With 1.56 times its rival's time and no correction it only draws level.
- **Its own correction is weak.** The chance to reach a goal of 18, 20, 22, 24 or 26 Tetrises without search, 4,000 games for each, averaged over the five. This is what the correction is trained for:

  | network | for Tetrises | no correction | 3,000 updates | 9,000 updates | today's correction |
  |---|---:|---:|---:|---:|---:|
  | recipe's, 20261226 | 57.5% | 59.0% | 57.7% | 61.3% | 61.9% |
  | recipe's, 20261225 | | 59.4% | | 61.4% | |
  | today's | 63.2% | 63.9% | | 68.9% | |

  It adds 2.0 to 2.4 points on the recipe's two networks and 5.0 on today's. 3,000 updates are worse than none, so fewer updates look like the wrong thing to try.
- **But a better correction isn't enough either.** Today's, with 2.3 times the time, gets +0.7 ± 0.45. That leaves the recipe's network itself as the likeliest reason for the rest, by elimination and not by a test.
- **Reaching goals more often doesn't mean winning more.** Without search, 8,000 games each, luck out, the recipe's network gains +3.5 ± 0.3 with no correction and only +1.3 ± 0.3 with its own. Today's gains +1.1 ± 0.2 with none and +1.9 ± 0.3 with its own. The first pair is explained by how it misses. Aiming at a set goal, the player that falls short falls further short with its own correction: by 9.5 Tetrises against 6.8 without (today's network: 8.5 against 6.1), as more of those games top out, 85% against 78%. A goal gives nothing for a near miss, but in a match the rival's count varies, so a near miss often still wins. The correction is trained on one set goal a game, so it never learns that.
- **Not tested:** the formula for the rival's count, with search. Without search the formula was used on both networks, and today's player still gained. Also untested are the pruner and stopping rule refitted to a win player, and a correction of its own with more time.
- Every game: [the test](results/win/simple-win-test1.csv.gz), [the swaps](results/win/simple-win-swaps.csv.gz), [without search](results/win/simple-win-no-search.csv.gz), [the goals](results/win/simple-win-goals.csv.gz) (`new` is 20261226, `d` is 20261225, `old` today's; `p` plays for Tetrises, `0` has no correction, `3` and `9` thousand updates, `newold` today's correction on 20261226). Made by [`tools/simple_win.sh`](tools/simple_win.sh).

### Teaching the win player what its search sees further on: no gain

> **Correction, 25 December:** these games were played in a build where the player misread its rival. The [forecast of the rival's count](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games) read a stale clock there, 2.4 Tetrises out (standard deviation), from 11:07 UTC on 24 December until the repair at 03:34 on the 25th. My mistake. Labels, fits and games all had it, so this shows no gain for that faulty player. It hasn't been repeated with the repair.

**The taught player gains nothing: +0.0 ± 0.2 points of win share a game on 800 unread deals.** [The plan](PLAN.md#teaching-the-win-player-its-own-searchs-opinion-fixed-24-december-1751-utc-before-any-label) asked for +0.5 before a race, so there wasn't one. The 95% interval ends at +0.4, against the 3.0 that [knowing one piece further exactly](#what-the-win-player-could-learn-from-its-own-search-3-points-at-most) would give.

Playing to win uses the points network and a correction, which turns points into a chance to win. Only the correction was taught, at its present size: 4 million positions from 15,600 games, each reply labelled with the chance to win that a look two pieces further gives. Six fits were fixed beforehand, 5 passes each. The one that gained most in play on 240 development deals went to the unread ones.

| fit | error on unseen labels | gain on those labels, points a deal, of 11.3 | gain in play after 30 pieces, development |
|---|---:|---:|---:|
| **a: plain** | −27% | +0.75 ± 0.13 | **+0.62 ± 0.62** |
| b: learns twice as fast | −22% | +0.69 ± 0.14 | +0.10 ± 0.48 |
| c: replies within 1 point of the best count most | −13% | +0.85 ± 0.14 | −0.48 ± 0.45 |
| d: the same, within 3 points | −22% | +1.18 ± 0.14 | +0.34 ± 0.49 |
| e: holds the level of a position more tightly | −26% | +0.77 ± 0.14 | +0.61 ± 0.60 |
| f: plain, seed 2 | −27% | +0.86 ± 0.15 | +0.56 ± 0.60 |

| fit a, 800 unread deals | |
|---|---:|
| landings changed a game | 8.0 |
| after 10 pieces | +0.12 ± 0.12 |
| **after 30 pieces** | **+0.02 ± 0.18** |

- **It learned the labels, but little of what decides a move.** The error fell by a quarter, yet the fits pick up only 6 to 10% of what the labels say those boards hold. My guess is that most of what it fixed was in replies that were never going to be played, but I did not measure that.
- **It does play differently,** at 8 landings a game where the perfect learner changes 12.7. Those changes are worth nothing on average.
- **More labels helped on the labels.** With a quarter as many, the best fits gained about +0.3 a deal there. Whether many more would show in play isn't known.
- **The choice among fits was close to a coin toss,** as the development errors are wider than the gaps. Fit d, best on the labels, was not tried on the unread deals.
- **Limits:** one size of correction, with the points network left alone. A larger one might hold more, but would take longer a move.

[Every changed landing](results/win/taught-gate.csv.gz), all six fits on development deals and fit a on the unread ones. The fitting is in [`src/winfit.c`](src/winfit.c), `teach`.

### What the win player could learn from its own search: 3 points at most

> **Repeated with the repaired player, 25 December: 2.90 ± 0.25 points** after 30 pieces and 2.62 ± 0.16 after 10, on the same 480 deals with the same rule. More search gives 2.45 ± 0.21, and the perfect learner beats it by 0.44 ± 0.13. The games below were played in a build that misread the rival's count ([the fault](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games)), and it made no visible difference. That's just under the 3 [set for trying to teach it again](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games) and well over the 1.5 that would have closed it, so the coordinator decides. [Every changed landing](results/win/perfect-learner-gate-repaired.csv.gz).

**If the network knew exactly what its search says one piece further on, playing to win would gain 3.0 ± 0.3 points of win share, at today's time a move.** That's three times the 1 point [asked beforehand](PLAN.md#can-the-win-player-learn-its-own-searchs-opinion-first-how-much-there-is-fixed-24-december-1109-utc-before-any-of-its-deals), so it's worth trying to teach. It's a ceiling: a real network keeps only part.

Today's player plays 480 new deals against the best Tetris player. Wherever another player would land elsewhere, both landings are played on 32 times.

| | time, today's = 1 | landings changed a game | after 10 pieces | after 30 pieces |
|---|---:|---:|---:|---:|
| a perfect learner of one piece further | 25.7 | 12.7 | +2.75 ± 0.15 | **+3.00 ± 0.28** |
| today's player, searching more | 7.0 | 10.4 | +2.21 ± 0.14 | +2.37 ± 0.25 |

- **How it plays:** today's search at today's price, but each value it uses is what a look one piece further says, over all seven next pieces. A network that had learned this would take no longer than today's.
- **It beats seven times the search,** by 0.63 ± 0.12 after 30 pieces.
- **A bug came first.** The first run said −22.9, because in the faster build the extra look placed pieces by another board's column heights. That was fixed and the same deals run again with the same rule. On 40 development deals the ordinary build, which never had the bug, agrees with the fixed one: +2.8 ± 0.7 and +3.2 ± 0.8 after 10 pieces.
- **Limits:** the same network judges the playouts. The gain is of changing one landing and then playing as now, added up over the game.

[Every changed landing](results/win/perfect-learner-gate.csv.gz), read by [`tools/winplay.py`](tools/winplay.py).

### A few playouts during play, at the closest calls: no better than more search

**No gain at equal time: +0.1 ± 0.1 points of win share a game, so there was no race.** Playing the closest calls out as the game goes does help, but the same time spent on looking further ahead helps as much. [The plan](PLAN.md#a-few-playouts-during-play-at-the-closest-calls-fixed-24-december-0811-utc-before-any-network-or-player-for-it-is-built) was fixed first, and asked for at least 1.0 before a race.

The check: 480 new deals of 130 lines. Today's player that aims to win plays its games against the best 340 player. Wherever a new one would land elsewhere, both landings are played on 128 times on the same pieces, unrelated to the playouts that chose.

| | time a move, today's = 1 | landings changed a game | gain after 10 pieces | **gain after 30 pieces** |
|---|---:|---:|---:|---:|
| playouts, 3 pieces long, at 13 landings a game | 1.61 | 1.2 | +0.65 ± 0.08 | **+0.74 ± 0.11** |
| more search, price .0007 | 1.82 | 4.9 | +0.79 ± 0.08 | **+0.85 ± 0.11** |
| longer search, then playouts, 5 pieces long, at 12 landings | 3.41 | 8.2 | +1.84 ± 0.12 | **+2.01 ± 0.16** |
| more search, price .00022 | 3.48 | 8.5 | +1.81 ± 0.11 | **+1.94 ± 0.15** |
| more search, price .0001 | 6.46 | 10.3 | +2.12 ± 0.13 | **+2.25 ± 0.17** |

- **Playouts less search, as the plan pairs them:** −0.11 ± 0.13 and +0.07 ± 0.14 after 30 pieces. The searching players got a little more time. Evened out by a line through their gains, it's +0.07 ± 0.12 and +0.10 ± 0.14.
- **Where to look is the hard part.** A rule guesses from the search's own values which calls playouts would change. On the 360 deals of the [room test](#how-much-more-there-is-in-playing-to-win), its 2 likeliest moves a game hold 0.1 of the 4.6 points, 5 hold 0.4, 10 hold 0.8, 20 hold 1.0 and 40 hold 1.4. Half the room is in about two landings a game, but which two shows only after playing many out.
- **How many:** at least 16 a landing. With 4, on development deals, players lost points: one playout in many loses the game, and 4 seldom show it. Here it's about 550 a game over 13 landings, for 60% more time.
- **More search finds much of the room,** about 2 of the 4.6 to 5.0 points at 3.5 times the time. From 3.5 to 6.5 times it adds only 0.31 ± 0.07 more. **That isn't a better player at equal time:** the rival had no extra time here. Whether aiming to win still gains more when both sides get it wasn't tested.
- **Would it carry over to 340 pieces? Probably not.** There, [playing close calls out](#playing-close-calls-out-while-it-plays) with 64 playouts a landing gained 0.12 ± 0.05 Tetrises a race for over 100 times the time, and 256 gained 0.23 ± 0.06. Three times the search buys about 0.12 too. A few playouts would have to beat that, with the same trouble finding the right calls. That's an argument from those figures, not a test.
- **Limits:** the gain is of changing one landing and then playing as now, added up over the game. The same network judges the playouts that choose and the ones that score, though the scoring ones go on 20 pieces longer or more. The rule, lengths and prices were picked from about 20 settings on 100 development deals, so a better one may exist.
- [Every changed landing](results/win/playouts-in-play-gate.csv.gz), read by [`tools/winplay.py`](tools/winplay.py). [`src/winplay.c`](src/winplay.c) plays them, and [`tools/pickfit.py`](tools/pickfit.py) fits the rule.

### The win player in the faster build

> **Correction, 25 December:** these games were played in a build where the player misread its rival. The [forecast of the rival's count](PLAN.md#does-the-simple-version-work-on-a-good-network-fixed-25-december-0335-utc-before-any-of-its-games) read a stale clock there, 2.4 Tetrises out (standard deviation), from 11:07 UTC on 24 December until the repair at 03:34 on the 25th. My mistake. The comparison on 50,000 boards is of the correction alone and stands. The times against the rival had the fault, and have been [set again](#the-simple-version-fails-on-a-good-network-too-playing-to-win-needs-its-other-parts): .00205 takes 0.98 of its rival's time.

**With `SWIFT=2` the player that aims to win now takes 1.10 times its rival's time, where it took 1.26.** That build sped up the points network but not the correction, so the equal time behind 52.5% held only in the ordinary build. Now the correction uses the same 16-bit sums.

- **The same answers, nearly:** on 50,000 boards the chance to win differs by 0.00002 on average (root mean square) and 0.00016 at most. That still tips some near-ties, so most games end differently. Its strength wasn't raced. The ordinary build plays exactly as before.
- **Time:** judging a board takes 1.3 µs in place of 2.4. The times against the rival are from 60 development deals at the usual prices, with other games running beside them, so they're rough.
- **For equal time in this build,** a price of about .0020 instead of .0017. The last 10% is about 0.2 points of win share, going by [what more search gains](#a-few-playouts-during-play-at-the-closest-calls-no-better-than-more-search).

**For another network:** `tools/play_to_win.sh` takes a network, its pruner, table and price, and makes its correction, uneven starts, an equal-time price for those starts and the direct match. It takes about two hours on four cores, an hour and a quarter of it training. The rival's forecast can stay as it is. [The correction can too, if it plays with search](#playing-to-win-with-the-new-best-network).

## Playing only to survive

**A small network trained only to survive, for 25 minutes from random weights, lives about 5–6 million pieces.** That is six to eight times as long as BCTS, a strong hand-made player. It isn't yet "safe" by the rule fixed beforehand in [PLAN.md](PLAN.md#endless-games), a lower 95% limit of 10 million.

Greedy, no lookahead, the real ceiling (a column above 15 after lines clear ends the game). The networks' 100 million pieces were not used for training or choosing: the streams were checked for overlap, since all seeds share one random cycle of 4.3 billion pieces. Intervals are 95%, from the death counts. [Long runs](results/survival-long.csv), [hand-made players and first looks](results/survival.csv).

| Player | Pieces | Deaths | Pieces per life | 95% interval | Points per piece | Lines as Tetrises |
|---|---:|---:|---:|---:|---:|---:|
| BCTS | 160M | 195 | 820,000 | 713,000–949,000 | 18.0 | 0.16% |
| Survival network, seed 1 (`survive-1`) | 100M | 19 | 5.3M | 3.4M–8.7M | 17.8 | 0.03% |
| Survival network, seed 2 (`survive-2`) | 100M | 16 | 6.3M | 3.8M–10.9M | 17.8 | 0.04% |

- **How it learns** ([live.c](src/live.c)). The network predicts the log of a board's risk, the expected value of 0.99^(pieces until death). There's no clock. The target averages over all seven next pieces with the safest landing for each, so there is no luck in it even when nobody dies. Spells of up to 12 random landings supply bad boards. Same width-32 network, no points anywhere.
- **Lifetime rose steeply over the first 15 minutes:** about 8,000 pieces after 5 minutes, 50,000–60,000 after 10, and around a million after 15. After that 4 million pieces is too few to tell. [Checkpoints](results/survival-checkpoints.csv).
- **Looking further ahead needs more training.** With 0.998 in place of 0.99, two seeds live 27,000 and 14,000 pieces, but were still improving 8- to 12-fold between minutes 10 and 20. Every board starts out as certain death, and safety spreads from there slowly.
- **Lower ceilings mislead.** Projected from 8, 10 and 12 rows, BCTS looked like 1.2–2 million pieces. It is 820,000. A network trained for 15 rows also plays badly under a lower ceiling.

### Starting from safe instead of dead

A new network gives every board about the same risk. Starting that at certain death (log risk 0), safety has to spread down one factor of the discount at a time. Started very safe instead (`START=-10`), danger spreads from boards about to die, which is faster. Same 25 minutes, same seeds. [Checkpoints](results/survival-checkpoints.csv).

| Network | Deaths in 4M pieces, 5 min of training | 25 min | Deaths in 40M fresh pieces | Pieces per life | 95% interval |
|---|---:|---:|---:|---:|---:|
| 0.99 from dead, seeds 1 and 2 | stopped at 100 each, about 8,000 pieces per life | 3 and 0 | see above | 5.3M and 6.3M | 3.4M–8.7M and 3.8M–10.9M |
| 0.99 from safe, seed 1 | 5 | 1 | 3 | 13M | 4.6M–65M |
| 0.99 from safe, seed 2 | 0 | 0 | 5 | 8.0M | 3.4M–25M |
| 0.998 from safe, seed 1 | 6 | 1 | 7 | 5.7M | 2.8M–14M |
| 0.998 from safe, seed 2 | 25 | 1 | 28 | 1.4M | 1.0M–2.1M |

After 25 minutes the 0.99 networks from safe aren't clearly better than those from dead; they get there sooner. None is "safe" yet: the 40 million pieces were a selection round, and only a separate run of at least 100 million can decide that.

### Training for longer

Another 50 minutes from the point where decay began (about 69 minutes in all) didn't measurably help: 3 deaths in 40 million pieces for each seed, against 3 and 5 after 25 minutes. All four intervals run from 3–5 million to 25–65 million pieces per life, so a modest change either way would not show. [Data](results/survival-long.csv).

### Looking one piece ahead

Search multiplies a survival network's lifetime. The three safest landings are judged again by the average, over the next piece, of the safest reply. Tested on a weaker network, where deaths are common enough to count (0.99 from dead, seed 2, after 10 minutes): 4 million fresh pieces each. [Data](results/survival-search.csv).

| Player | Deaths | Pieces per life | 95% interval | µs a piece |
|---|---:|---:|---:|---:|
| Greedy | 101 | 40,000 | 33,000–49,000 | 11 |
| Best 3, one ahead | 5 | 800,000 | 343,000–2.5M | 260 |

That is 20 times as long, with a 95% interval of 8 to 63 times. It may be less for a stronger network, which has fewer mistakes for search to catch. The "safe" rule is for greedy play, so search is reported separately.

Searching only risky boards keeps part of the gain at close to plain speed. The same network, 40 million pieces a row, searching only when the safest landing's log risk is above a threshold. [Data](results/survival-threshold.csv).

| Search above | Moves searched | Deaths | Pieces per life | 95% interval | µs a piece |
|---|---:|---:|---:|---:|---:|
| never (greedy) | 0% | 927 | 43,000 | 40,000–46,000 | 13.1 |
| -4 | 0.4% | 444 | 90,000 | 82,000–99,000 | 13.9 |
| -5 | 0.8% | 278 | 144,000 | 128,000–162,000 | 15.3 |
| -6 | 1.8% | 208 | 192,000 | 168,000–221,000 | 18.3 |
| -7 | 5.5% | 135 | 296,000 | 250,000–353,000 | 26.8 |

The rule fixed beforehand (fewest deaths at under twice plain speed) picks -6: 4.5 times the lifetime for 1.4 times the cost. -7 does better, 6.9 times, but costs 2.05 times as much and just misses. Thresholds of -8 and -10 were planned too, but searched 95–100% of moves in a 100,000-piece check, so they couldn't qualify and weren't run.

### 100 million fresh pieces each, and search on risky boards

Long-cycle generator, streams 1001–1020, never played before by a survivor. Search is the setting fixed beforehand in [PLAN.md](PLAN.md#endless-games): the 3 safest landings, one piece ahead, only above a log risk of -6. [Data](results/survival-fresh.csv).

| Player | Deaths | Pieces per life | 95% interval | Tetris rate (lines) | Tetrises per life | µs a piece |
|---|---:|---:|---:|---:|---:|---:|
| Seed 1, greedy | 7 | 14.3M | 6.9M–35.5M | 0.03% | 404 | 7.6 |
| Seed 1, search | 4 | 25.0M | 9.8M–91.8M | 0.03% | 728 | 7.8 |
| Seed 2, greedy | 7 | 14.3M | 6.9M–35.5M | 0.02% | 296 | 7.7 |
| Seed 2, search | 0 | | over 27.1M | 0.02% | over 575 | 7.8 |

- Neither greedy player is "safe": that needs a lower limit of 10 million.
- Over both seeds, search has 4 deaths in 200M against 14. On a strong network only about 1 move in 100,000 is above -6, so it costs 2% more time and has little to work on.

### A billion pieces

Survivor seed 1 with the search fixed beforehand (3 safest landings, one piece ahead, above -6) played 1 billion pieces: long-cycle streams 1001–1200, 5 million each, starting from an empty board. The seed was fixed before any of these pieces were played, so the first 100 million, in the table above, count too. [Data](results/survival-billion.csv).

**29 deaths: 34.5 million pieces per life, 95% interval 24.0–51.5 million.** It clears 0.03% of its lines as Tetrises, 979 Tetrises a life (682–1,462), at 17.8 points per piece and 7.8 µs a piece. That is about 42 times as long as BCTS (820,000). Deaths fell evenly over the streams: 6, 6, 7, 5 and 5 in each fifth.

A clean billion would take a player that lives some 30 times longer still.

**Searching earlier, and deeper on the worst boards, cut that to 1 death in a billion fresh pieces.** The same network, but its 5 safest landings, one piece ahead when log risk is above -13 and two pieces ahead when it is above -10. The setting was chosen on other pieces, and the billion was fixed before play: streams 1201–1400. That is about a billion pieces per life, but one death leaves the range wide, 179 million to 39 billion. [Data](results/survival-deep-billion.csv).

- **The gain isn't luck.** If both settings died equally often, 30 deaths would split 29 to 1 or worse about once in 17 million tries.
- **It thinks on 0.8% of moves, and two pieces ahead on 0.02%.** The run took 16.6 µs a piece against 7.8, partly timed on a busy machine, so don't read a cost from that.
- **Trigger, depth and number of landings all changed together,** so it doesn't say which did it. It's one network, trained to survive, that makes almost no Tetrises. The same setting hasn't been tried on the Tetris players.

### What kills a survivor

All 14 greedy deaths above, from the 200 boards kept before each ([doom.c](src/doom.c)).

- **No death was forced from far out.** Knowing the pieces to come, a wide search survives every game from 2 to 11 pieces before the fatal one, and on past it for 100 more. One piece later, trying every landing proves the game lost. The two meet exactly in all 14. [Data](results/survival-deaths-hindsight.csv).
- **Mostly bad runs of pieces, for a player this good.** Over the last 120 pieces, replays split each rise in the chance of dying into the piece dealt and the landing chosen. Pieces account for 0.92 of it on average and landings for 0.07. The judge is the same network looking one piece ahead, choosing among its own 4 safest landings, with 60 plays each. So this rules out frequent blunders it could have seen. It doesn't show that a stronger player would have died. Noise makes single games unreliable: some shares fall outside 0 to 1. [Data](results/survival-deaths-luck.csv).
- **O, S and Z do the damage.** They carry nearly all the bad luck. O was dealt 278 times in those 1,680 pieces, where 240 is normal. None of the 14 ends in a pure S and Z flood.
- **S and Z floods aren't a practical limit.** From 10 ordinary boards, 200 random S and Z pieces were survivable each time for a player who knows them. Dealt the worst piece every time, our player dies after 25 to 34 pieces (8 games), and one particular run of 32 pieces comes up about once in 10^27. No ceiling near a billion follows from sequences like these. That isn't a proof that none exists.

**A faster measure.** [`tools/raredeaths.py`](tools/raredeaths.py) replays risky moments many times over. In about a minute it gives 12.8M (11.0M–14.9M) for seed 1 and 14.1M (12.0M–16.4M) for seed 2, greedy, in line with the table. [Data](results/survival-raredeaths.csv).

### Lifetimes from regions of boards

Andrew's idea: divide boards into regions such as heights, measure how a player moves between them, and work out its life from that. **It recovers known lives from about 1.8 million pieces a player, if play restarts from boards as they first reach a region. Restarting from any board of that region, the plain Markov version, makes lives 7 to 24 times too short.**

Sixteen greedy players that live 170,000 to 14 million pieces, six of them small networks from the [self-adjusting price](#a-price-on-dying-that-finds-its-own-level) runs. A stretch of ordinary play finds boards entering the first region, which at most 1.5% of boards reach. From those, many short plays on fresh pieces show how often it gets worse before it gets better, and so on up. Eight separate rounds give the error. The estimates were [committed](results/regions/estimates.csv) before the direct lives were opened, except for `survive-1` and `survive-long-1`, whose direct lives were already known. [Every comparison](results/regions/against-direct.csv).

| Plays start from | Estimate over direct life, average | Misfit (16 expected) | Typical error, one player | Pieces |
|---|---:|---:|---:|---:|
| boards first reaching a level of predicted risk | 0.95 | 17 | 8% | 1.8M |
| boards first reaching a height | 1.08 | 21 | 25% | 1.7M |
| any board at that risk | 0.14 | 2,286 | | 2.3M |
| any board at that height | 0.04 | 1,832 | | 2.5M |

| Player | Direct life | By risk | By height | Any board at that height |
|---|---:|---:|---:|---:|
| `tetris-15000-1` | 171,000 (150,000–195,000) | 143,000 | 162,000 | 25,000 |
| `tetris-log-s1-150000` | 645,000 (503,000–841,000) | 666,000 | 873,000 | 52,000 |
| `tetris-mean-bank16-150000-1` | 2.9M (2.1M–4.1M) | 2.6M | 3.3M | 83,000 |
| `survive-long-1` | 14.3M (6.9M–35.5M) | 14.1M | 20.2M | 155,000 |

- **Why any board won't do:** a doomed game lingers at a height, so most boards there are about to die. The error multiplies at every level. Dividing more finely, by risk and height together, doesn't help.
- **Regions add nothing of their own.** If each board counts as often as ordinary play would meet it, every division gives back the staged estimate, even height alone. In the same way, a chain fitted to ordinary play that contains the deaths gives pieces over deaths, and one without deaths says forever. What matters is which boards the plays start from.
- **Height is enough to be right, but not to be cheap.** It needs about 10 times the play for the same error. Rows stop at 15 and nearly every visit there survives, so the last step is still a rare one, while risk goes on dividing it.
- **Direct play needs about 170 deaths for an 8% error:** 100 million pieces for a life of 600,000.
- **Predicting ordinary climbs, height does well.** The chance of reaching the height that 0.1% of boards reach, within 1,000 pieces of a usual board, is 60% against a real 54%, 63% against 65%, 48% against 46% and 49% against 49% for four players. Learned from half of the play, tested on the other. Bands of predicted risk overstate the same kind of chance by 1.1 to 1.6 times. [Data](results/regions/many-pieces-later.csv).

**[`tools/raredeaths.py`](tools/raredeaths.py) is already this method,** staged by predicted risk in three steps, and stays the tool to use. Smaller steps are no better for the same play: on `tetris-15000-1` seven repeats of it spread by 5% at 3.3 million pieces each, and one round of this by 25% at 184,000, which is 6% at 3.3 million. Its own intervals are honest there ([repeats](results/regions/raredeaths-repeats.csv)), and on the 13 players both have judged it is 1.02 times the direct life on average, with a misfit of 8 where 13 is expected. So the one player it put 40% too high is within luck. The 32 further rounds behind that comparison, played after the direct life was known, give 171,000 (156,000–187,000).

**Written down in advance:** the larger survivor `survive-rc-bank-1`, greedy, lives 1.76 billion pieces (1.39–2.23 billion), from 3 million pieces of play. A billion pieces of direct play should then show no deaths 57% of the time.

**Measured again with fresh play, it lives 1.53 billion pieces, 1.47–1.59 billion.** Each row has its own rounds, 40 unless it says otherwise, and nothing in it is pooled ([data](results/regions/survive-rc-bank-1.csv)):

| Plays start from | Life, pieces | 95% interval | Error | Pieces played |
|---|---:|---:|---:|---:|
| first estimate, 8 rounds | 1.76 billion | 1.39–2.23 | 10% | 3M |
| **a level of its own predicted risk** | **1.53 billion** | **1.47–1.59** | 2% | 102M |
| a level of risk predicted by `survive-long-1` | 1.65 billion | 1.43–1.89 | 7% | 14M |
| a height | 2.47 billion | 1.53–3.98 | 24% | 60M |
| a height, 60 further rounds | 1.04 billion | 0.64–1.67 | 24% | 113M |

The three by risk agree. The first height set came out about 2 standard errors higher, so a second of fixed size was played, and it came out 1.6 lower. Averaged over all 100 rounds, height gives 1.35 billion, ±19%, within one standard error of 1.53. The two sets differ from each other by 2.2 standard errors. Deaths by height come in clumps: 3 of the last 60 rounds hold 65 of their 162 deaths, because a few boards at row 15 lead to most of them. So even 173 million pieces leave height far looser than 14 million by risk, and its intervals are rough. The errors are luck of the play only, and the method is checked against direct play only up to lives of about 50 million pieces, [roughly](results/regions/rc-3900-direct.csv) above 14 million.

Four more, from 9–11 million pieces each, before any direct play of them was seen ([estimates](results/regions/longer-lives.csv)):

| Player | Estimated life, pieces | 95% interval | Direct life | Deaths, expected and seen |
|---|---:|---:|---:|---:|
| `rc-short-2000` | 12.6M | 11.4–14.0M | 20.0M (8.6–61.6M) | 7.9, 5 |
| `rc-short-2800` | 18.1M | 16.9–19.3M | 25.0M (9.8–91.8M) | 5.5, 4 |
| `rc-3900-1` (`survive-rc-1`) | 71M | 65–78M | 52.6M (33.7–87.4M) | 14.0, 19 |
| `rc-3900-2` | 55M | 49–62M | 41.7M (28.0–65.0M) | 18.2, 24 |

The short pair's [direct play](results/survival-rc-short.csv), 100 million pieces each, came after the estimates: 9 deaths where 13.4 were expected (p = 0.14). That agrees, but so few deaths would also allow lives twice as long.

**The rc-3900 pair died a little more often than estimated, but not clearly:** 43 deaths in [a billion direct pieces each](results/regions/rc-3900-direct.csv) where 32.2 were expected (p = 0.08, two-sided). Both direct intervals hold their estimate. Taken at face value the estimates are about a third too long for these two. Over all four players it's 52 deaths against 45.6, well within luck (p = 0.4). So the method holds to within about 30% up to lives of some 50 million pieces, and this play can't say more. These two weren't blind: earlier `raredeaths.py` estimates, 58 and 64 million, had been seen.

Programs: [`regions.c`](src/regions.c), [`regions.py`](tools/regions.py), [`regions_check.py`](tools/regions_check.py).

```sh
F="ARCH=native WIDTH=32 CAP=1 BUILD=build-regions"
make $F CFLAGS="-DSTART=-10 -DLONG_CYCLE=1 -DBOTH=1 -DTETRIS_ONLY=1" build-regions/regions
mkdir -p d; for r in 1 2 3 4 5 6 7 8; do PRICE=1.8e7 build-regions/regions split models/tetris-15000-1.bin $r 100000 600 risk d/tetris-15000.risk.$r.trace > d/tetris-15000.risk.$r.csv; done
python3 tools/regions.py life d estimates.csv
```

### Training on the player's own risky boards

Andrew's idea: dying matters a lot and happens rarely, so train on the boards where it happens. **It fixes much of the network's misjudged risk, but no gain in lifetime shows.**

**The boards were missing.** Today's trainer finds danger with spells of random landings. On 200 boards it learns from, real risk matches the prediction (0.102 against 0.093; risk is the average of 0.99^pieces until death). On the player's own boards before a death, real risk is higher than predicted: 1.4 times within 10 pieces, 2.2 at 11–25, 2.0 at 26–60 and 3.5 at 61–200, from 19–40 boards each. Boards picked because a death followed lean towards ones the network misjudges.

**Three trainers**, small bands, 2 seeds, from the same states at 75% of the long runs, 16,000 updates at equal time (15,000 for the adversary's). In two of them 16 of the 64 games start from a bank of risky boards, sorted by distance from death and refreshed during training, and go on with ordinary random pieces. The boards come from the player's own near-deaths, or from play where 20% of the pieces are the worst of the seven. Lifetimes are estimates from `tools/raredeaths.py`, in millions of pieces, about ±15% greedy and ±30% with search. [Data](results/survival-banks.csv), [calibration](results/survival-banks-calibration.csv).

| Trainer | Greedy, seeds 1 and 2 | With search | Real over predicted risk near death | In ordinary play, roughly |
|---|---:|---:|---:|---:|
| Baseline | 15.5, 11.8 | 304, 197 | 1.34, 1.74 | 16, 28 |
| Own near-deaths | 13.0, 15.6 | 276, 324 | 1.06, 1.20 | 3, 3 |
| Adversary's boards | 14.0, 14.2 | 276, 324 | 1.12, 1.27 | 4.5, 4.5 |

- Search here looks one piece ahead at the 3 safest landings on roughly the riskiest 1% of moves. It multiplies every network's lifetime by about 17 to 23.
- With search, both banks average about 1.2 times the baseline, but the seeds disagree. That isn't a clear gain.
- Near-death boards in the last test were in no bank. Ordinary play compares the average prediction over 1M pieces with the estimated death rate.
- A survivor only needs its landings in the right order, which may be why better-sized risks don't help it. A player that trades risk against points uses the size too, so the bank may still help there. Not tested.

### Larger survivors

**A row-and-column network trained only to survive played a billion fresh pieces, greedy, with no deaths.** That is at least 271 million pieces per life (95%). The best small network, with search on risky boards, died 29 times in its own billion: 34.5 million a life (24.0–51.5). [Data](results/survival-rc-billion.csv).

- It doesn't show that a life lasts a billion. The quick estimate below, 1.52 billion, expected 0.7 deaths, so none was about an even chance. It fits that estimate and also much longer or somewhat shorter lives.
- It plays 200 games of 5 million pieces, each from an empty board, so no single game was a billion long.
- It gets there by avoiding risk: 15% of max, and 0.002% of its lines cleared as Tetrises. It takes about 34 µs a piece.
- The first 200 million were fixed in advance as the test of the "safe" rule in [PLAN.md](PLAN.md#endless-games), and it was the first player to pass. [Data](results/survival-rc-200M.csv).

It has 51,898 weights (`WIDTH=16 SPATIAL=1 DELTA=2`), against about 5,000 for the small bands. Turbo10 trained both seeds from random weights for 12,000 updates. Each was then finished to 15,800 with the rate falling, or averaged over its last updates.

Choosing one: ten candidates, by the quick estimate, on a seed and rule fixed before any direct play. Billions of pieces per life, 21–50 deaths each. [Data](results/survival-rc-estimates.csv).

| | Seed 1 | Seed 2 |
|---|---:|---:|
| Falling rate, bank of near-death boards | **1.52** (0.99–2.31) | 1.39 (0.89–2.18) |
| Falling rate | 1.19 (0.76–1.87) | 1.09 (0.80–1.49) |
| Constant rate, averaged over 300 updates | 1.34 (0.98–1.83) | 1.15 (0.77–1.72) |
| Averaged over 1,000 | 1.15 (0.77–1.72) | 1.33 (0.90–1.98) |
| Averaged over 3,000 | 0.93 (0.64–1.35) | 1.04 (0.72–1.51) |
| After only 3,900 updates | 0.064 | 0.058 |

- All ten overlap, so none is a proven best. The estimate was checked on this shape at shorter lives only (below).
- Size and time both matter: 58–64 million after 3,900 updates and about a billion after 15,800, where the small networks stay near 14 million however long they train.

**The quick estimate holds up on this shape, at lives of 10 to 25 million.** Two networks trained briefly so that their deaths could be counted, 100 million fresh pieces each, greedy. The estimates were fixed first. [Data](results/survival-rc-short.csv).

| Updates | Estimated life | Deaths expected | Deaths seen | Life played (95%) |
|---:|---:|---:|---:|---:|
| 2,000 | 12.4M (10.1–15.2M) | 8.1 | 5 | 20.0M (8.6–61.6M) |
| 2,800 | 22.3M (18.7–26.7M) | 4.5 | 4 | 25.0M (9.8–91.8M) |

Nine deaths against 12.5 expected is an ordinary result (p = 0.2). It rules out an estimate that is wrong by several times, not one that is off by half.

**Four attempts to beat it, none clearly better.** Same starting states at 12,000 updates except in the last row, same bank, both seeds, one new seed for every estimate. A clear win was defined beforehand: both seeds improve and the pooled ranges don't overlap. Life is in billions of pieces, by the quick estimate. [Data](results/survival-rc-recipes.csv), [calibration](results/survival-rc-calibration.csv).

| Trainer, all with the bank | Seeds 1 and 2 | Pooled (95%) | Real over predicted risk near death | In ordinary play |
|---|---:|---:|---:|---:|
| To 15,800 updates (the player above is seed 1) | 1.90, 1.75 | 1.83 (1.29–2.58) | 1.02, 1.04 | 4.2, 4.4 |
| To 24,000 updates: the control | 1.47, 1.62 | 1.54 (1.20–1.98) | 1.05, 1.07 | 5.5, 3.1 |
| To 24,000, an adversary removing the safest pieces | 0.74, 1.68 | 1.03 (0.76–1.38) | n/a | n/a |
| To 24,000, fitting mean risk (`LOSS=mean`) | 2.72, 1.59 | 2.01 (1.53–2.64) | 1.04, 1.03 | 2.8, 6.0 |
| To 15,800, fitting mean risk from random weights | 1.67, 1.13 | 1.35 (1.02–1.77) | 1.00, 1.01 | 1.9, 4.1 |

- **Training longer:** no gain shows after 15,800 updates.
- **The adversary** removes the safest 10% of piece draws while training. If anything it hurts. It predicts risk under the adversary, so its ratios on ordinary pieces mean nothing.
- **Fitting mean risk** gave 1.30 times the control's life (0.90–1.89), but seed 2 didn't improve. Risk near death was already right with the bank alone, and ordinary play is still 3 to 6 times riskier than predicted. Using it from random weights, with nothing else changed from the first row, didn't help: 0.74 times that row's life (0.47–1.15), and ordinary play is still 2 to 4 times riskier than predicted.
- The ordinary-play ratios carry roughly ±40%, from the estimated deaths alone.

**Does playing for Tetrises live as long? No.** The Tetris-only network with search on risky boards, clearing about 40% of its lines as Tetrises, died 9 times in 400 million fresh pieces: 44 million a life (23–97). This survivor, greedy, didn't die in a billion. With equal lifetimes a split that uneven would come up about once in 80,000 tries.

### Adding points back

A points network (`points-500`, the CAP 500 network with the most points per piece in continuous play) picks the move, but only among landings whose risk is within a factor of the safest one, as judged by `survive-2` ([brake.c](src/brake.c)). First look: 2.4 million pieces a row, or until 50 deaths in each of four streams. These streams include those used to pick `survive-2`. [Data](results/brake.csv).

| Risk allowed, against the safest landing | Points per piece | Deaths | Pieces per life | 95% interval | Lines as Tetrises |
|---|---:|---:|---:|---:|---:|
| within 1.05 times | 18.3 | 0 | | over 650,000 | 0.1% |
| 1.1 | 19.1 | 2 | 1.2M | 332,000–9.9M | 0.2% |
| 1.2 | 20.7 | 1 | 2.4M | 431,000–95M | 0.7% |
| 1.5 | 25.5 | 9 | 267,000 | 140,000–583,000 | 3.9% |
| 2 | 33.4 | 24 | 100,000 | 67,000–156,000 | 10.9% |
| 3 | 45.7 | 92 | 26,000 | 21,000–32,000 | 23% |
| 5 | 57.6 | 136 | 18,000 | 15,000–21,000 | 36% |

Points and lifetime trade smoothly: with this brake, Tetrises are the first thing to go. From 1.2 times upward each step costs more lifetime than it gains in points. This is one way of combining two networks that never trained together, so it shows what is possible now, not the best possible trade.

**Training the two together does much better.** [both.c](src/both.c) has one network with two outputs, discounted points and the risk of dying, and picks the most points less PRICE times risk. Each started from a survivor (0.99 from safe, seed 1) and trained for about 25 minutes, one seed per price. [Data](results/both.csv).

| Price on dying | Points per piece | Pieces played | Deaths | Pieces per life | 95% interval | Lines as Tetrises |
|---:|---:|---:|---:|---:|---:|---:|
| 1e6 | 63.9 | 4M | 108 | 37,000 | 31,000–45,000 | 43.4% |
| 3e6 | 61.5 | 4M | 54 | 74,000 | 57,000–99,000 | 41.1% |
| 1e7 | 59.1 | 4M | 30 | 133,000 | 93,000–198,000 | 38.7% |
| 3e7 | 53.7 | 4M | 18 | 222,000 | 141,000–375,000 | 33.2% |
| 1e8 | 47.2 | 40M | 74 | 541,000 | 431,000–688,000 | 26.2% |
| 3e8 | 40.0 | 40M | 53 | 755,000 | 577,000–1,008,000 | 18.3% |
| 1e9 | 23.0 | 40M | 9 | 4,444,000 | 2,341,000–9,720,000 | 1.4% |
| 3e9 | 18.6 | 40M | 5 | 8,000,000 | 3,428,000–24,638,000 | 0.1% |

At a price of 3e7 it scores more than the brake at 3 times (53.7 against 45.7) and lives about 8 times as long. Up to a price of 3e8, lifetime rises 20-fold and more than a third of the points go; Tetrises fade but don't vanish. Between 3e8 and 1e9 they nearly do, from 18% of lines to 1.4%, and points fall from 40 to 23. At 3e9 it plays almost like a pure survivor. No row meets the safe rule.

**These networks underprice dying.** Judged by its own aim, points per piece less price times deaths per piece, no network from 1e6 to 1e9 is the best one for its own price: one trained at 3 to about 30 times that price does better (at 1e6, the 1e7 network makes 51.6 against 36.9). So these points aren't the best possible trade. Better risk estimates, longer training or search on risky boards could all move them out.

### Only Tetrises score

Andrew's version of the endless game: a Tetris earns 1 and every other clear earns nothing. The aim is a single number, **Tetrises per life**, so there is no price to choose. In play without end 0.4 lines clear per piece, so it is 0.1 times the share of lines cleared as Tetrises, times pieces per life. The interval comes from the deaths.

Players trained on the normal scores already show a peak in the middle. [Data](results/both.csv), greedy.

| Price on dying (normal scores) | Tetrises per life | 95% interval |
|---:|---:|---:|
| 1e6 | 1,607 | 1,331–1,959 |
| 3e6 | 3,044 | 2,333–4,052 |
| 1e7 | 5,164 | 3,617–7,654 |
| 3e7 | 7,388 | 4,675–12,466 |
| 1e8 | 14,142 | 11,265–18,010 |
| 3e8 | 13,794 | 10,546–18,415 |
| 1e9 | 6,133 | 3,231–13,412 |
| 3e9 | 480 | 206–1,478 |

To train for it, build with `CFLAGS="-DSTART=-10 -DTETRIS_ONLY=1"`. A Tetris still counts 1200 inside the trainer, so a price of 1200 V says that a life is worth V Tetrises. For a perfect player V would equal its own Tetrises per life. These networks underprice dying, so the best V in training can be well above that, and players are judged by the Tetrises per life they reach. `tools/lifetimes.py` reports it for every player.

**First networks trained for it.** Each value of a life, V, starts from the survivor `survive-low-1` and trains for about 25 minutes. One seed each, greedy, 40 million pieces. [Data](results/tetris-only.csv), networks `models/tetris-V-1.bin`.

| V | Tetrises per life | 95% interval | Tetrises per 1,000 pieces | Pieces per life | 95% interval | Singles / doubles / triples / Tetrises, % of lines |
|---:|---:|---:|---:|---:|---:|---|
| 15,000 | 6,589 | 5,797–7,522 | 38.5 | 171,000 | 150,000–195,000 | 36 / 21 / 5 / 39 |
| 50,000 | 10,405 | 8,721–12,520 | 32.0 | 325,000 | 273,000–391,000 | 39 / 23 / 5 / 32 |
| 150,000 | 16,443 | 12,852–21,399 | 25.9 | 635,000 | 496,000–826,000 | 42 / 25 / 7 / 26 |
| 500,000 | 21,882 | 14,168–35,824 | 10.9 | 2,000,000 | 1,295,000–3,274,000 | 49 / 32 / 9 / 11 |

Tetrises per life rises all the way to the highest V tried, so the peak may be higher still. The top two aren't clearly apart. The best here, 21,900, is above the best normal-score network's 14,100, but those intervals overlap too.

At the same share of Tetrises, the new rule may lengthen life a little: at 26%, 635,000 pieces per life (496,000–826,000) for V = 150,000 against 541,000 (431,000–688,000) for the normal-score network at 1e8. That could be chance. None lives nearly as long as the pure survivors, at about 13 million.

With nothing to earn from them, triples fall from 13% to 7% of lines at that share, and singles and doubles take their place.

**Looking ahead on risky boards multiplies all of them.** The same networks and the same 40 million pieces. When the best landing's log risk is above -10, the three best are judged again one piece ahead (`SEARCH=3:ABOVE=-10`).

| V | Deaths, greedy → look-ahead | Tetrises per life | 95% interval | Pieces per life | 95% interval | Lines as Tetrises | µs a piece |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 15,000 | 234 → 24 | 66,935 | 44,985–104,468 | 1,667,000 | 1,120,000–2,601,000 | 40% | 13.4 → 51.9 |
| 50,000 | 123 → 11 | 117,506 | 65,672–235,390 | 3,636,000 | 2,032,000–7,284,000 | 32% | 11.6 → 18.1 |
| 150,000 | 63 → 3 | 347,239 | 118,819–1,683,793 | 13,333,000 | 4,562,000–64,655,000 | 26% | 10.9 → 15.2 |
| 500,000 | 20 → 5 | 87,523 | 37,505–269,553 | 8,000,000 | 3,428,000–24,638,000 | 11% | 10.9 → 13.1 |

**Fresh pieces brought the best row down.** It was the best of four and rested on 3 deaths, so V = 150,000 then played 100 million new pieces on the long-cycle generator: 24 deaths, **108,000 Tetrises per life (73,000–169,000)** and 4.2 million pieces per life (2.8–6.5 million). [Data](results/tetris-fresh.csv). Use that figure and not the 347,000 above. It is still about 6.6 times what the same network makes greedy, for 1.4 times the computing and with the same 26% share of Tetrises. It doesn't live as long as the pure survivors, at about 14 million greedy. The other three rows haven't been checked on fresh pieces, and which V is best with look-ahead is open.

**A quick estimate for Tetris players.** `tools/raredeaths.py`, which replays risky moments, now takes `both:MODEL:PRICE` players too ([doomboth.c](src/doomboth.c)). It agrees with direct play for all five players checked. [Data](results/tetris-rare.csv).

| Player | Pieces per life, estimated | Pieces per life, played |
|---|---:|---:|
| V = 15,000, greedy | 179,000 (163,000–197,000) | 171,000 (150,000–195,000) |
| V = 50,000, greedy | 347,000 (307,000–393,000) | 325,000 (273,000–391,000) |
| V = 150,000, greedy | 590,000 (524,000–664,000) | 635,000 (496,000–826,000) |
| V = 500,000, greedy | 1.75M (1.56–1.97M) | 2.0M (1.3–3.3M) |
| V = 150,000, look-ahead | 5.0M (4.4–5.6M) | 4.2M (2.8–6.5M) |

The look-ahead estimate took 14 minutes on one busy core, for an error of 6%. Direct play of 100 million pieces takes about 29 core-minutes for 20%. `TIMES` sets how many replays it makes, so ranking can be quicker. Direct play on fresh pieces still decides what is reported.

**The larger shape: rows and columns.** Turbo10's settings and survivor, one seed, 3,900 updates, greedy on fresh pieces (40 million for the first two). [Data](results/tetris-rc.csv).

| V | Deaths | Tetrises per life | 95% interval | Pieces per life | Lines as Tetrises |
|---:|---:|---:|---:|---:|---:|
| 50,000 | 32 | 59,000 | 42,000–86,000 | 1,250,000 | 47% |
| 150,000 | 18 | 60,000 | 38,000–102,000 | 2,222,000 | 27% |
| 500,000 | 0 in 10M | – | – | over 2.7M | 0.01% |

- The shape helps a lot: at V = 50,000 the small bands made 10,400.
- The rule makes no clear difference here. The same shape trained on normal scores at 3e7, which is V = 25,000, made about 55,000 with 47% of lines as Tetrises.
- Only V = 50,000 had a fair chance. All three began from a pure survivor. V = 50,000 took off after about 1,000 updates, 150,000 only after about 3,000, and 500,000 never did.

**Starting from a network that already makes Tetrises.** The same three values, 3,900 more updates each from the V = 50,000 network above (`FROM_BOTH=1`), one seed. **These are estimates** from `tools/raredeaths.py`, with 95% intervals that are a little narrow. Search is `SEARCH=3:ABOVE=-10`. [Data](results/tetris-rc-rare.csv), networks `models/tetris-rc-next-V-1.bin`.

| V | Lines as Tetrises | Tetrises per life, greedy | Pieces per life | Tetrises per life, with search | Pieces per life |
|---:|---:|---:|---:|---:|---:|
| 50,000 | 49% | 70,000 (57,000–85,000) | 1,400,000 | 250,000 (190,000–320,000) | 5,100,000 |
| 150,000 | 46% | 130,000 (110,000–160,000) | 2,900,000 | 670,000 (480,000–940,000) | 15,000,000 |
| 500,000 | 40% | 240,000 (180,000–320,000) | 6,000,000 | 1,100,000 (660,000–1,900,000) | 28,000,000 |
| 1,500,000 | 35% | 600,000 (400,000–900,000) | 17,000,000 | 3,300,000 (1,600,000–6,700,000) | 94,000,000 |

V = 1,500,000 (`models/tetris-rc-third-1500000-1.bin`) began from the V = 500,000 network, so it has had 3,900 more updates than the others. Its estimate with search rests on 8 deaths in replays; [a larger set](#higher-prices-on-dying-with-and-without-search) puts it at 1.8M. Nothing has been played directly. Now a higher V gives more Tetrises per life all the way up. The Tetris share falls from 49% to 35%. The estimator was checked on this shape with the normal-score 3e7 network with search: 3.4 million pieces per life (2.7–4.4) against 4.0 million (2.6–6.5) in 80 million played. Direct play of V = 500,000 on fresh pieces (streams 4001 on) decides what stands:

| Play | Pieces | Deaths | Pieces per life (95%) | Tetrises per life (95%) | Lines as Tetrises | Score | Time per move |
|---|---:|---:|---:|---:|---:|---:|---:|
| Greedy | 100M | 9 | 11,000,000 (5,900,000–24,000,000) | 450,000 (230,000–980,000) | 40.1% | 49.5% of max | 49 µs |
| With search | 400M | 9 | 44,000,000 (23,000,000–97,000,000) | 1,800,000 (940,000–3,900,000) | 40.2% | 49.5% of max | 51 µs |

**Search makes this player live about 4 times as long** (9 deaths in 400M against 9 in 100M, p = 0.004) and costs no Tetrises. [Data](results/tetris-rc.csv).

**The quick estimates were a little low for this player.** Greedy they said 241,000 (179,000–325,000) Tetrises per life, and with search 1,116,000 (659,000–1,890,000). Direct play gave 446,000 and 1,784,000. That is 18 deaths where the estimates implied 31, about 1.7 times too many. Each pair of ranges overlaps, and together the gap is about two standard errors, so it could still be chance. The order and the gain from search held up.

```sh
make ARCH=native WIDTH=32 CAP=1 BUILD=build-live build-live/live
build-live/live train 1 1500      # seed and seconds; writes model-1.bin and checkpoints here
FIRST=101 SEEDS=20 python3 tools/lifetimes.py out.csv 5000000 1000 15 net=model-1.bin
python3 tools/lifetimes.py out.csv 600000 50 15 braked=brake:models/points-500.bin:models/survive-2.bin:1.5:-inf
```

### Pieces dealt as NES Tetris deals them

**Players live 7 to 18 times as long with the NES piece odds as with even odds, and the factor is larger for the longest-lived.** At the same Tetris rate that is worth 11 times the Tetrises a life to a small network and about 47 times to the dial network. Andrew suspected the NES was kinder to survivalists. Even odds stay our standard. The networks here never trained on NES odds and aren't told the last piece.

The NES rolls 0–7. On a 7 or a repeat of the last piece it rolls again, and keeps what comes. So a repeat has a chance of 1 in 28 and not 1 in 7, and runs of S and Z are rarer. No search, all pieces fresh.

| Player | How measured | Pieces a life, even | Pieces a life, NES | Factor (95%) |
|---|---|---:|---:|---:|
| Dellacherie, hand-made | played, 40 and 113 deaths | 500,000 | 3.5M | 7.1 (4.8–10.2) |
| BCTS, hand-made | played, 52 and 63 | 769,000 | 6.3M | 8.3 (5.6–12.1) |
| Small Tetris network, V = 15,000 | played, 75 and 31 | 160,000 | 1.3M | 8.1 (5.2–12.7) |
| Small Tetris network, V = 50,000 | played, 64 and 50 | 313,000 | 2.4M | 7.7 (5.2–11.4) |
| Survivor, `survive-1` | estimated | 4.5M | 68M | 15 (13–17) |
| [Dial network](results/dial/dial.csv), seed 1, V = 150,000 | estimated | 7.7M | 141M | 18 (16–21) |

**Tetrises come easier too,** so at one setting the rate rises: from 40.2% to 45.9% of lines for the dial. Raising the price on dying until the rate is back gives the fair comparison:

| Player | Price, even / NES | Tetris rate, even / NES | Tetrises a life, even | Tetrises a life, NES | Factor (95%) |
|---|---|---|---:|---:|---:|
| Small network, played | 15,000 / 30,000 | 38.5 / 39.4% | 6,164 | 67,970 | 11 (8–15) |
| Dial network, estimated | 150,000 / 500,000 | 40.2 / 40.4% | 309,000 | 14.6M | 47 (40–57) |

- **The estimates** are [`raredeaths.py`](tools/raredeaths.py)'s, two seeds pooled, with ranges a little narrow. They agree with direct play wherever both exist: the small V = 50,000 network with even odds (337,000 against 313,000) and NES odds (2.8M against 2.4M), the survivor with even odds (4.5M against 5.6M, 36 deaths) and the dial with even odds (7.7M against 9.6M, 25 deaths). No player that lives over 7M pieces has been checked directly with NES odds.
- **The console's second roll isn't quite even:** it adds the last piece's number, so one piece of the seven comes twice as often. With that, the factors are 11 (10–13) for the survivor and 14 (13–16) for the dial. I wrote that table from memory and couldn't check it against a disassembly, so it's left out above.
- Build with `-DNES=1`, or `NES=2` for the console's second roll ([board.h](src/board.h), [test](tests/nes.c)). [Direct play](results/nes-direct.csv), [estimates](results/nes-estimates.csv), [factors](results/nes-factors.csv), recomputed by [nes.py](tools/nes.py).

#### Networks trained on the NES odds

**Training on the NES odds pays, telling the network the last piece shows no gain.** The last piece sets the odds of the next, so a player could use it. The 13,342-weight network was trained on NES odds from today's price-3,000 networks through rising prices, 4,000 updates a price, with and without seven inputs for the last piece (`TOLD=1`, [test](tests/told.c)). Two seeds. All rows are played under NES odds without search, and all are estimates, two streams pooled, with ranges of about 10–30% either way.

| Trained on | Price | Updates | Tetris rate, seed 1 / 2 | Tetrises a life, millions |
|---|---:|---:|---:|---:|
| Even odds | 100,000 | 20,000 | 44 / 42% | 1.47 / 1.67 |
| NES odds | 3M | 24,000 | 46 / 44% | 2.30 / 1.66 |
| Even odds | 300,000 | 24,000 | 39 / 34% | 2.51 / 2.98 |
| NES odds | 10M | 28,000 | 39 / 37% | 5.31 / 4.11 |
| NES odds, told the last piece | 10M | 28,000 | 39 / 33% | 5.18 / 3.81 |
| NES odds | 30M | 32,000 | 34 / 30% | **8.58 / 7.35** |
| Even odds, today's | 1M | 20,000 | 28 / 20% | 2.40 / 7.27 |

- **NES odds against even odds, for the best network of this size at each Tetris rate: about 60 times the Tetrises a life at 45%, 50 times at 38% and 45 times at 31%.** That is 33,000, 89,000 and 174,000 with [even odds](#tetrises-per-life-against-size) against 1.95M, 4.7M and 7.9M here (means of two seeds). The NES networks have had two to three times the training, which flatters the factor a little.
- **Training on the odds it plays is worth about 1.7 times at 38%, and perhaps 1.2 times at 45%,** where the two seeds disagree. Rates and updates are only roughly matched, a little in the NES networks' favour on updates.
- **Told the last piece against not told, seed 1 / 2:** 1.00 / 0.79 at a price of 100,000, 1.02 / 0.66 at 300,000, 1.15 / 0.62 at 1M, 1.23 / 1.16 at 3M and 0.98 / 0.93 at 10M. A gain under about 20% could hide in that. Not confirmed by direct play, since the seeds differ by more than play would settle.
- **The price has to be much higher.** At one price these networks take more risk than today's, because deaths are rarer. At 3M even-odds training gives up Tetrises (0.2% and less), while NES training still makes 34% and 30% at 30M. More might be left above that.
- **From random weights at a price of 3,000 the NES odds trapped both networks tried** (one told, one not) into surviving without Tetrises. So these start from networks that make them.
- [Every network](results/nes-trained.csv), [every estimate](results/nes-trained-estimates.csv). Models are `tetris-s8-12-8-32-nes-PRICE-SEED.bin` and `-nestold-`. Trained by [ladder.sh](tools/ladder.sh) with `NES=1` and `FROM`.

### How much the next piece matters, and whether a judge knows

**One piece moves the next 100 pieces by about half a Tetris from worst to best, and half of that is on a quarter of the boards.** On each board all seven pieces are dealt in turn, then 99 even-odds pieces, 800 times each with the same later pieces ([orders.c](src/orders.c)). Boards come from the player's own even-odds games. The weak player is the points network with 100 pieces to plan, about 1,400 pieces a life. The middling one is the small Tetris network at V = 15,000, 160,000 a life. "In danger" are its boards where the survival judge's log risk is above -6.

| | Weak | Middling | Middling, in danger |
|---|---:|---:|---:|
| Boards | 300 | 300 | 150 |
| Tetrises in 100 pieces | 4.77 | 3.82 | 2.23 |
| Gap, truly worst to truly best piece | 0.56 | 0.46 | 0.66 |
| The same on the 10th / 50th / 90th board of 100 | 0.15 / 0.47 / 1.10 | 0.10 / 0.40 / 0.92 | 0.21 / 0.61 / 1.29 |
| Chance of topping out in 100, worst less best | 2.3% | too rare | 3.1% |

**The survival judge finds 63–78% of the harm and 74–97% of the help there is to do. A judge that predicts Tetrises is clearly better on the middling player's ordinary boards.** Shares are what the judge's worst and best piece do, against the truly worst and best. The favour columns are what's lost and gained when a favour of -3 or +3 is dealt by the judge's values under the [1/x rule](src/budget.h).

| Boards | Judge | Harm | Help | Favour -3 | Favour +3 |
|---|---|---:|---:|---:|---:|
| Weak | survival, `survive-long-1` | 70% (62–76) | 78% (72–83) | 63% | 67% |
| Weak | Tetrises, V = 500,000 | 68% (61–75) | 82% (77–88) | 69% | 71% |
| Weak | one fixed order, I J T L O S Z | 36% (27–45) | 74% (67–80) | 48% | 47% |
| Middling | survival | 63% (55–71) | 74% (68–79) | 57% | 59% |
| Middling | Tetrises, V = 500,000 | 80% (73–87) | 98% (95–101) | 88% | 81% |
| Middling | one fixed order | 25% (17–34) | 58% (50–65) | 40% | 39% |
| In danger | survival | 78% (71–84) | 97% (94–100) | 82% | 81% |
| In danger | Tetrises, V = 500,000 | 77% (70–84) | 95% (91–98) | 81% | 80% |
| In danger | one fixed order | 47% (37–56) | 78% (70–84) | 56% | 60% |

- **Tetrises judge less survival judge,** same boards: +17 points of harm (11–24) and +24 of help (19–30) for the middling player, +5 of help (1–9) for the weak one, nothing clear on its harm or in danger. A second Tetrises judge, at V = 1.5M, falls between the two on the middling boards.
- **Unkindness needs to read the board; kindness less so.** One fixed order gets most of the help for the weak player but barely a third of the harm. The I is truly best on 48%, 38% and 46% of boards.
- **The judges know something of when it matters.** The spread of the survival judge's log risks ranks boards by their true gap with a correlation of .54, .60 and .71.
- **At topping out, both judges get about all there is** for the weak player and in danger (90% or more, within noise of everything).
- Where the truly worst and best are needed they are picked on half the plays and scored on the other half, so luck doesn't inflate them. It does leave them a little low, so shares can pass 100%.
- [Summary](results/piece-order.csv), [every board](results/piece-order-boards.csv), [every batch](results/piece-order), scored by [orders.py](tools/orders.py). This is what one changed piece does before even odds return, not what a whole game of changed pieces does.

### How much favour makes a match even at 340 pieces

**Smaller networks need very little favour to win half their races against the record player: +1.7 at 238 weights and +0.3 at 13,342. A player that slips needs far more, and at 20% slips no favour up to +100 is enough.** Hindering the strong player takes 40–60% as much favour as helping the weak one when both are networks, and sharing it takes less still.

The strong player is taught seed 1 (51,898 weights, no search), and no player is told its favour or trained with it. Most Tetrises wins, then the earlier last Tetris. Both sides share their draws, so at favour 0 they get the same pieces, and each piece's worth is the player's own value of its best landing. All these networks value NES score, not Tetrises. The slipping players are the strong network with that share of moves one column off or wrongly rotated, a stand-in for beginners. In brackets is the weaker player's win share at that favour in 4,096 races not used to find it, ± 0.8 points or less.

| Weaker player | Wins at favour 0 | Weaker helped | Stronger hindered | Same on both |
|---|---:|---:|---:|---:|
| 238 weights | 5.7% | +1.69 (51.5%) | −0.68 (50.1%) | ±0.38 (49.6%) |
| 1,003 weights | 10.3% | +0.96 (50.2%) | −0.52 (50.5%) | ±0.28 (49.0%) * |
| 4,178 weights | 29.8% | +0.31 (50.9%) | −0.18 (49.9%) | ±0.11 (51.0%) |
| 13,342 weights | 31.4% | +0.29 (50.8%) | −0.17 (51.3%) | ±0.10 (49.8%) |
| slips on 5% of moves | 1.0% | +5.58 (49.7%) | −1.82 (50.8%) | ±0.945 (50.1%) * |
| slips on 10% | 0.1% | +80 (51.0%) | −4.06 (50.4%) | ±2.28 (49.9%) |
| slips on 20% | 0.07% | **none up to +100** | −10.5 (51.3%) * | ±5.2 (48.8%) |

\* The first setting missed half by more than 2 points (±0.29 gave 52.3%, ±0.96 gave 52.2%, −9.05 gave 47.6%), so it was adjusted and played once more on new races.

**Is it still a good game?** Weaker / stronger player at each even setting:

| Weaker player | Way | Tetrises | Topped out | Draws | Within 2 Tetrises | Same piece |
|---|---|---:|---:|---:|---:|---:|
| 238 | helped | 22.4 / 22.1 | 4% / 11% | 4.6% | 52% | 90% |
| | hindered | 14.8 / 14.7 | 26% / 33% | 1.8% | 36% | 95% |
| | both | 17.9 / 17.7 | 13% / 23% | 2.8% | 41% | 94% |
| 1,003 | helped | 22.2 / 22.1 | 13% / 11% | 4.0% | 51% | 93% |
| | hindered | 16.4 / 16.2 | 32% / 27% | 1.4% | 36% | 96% |
| | both | 18.8 / 18.8 | 22% / 19% | 2.8% | 42% | 95% |
| 4,178 | helped | 22.2 / 22.1 | 15% / 11% | 5.1% | 50% | 97% |
| | hindered | 19.7 / 19.8 | 24% / 15% | 3.2% | 41% | 98% |
| | both | 20.8 / 20.7 | 21% / 14% | 3.7% | 45% | 98% |
| 13,342 | helped | 22.2 / 22.1 | 8% / 11% | 5.0% | 52% | 97% |
| | hindered | 20.1 / 20.0 | 14% / 15% | 4.3% | 46% | 98% |
| | both | 20.9 / 20.8 | 11% / 13% | 4.1% | 47% | 98% |
| slips 5% | helped | 21.4 / 22.1 | 20% / 11% | 1.5% | 40% | 79% |
| | hindered | 7.2 / 7.1 | 83% / 70% | 1.5% | 30% | 89% |
| | both | 12.1 / 12.5 | 60% / 41% | 0.9% | 25% | 88% |
| slips 10% | helped | 21.7 / 22.1 | 14% / 11% | 0.4% | 42% | 44% |
| | hindered | 1.7 / 1.8 | 100% / 98% | 16% | 70% | 82% |
| | both | 5.3 / 5.3 | 90% / 81% | 2.1% | 36% | 80% |
| slips 20% | hindered | 0.25 / 0.23 | 100% / 100% | 67% | 99% | 71% |
| | both | 0.9 / 1.1 | 100% / 100% | 27% | 83% | 69% |

- **Between networks it stays a good game all three ways.** At least nine pieces in ten are the same, and most races last to the end. Helping keeps both at the strong player's 22 Tetrises; hindering brings both down to the weaker one's level.
- **Against a player that slips, only helping keeps a proper race.** Hindering turns it into who tops out later: at 10% slips both make under 2 Tetrises, and at 20% two races in three are drawn.
- **At 10% slips the +80 is hardly the same game:** 22% of the weaker player's pieces are I, against an even 14%, and it shares under half its pieces with the opponent.
- **Slips cost far more than size.** 5% slips lose more races than 1/200 of the weights. The values that choose the pieces take no account of slips, so a dealer that did might need less favour. Not tested.
- **Letting the strong network judge the weaker one's pieces doesn't reduce the favour needed.** It takes +1.77 ± 0.04 against +1.69 ± 0.03 at 238 weights, and +0.27 ± 0.01 against +0.29 ± 0.01 at 13,342.
- "Within 2" counts races whose Tetrises differ by two or less. 4,178 is the best network of eight, so it nearly matches 13,342, the better of two.
- [Every even setting](results/favour/final.csv), [the three replayed](results/favour/final-again.csv), [judged by the strong network](results/favour/final-judged.csv), [win share from favour 0 to 100](results/favour/sweep.csv), [every race](results/favour/races.csv.gz). Made by `bash tools/favour.sh DIR` ([script](tools/favour.sh), [tool](tools/favour.py)).

### How much luck makes a match even at 340 pieces

**Luck evens smaller gaps than favour. Helping only the weaker player, luck up to +2 reaches down to 1,003 weights, and favour goes past that to 238 weights and to 5% slips.** Luck is ranked among a player's own games, so it can only give it one of its own good ones, and a weak player's good game still loses to a strong one's ordinary game. Where luck does reach, helping makes as good a match as favour.

The same players, races and rules as [for favour](#how-much-favour-makes-a-match-even-at-340-pieces), with [luck](#dealing-luck) asked from -2 to +2 and no further. Each player has a forecast fitted to its own games. In each cell: luck asked, then dealt **by result** and **by the pieces**, then the weaker player's wins in 4,096 races not used to find it, ± 0.8 points. By result is where the race stands among that player's ordinary races. By the pieces is √(asked × by result), [the formula below](#for-a-weak-player-and-beside-favour), not a measurement.

| Weaker player | Weaker lucky | Stronger unlucky | Same asked of both |
|---|---|---|---|
| 238 weights | **not reachable** (wins 31% at +2) | −1.51 / −1.66 / −1.58 (49.8%) | ±1.01: +0.83 / +0.91 and −1.09 / −1.05 (50.8%) |
| 1,003 weights | +1.97 / +1.59 / +1.77 (52.0%) | −1.29 / −1.44 / −1.36 (51.9%) | ±0.78: +0.68 / +0.73 and −0.82 / −0.80 (49.6%) |
| 4,178 weights | +0.69 / +0.60 / +0.64 (49.1%) * | −0.64 / −0.66 / −0.65 (49.6%) | ±0.36: +0.31 / +0.33 and −0.36 / −0.36 (50.8%) |
| 13,342 weights | +0.68 / +0.63 / +0.65 (52.0%) | −0.57 / −0.59 / −0.58 (50.1%) | ±0.33: +0.31 / +0.32 and −0.32 / −0.33 (50.5%) |
| slips on 5% of moves | **not reachable** (6%) | **not reachable** (42% at −2) | ±1.82: +0.79 / +1.20 and −1.98 / −1.90 (50.4%) |
| slips on 10% | **not reachable** (0.5%) | **not reachable** (22%) | **not reachable** (29% at ±2) |
| slips on 20% | **not reachable** (0.1%) | **not reachable** (14%) | **not reachable** (17%) |

\* +0.72 gave 52.3%, more than 2 points off, so it was adjusted and played once more on new races.

**Is it still a good game?** Weaker / stronger player:

| Weaker player | Way | Tetrises | Topped out | Draws | Within 2 Tetrises | Same piece |
|---|---|---:|---:|---:|---:|---:|
| 238 | unlucky | 14.8 / 13.3 | 26% / 47% | 1.2% | 26% | 96% |
| | both | 18.3 / 17.0 | 13% / 31% | 1.8% | 35% | 96% |
| 1,003 | lucky | 22.4 / 22.1 | 12% / 11% | 3.2% | 48% | 95% |
| | unlucky | 16.4 / 14.8 | 32% / 41% | 1.8% | 30% | 96% |
| | both | 19.3 / 18.6 | 22% / 23% | 1.9% | 38% | 97% |
| 4,178 | lucky | 22.1 / 22.1 | 16% / 11% | 4.8% | 49% | 98% |
| | unlucky | 19.7 / 19.3 | 24% / 22% | 3.1% | 40% | 98% |
| | both | 21.1 / 20.7 | 19% / 15% | 3.5% | 46% | 99% |
| 13,342 | lucky | 22.3 / 22.1 | 7% / 11% | 4.7% | 51% | 98% |
| | unlucky | 20.1 / 19.7 | 14% / 20% | 3.4% | 43% | 99% |
| | both | 21.2 / 20.9 | 10% / 14% | 3.9% | 47% | 99% |
| slips 5% | both | 11.6 / 11.0 | 65% / 57% | 1.1% | 21% | 92% |

- **Making the strong player unlucky is a worse match than hindering it with favour.** Much of its bad luck is topping out: 47% of races against 238 weights, where favour gives 33%, and its Tetrises vary more (spread 7.6 against 4.9).
- **The strong player gets a little more bad luck than asked,** as [its calibration](#dealing-luck) found. The weaker ones get less good luck than asked, and a slipping player under half.

**Beginners against a nearer opponent.** Only the beginner is helped, and the two slip at different moments:

| Beginner | Opponent | Wins unhelped | Even at favour | Wins at luck +2 |
|---|---|---:|---|---:|
| slips 10% | slips 5% | 17% | +3.52 (50.8%) | 31% |
| slips 20% | slips 10% | 25% † | +11.4 (50.2%) | 35% |
| slips 20% | slips 5% | 7% | not reachable (48% at +100) | 11% |

- **Favour bridges one doubling of slips, and it still feels like the same game for 10% against 5%:** both make about 7 Tetrises, 84% of pieces are the same, and 16.5% of the beginner's are I against an even 14.3%.
- **20% against 10% can be evened but isn't much of a race.** Both make under 2 Tetrises, nearly every game tops out and 14% are drawn. 71% of pieces are the same and 19% of the beginner's are I.
- **Luck up to +2 doesn't bridge even that step.** It takes slips of 10% from 1.7 Tetrises to 3.3, and of 20% from 0.24 to 0.54.

† A third of these are draws, counted as half.

[Luck: every even setting](results/luck/level/final.csv), [the one replayed](results/luck/level/final-again.csv), [win share by luck](results/luck/level/sweep.csv), [every race](results/luck/level/races.csv.gz), [beginners](results/luck/level/sweep-beginner.csv). Favour for beginners: [against 5%](results/favour/final-beginner.csv), [against 10%](results/favour/final-beginner10.csv). Made by `bash tools/lucklevel.sh DIR` and `bash tools/favour.sh DIR`.

### The first trained dealer, on its own player's boards

**The player learned what its pieces are worth; the dealer trained beside it learned much less.** Item 28's pilot is a 13,342-weight player and a dealer (the network that changes the pieces, [modifier.h](src/modifier.h)) trained together, two seeds. The test is the one above: 300 boards a seed from that player's own even-odds games, one piece dealt, then even odds. The dealer is asked for its values at favour 0. Shares of what's possible, seed 1 / seed 2:

| Values from | Harm | Help | Favour -3 | Favour +3 | Rank correlation |
|---|---:|---:|---:|---:|---:|
| Its dealer | 53 / 58% | 71 / 77% | 61 / 66% | 54 / 60% | .36 / .39 |
| The player itself | 89 / 90% | 96 / 98% | 95 / 96% | 91 / 95% | .70 / .71 |
| V = 500,000 network | 79 / 81% | 88 / 93% | 83 / 82% | 80 / 81% | .62 / .60 |
| `survive-long-1` | 69 / 77% | 78 / 84% | 63 / 64% | 67 / 71% | .49 / .50 |
| One fixed order, I J T L O S Z | 24 / 36% | 67 / 71% | 45 / 48% | 44 / 47% | .29 / .28 |

The 95% ranges are about 5–8 points either way for harm and help and 2–6 for favour. The test can't say whether the dealer is too small, trained too little, or spread over too many favours.

**In whole games the player's own values deal much better in both directions.** Races of 1,000 pieces, 240 a row, favour spent on every piece. Mean of the two seeds, whose rows agree within 2.5 Tetrises:

| Favour | Dealt by | Player told the favour | Player told 0 |
|---|---|---:|---:|
| +3 | its dealer | 71.2 | 66.0 |
| +3 | the player's values | 81.0 | 75.7 |
| 0 | even odds | | 47.6 |
| -3 | its dealer | 0.4 | 14.5 (29% top out) |
| -3 | the player's values | 0.1 (72% top out) | 5.3 (92% top out) |
| 0 dealt, player told -3 | even odds | 1.3 | |

- **At -3 the player gives up Tetrises when told,** even if the pieces are even: 1.3 in 1,000 pieces against 47.6. So most of the fall at -3 is the player's choice, not the dealer's doing. A likely reason is the price: a death costs 3,000 Tetrises at every favour, far more than a life at -3 can earn, so the player just survives. A price that falls with the favour would test that.
- **At +3, being told is worth 5 Tetrises** with either dealing.
- **On boards from play at +3 the dealer is no better.** There the dealer picks the later pieces too, 150 boards a seed, and the player makes 7.2 Tetrises in 100 pieces. Of what's possible at favour +3 the dealer's values get 59 / 55%, the player's own 94 / 99% and the V = 500,000 network's 74 / 78%. Ranges are about 7–8 points either way for the dealer and 4–6 for the player.
- Boards at -3, with the dealer choosing the later pieces too, can't rank anyone: the player makes 0.01 and 0.08 Tetrises in 100 pieces, so no piece matters to its score.
- [Shares](results/dealer-pilot.csv), [races](results/dealer-pilot-races.csv), [every batch](results/piece-order) (`pilot*`).

### The best networks at the game mode's strengths

How many Tetrises can a network make when the game deals bad pieces on purpose, and how far is that below normal play? Each network here was trained on the pieces it is scored on: [both.c](src/both.c) with `TILT=s`, dealing by [tilt.h](src/tilt.h) with one fixed judge, `survive-long-1`. Only Tetrises score. All use the mean risk loss, and V is what a life is worth in training, in Tetrises. **Training for a strength makes 2.4 times the Tetrises of the best normal network at .58, 3.8 times at .41 and 3.3 times at .29.** Greedy play, 400 lives a row on seeds kept back from choosing. Scored by [strength.py](tools/strength.py). [Data](results/strength-fresh.csv).

| Strength | Network | Tetrises per life (95%) | Gain (95%) | Pieces per life | Lines as Tetrises | Score |
|---:|---|---:|---:|---:|---:|---:|
| .58 | trained for it, 2 rounds, V = 16 | 5.70 (5.19–6.26) | 2.4 (2.1–2.7) | 613 | 9.8% | 22.8% of max |
| .58 | best normal, V = 150,000 | 2.40 (2.16–2.67) | | 374 | 7.0% | 19.2% of max |
| .41 | trained for it, 3 rounds, V = 500 | 111 (100–122) | 3.8 (3.4–4.4) | 7,583 | 14.6% | 28.2% of max |
| .41 | best normal, V = 500,000, mean loss and bank | 28.8 (26.2–31.5) | | 2,706 | 10.8% | 24.1% of max |
| .29 | trained for it, 3 rounds, V = 3,600 | 1,330 (1,202–1,470) | 3.3 (2.9–3.8) | 63,448 | 21.0% | 33.6% of max |
| .29 | best normal, V = 500,000, mean loss and bank | 403 (368–442) | | 21,323 | 19.0% | 31.5% of max |

- **Rounds are 3,900 updates**, each from the round before. Training stopped at a strength once a round added less than about 15%.
- **V should be above the player's own score, but not by much.** At .41, V at three times it made 103 Tetrises a life against 78 for V about equal to it. Past that, more V buys lifetime and pays in Tetrises: at .41, V = 180 and 500 make 101 and 111 a life, at 21.1% and 14.6% of lines as Tetrises. At .58, V = 50 lost nearly half of what V = 16 made. [Every network, on the seeds used for choosing](results/strength-first.csv).
- **What helped in normal endless play makes no difference at .41.** From one start with V = 180, the mean loss makes 103 and 101 (two seeds), the mean loss with a bank of near-death boards 100 and the old log loss 100, each ±10. The bank began from boards of the player's own lost games at that strength ([mode.c](src/mode.c), `NEAR`). Deaths are common here, so such boards are probably not scarce.
- **The best normal network depends on the strength.** At .58 the longest-lived ones do worst. Lowering the price on dying at play doesn't change that (first look, 200 lives each: 2.5 to 2.9 for eight settings).
- **The cut from normal play is far larger for the best networks than for weak players.** The best player in direct play without search (Turbo13's V = 500,000, mean loss and bank) makes 524,000 Tetrises a life in the normal game, from 7 deaths. Against that the cut is about 390 times at .29 (190–990), 4,700 at .41 (2,300–12,000) and 92,000 at .58 (44,000–230,000). Weaker players average about 27 at .41. A better network at a strength would shrink its cut, and a better one in normal play would raise all three. [cuts.py](tools/cuts.py) recomputes them from the latest results. [Data](results/strength-cuts.csv).
- **Not settled:** the networks at .58 and .29 are one training seed each. Strength .14 was paused part way, before its networks were confirmed: [first scores](results/strength-14.csv).

#### Smaller networks at these strengths

**One multiplier a strength can't be fair to every size. The same strength cuts a good network's Tetrises far more than a weak one's, though at .29 the two larger sizes agree.** Training for the strength helps every size, and helps 13,342 weights more than 1,003.

Two seeds a size, the mean of both; each was scored on 400 lives on fresh seeds, greedy. The V trained at was chosen on other seeds, up to 3 rounds. "Normal" is the network trained for ordinary play that does best at that strength. The cut is from the best ordinary play of that size: 4,100 Tetrises a life for 1,003 weights, 195,000 for 13,342, 524,000 for 51,898.

| strength | weights | trained for it, seeds 1 / 2 | normal, seeds 1 / 2 | gain | cut |
|---:|---:|---:|---:|---:|---:|
| .58 | 1,003 | 1.39 / 1.35 | 1.07 / 1.20 | 1.2 | 3,000 |
| .58 | 13,342 | 3.26 / 3.76 | 1.80 / 1.84 | 1.9 | 55,500 |
| .58 | 51,898 | 5.70 | 2.40 | 2.4 | 92,000 |
| .41 | 1,003 | 5.50 / 5.68 | 3.87 / 4.05 | 1.4 | 730 |
| .41 | 13,342 | 43.8 / 49.7 | 15.5 / 13.3 | 3.2 | 4,200 |
| .41 | 51,898 | 111 | 28.8 | 3.8 | 4,700 |
| .29 | 1,003 | 22.5 / 25.9 | 16.8 / 16.0 | 1.5 | 170 |
| .29 | 13,342 | 482 / 513 | 221 / 199 | 2.4 | 390 |
| .29 | 51,898 | 1,330 | 403 | 3.3 | 390 |

- Ranges from lives are about ±10% a network. The cuts for the larger two are rougher: their ordinary play rests on 32 and 7 deaths.
- At .29 the longest-trained price was the best or level for both sizes, so a higher one might still add a little.
- 4,161 weights at these strengths was started and dropped.

[Fresh seeds](results/size/strength-small.csv), [choosing](results/size/strength-small-first.csv). The networks are in `models/strength-small`.

### Higher prices on dying, with and without search

**The most Tetrises a life come from pricing a death at about 5 million Tetrises and searching on risky boards: an estimated 5.8M to 7.6M for the best five, but at a Tetris rate of only 15–18%.** At a rate near 35% the best make about 2M. All are the row-and-column shape with the Tetris-only rule, unless marked. These are replay estimates from [`raredeaths.py`](tools/raredeaths.py) with 95% ranges that are a little narrow; four of the players have also been played directly (below). Search looks one piece ahead at the three best landings when the log risk is above -10.

| Player | Price | Tetris rate | Tetrises a life, no search | Tetrises a life, search | Pieces a life, search |
|---|---:|---:|---:|---:|---:|
| [Dial network](results/dial/dial.csv), seed 1 | 5M | 16.2% | 1.30M | **7.6M** (5.4–10.7M) | 471M |
| Dial network, seed 2 | 5M | 18.1% | 1.35M | 5.8M (4.3–7.8M) | 320M |
| Separate, 7,800 updates, seed 1 | 5M | 18.1% | 1.43M | 6.8M (4.1–11.3M) | 377M |
| Separate, 7,800 updates, seed 2 | 5M | 15.4% | 1.19M | 6.2M (4.0–9.6M) | 400M |
| Normal scores, `both-rc-1e10` | 8.33M | 16.7% | 1.10M | 6.6M (4.5–9.6M) | 395M |
| Separate, 3,900 updates, seed 1 | 5M | 20.6% | 1.15M | 5.1M (3.8–6.8M) | 246M |
| Separate, 3,900 updates, seed 2 | 5M | 19.6% | 0.80M | 3.4M (2.5–4.6M) | 172M |
| Separate, 7,800 updates, seed 1 | 1.5M | 27.3% | 1.08M | **4.4M** (3.6–5.3M) | 161M |
| Separate, 7,800 updates, seed 2 | 1.5M | 26.4% | 1.14M | 3.5M (3.0–4.2M) | 134M |
| Separate, 15,600 updates, seed 2 | 1.5M | 29.8% | 0.86M | 3.8M (3.1–4.6M) | 126M |
| Dial network, seeds 1 / 2 | 1.5M | 27.1 / 29.1% | 0.88 / 0.81M | 3.1 / 3.7M | 114 / 128M |
| Separate, 3,900 updates, seeds 1 / 2 | 1.5M | 30.5 / 30.6% | 0.44 / 0.61M | 2.1 / 2.7M | 68 / 87M |
| Separate, 3,900 updates, log loss, no bank | 1.5M | 35.0% | 0.52M | 1.8M (1.6–2.2M) | 53M |
| Dial network, seeds 1 / 2 | 500k | 34.8 / 35.7% | 0.59 / 0.48M | **2.1 / 1.7M** | 59 / 48M |
| Separate, seeds 1 / 2 | 500k | 36.5 / 36.6% | 0.37 / 0.48M | 1.6 / 1.6M | 44 / 44M |
| Separate, log loss | 500k | 40.2% | 0.25M | 1.0M (0.87–1.16M) | 25M |
| Dial network, seeds 1 / 2 | 150k | 40.4 / 41.2% | 0.29 / 0.26M | 1.2 / 1.2M | 30 / 29M |

**A billion pieces played directly agree with the estimate.** `tetris-rc-long-1500000-1` (price 1.5M, 7,800 updates, seed 1, search), chosen by its estimate, which was fixed before play. Streams 7001–7200, 5 million pieces each, all from empty boards. [Data](results/tetris-rc.csv).

| | Deaths | Tetrises a life (95%) | Pieces a life (95%) | Tetris rate | Score | Time a move |
|---|---:|---:|---:|---:|---:|---:|
| Played, 1 billion pieces | 6 | **4.5M** (2.1–12.4M) | 167M (77–454M) | 27.3% | 39.0% of max | 42 µs |
| Estimated | 6.2 expected | 4.4M (3.6–5.3M) | 161M (133–195M) | 27.3% | | |

**Pricing a death at 5M instead was no better in direct play: 4.5M Tetrises a life again, at a Tetris rate of 18% against 27%.** `tetris-rc-mean-bank16-5000000-longer-1` with the same search, also chosen by its estimate (the best of three), streams 9001–9200.

| | Deaths | Tetrises a life (95%) | Pieces a life (95%) | Tetris rate | Score | Time a move |
|---|---:|---:|---:|---:|---:|---:|
| Played, 1 billion pieces | 4 | **4.5M** (1.8–16.6M) | 250M (98–918M) | 18.1% | 31.5% of max | 52 µs |
| Estimated | 2.7 expected | 6.8M (4.1–11.3M) | 377M (228–624M) | 18.1% | | |

With 4 and 6 deaths, a gap of two or three times between the two could still hide. The estimates expected 8.9 deaths in the two billions together, and there were 10.

These two make the most Tetrises a life of any players measured directly. The best before them, the log-loss network at 500,000 with search, made 1.8M (0.94–3.9M) from 9 deaths, so the 1.5M network's lead is likely but not certain (one-sided p = 0.06), and it costs 13 points of Tetris rate.

- **Search multiplies Tetrises a life by 3 to 7,** most at the highest prices.
- **The mean loss and bank aren't a clear win over the log loss.** At 1.5M and equal training they make 1.12 and 1.44 times as many with search, but at 30–31% against 35%, so it could be a move along the same trade-off. The log loss has one seed.
- **Doubling the training at 1.5M raised Tetrises a life by 1.3 and 2.1 times with search,** at 3–4 points less Tetris rate. Same starting networks; the bank's first boards differed too. **Doubling it again, for seed 2, added nothing clear:** 3.8M (3.1–4.6M) after 15,600 updates against 3.5M (3.0–4.2M), and fewer without search (0.86M against 1.14M).
- **Longer training at 5M made 1.3 and 1.8 times as many with search,** at 2.5–4 points less Tetris rate, but each pair's ranges overlap. The longer pair had 7,800 updates at 5M after 7,800 at 1.5M, the shorter pair 3,900 after 3,900. At 500k, 3,900 more updates changed nothing measurable without search (389,000 against 366,000, one seed).
- **The top five can't be told apart.** Their ranges with search all overlap, and those at 5M with 7,800 updates rest on 17 and 20 deaths at the last stage. Of the five, only the 7,800-update seed 1 has been played directly.
- **At a Tetris rate of 35% or more, the dial network at 500,000 (seed 2) is the best: 2.4M Tetrises a life (1.4–4.3M)** over a billion fresh pieces with search. That is 15 deaths, 67M pieces a life (40–119M), a 35.8% rate and 46.0% of the maximum score. The [log-loss network at 500,000](#only-tetrises-score), at a 40.2% rate, had 1.8M (0.94–3.9M) from 9 deaths in 400M pieces. Direct play alone can't separate the two; the estimates do, at 1.9M against 1.1M, four repeats each. Seed 1 of the dial is estimated at 2.1M but sits just under the line, at 34.8%.
- **The estimates hold up at 500,000.** These two players died less often than first estimated, so I repeated both on three more sets of pieces. The dial's four give 1.7M, 1.9M, 2.0M and 2.0M; the log-loss network's 1.0M, 1.1M, 1.1M and 1.1M. They spread by 8% and 5%, about what each claims as its error, and it makes no difference whether the ordinary play that finds the risky boards has search. Over all four players with long direct play there were 34 deaths where 43 were expected, which has about a 1 in 10 chance if the estimates are right. [Data](results/tetris-high-prices-repeats.csv).
- **The 3.3M given above for the log-loss network rested on 8 deaths.** With 203 it is 1.8M.
- Each stage starts from the network trained at the price below it. [Every estimate](results/tetris-high-prices.csv).

### A price on dying that finds its own level

In theory the right price on dying when only Tetrises score is the player's own Tetrises per life. [selfprice.c](src/selfprice.c) measures that in clean games beside training and moves the price towards it. **It settles near the player's own score, within about 30% in the three runs from trained networks, but far too low to play well.** From scratch it fell to the lower limit early on and was still climbing at the end. One seed each, 15,400 updates (about 31 minutes, four at once), greedy, 40M fresh pieces on the long-cycle generator. [Data](results/selfprice.csv).

| Loss on risk | Start | Price it settled at, in Tetrises | Tetrises per life (95%) | Pieces per life (95%) | Lines as Tetrises | Score, of max | Real risk / predicted (95%) |
|---|---|---:|---:|---:|---:|---:|---:|
| mean | survivor | 7,951 | 6,523 (5,735–7,451) | 172,414 (151,599–196,943) | 37.8% | 47.8% | 2.5 (2.2–2.9) |
| log | survivor | 3,990 | 3,648 (3,330–4,005) | 86,393 (78,871–94,836) | 42.2% | 51.5% | 3.7 (3.4–4.1) |
| mean | points, price 1e8 | 10,805 | 8,514 (7,351–9,917) | 224,719 (194,027–261,762) | 37.9% | 47.8% | 2.5 (2.2–2.9) |
| mean | scratch | 712 | 1,829 (1,717–1,950) | 41,365 (38,838–44,101) | 44.3% | 53.2% | 2.2 (2.0–2.3) |

The best fixed prices so far, 150,000 and 500,000 Tetrises, reach 16,443 and 21,882 with the log loss. The likely reason is that the network's risk is too low, so an honest price buys too little safety. The rule would need correct risks, or a price some way above the player's own score.

**Where the risk goes wrong.** [calibrate.c](src/calibrate.c) compares the predicted risk of each landing chosen in clean play with the discounted deaths that followed. In every network checked so far, the shortfall is small next to death and grows with distance from it. [By level](results/selfprice-risk.csv).

| Log risk predicted | 0 | -2 | -4 | -6 | -8 |
|---|---:|---:|---:|---:|---:|
| Real / predicted, log loss | 1.3 | 2.1 | 3.2 | 4.4 | 5.6 |
| Real / predicted, mean loss | 1.1 | 1.7 | 2.7 | 2.9 | 3.1 |

Squared error on the log of risk settles on a geometric mean, which is below the real one. `meanRisk` in [both.c](src/both.c) uses target/risk + log risk, which settles on the mean. **It closes roughly half of the gap at ordinary boards, not all of it.** These two networks ended at different prices and play differently, so the comparison is suggestive only. The rest may come from picking the landing whose risk is guessed lowest and then learning from that guess.

**At fixed prices, the start matters.** Same training length, greedy, one row a network. Lifetimes are quick estimates from [raredeaths.py](tools/raredeaths.py), not direct play; the first row is scored directly further down, and does worse. [Data](results/selfprice-quick.csv).

| Price in Tetrises | Start | Targets | Seed | Pieces per life (95%) | Tetrises per life (95%) |
|---:|---|---|---:|---:|---:|
| 150,000 | points, price 1e8 | one step | 1 | 1,299,400 (1,126,500–1,498,800) | 24,900 (21,600–28,700) |
| 50,000 | points, price 1e8 | one step | 1 | 545,100 (477,100–622,900) | 15,400 (13,400–17,600) |
| 50,000 | survivor | one step | 1 | 521,900 (461,700–589,900) | 14,000 (12,400–15,800) |
| 50,000 | points, price 1e8 | several steps | 1 | 1,367,900 (1,198,900–1,560,800) | 4,800 (4,200–5,500) |
| 150,000 | survivor | one step | 1 | 14,123,400 (12,032,500–16,577,600) | 300 (250–350) |
| 150,000 | survivor | one step | 2 | 13,324,000 (11,426,800–15,536,100) | 470 (400–540) |
| 150,000 | survivor | several steps | 1 | 3,094,800 (2,584,000–3,706,600) | 330 (280–400) |
| 150,000 | survivor | several steps | 2 | 4,017,800 (3,505,300–4,605,300) | 790 (690–910) |

- **A high price traps a pure survivor.** At 150,000 both seeds from the survivor hardly make Tetrises, so they never learn what one is worth. From a network that already makes them, the same price works. At 50,000 the start hardly matters.
- **Against the log loss:** at 50,000 from the survivor, about 14,000 against 10,405 (8,721–12,520, direct play). That is one seed each and two ways of measuring, and it doesn't hold at 150,000 (below).
- **Targets that carry real deaths back several steps don't help.** At 50,000 from the points network they live 2.5 times as long but make a third of the Tetrises per life.

**The mean loss and the bank together make about half as many Tetrises again; neither clearly helps alone.** Price 150,000, all from the points network at 1e8, 15,400 updates, greedy, direct play on 40M fresh pieces (100M for the last two). The bank gives 16 of the 64 training games to the player's own near-death boards (`-bank16`, from [live.c](src/live.c)). [Data](results/selfprice.csv), [risk by level](results/selfprice-risk.csv).

| Loss | Seed | Deaths | Tetrises per life (95%) | Pieces per life (95%) | Lines as Tetrises | Score, of max | Real / predicted risk (95%) |
|---|---:|---:|---:|---:|---:|---:|---:|
| log | 1 | 62 | 17,589 (13,721–22,942) | 645,161 (503,264–841,484) | 27.3% | 39.1% | 4.3 (3.3–5.6) |
| log | 2 | 63 | 17,790 (13,904–23,151) | 634,921 (496,251–826,260) | 28.0% | 39.8% | 4.8 (3.7–6.2) |
| log + bank | 1 | 56 | 16,034 (12,347–21,226) | 714,286 (550,050–945,586) | 22.4% | 35.2% | 3.3 (2.5–4.3) |
| log + bank | 2 | 36 | 19,969 (14,424–28,511) | 1,111,111 (802,582–1,586,423) | 18.0% | 31.6% | 2.6 (1.8–3.6) |
| mean | 1 | 43 | 18,014 (13,374–24,892) | 930,233 (690,599–1,285,375) | 19.4% | 32.6% | 3.4 (2.5–4.6) |
| mean | 2 | 28 | 26,591 (18,398–40,016) | 1,428,571 (988,440–2,149,868) | 18.6% | 32.1% | 2.5 (1.7–3.6) |
| mean + bank | 1 | 35 | 27,804 (19,992–39,918) | 2,857,143 (2,054,378–4,101,928) | 9.7% | 24.6% | 1.5 (1.1–2.2) |
| mean + bank | 2 | 25 | 27,270 (18,473–42,138) | 4,000,000 (2,709,665–6,180,973) | 6.8% | 21.8% | 1.4 (0.9–2.1) |

- **Both changes together:** 27,600 Tetrises per life over both seeds against 17,700 for the log loss alone, 1.56 times (95% 1.15–2.12). The two seeds agree, at 27,804 and 27,270.
- **The risk estimates are then nearly right:** real risk is 1.5 and 1.4 times the prediction, against 4.3 and 4.8.
- **One at a time isn't clearly better.** The mean loss makes 1.21 times the log loss's Tetrises (0.90–1.62) and the bank 0.99 times. An earlier version of this section said neither helped, before the two had been tried together.
- **The gain comes from living longer, not from more Tetrises.** They live 2.9M and 4.0M pieces against 0.64M, but only 10% and 7% of lines are Tetrises, against 27–28%. At 500,000 the mean loss goes too far (estimated 10,200 Tetrises per life), so its best price is lower than the log loss's. Prices under 150,000 haven't been tried with both.
- **Quick estimates are good for ranking, not for the last word.** For the mean loss's two seeds they gave 24,900 and 21,900, where direct play gave 18,014 and 26,591.

**Weighting the bank's boards back towards ordinary play makes the player worse.** The bank makes risky boards far commoner in training than in play. `CORRECT=a` weights each board, for both outputs, by (how often clean play meets its risk region / how often training does) to the power a, with regions split at log risk -9, -6 and -3, and scales each batch to average 1. Mean loss, price 150,000, same start and length as above, greedy. All rows are [quick estimates](results/selfprice-quick.csv), not direct play. Intervals cover deaths only, not differences between training runs.

| Training | Seed | Tetrises per life (95%) | Pieces per life (95%) | Lines as Tetrises |
|---|---:|---:|---:|---:|
| no bank | 1 | 24,900 (21,600–28,700) | 1,299,000 (1,126,000–1,499,000) | 19.1% |
| no bank | 2 | 21,900 (19,200–25,100) | 1,177,000 (1,030,000–1,346,000) | 18.6% |
| bank, a = 0 | 1 | 28,500 (24,300–33,300) | 2,926,000 (2,504,000–3,420,000) | 9.7% |
| bank, a = 0 | 2 | 24,700 (20,900–29,200) | 3,765,000 (3,186,000–4,449,000) | 6.6% |
| bank, a = 0.5 | 1 | 17,000 (14,700–19,600) | 1,783,000 (1,540,000–2,064,000) | 9.5% |
| bank, a = 0.5 | 2 | 5,700 (4,900–6,700) | 2,808,000 (2,394,000–3,295,000) | 2.0% |
| bank, a = 1 | 1 | 19 (17–22) | 355,000 (311,000–406,000) | 0.1% |
| bank, a = 1 | 2 | 2,700 (2,400–3,100) | 88,000 (78,000–99,000) | 31.2% |

- **Likely reason, not tested:** every board learns its risk from the boards after it, back from the ones about to die. At a = 1 those count about 1/3,000 as much as ordinary ones, so their risk is learned badly and the error spreads. The clean games beside training point the same way: at the end they died about 4 times as often as predicted at a = 1, and 1.6 to 1.8 times at a = 0.5.
- **It corrects for the random spells too,** which every arm has, including the one without a bank. So a = 1 goes further than undoing the bank. Correcting only for the bank's extra boards is gentler and untested.
- The recipe stays at the mean loss and the bank with no correction.

**The larger shape: more Tetrises per life at the same price, but not shown to beat the trade-off.** Rows and columns at price 500,000, 3,900 updates from `tetris-rc-50000-1.bin`, greedy. Direct play is on 100M fresh pieces a network. [Direct](results/selfprice-rc.csv), [risk by level](results/selfprice-rc-risk.csv), [quick estimates](results/selfprice-quick.csv). The log loss's first seed is Turbo4's, from [the frontier table](results/endless-frontier.csv).

| Training | Seed | Deaths | Tetrises per life, direct (95%) | Pieces per life, direct (95%) | Lines as Tetrises | Score, of max | Real / predicted risk (95%) | Tetrises per life, quick (95%) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| log | 1 | 9 | 445,958 (234,900–975,300) | 11.1M (5.9M–24.3M) | 40.1% | 49.5% | | 241,000 (179,000–325,000) |
| log | 2 | 15 | 270,972 (164,291–484,145) | 6.7M (4.0M–11.9M) | 40.7% | 49.9% | 2.6 (1.4–4.2) | 261,000 (229,000–299,000) |
| mean + bank | 1 | 7 | 524,294 (254,464–1,304,045) | 14.3M (6.9M–35.5M) | 36.7% | 46.7% | 1.3 (0.5–2.7) | 379,000 (328,000–439,000) |
| mean + bank | 2 | | not played | | 36.6% (quick) | | | 512,000 (440,000–597,000) |

- **Direct play can't separate them:** 1.56 times the Tetrises per life of the log loss's two seeds together (95% 0.65–4.28, from deaths alone). The quick estimates favour the mean loss and bank in both seeds, by about 1.8 times on average.
- **The Tetris rate is 3.7 points lower,** and moving along a price series buys lifetime the same way. Over earlier players of this shape, that much Tetris rate went with about 1.3 to 2.6 times the Tetrises per life. So the gain may be the same trade-off at a different point. No log-loss network at this price has a rate near 37%.
- **The log loss at a higher price does as well, by quick estimate:** `tetris-rc-third-1500000-1.bin`, one seed at price 1,500,000, makes 597,000 (396,000–901,000) [without search](results/tetris-rc-rare.csv) at a 35.0% Tetris rate, against 379,000 and 512,000 here at about 36.6%. It has had 3,900 more updates, so this isn't an even match either.
- To settle it, compare the losses at matched Tetris rates and equal training, or each at its own best price.

#### Tetrises per life against size

One network climbs through rising prices with the mean loss and the bank ([ladder.sh](tools/ladder.sh)), 4,000 updates a price from random weights, two seeds, greedy. 1,003 weights is 14 hand-made totals (`c59`), 4,161 and 13,342 are rows and columns (`s4-8-4-16`, `s8-12-8-32`). The last row is the larger shape above, trained differently. The smallest dies too often for quick estimates, so it was played directly, 10M to 40M pieces a network. [Direct](results/endless-size.csv), [quick](results/selfprice-quick.csv). The networks are `models/tetris-SHAPE-PRICE-SEED.bin`.

| Weights | Price in Tetrises | Tetrises per life, seed 1 | Seed 2 | Lines as Tetrises | Measured |
|---:|---:|---:|---:|---:|---|
| 1,003 | 1,000 | 808 | 1,015 | 41%, 41% | direct |
| 1,003 | 5,000 | 2,038 | 2,130 | 36%, 36% | direct |
| 1,003 | 20,000 | 3,675 | 3,966 | 27%, 25% | direct |
| 1,003 | 60,000 | 4,553 | 3,664 | 13%, 9% | direct |
| 13,342 | 3,000 | 9,540 | 7,420 | 48%, 45% | quick |
| 13,342 | 20,000 | 32,800 | 33,100 | 45%, 43% | quick |
| 13,342 | 100,000 | 86,100 | 92,100 | 38%, 38% | quick |
| 13,342 | 300,000 | 174,000 | 174,000 | 32%, 29% | quick |
| 13,342 | 300,000 | 228,000 | 162,000 | 32%, 29% | direct, 100M pieces each |
| 13,342 | 1,000,000 | 190,000 | 283,000 | 24%, 16% | quick |
| 51,898 | 500,000 | 379,000 | 512,000 | 36%, 37% | quick |

- **At a Tetris rate of 36–38%,** 1,003 weights make about 2,100 Tetrises per life, 13,342 about 89,000 and 51,898 about 450,000. So 13 times the weights gave about 43 times the Tetrises, and 4 times more gave about 5 times. That mixes direct play with quick estimates.
- **1,003 weights level off near 4,000,** whatever the price. From 20,000 to 60,000 the lifetime more than doubles but the Tetris rate halves, and seed 2 makes no more Tetrises.
- **13,342 weights gain less above 300,000.** At 1,000,000 seed 1 makes 190,000 (150,000–241,000), not clearly more than its 174,000, and seed 2 makes 283,000 (238,000–337,000). Both get there on a lower Tetris rate.
- **Search on risky boards multiplies 13,342 weights by about 5 to 6** (three best landings judged one piece ahead when log risk is above -10; quick estimates): 508,000 and 579,000 at a price of 100,000, 917,000 and 1,096,000 at 300,000, and 1,231,000 (983,000–1,541,000) and 1,791,000 (1,415,000–2,268,000) at 1,000,000. So this size with search passes the 51,898-weight networks without it. Direct play agrees at 300,000: **870,000 (486,000–1,742,000) and 795,000 (445,000–1,593,000)** Tetrises a life, 11 deaths in 300M pieces for each seed, against 228,000 and 162,000 without search.
- **With the same search, 4,161 weights make 249,000, 276,000 and 342,000** (seeds 1, 3, 4 at 100,000, quick), 7 to 11 times as many as without. The quick estimates take the Tetrises a piece from play without search. Playing 2M pieces both ways, the same pieces, search changed that by 1.4% at most in these seven networks ([counts](results/search-tetris-rate.csv)).
- **Search helps 1,003 weights most,** 13 to 33 times. The same networks and search, played directly ([rows](results/endless-size-search.csv)):

| Price in Tetrises | Seed 1 | Seed 2 | Lines as Tetrises | Of max | Deaths |
|---:|---:|---:|---:|---:|---:|
| 5,000 | 66,600 (32,300–166,000) | 35,700 (20,900–67,100) | 47%, 46% | 55%, 55% | 7, 13 |
| 20,000 | 113,000 (66,300–213,000) | 51,600 (35,400–78,200) | 37%, 35% | 47%, 45% | 13, 27 |
| 60,000 | 87,500 (40,200–239,000) | 74,100 (31,700–228,000) | 13%, 9% | 27%, 24% | 6, 5 |

- **At 1,003 weights search also raises the Tetris rate,** from 36% to 46–47% at 5,000 and from 25–27% to 35–37% at 20,000. It isn't the same amount of work at every size, though: these players' boards are above -10 far more often. On a busy machine a move took roughly 160–180 µs at 5,000 and 20,000, against 25–30 µs for 4,161 and 13,342 weights with search. So part of the gain is bought with compute.
- **With search and a 35–38% Tetris rate,** 1,003 weights make 52,000 to 113,000 (direct) and 13,342 make 508,000 to 579,000 (quick). Without it the gap was about 43 times; with it, about 5 to 11.
- **Direct play agrees with the quick estimates for 13,342 weights at 300,000:** 227,603 (135,653 to 416,314, 14 deaths) and 161,903 (102,442 to 273,179, 18 deaths), at 43% and 40% of max. Real risk is 1.4 and 1.9 times what the networks predict.
- **About 4,000 weights (4,161) falls between,** in the three seeds that learned to make Tetrises:

| Price in Tetrises | Seed 1 | Seed 3 | Seed 4 | Lines as Tetrises | Measured |
|---:|---:|---:|---:|---:|---|
| 3,000 | 3,770 | 6,000 | 6,890 | 37%, 38%, 45% | direct |
| 20,000 | 12,600 | 14,000 | 16,000 | 34%, 31%, 38% | quick |
| 100,000 | 24,700 | 38,900 | 30,800 | 26%, 26%, 20% | quick |

- **At 36–38% this size runs from 3,800 to 16,000,** because the seeds reach that rate at different prices: seeds 1 and 3 at 3,000, seed 4 at 20,000.
- **Small networks often fail to start.** These three are picked from more tries. First price 3,000: seeds 1 and 2 both became survivors that hardly make Tetrises. First price 300: seed 1 recovered at the next price, seed 2 never did (75 Tetrises per life at 100,000). First price 30: seed 2 failed, seed 3 worked, and seed 4 learned Tetrises, lost them on the jump to 3,000, and kept them when restarted from its 30 network with a step at 300. So the schedules differ between seeds, and seed 2 has no working network.

```sh
tools/selfprice.sh runs-self mean-survivor:1 log-survivor:1 mean-1e8:1 mean-scratch:1   # repeat after a restart
python3 tools/tetris_score.py results/selfprice.csv results/selfprice-risk.csv 40000000 NAME=MODEL:PRICE
```

#### 115,670 weights at a price of 1,500,000

**After 7,800 updates a larger network makes about as many Tetrises per life as the 51,898-weight ones, while scoring about 50% of max instead of 39%.** It loses its lead in Tetrises per life with longer training, but keeps a much higher Tetris rate. One lucky start may explain that, as below.

Rows and columns, 24/36/24/96, with the same steps as the 51,898: a survivor, then prices of 50,000 (log loss), 500,000 and 1,500,000 (mean loss and bank). Greedy, two seeds. Tetrises per life are quick estimates with 95% intervals, all from one new seed. The rest is 1M pieces of direct play a network, without a death. [Data](results/tetris-larger.csv), networks `models/tetris-s24-36-24-96-1500000-SEED.bin` and `-long-1500000-SEED.bin`.

| Weights | Updates at 1.5M | Seed | Tetrises per life | Million pieces per life | Lines as Tetrises | Of max | Main well column |
|---:|---:|---:|---:|---:|---:|---:|---|
| 51,898 | 3,900 | 1 | 649,000 (550,000–766,000) | 21.1 | 30.6% | 41.8% | 6 (50%) |
| 51,898 | 3,900 | 2 | 661,000 (569,000–770,000) | 21.8 | 30.4% | 41.7% | 6 (39%) |
| 115,670 | 3,900 | 1 | 974,000 (823,000–1,153,000) | 24.2 | 40.6% | 50.2% | 10 (93%) |
| 115,670 | 3,900 | 2 | 779,000 (662,000–917,000) | 19.0 | 41.0% | 50.5% | 10 (95%) |
| 51,898 | 7,800 | 1 | 1,106,000 (928,000–1,319,000) | 40.7 | 27.1% | 38.9% | 5 (79%) |
| 51,898 | 7,800 | 2 | 999,000 (837,000–1,192,000) | 37.7 | 26.5% | 38.5% | 5 (35%) |
| 115,670 | 7,800 | 1 | 1,208,000 (967,000–1,509,000) | 30.1 | 40.2% | 49.9% | 10 (90%) |
| 115,670 | 7,800 | 2 | 1,018,000 (853,000–1,215,000) | 24.8 | 41.4% | 50.9% | 10 (96%) |

- **By the rule set before training, it's no better in Tetrises per life at this length.** That needed both larger seeds ahead of both smaller ones. They were at 3,900 updates and aren't at 7,800.
- **It doesn't look like the one still catching up.** From 3,900 to 7,800 it gained 24% and 31%; the smaller gained 70% and 51%.
- **The two reach the same total differently.** The smaller lives longer and makes fewer Tetrises per piece. That the larger has the better trade-off was noticed in the results, not predicted.
- **Size and well position can't be separated here** ([a middle well for the larger network](#a-middle-well-for-the-larger-network) came later). The larger keeps its well at the right edge and the smaller near the middle. Each pair inherited that from one shared price-50,000 network: the larger one already made 45% of its Tetrises in column 10, the smaller one 4%. Trying for a smaller network with an edge well [failed](#51898-weights-dont-keep-an-edge-well-in-this-training).
- **One of two starts failed.** At 50,000 the larger seed 1 never learned to make Tetrises, so by a fallback fixed before that stage ended, both seeds go on from seed 2's network. They are two finishes of one start, not two independent runs. The smaller pair shares its start too.
- **Cost:** 57 µs a move against 34, both greedy, on one machine. Training to the 7,800 mark took about 4.9 core-hours a seed counting its shared start, and 12.1 for everything including the failed start and the 3,900 runs. An update takes 0.68 s against 0.37.

**With search on risky boards the larger network makes an estimated 3.3M Tetrises per life at a 40–41% Tetris rate.** Three best landings, one piece ahead, when log risk is above -10; both networks after 7,800 updates. [Data](results/tetris-larger-search.csv).

| Network | Tetrises per life, search | Pieces per life | Lines as Tetrises |
|---|---:|---:|---:|
| 115,670, seed 1 | 3.28M (2.56–4.21M) | 82M | 40.0% |
| 115,670, seed 2 | 3.31M (2.61–4.20M) | 81M | 40.8% |
| [Dial network](#higher-prices-on-dying-with-and-without-search), 51,898, seeds 1 / 2 | 1.2 / 1.2M | 30 / 29M | 40.4 / 41.2% |
| 51,898, 7,800 updates at 1.5M, seeds 1 / 2 | 4.4 / 3.5M | 161 / 134M | 27.3 / 26.4% |

Near a 40% rate that is about 2.7 times the dial network, on other replays. The dial covers many rates with one network, so it isn't an even match.

**Direct play agrees: 6 deaths in 500M pieces, where the estimate for seed 2 predicted 6.2.** That is 3.42M Tetrises per life (1.57–9.32M) at a 41.0% Tetris rate and 50.6% of max, against an estimated 3.31M. The number of pieces was fixed beforehand. Six deaths can't rule out an estimate that is wrong by a factor of two. 87 µs a move with search. [Data](results/tetris-larger-direct.csv), [each stream](results/tetris-larger-direct-streams.csv).

#### A Tetris-rate dial at 115,670 weights

**One larger network with a dial makes more Tetrises per life than today's dial at 30%, 35% and 40% Tetris rates: over twice as many at 35% and 40%.** That passes the rule fixed before training: both larger seeds ahead of the better of today's two at all three rates. At 30% seed 2 passes only narrowly, by 16%, well inside the error.

The same dial recipe as `tetris-rc-dial-SEED`, but for values of a life from 40,000 to 40M Tetrises instead of 12M, 7,800 updates from the larger networks at 500,000. Tetrises per life are quick estimates with 95% intervals, with search (three best landings, one piece ahead, when log risk is above -10), all on one replay seed not used to choose anything. [Data](results/tetris-larger-dial.csv), networks `models/tetris-s24-36-24-96-dial-SEED.bin`, recipe [endlessdial.sh](tools/endlessdial.sh).

| Tetris rate | 115,670, seed 1 | 115,670, seed 2 | 51,898, seed 1 | 51,898, seed 2 |
|---:|---:|---:|---:|---:|
| 40% | 2.79M (2.19–3.56M) | 3.09M (2.44–3.91M) | 1.24M (1.07–1.44M) | 1.21M (1.05–1.40M) |
| 35% | 4.45M (3.49–5.67M) | 5.01M (3.90–6.43M) | 2.09M (1.80–2.44M) | 2.10M (1.81–2.43M) |
| 30% | 7.47M (5.00–11.15M) | 3.84M (2.79–5.28M) | 2.94M (2.49–3.47M) | 3.30M (2.70–4.03M) |

- **The 30% row is the weakest.** The two larger seeds are a factor of two apart there, from 26 and 42 replayed deaths, so don't read a size of gain from it.
- **Seed 2 on two replay seeds, pooled:** 6.5M (4.3–9.6M) at 20%, 4.3M (3.4–5.6M) at 30%, 4.9M (4.1–5.8M) at 35%, 3.0M (2.5–3.6M) at 40% and 2.1M (1.9–2.4M) at 44%. 30% and 35% can't be told apart. These are what [the demo](https://botreevo.github.io/stacklab/endless/) quotes, with one shared figure for 30% and 35%. The second seed was run for all of them because 30% came out below 35% on the first. [Data](results/tetris-larger-dial-demo.csv).
- **One network for every rate costs little, if anything: it keeps an estimated 0.90 (0.72–1.12) of the Tetrises per life of separate networks for one price.** Those are the 1,500,000 ones above, with the same training length and starts, against the dial set to their rates: 2.70M against 3.22M at 40.0%, and 2.56M against 2.67M at 41%, on the same replay seed. [Data](results/tetris-larger-dial-cost.csv).
- **The score is about the same as today's dial, or a little higher:** 49.6–49.7% of max at the 40% setting against 49.7–49.8%, 45.9–46.1% at 35% against 45.1–45.3%, and 41.5–42.0% at 30% against 41.3–41.6%. 1M pieces each, with search. [Data](results/tetris-larger-dial-scores.csv).
- **It covers 51% down to 14% (seed 1) or 9% (seed 2)**, falling steadily with no jumps. Seed 1 on [its table](results/dial/rate-table-larger-1.csv), seed 2 on [its own](results/dial/rate-table-larger-2.csv). On fresh pieces every target from 15% to 40% came within 0.4 points ([1](results/dial/rate-check-larger-1.csv), [2](results/dial/rate-check-larger-2.csv)). Rates above about 45% weren't tested for lives.
- **The two larger seeds share a start**, as [above](#115670-weights-at-a-price-of-1500000), so they aren't fully independent.
- **Size alone may not explain it.** The larger networks keep their well at the right edge, today's dial near the middle. With [a middle well for the larger network](#a-middle-well-for-the-larger-network), about half the gain is left.
- **Cost:** about 57 µs a move against 34, greedy, and 2 core-hours a seed for the dial stage alone (0.9 s an update on one core, against the clock on a busy machine).

#### A middle well for the larger network

**With its well in the middle, the larger network still makes about 1.6 times the Tetrises per life of the 51,898-weight dial, but not the 2.3 times it makes with a well at the edge.** By the rule set before training that is "some of each, or not settled".

All with search, on the replay seed used for the dials above. Quick estimates, 95% intervals. [Data](results/tetris-larger-middle-well.csv), networks `models/tetris-s24-36-24-96-middle-dial-SEED.bin`.

| Tetris rate | Seed | 115,670, middle well | 115,670, edge well | 51,898 |
|---:|---:|---:|---:|---:|
| 40% | 1 | 2.01M (1.64–2.46M) | 2.79M (2.19–3.56M) | 1.24M (1.07–1.44M) |
| 40% | 2 | 2.09M (1.76–2.50M) | 3.09M (2.44–3.91M) | 1.21M (1.05–1.40M) |
| 35% | 1 | 3.27M (2.57–4.15M) | 4.45M (3.49–5.67M) | 2.09M (1.80–2.44M) |
| 35% | 2 | 3.19M (2.42–4.20M) | 5.01M (3.90–6.43M) | 2.10M (1.81–2.43M) |
| **All four, geometric mean** | | **2.57M** | **3.72M** | **1.60M** |
| Main well column | | 6 (46–50%), then 5 (30–35%) | 10 (91–93%) | 4 (37–41%) seed 1, 5 (41–43%) seed 2 |

- **Against the smaller network: 1.61 times (1.40–1.84).** The edge well against the middle one, at the same size: 1.45 times (1.23–1.71). The intervals cover the replays' error only, not how much training runs differ.
- **On a log scale the middle well keeps 0.56 ± 0.08 of the edge well's gain** (seed 1 0.56, seed 2 0.57). The rule, fixed first: 0.75 or more, with both seeds at 0.5 or more, would have meant size explains it, and 0.25 or less, with both at 0.5 or less, the well. No finer split is claimed.
- **Each pair shares a parent**, so the seeds agreeing says little about another start. Of the two middle-well starts, one made 0.05% of its lines as Tetrises after the first stage, so by the rule it went on from the other's network.
- **The well may not be the only difference.** The middle one was taught by paying a triple's 300 points for Tetrises outside columns 5 and 6 (`CENTRED=1`) while a death cost 50,000 Tetrises, 3,900 updates. After that everything was the same as for the edge well. That stage could have cost something besides moving the well.
- **It doesn't show what a small network with an edge well would do.** Those [didn't keep one](#51898-weights-dont-keep-an-edge-well-in-this-training).
- **Score:** 49.3–49.9% of max at the 40% setting and 45.4–45.8% at 35%, about the same as both others. 1M pieces each, with search, no deaths.
- **It stayed in the middle after normal scoring came back,** through 11,700 updates, but moves between columns 5 and 6: about half of its Tetrises are in the same column as the one before. Column 10 has under 1%. Wells are from 300,000 pieces without search.
- Rates come from each network's table ([1](results/dial/rate-table-middle-1.csv), [2](results/dial/rate-table-middle-2.csv)). On fresh pieces every target from 20% to 40% came within 0.4 points ([1](results/dial/rate-check-middle-1.csv), [2](results/dial/rate-check-middle-2.csv)).

#### One stage from random weights, held at a 40% Tetris rate

**Trained from random weights in one stage, the 115,670-weight player makes about 6M Tetrises a life at a 40% Tetris rate, twice the edge-well dials. It did so from both starts tried: 6.2M and 5.6M against 2.96M.** They had 50,000 updates against the dials' 19,500. Stopped at 19,500, the second start makes 4.1M, 1.4 times the dials, so both the recipe and the length help. The first start:

All with search (best 3, one ahead, above log risk -10), 95% intervals. [Data](results/tetris-larger-steady40.csv), network `models/tetris-s24-36-24-96-steady40-54.bin`.

| Replay seed | New player | Edge-well dial 1 | Edge-well dial 2 |
|---:|---:|---:|---:|
| 47, the one the rule used | 6.39M (4.89–8.35M) | 2.79M (2.19–3.56M) | 3.09M (2.44–3.91M) |
| 48 | 6.48M (4.94–8.50M) | 3.08M (2.38–3.98M) | 2.92M (2.31–3.70M) |
| 49 | 5.79M (4.45–7.53M) | | |
| **Together** | **6.20M (5.31–7.24M)** | **2.92M (2.45–3.49M)** | **3.01M (2.54–3.55M)** |

- **By the rule set before training it's "as good or better"** (at least 2.94M on seed 47). Seeds 48 and 49 were added after seeing 47, because the lead was large and only 67 replayed deaths were behind it. Both are reported in full.
- **Score:** 49.7% of max at a 39.9% rate, 1M pieces with search, no deaths ([data](results/tetris-larger-steady40-play.csv)). The dials score 49.6 and 49.7%. Same shape and search, so the same work a move. The price in play is 2,855,364,594 points a life (2.38M Tetrises), from its [rate table](results/tetris-larger-steady40-rates.csv), not training's last one.
- **A quarter of the way, at 12,500 updates, it made 1.24M (1.01–1.54M).** The learning rate falls over the last 12,500.
- **How it works:** the [price on dying](tools/endless40.sh) moves by itself to hold clean play at a 40% Tetris rate (`AIM=.4`). It fell from 1,000 Tetrises to its floor of 300, then climbed to 6.4M at most, and ended at 2.7M. There is no survivor, no series of prices, no dial, and no boards from other networks: the bank of near-death boards fills from its own deaths. [Log](results/tetris-larger-steady40-log.csv).
- **It isn't an even match with a dial,** which plays many rates with one network. The two networks trained at one price near this rate [made 3.28M and 3.31M](#115670-weights-at-a-price-of-1500000), on other replays.
- **Choosing the start is part of the recipe.** All four short starts (seeds 51–54, 4,000 updates) learned to make Tetrises. Seed 54 went on because one edge column had over half of them. The rule was loosely worded and settled after seeing the wells; another reading would have picked 53 ([plan](PLAN.md)). The well stayed: column 10 has 78% at the end and column 9 has 20% ([data](results/tetris-larger-steady40-wells.csv)).
- **Cost:** about 19 core-hours, 5 of them for the four starts. The edge-well dials took about 16 for the two, counting a failed start.
- **Changed on the way:** the price met a 3M ceiling in the code at 12,400 updates. It was raised to 40M before any lives were measured.
- **All lives here are replay estimates.** One such estimate was [checked in direct play](#115670-weights-at-a-price-of-1500000) and agreed, with 6 deaths.

**A second start, stopped at the dials' 19,500 updates, makes about 4.1M Tetrises a life: 1.4 times the dials (1.1–1.7).** Seed 61, same recipe and search, at a 40.2% rate and 49.9% of max (1M pieces, no deaths). Network `models/tetris-s24-36-24-96-steady40-61-short.bin`, played at 2,292,053,904 points a life.

| Replay seed | Second start, 19,500 updates | Edge-well dials, 19,500 updates |
|---:|---:|---:|
| 47 | 3.51M (2.76–4.46M) | 2.79M, 3.09M |
| 48 | 4.96M (3.76–6.56M) | 3.08M, 2.92M |
| **Together** | **4.07M (3.39–4.88M)** | **2.96M** |

- **By the rule set before training, it's the recipe and not only the length** (at least 3.8M). It's close: the interval reaches down to 3.4M, which would have counted as level.
- **Cost:** about 8 core-hours, 3.5 of them for its four starts.
- **Three of its four starts counted,** by a wider rule fixed beforehand: columns 1 and 10 together have at least half of the Tetrises. Seed 61 had 95% in column 10. At the end column 10 has 87% and column 9 has 11%.

**Taken on to 50,000 updates, the second start makes 5.63M Tetrises a life (4.68–6.76M), 1.9 times the dials (1.5–2.4). So the first start wasn't a lucky one.** By the rule set before training, the recipe repeats (at least 4.4M). Network `models/tetris-s24-36-24-96-steady40-61.bin`, played at 2,700,011,566 points a life.

| Start | Updates | Replay seeds 47, 48, 49 | Together | Times the dials |
|---|---:|---|---:|---:|
| 54 | 50,000 | 6.39M, 6.48M, 5.79M | 6.20M (5.31–7.24M) | 2.1 (1.7–2.5) |
| 61 | 50,000 | 5.70M, 5.56M | 5.63M (4.68–6.76M) | 1.9 (1.5–2.4) |
| 61 | 19,500 | 3.51M, 4.96M | 4.07M (3.39–4.88M) | 1.4 (1.1–1.7) |

- **Score:** 49.7% of max at a 39.9% rate, 1M pieces with search, no deaths.
- **The longer training gives 1.4 times the short one (1.1–1.8),** from the same state at 4,000 updates.
- **The well stayed at the edge:** column 10 has 80% of the Tetrises and column 9 has 18%, much as for seed 54.
- **Cost:** about 13 core-hours with its four starts. The first start's 19 was partly a slower machine.
- **All eight short starts learned to make Tetrises,** and five had an edge well by the wider rule. Two finished players don't show how often the recipe fails later on.

**Twice as long again pays: at 100,000 updates the second start makes 7.81M Tetrises a life (6.88–8.85M) at a 40.1% Tetris rate, 1.28 times what it made at 50,000 (1.10–1.50).** By the rule set before training that's a pass: at least 1.2, with the interval above 1. Network `models/tetris-s24-36-24-96-steady40-61-long.bin`, played at 3,869,700,486 points a life.

Eight new replay seeds for each, usual search ([data](results/tetris-larger-steady40.csv)):

| Updates | Seeds 49 to 56, millions | Together |
|---:|---|---:|
| 50,000 | 6.61, 6.59, 6.28, 5.90, 5.96, 5.12, 6.11, 6.36 | 6.08M (5.54–6.67M) |
| 100,000 | 8.63, 5.97, 8.83, 6.93, 7.78, 8.52, 7.11, 10.26 | **7.81M (6.88–8.85M)** |

**With more boards searched, best 3 above -14.6, it makes 13.0M (11.5–14.7M).** Replays in four stages by [`searchlives.py`](tools/searchlives.py), seeds 51 and 52 together, 16-bit build ([data](results/tetris-larger-steady40-long-search.csv)):

| Player | Usual search, above -10 | Above -14.6 | µs a move, usual / -14.6 |
|---|---:|---:|---:|
| Second start, 100,000 updates | 8.28M (7.28–9.41M) | **13.0M (11.5–14.7M)** | 34 / 49 |
| Second start, 50,000 | 5.90M (5.22–6.68M) | 10.4M (9.1–11.8M) | 33 / 55 |
| First start, 50,000 ([Turbo5's rows](results/tetris-steady40-far.csv)) | 6.68M (5.87–7.61M) | 9.3M (7.7–11.2M), seed 51 only | 33 / 56 |

- **Whether it beats the first start with this search isn't settled.** On other seeds and the older tool the first start made [12.2M](#more-boards-searched-for-the-one-stage-40-player). With the usual search it's 1.24 times as good (1.03–1.49) on the same two seeds.
- **It searches less for the same threshold,** 2.6% of moves against 3.5 to 3.8%, so it's also about 10% quicker there. Times are 1M pieces twice on one core of an idle machine ([data](results/tetris-larger-steady40-long-times.csv)).
- **Score:** 50.05% of max at a 40.3% rate, 1M pieces with the usual search, no deaths.
- **A check on the way was thin:** at 70,000 updates, before its learning rate fell, it made 1.13 times (0.84–1.52) what it did at 37,000 ([data](results/tetris-larger-steady40-100k-check.csv)).
- **The well stayed:** column 10 has 82% of the Tetrises and column 9 has 16%.
- **Cost:** about 24 core-hours past its start, against about 10 for the 50,000. So 1.28 times the life took 2.5 times the training.
- **One start.** The interval is replay error, not training luck. The first start, taken to 100,000 as well, gained more (below).

**It repeats: the first start taken to 100,000 updates makes 9.92M Tetrises a life (8.70–11.31M) at a 40.2% Tetris rate, 1.57 times what it made at 50,000 (1.34–1.85).** By the [rule set before training](PLAN.md#does-it-repeat-seed-54-to-100000-updates-fixed-24-december-1140-utc-before-any-of-its-updates-past-4000) that's a repeat: at least 1.2, with the interval above 1. Network `models/tetris-s24-36-24-96-steady40-54-long.bin`, played at 3,664,817,195 points a life.

| Start | 50,000 updates | 100,000 updates | Times as long | Replay seeds |
|---|---:|---:|---:|---|
| Second, 61 | 6.08M (5.54–6.67M) | 7.81M (6.88–8.85M) | 1.28 (1.10–1.50) | 49 to 56 |
| First, 54 | 6.30M (5.72–6.93M) | **9.92M (8.70–11.31M)** | 1.57 (1.34–1.85) | 61 to 68 |
| **Both** | | | **1.42 (1.27–1.59)** | |

Usual search, eight replay seeds for each network ([data](results/tetris-larger-steady40.csv)). "Both" is the average of the two log ratios. The intervals are replay error only, and two starts say little about training luck.

**With best 3 above -14.6 it makes 16.3M (14.3–18.6M), 1.63 times its 50,000 (1.36–1.96).** Same tool and seeds as the table above, 51 and 52 ([data](results/tetris-larger-steady40-long-search.csv)):

| Player | Usual search, above -10 | Above -14.6 | Tetris rate at -14.6 | µs a move, usual / -14.6 |
|---|---:|---:|---:|---:|
| First start, 100,000 updates | 8.01M (7.05–9.11M) | **16.3M (14.3–18.6M)** | 40.0% | 36 / 53 |
| First start, 50,000 | 6.68M (5.87–7.61M) | 10.0M (8.8–11.4M) | 40.1% | 33 / 56 |
| Second start, 100,000 | 8.28M (7.28–9.41M) | 13.0M (11.5–14.7M) | 40.1% | 34 / 49 |

- **It looked better than the second start's long run here, but [with much more search the two are level](#seed-54s-longer-trained-network-in-its-place-no-better).** Above -14.6 it's 1.25 times as good (1.05–1.50) on the same two seeds, at 8% more time a move. With the usual search on those seeds the two are level, 0.97 (0.81–1.16).
- **The usual search's gain is smaller on these two seeds,** 1.20 times (1.00–1.44), than on the eight the rule used.
- **Score:** 49.72% of max at a 39.9% rate, 1M pieces with the usual search, no deaths ([data](results/tetris-larger-steady40-play.csv)). At 50,000 it was 49.71%: the extra training buys life, not points a piece.
- **The well moved a little:** column 10 has 76% of the Tetrises and column 9 has 22%, against 78 and 20% at 50,000 ([data](results/tetris-larger-steady40-wells.csv)).
- **Not quite a clean doubling.** Its 50,000 run met the old 3M price ceiling for updates 12,400 to 12,500, and this one didn't.
- **Cost:** about 24 core-hours past its start. [Log](results/tetris-larger-steady40-log-54-long.csv), [rate table](results/tetris-larger-steady40-rates-54-long.csv).

#### Rows only at a 40% Tetris rate: about a ninth of the Tetrises at equal time

**In endless play, a network that reads the board by rows only is much worse: 435,000 Tetrises a life (392,000–484,000) at equal time a move, against 4.07M for the benchmark.** By the rule set before training, that's worse (under 2.7M). At 340 pieces the same change [costs little](RECIPE.md#rows-only-at-full-length).

Same [one-stage recipe](tools/endless40.sh) and 19,500 updates as [the second start's short finish](#one-stage-from-random-weights-held-at-a-40-tetris-rate), with 16 filters, 24 for rows, none for columns and 64 hidden: 37,034 weights against 115,670. Both search the 3 best landings one ahead on risky boards. 95% intervals.

| | Search above log risk | Time a move | Replay seed 47 | Seed 48 | Together | Benchmark makes |
|---|---:|---:|---:|---:|---:|---:|
| Benchmark | -10 | 1 | 3.51M | 4.96M | **4.07M (3.39–4.88M)** | |
| Rows only, same search | -10 | 0.42 | 276,000 | 255,000 | **266,000 (244,000–290,000)** | 15 times as many (12–19) |
| Rows only, equal time | -11.5 | 0.96 | 434,000 | 437,000 | **435,000 (392,000–484,000)** | 9 times as many (8–12) |

- **It isn't the Tetris rate.** That's 39.6% without search, 39.7% with it above -10 (1M pieces each), and 40.4% above -11.5 (60M). It scores 49.3, 49.4 and 50.0% of max. It just dies far more often.
- **Direct play allows for it, no more:** 9 deaths in 60M pieces above -11.5, or 269,000 Tetrises a life (142,000–589,000). The replays predict 5.6 deaths. Nine or more would happen about one time in nine.
- **The columns and the size changed together, so this test can't say which did it.** [The next one](#columns-or-size-both-and-size-more) does: both. A hint that it isn't size alone: [13,342 weights with columns](#tetrises-per-life-against-size) make 508,000 and 579,000 with the same search at about a 38% rate. That's twice this network on a third of its weights, but at a slightly lower rate and from longer training through rising prices.
- **It had to be taught the well.** None of the first four starts (seeds 81–84) settled on an edge column, though all made about 50% Tetrises. Seeds 85–88 were paid in full only for Tetrises at an edge. Three of them never learned to make Tetrises, and seed 87 went on: one of eight counted. It finished with 96.5% in column 10. The benchmark's starts needed no such pay, and three of its four counted.
- **One finished network each,** so training luck isn't measured. It would have to be worth a factor of 6 to change the verdict.
- **Cost:** about 3 core-hours to train, with all eight starts, against about 8 for the benchmark.
- **The equal-time replays changed tool before they gave a figure.** The usual one starts where the search does, and there this network's replays hardly ever end. [`tools/searchedlives.py`](tools/searchedlives.py) searches in the ordinary play too and starts at -10.

Network `models/tetris-s16-24-0-64-steady40-87-short.bin`, played at 92,785,131 points a life (77,321 Tetrises), from its [rate table](results/endless-rows-only/rates.csv). [Lives](results/endless-rows-only/lives.csv), [play](results/endless-rows-only/play.csv), [times](results/endless-rows-only/timing.csv), [starts](results/endless-rows-only/starts.csv), [log](results/endless-rows-only/log-87.csv). Rules in [PLAN.md](PLAN.md).

#### Columns or size? Both, and size more

**With its columns back, the same small size makes twice as many Tetrises a life: 893,000 (768,000–1,038,000) at equal time, against 435,000 by rows only. The benchmark, three times the weights, makes 4.6 times as many again (3.6–5.8).** By the rule set before training, both matter (between 650,000 and 2.7M).

This separates the two changes in the test above. Same recipe, updates and judging, with 14 filters, 22 for rows, 16 for columns and 48 hidden. 95% intervals, replay seeds 47 and 48 together.

| | Weights | Same search (above -10) | Time a move | Equal time | Searches above | Usable starts |
|---|---:|---:|---:|---:|---:|---:|
| Rows only | 37,034 | 266,000 (244,000–290,000) | 0.42 | 435,000 (392,000–484,000) | -11.5 | 0 of 4, then 1 of 4 with edge pay |
| With columns | 37,238 | 573,000 (526,000–626,000) | 0.50 | **893,000 (768,000–1,038,000)** | -11.5 | 2 of 4 |
| Benchmark | 115,670 | 4.07M (3.39–4.88M) | 1 | 4.07M | -10 | 3 of 4 |

| What it's worth | Same search | Equal time |
|---|---:|---:|
| Columns, at about 37,000 weights | 2.2 times (1.9–2.4) | 2.1 times (1.7–2.5) |
| Three times the weights, with columns | 7.1 times (5.8–8.7) | 4.6 times (3.6–5.8) |

- **A small network with more search is no cheaper way to long lives here.** Searching more in the time it saves gives it 1.6 times the lives, and it would need 7.
- **Columns also make the recipe more reliable.** Two of the first four starts had an edge well, with no edge pay. Four starts are few, so that's a hint and not a rate.
- **The Tetris rate held:** 40.3% with and without search on 1M pieces, 40.7% above -11.5 (60M). It scores 50% of max.
- **Direct play agrees, loosely:** 2 deaths in 60M pieces above -11.5, where the replays predict 2.7. That's 1.2M Tetrises a life (338,000–10M).
- **One finished network of each kind.** The intervals are replay error only. Training luck could move the factor of 2 a good deal; the two finished starts of the benchmark's shape at 50,000 updates were within 1.1 times of each other.
- **The columns' worth is measured only at this size,** and the two small networks also divide their weights differently.
- **Cost:** about 2 core-hours to train, with its four starts.

Network `models/tetris-s14-22-16-48-steady40-92-short.bin`, played at 152,788,520 points a life (127,324 Tetrises), from its [rate table](results/endless-small-columns/rates.csv). [Lives](results/endless-small-columns/lives.csv), [play](results/endless-small-columns/play.csv), [times](results/endless-small-columns/timing.csv), [starts](results/endless-small-columns/starts.csv), [log](results/endless-small-columns/log-92.csv). Rules in [PLAN.md](PLAN.md).

#### A larger network, 318,862 weights: longer lives, but the time is better spent on search

**At equal time the larger network makes 0.64 times as many Tetrises a life as the benchmark (0.53–0.76): 6.00M against 9.42M. By the rule set before training it fails.** With the same search it makes 1.26 times as many (1.06–1.50), so it's a real gain only when time is free, and a small one for 2.8 times the weights.

Same [one-stage recipe](tools/endless40.sh) and 19,500 updates as the benchmark, with every part five thirds as large: 40 filters, 60 for rows, 40 for columns and 160 hidden. Both keep the 3 best landings and look one ahead on risky boards. Replay seeds 47 and 48 with [`searchlives.py`](tools/searchlives.py), 16-bit build, 95% intervals.

| | Weights | Searches above | Time a move | Seed 47 | Seed 48 | Together | Tetris rate |
|---|---:|---:|---:|---:|---:|---:|---:|
| Larger network | 318,862 | -10 | 74 µs | 5.72M | 6.33M | **6.00M (5.34–6.74M)** | 40.0% |
| Benchmark, equal time | 115,670 | -14.6 | 71 µs | 10.41M | 8.62M | **9.42M (8.25–10.76M)** | 40.1% |
| Benchmark, same search | 115,670 | -10 | 33 µs | 4.75M | 4.79M | 4.76M (4.18–5.43M) | 40.1% |

- **Up to about 70 µs a move, search is the cheaper way on.** Doubling the benchmark's time with search gives it 2.0 times the life. Spending it on weights gives 1.26. From 37,000 weights to 115,670 [it was the other way round](#columns-or-size-both-and-size-more).
- **At about 167 µs, with both searching far more, the two can't be told apart:** 1.11 times the benchmark's life (0.94–1.32). This extra was planned after the result above.

| At about 167 µs a move | Searches above | Moves searched | Seed 47 | Seed 48 | Together | Tetris rate |
|---|---:|---:|---:|---:|---:|---:|
| Larger network | -15.2 | 7% | 11.34M | 12.80M | 12.03M (10.56–13.71M) | 40.3% |
| Benchmark, at 1.2 times its price | -14.925 | 22% | 10.67M | 10.94M | 10.80M (9.66–12.08M) | 39.9% |
| Benchmark, at its usual price | -14.925 | 24% | 11.35M | 9.59M | 10.41M (9.19–11.79M) | 41.1%, over the limit |

- **More of this search has little left to give the benchmark.** From 71 to 167 µs its life grew 1.15 times (0.96–1.37), and the larger network's doubled from 74. So size may pay with more time than this. Two cheaper ways already do better: [twice the training](#one-stage-from-random-weights-held-at-a-40-tetris-rate) makes 13.0M at about 50 µs, and [looking two ahead](PLAN.md) with a pruner is being tested at about 100.
- **An early lead didn't last.** At 7,000 updates it made 872,000 (645,000–1,180,000), 2.6 times the two benchmark starts together (1.8–3.6), so it wasn't stopped there. Those two are 2.7 times apart.
- **One start in four counted, against three in four for the benchmark's shape.** All four learned to make Tetrises, but three put their well away from the edge. Four a side is too few to call that a difference.
- **Cost:** about 23 core-hours of training, against about 8 for the benchmark. The four starts took 9.5, and 7 of those went on the three that didn't count.
- **One finished network,** so training luck isn't in the intervals. It may also need more updates: it had the same number, and [the benchmark's shape still gained](#one-stage-from-random-weights-held-at-a-40-tetris-rate) past 19,500.
- **It agrees with an earlier try.** A [287,170-weight dial](#a-dial-at-287170-weights) also made about as many as the 115,670 for twice the time.
- **The benchmark's 4.76M is a new estimate** of the same player. The older tool gave 4.07M (3.39–4.88M), and the two agree within their errors.
- **No deaths in 2M ordinary pieces a seed for any of them,** nor in 1M others, so the lives rest on the replays.
- **NES score:** 49.8% of max without search.

Network `models/tetris-s40-60-40-160-steady40-103-short.bin`, played at 4,195,917,086 points a life (3,496,598 Tetrises), from its [rate table](results/endless-larger/rates.csv). [Lives](results/endless-larger/lives.csv), [at 7,000 updates](results/endless-larger/lives-at-7000.csv), [times](results/endless-larger/timing.csv), [play](results/endless-larger/play.csv), [starts](results/endless-larger/starts-at-4000.csv), [log](results/endless-larger/log-103.csv). Rules in [PLAN.md](PLAN.md).

#### A slow average doesn't replace the falling learning rate, which is worth half as much life again

**Averaging the weights neither saves training nor lengthens the 40% player's life.** The averages picked by the plan's rule make 0.49 times the finished network's Tetrises a life at 14,625 updates (0.41–0.58) and 0.69 times at 19,500 (0.58–0.82). At 340 pieces without search [an average beats a falling finish](#a-slow-average-instead-of-a-decayed-finish), so that doesn't carry over.

**What matters is the falling rate itself.** With the same 19,500 updates and the same path to 14,625, letting the rate fall over the last 4,875 makes 1.51 times the life of keeping it up (1.26–1.81).

The benchmark's shape and recipe, seed 61. Best 3, one ahead, at the finished network's time (39 µs a move, with [Turbo9's pruner](PLAN.md) and boards above -10 searched whole), each at its own price for 40%. Replay seeds 47 and 48 together, 95% intervals.

| Tetrises a life | At 14,625 updates | At 19,500 |
|---|---:|---:|
| **Finished, the rate falling from 14,625** | | **8.97M (7.87–10.24M)** |
| Plain network, full rate throughout | 4.31M (3.83–4.84M) | 5.95M (5.25–6.75M) |
| Average over about 1,000 updates | 4.37M (3.85–4.96M) | 6.16M (5.47–6.93M) |
| Average over about 3,000 updates | 2.79M (2.37–3.29M) | 7.05M (6.25–7.94M) |

- **Against the plain network,** the 1,000 average is level at both points: 1.01 times (0.85–1.20) and 1.03 (0.87–1.23). The 3,000 is worse at 14,625, 0.65 times (0.53–0.79), and perhaps better at 19,500, 1.18 (1.00–1.41), where it's still short of the finished one.
- **Don't judge a run by a network from its middle.** The last 4,875 updates of the finished run doubled its life (2.1 times, 1.7–2.5). At the full rate the same updates gave 1.38 (1.16–1.64).
- **Stopped early, against the plan.** It said nine fresh replay seeds would be played whatever the first ones showed. The marks were 1.15 times for a longer life, and an interval above 0.87 for the cheaper one. At 0.69 and 0.49 no plausible draw reaches either, and stopping for failure can't make a false pass.
- **The plain networks were added after the averages' result,** to tell whether averaging hurt or the finish helped.
- **One training run,** so this doesn't measure how the finish's worth varies from seed to seed.
- **Averages read risk differently.** A network's risk for a safe board is still falling during training, so an average, which lags, puts every board higher: by up to 2 in the log here. The search threshold has to move with it. One bias and the price were shifted to match, which changes no choice.
- **Cost:** about 5 core-hours to train and 5 to judge.

[Lives](results/endless-averages/lives.csv), [rate tables](results/endless-averages/rates.csv), [times](results/endless-averages/timing.csv), [log](results/endless-averages/log-61.csv). Rules in [PLAN.md](PLAN.md). To keep averages in any run of `endless40.sh`, set `AVERAGES=1000,3000`.

#### A longer finish doesn't lengthen the 40% player's life by much, if at all

**Starting the fall of the learning rate at the halfway mark, not three quarters, makes 1.04 times the life (0.95–1.13).** The mark was 1.15, fixed beforehand, so the recipe keeps its last quarter. Letting the rate fall all the way from the short start looks worse. Same total training, 19,500 updates.

| The rate falls from | Life on seeds 47 and 48, to pick | Life on seeds 101 to 109, the test | Training price at the end | Price for 40% in play |
|---|---:|---:|---:|---:|
| **14,625, the last quarter (present)** | 8.97M (7.87–10.24M) | 8.66M (8.14–9.22M) | 2.40M | 1.91M |
| 9,750, the last half | 9.30M (8.11–10.66M) | 8.97M (8.42–9.57M) | 2.14M | 1.58M |
| 4,000, everything after the start | 7.94M (7.08–8.91M) | not played | 1.98M | 1.84M |

All in Tetrises, with 95% intervals. Each at its own price for a 40% Tetris rate (40.0–40.4% in every run), best 3, one ahead, with [Turbo9's pruner](PLAN.md), at times within 5% of each other (39–40 µs a move).

![Price through training](results/endless-finish/price.avif)

- **The price didn't lag.** I expected a low learning rate to leave it behind while it was climbing. It climbed as fast or faster: at 10,000 updates it stood at 0.50M for the run falling from 4,000, against 0.21M for the present one. Both longer falls then peaked lower, at 2.6 to 2.7M against 3.0M.
- **Training's own price is a poor judge here.** At the end the run falling from 9,750 is 11% below the present one, yet it lives at least about as long.
- **A gain of up to 13% isn't ruled out,** nor a loss of 5%. All 11 seeds together also give 1.04 (0.96–1.12).
- **Falling from 4,000** made 0.89 times (0.74–1.05) on two seeds only, so it's probably worse, but that isn't settled.
- **One training run each,** all seed 61 and the same path up to where the falls begin. How much a run varies by itself isn't in these intervals.
- **Cost:** about 8.5 core-hours to train and 6 to judge.

[Lives](results/endless-finish/lives.csv), [rate tables](results/endless-finish/rates.csv), [times](results/endless-finish/timing.csv), logs [from 9,750](results/endless-finish/log-61-from-9750.csv), [from 4,000](results/endless-finish/log-61-from-4000.csv) and [the present one](results/tetris-larger-steady40-log-61-short.csv). [Plan](PLAN.md). To set the length of the fall: `FALL=` in [`endless40.sh`](tools/endless40.sh).

#### One stage from random weights at a 65% Tetris rate: it doesn't get there

**The recipe that beats the dials at 40% can't hold a 65% Tetris rate without search, from either of two starts, nor looking further ahead.** No player got good enough for its price on dying to matter: the price fell to its floor, a life worth 10 Tetrises, and stayed there. All were stopped by rules fixed beforehand, before any race.

The aim was a better 10,000-piece player. 65% without search is where the [larger dial for high rates](results/dial/larger-high-plan.md) plays such a race; with search that dial makes 69.6%. All rates below are without search.

| | Updates | Tetris rate | Deaths per 100,000 pieces | A life worth |
|---|---:|---:|---:|---:|
| Seed 71 | 20,000 | 62.3% | 13 | 10 |
| Seed 74 | 12,500 | 64.0% | 14 | 10 |
| Seed 74, looking 333 pieces ahead | 12,500 | 62.2% | 7 | 10 |
| Larger dial, [rate table](results/dial/rate-table-larger-high-1.csv) | 42,900 in all | 68.8% | 9 | 14 |
| The same | | 64.8% | 0.6 (3 deaths) | 290 |

- **Rates and deaths** are over the last 2,000 updates for the new players, about a million pieces each, and 500,000 pieces a row for the dial.
- **More time at the full learning rate wasn't helping.** Seed 71 stayed between 61 and 63% for its last 5,500 updates, and seed 74 between 63.6 and 64.7% from 7,000 on.
- **The falling learning rate wouldn't have closed the gap.** Neither run reached that phase. It added about 1 to 1.5 points to the larger dial of seed 2 ([log](results/dial/log-larger-high-dial-2-stage1.csv)). That would have brought seed 74 to about 65%, still dying many times as often as the dial does there.
- **Looking further ahead isn't what was missing.** The recipe looks 100 pieces ahead and the dial 333. Given the dial's 333, seed 74 made a lower rate, 62.2%, and died half as often. Both fit a dearer death: the pieces that would have followed count too, about 22 Tetrises against 7. It was still far below the dial. Its well settled in column 10 (92%), so a split well wasn't what held it back either. One run.
- **What's left isn't known.** The dial grew from a player that already made 40% Tetrises safely, and had 3.4 times the updates in all. Neither was tested alone.
- **The starts:** 71 was the lowest of four that counted. 74 was picked after seeing all four and after 71 failed, as the likeliest to get there, so its failure says more than a win would have.

Logs: [71](results/one-stage-65/log-71.csv), [74](results/one-stage-65/log-74.csv), [74 looking 333 ahead](results/one-stage-65/log-74-look-333.csv). Settings and rules in [PLAN.md](PLAN.md).

#### One stage from random weights at a 60% Tetris rate: it holds the rate, and lives half as long as the dial

**The one-stage recipe can hold 60%, but at that rate it makes 0.45 times the larger dial's Tetrises a life (0.39–0.51).** By the rule set before training that's worse (under 100,000), so there's no second start. The recipe [makes twice the dials' at 40%](#one-stage-from-random-weights-held-at-a-40-tetris-rate) and [can't reach 65%](#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there).

Both have 115,670 weights and 42,900 updates in all. Replay estimates on seed 47 except where noted, 95% intervals.

| | Tetris rate | Tetrises a life | Larger dial, seed 1 | Times the dial |
|---|---:|---:|---:|---:|
| With search, best 3 one ahead on risky boards | 60.2% | **54,800 (50,300–59,600)** | **126,800 (114,700–140,200)** at 60.1% | **0.45 (0.39–0.51)** |
| Without search | 60.1% | 32,700 (30,400–35,300) | 60,100 at 60.1%, 20 deaths in direct play | 0.55 (0.35–0.86) |

- **The last column allows for the rate:** a factor of 1.25 in life for each point, the dial's own slope. It takes the 54,800 to 56,500 at 60.1%.
- **It's the best of four starts, chosen knowing their strength.** Seed 74 had the highest rate and the clearest edge well at 4,000 updates. The rule was changed to pick it after [71 failed at 65%](#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there). A favoured start that loses says more than one that wins.
- **The price did its job.** It fell to 19 Tetrises by 3,100 updates, climbed to 1,000 by 8,000, stayed between 1,000 and 2,700 until 36,000, and reached 4,570 as the learning rate fell. Training stayed within a point of 60% from 8,000 updates on.
- **The well isn't as clean as at 40%:** column 10 has 71.5% of the Tetrises, column 1 has 7.7% and column 8 has 4.7%.
- **Search starts above a log risk of -6 here and -7 for the dial.** The level was set by time alone, for about 1.06 times the time without search. -6 and -7 both came to 1.09, so -7 would have been as fair. It can't be the whole gap, which is there without search too.
- **Why isn't known.** The dial grew from a player that already made 40% Tetrises safely, and it looks 333 pieces ahead in training against 100 here. Looking further [didn't help at 65%](#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there); it wasn't tried at 60%.
- **One finished network and one dial seed,** so training luck isn't measured. The dial's second seed makes about as much without search (66,800).

[Lives](results/one-stage-60/lives.csv), [rate table](results/one-stage-60/rates.csv), [times](results/one-stage-60/times.csv), [log](results/one-stage-60/log-74.csv). It was played at a life worth 3,748 Tetrises. Rules in [PLAN.md](PLAN.md).

#### More search for the 115,670-weight dial

**Searching more boards, not more landings on each, makes about twice the Tetrises a life at a 40% Tetris rate, for 42% more time a move.** Keep the usual best 3, one piece ahead, and lower the log risk it starts at from -10 to -13.6. At equal time that does at least as well as best 6 above -13, the setting that was in the lead. Replay estimates, both dial seeds, replay seed 47, 95% intervals.

| Search, at the 40% setting | Seed 1 | Seed 2 | Times the usual, both seeds | µs a move |
|---|---:|---:|---:|---:|
| Best 3 above -10 (the usual) | 2.79M (2.19–3.56M) | 3.09M (2.44–3.91M) | 1 | 55.0 |
| **Best 3 above -13.6** | **5.67M (4.41–7.30M)** | **6.47M (5.00–8.37M)** | **2.06 (1.6–2.6)** | **78.3** |
| Best 6 above -13 | 5.42M (4.21–6.97M) | 4.86M (3.81–6.19M) | 1.75 (1.4–2.2) | 78.5 |
| Best 3 above -10, two ahead with 3 replies | 4.84M (3.6–6.4M) | not finished | 1.73 (seed 1) | 73 |

Same networks and prices as above. [Data](results/tetris-larger-dial-search.csv). Times are seed 1 on one core with the others idle, 2M pieces, without `SWIFT` ([data](results/tetris-larger-dial-search-times.csv)). On a busy machine every search looked about as fast as the others, which was wrong.

- **At equal time, best 6 above -13 makes 0.85 times (0.66–1.09) as many as best 3 above -13.6.** The question was whether it led by 1.5 times, and that is ruled out.
- **The Tetris rate holds:** 40.0% with the usual search, 40.1% with either of the others, on the same 2M pieces.
- **The threshold costs the time, not the number of landings.** Above -10, best 6 takes no longer than best 3 (56 µs), and hardly longer than no search (55).
- **Two ahead was dropped.** It is much slower to replay. Two ahead on top of best 6 above -13 takes 127 µs.
- **Below -13 the replays still start at -13,** with the search also on in the play that finds the boards (`SEARCHED=1`). Starting them at -14 doesn't work: ordinary boards sit there, so a replay hardly ever ends. A first try did that and was thrown away unfinished.

**Direct play with best 6 above -13: 3 deaths in 500M pieces, 6.65M (2.28–32.3M) Tetrises a life at a 39.9% rate and 49.6% of max.** 2 deaths in 250M pieces on seed 1, 1 in 250M on seed 2, which agrees with the replays. [Totals](results/tetris-larger-dial-search-direct.csv), [streams](results/tetris-larger-dial-search-streams.csv).

The rule, set on 23 December before the direct play, was to combine a direct comparison of the two equal-time searches, 500M pieces each, with the replays: confirmed at 1.5 or more, no useful gain under 1.2. The direct play of best 3 above -13.6 was stopped in its first minutes, before any stream had ended, to give the cores to the player below. So the verdict is the replays' alone. The direct ratio would have carried only a few per cent of the weight.

#### The dial for high Tetris rates, played endlessly with search

**With search, the 115,670-weight dial for high Tetris rates makes about 127,000 Tetrises a life at a 60% rate, twice what it makes without.** At 54% it's about 458,000, 2.5 times. Direct play backs the 60% figure: 45 deaths in 100M pieces, where the replays predicted 47 (95% range 34–61).

One network, `models/tetris-s24-36-24-96-high-dial-1.bin`. The usual search is best 3, one piece ahead, on risky boards. 95% intervals.

| Tetris rate | Tetrises a life, usual search | From | Without search |
|---:|---:|---|---:|
| 64.1% | 30,500 (24,600–38,000) | direct play, 84 deaths in 40M pieces | not measured |
| 60.1% | 127,000 (115,000–140,000) | replays; direct play gives 133,000 | 60,000 ± 13,000 |
| 54.3% | 458,000 (410,000–512,000) | replays only | 184,000 (165,000–206,000) |

**At 64% the replays were too low.** They gave 24,400 and predicted 105 deaths (85–126), and there were 84. By the rule fixed beforehand the direct figure is the one to quote.

**Life against Tetris rate isn't one curve.** With the [other dial at 40% and 35%](#a-tetris-rate-dial-at-115670-weights), a straight line on a log scale misses by up to 1.7 times, and 1.3 was the limit. It bends: a point of Tetris rate given up buys less the lower the rate.

| From | To | Longer life for each point given up |
|---:|---:|---:|
| 64% | 60% | 42% |
| 60% | 54% | 25% |
| 54% | 40% | 14% |
| 40% | 35% | 10% |

The third row crosses from one dial to the other, which was trained for other prices, so part of it may be the networks. The 51,898-weight players at [27%](#115670-weights-at-a-price-of-1500000) make 3.5–4.4M, fewer than the larger dial at 35%, but they're half the size.

**More search adds about 30% at 60% and 54%, and little at 64%.** Unlike [at 40%](#more-search-for-the-115670-weight-dial), more boards and more landings come out level at about equal time. Replay estimates only:

| Rate | Usual | Best 6 landings | Best 3 on more boards |
|---:|---:|---:|---:|
| 64% | 24,400 above -6 (77 µs) | 24,800 above -6 (90 µs) | 27,000 above -6.25 (88 µs) |
| 60% | 127,000 above -7 (68 µs) | 165,000 above -8 (105 µs) | 166,000 above -8.15 (98 µs) |
| 54% | 458,000 above -9 (73 µs) | 588,000 above -9.5 (87 µs) | 576,000 above -9.75 (86 µs) |

- **There's little room for more boards here.** This network's risk has a floor, about -9 at 60% and -10 at 54%, that most boards sit on. A level that reaches it searches nearly all of them: above -8.5 at 60% a move takes 1,200 µs. Without search it's about 67.
- **Times** are 200,000 pieces on two streams, one core with the others idle, without `SWIFT`.
- **50% can't be played.** At its dearest life this dial still makes 52.7% of its lines as Tetrises.
- **One training seed.** [A second](results/dial/larger-high-plan.md) is level with it without search, but wasn't run here.

Data: [replays](results/dial/larger-high-lives-search.csv), [direct play](results/dial/larger-high-lives-search-direct.csv), [times](results/dial/larger-high-lives-search-times.csv). Fixed beforehand in [PLAN.md](PLAN.md).

#### 43 million Tetrises a life at a 40% rate, for about 100 µs a move

**Newer and sharper, 25 December: 37.7M Tetrises a life (27.0–52.6M), from [ten fresh seeds](#seed-54s-longer-trained-network-in-its-place-no-better).** That range includes the error of the check on real deaths, and the one to compare it with is 29.2–63.0M for the 42.9M below. The two agree. Below is the first measurement, on four seeds.

**The longer-trained network, with far more search made cheap by a pruner, makes 42.9M Tetrises a life (34.7–52.9M) at a 39.9% Tetris rate, for 102 µs a move.** Andrew had asked about 25 million, and the low end of the range is above that. It's a replay estimate on seeds nothing had been picked on, not direct play. [A check on real deaths](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected) held, and with that check's own error added the range is **29–63M**.

| Seed | Tetrises a life | Tetris rate | Deaths at the last stage |
|---:|---:|---:|---:|
| 53 | 37.9M (25.4–56.8M) | 39.84% | 42 |
| 54 | 57.1M (35.9–91.0M) | 40.00% | 28 |
| 55 | 49.9M (32.7–76.3M) | 39.94% | 32 |
| 56 | 33.9M (22.6–50.9M) | 39.88% | 47 |
| **All four** | **42.9M (34.7–52.9M)** | **39.9%** | **149** |

- **The player:** `models/tetris-s24-36-24-96-steady40-61-long.bin` at 1.81 times its price of 3869700486.4553766. Best 3 landings, one ahead on every board and two ahead where the log risk is above -12. The pruner keeps 90% of its odds, and above -10 every reply is valued. [How it was made and tested](#a-pruner-for-the-endless-players-search).
- **Time:** 101.9 µs on one core with the rest idle, `SWIFT=2`, from 98.8 to 107.3 over five blocks. Without the pruner it's 475 ([data](results/tetris-steady40-61-long-times.csv)).
- **What it gains:** 3.3 times (2.6–4.2) its own 13.0M at the usual player's search, and 1.64 times (1.20–2.26) `steady40-54` at this search without a pruner. Both are across different seeds.
- **Two rules disagreed on whether the pruner carries over.** It was made for `steady40-54`. Mine, fixed first and for these lives, judged the 90% share in use, and it passed by 1.7 joint errors against a mark of two. Turbo9's asked at every share, and it failed at 95%, by 2.2. The present pruner was kept before anyone read a life. Any loss from it makes the figure too low.
- **One seed is thin.** Seed 54 has 28 deaths at the last stage, under the 30 I'd set for trusting an estimate by itself. The four agree within their errors.
- **Direct play can't easily check it.** A life is about 1.1 billion pieces, so a billion pieces would see about one death. At 25 million a life it would see about 1.6. The estimator was checked instead, on the same network, search and pruner at a price where games do end, and [it held](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected). With that check's error added, the range is 29.2–63.0M.

[My two seeds](results/tetris-steady40-61-long-lives.csv), [Turbo9's two](results/endless-pruner/lives-longer-55-56.csv), [the price](results/tetris-steady40-61-long-price.csv). One training seed.

##### Seed 54's longer-trained network in its place: no better

**The record stays. In the 43 million player, seed 54's network makes 38.9M Tetrises a life (35.7–42.3M) and the present one, seed 61's, makes 37.7M (34.5–41.1M): 1.03 times (0.91–1.17).** By the [rule set beforehand](PLAN.md) the range had to be above 1. Both play at a 40.0% Tetris rate and take the same time a move.

| Network, 100,000 updates | Seeds 131 to 140, millions | Together | Tetris rate | µs a move |
|---|---|---:|---:|---:|
| `steady40-61-long`, present | 36.4, 40.5, 42.5, 54.2, 32.1, 34.4, 31.2, 43.1, 39.9, 32.4 | 37.7M (34.5–41.1M) | 39.97% | 143.7 |
| `steady40-54-long` | 44.2, 31.7, 44.6, 51.9, 36.2, 43.1, 34.4, 38.5, 35.3, 36.7 | 38.9M (35.7–42.3M) | 40.00% | 144.7 |

- **The lead it had with less search is gone.** That was 1.25 times (1.05–1.50) with best 3 above -14.6, on two seeds, and it was level with the usual search. A lead of 1.25 is outside the range here.
- **A sharper figure for the record player:** 37.7M on these ten seeds, with 1,698 replayed deaths, against 42.9M (34.7–52.9M) on its first four, with 149. The two agree. **With the [error of the check on real deaths](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected) added, the range is 27.0–52.6M,** where 42.9M's is 29.2–63.0M. Most of it is now that check's error, about 16%, against 4.5% from the replays, so more replay seeds would hardly narrow it.
- **Two starts, one level.** Trained alike from different random weights, the two end up alike at this search, so the 43 million player wasn't one lucky start.
- **Same search for both:** `3@-16+2x3@-12`, pruner at 90%, prices 1.77 and 1.81 times their own. Time is five rounds turn about on one idle core, 1.007 ± 0.017 times, on a slower machine than the 102 µs above.
- **Played on three machines.** The two that joined first repeated the opening stages of a finished life count for count.

[Lives](results/tetris-steady40-54-long-record-lives.csv), [times](results/tetris-steady40-54-long-record-times.csv), [price](results/tetris-steady40-54-long-record-price.csv).

##### What less training buys the 40% endless player

**A fifth of the hours makes most of the player: 19,500 updates, 5.2 core-hours from random weights, make 25.8M Tetrises a life (23.0–28.8M), against 32.7M (28.2–37.9M) for 100,000 updates and 25.1 core-hours.** Below that it falls off a cliff: 10,000 updates make 7.6M. [Fixed beforehand](PLAN.md#what-does-less-training-buy-the-40-endless-player-fixed-24-december-1441-utc-before-any-of-these-lives), to be read as a curve.

All from seed 61, each run finished at its own length, the same search, about 100 µs a move, and a price set for a 40% Tetris rate. Seeds 121 to 128, replay estimates. Ranges are 95% and hold replay error only.

| Updates | Core-hours, one start | With all four starts | Tetrises a life | Tetris rate | Against the row above |
|---:|---:|---:|---:|---:|---:|
| 10,000 | 2.6 | 5.2 | 7.6M (6.9–8.5M) | 40.2% | |
| **19,500** | **5.2** | **7.8** | **25.8M (23.0–28.8M)** | 40.0% | **3.38 times (2.90–3.94)** |
| 50,000 | 10.7 | 13.3 | 30.5M (27.0–34.5M) | 40.1% | 1.18 times (1.00–1.40) |
| 100,000 | 25.1 | 27.7 | 32.7M (28.2–37.9M) | 39.9% | 1.07 times (0.88–1.30) |

- **By the rule, a step pays if its range is above 1.** 10,000 to 19,500 does, easily. 19,500 to 50,000 does by a hair (1.002). 50,000 to 100,000 isn't shown on these seeds. None after the first reaches the 1.3 I'd set as worth the hours to most people.
- **With every seed ever played, 100,000 does beat 50,000: 1.20 times (1.03–1.39).** That adds the 14 other seeds the longest player has had at this setting, for 36.4M (33.3–39.8M) over 22. Decided after seeing the table, so it's a second look and not the test. With less search the last doubling gave [1.42 times over two starts](#one-stage-from-random-weights-held-at-a-40-tetris-rate).
- **Finish the run.** The long run's state at 50,000, before its learning rate fell, makes 15.3M (13.1–17.9M). The 50,000 player that was finished makes 2.07 times that (1.64–2.61), on the four seeds both played.
- **The 10,000 player needed its own lines.** It hasn't learned how safe its safest boards are: its log risk never goes below -13, where the others' reach -15 to -17. So it looks two ahead above -10.5, not -12, which makes it take 1.08 times the others' time a move, and its replays start above -11 and end at -9, -7, -4 and death. Two seeds of the 19,500 player done with those higher lines gave 33.3M (25.2–44.2M), 1.29 times its figure here (0.96–1.75): they agree, but only loosely. If the lines did flatter, the 10,000 player would be weaker still.
- **Pruners:** [Turbo9's](#a-pruner-for-the-endless-players-search) serves three of the four. The 50,000 player just failed the check (98.3 ± 0.4% of the gain kept towards danger, where the longest keeps 99.4 ± 0.2%), so it has one made from its own boards. One made from random weights on the same labels in the same 20,000 steps is worse: 93.2 ± 3.3% in one place, and it values a quarter more replies.
- **Time:** measured in turn on one idle core. The first three rows after the 10,000 are within 1.5% of each other. The machine was running at about 0.6 of its usual speed, so only the comparison counts.
- **Expected beforehand:** 13M, 22M, 33M and 43M.
- **Limits:** one training seed, so training luck is in none of the ranges. The [check on real deaths](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected) has an error of about 16% that all rows share. Core-hours leave out the pruner, 1.3 of them, and the price, about half of one.

[Every life](results/endless-less-training/lives.csv), [prices](results/endless-less-training/prices.csv), [times](results/endless-less-training/times.csv), [the pruner check](results/endless-less-training/pruner-check.csv), [the higher lines](results/endless-less-training/higher-lines.csv). [`tools/endless_price.py`](tools/endless_price.py) finds a price and [`tools/endless_ratio.py`](tools/endless_ratio.py) reads the lives. New: `models/tetris-s24-36-24-96-steady40-61-tenth.bin` and `models/pruner/endless-steady40-61-by-losses-1.net`. [`tools/endless.sh`](tools/endless.sh) is a draft of the whole thing as one command. It has never been run, and is paused.

##### The estimate holds for real lives: 48 deaths where 50.5 were expected

**The same network, search and pruner, at a price where it dies often, lives about as long as the replays say.** 46 million pieces were played to see: 48 deaths, where the estimate made beforehand expected 50.5. It was to hold from 37 to 69.

| | Pieces a life | Tetrises a life | Tetris rate |
|---|---:|---:|---:|
| Estimated by replays | 911,000 ± 8% | 48,400 and 60,300 | 58.8% |
| Played | 958,000 ± 14% | 56,400 | 58.9% |

- **What was changed:** only the price on dying, to a ten-thousandth of the network's own. At a thousandth a life was still 4.9 million pieces, too long to see enough deaths, so by the rule it went down once more.
- **How well it checks:** played over estimated is 1.05 ± 0.16 (one standard error). An estimate a third too high or too low would probably not have been caught.
- **The 43 million's range with this error added is 29.2–63.0M** in place of 34.7–52.9M. Its low end is still above 25 million.
- **What it can't show:** whether the estimate still holds where a life is about a thousand times as long, and a loss takes a rarer run of pieces. Only the method and the build are checked.

[Each million pieces](results/real-lives/direct.csv), [the estimates](results/real-lives/estimates.csv). Fixed beforehand in [PLAN.md](PLAN.md#do-the-long-lives-estimates-hold-for-real-lives-and-what-do-other-tetris-rates-give-fixed-24-december-1421-utc).

##### More than 100 µs a move: a little more, not enough to go on with

**None of five slower settings of the 43 million player reached 1.15 times today's, the mark fixed beforehand for taking one to fresh seeds.** Looking two ahead on more boards, down to log risk -15, does help a little: 1.11 times (1.05–1.18) for 1.4 times the time. So today's setting stays.

| Search, best 3 unless said | µs a move | Times rarer climbs to log risk -10 | Score | Tetrises a life, seeds 57 and 58 | Tetris rate |
|---|---:|---:|---:|---:|---:|
| **Two ahead above -12, today's** | **109** | **1** | **1** | 43.8M (32.8–58.6M) | 39.9% |
| Two ahead above -14 | 117 | 1.01 (0.95–1.07) | 1.01 | 49.2M (36.5–66.3M) | 40.0% |
| Two ahead above -15 | 153 | 1.11 (1.05–1.18) | 1.11 | 40.7M (30.7–54.0M) | 40.0% |
| Best 6, two ahead above -12 | 197 | 0.99 (0.94–1.05) | 1.08 | 51.6M (37.9–70.3M) | 40.1% |
| Three ahead above -12 | 126 | 0.96 (0.90–1.02) | stopped | not played | 39.9% |

- **Climbs did the choosing.** Two seeds' lives are far too rough to rank these settings, and they don't. Climbs from log risk -13 to -10 were counted over ten seeds, 57 to 66, 20 million pieces a setting, with the same pieces dealt to all.
- **Six landings** plays differently above -10 as well, so its score is its climbs times 1.09 for the later stages, which comes from the two seeds' lives and is rough.
- **Three ahead** was played because its replays turned out cheap. Its climbs came out no rarer, so by its rule no full lives were played. It may do better above -10, which this doesn't show.
- **Times** are on one core with the rest idle, `SWIFT=2`, the mean of five blocks of 100,000 pieces, turn about. Three ahead was timed later, beside today's again, which then took 107. Blocks vary by 10 to 20% (three ahead's from 110 to 162).
- **The one that helps is no surprise:** 1.11 times for 1.4 times the time is about what [each doubling bought `steady40-54`](#how-far-search-takes-steady40-54). It wasn't checked on fresh seeds, and as the best of several it may flatter itself.

[Climbs](results/tetris-steady40-61-long-more-climb.csv), [lives](results/tetris-steady40-61-long-more-lives.csv), [times](results/tetris-steady40-61-long-more-times.csv), three ahead's [climbs](results/tetris-steady40-61-long-three-climb.csv) and [times](results/tetris-steady40-61-long-three-times.csv). Fixed beforehand in [PLAN.md](PLAN.md).

##### Learning from its own play on dangerous boards: too little there to learn

**Playouts found almost nothing the 43 million player should do differently on dangerous boards, so no lesson is planned.** The rule wanted lives at least 1.5 times as long with perfect choices. Choosing by 192 playouts makes them shorter, 0.42 times (0.30–0.61). A rougher estimate, made afterwards, puts a perfect learner at about 1.07 times (1.02–1.28).

This looks only 10 pieces ahead, then trusts the network's own risk, corrected by what replays say. **Mistakes that take longer than that to show are not seen.** It also tries only the four rivals the network itself likes best, within 1.5 of the best log risk.

1,781 moves above log risk -12 were drawn from the player's own replays towards death. On 1,506 of them its choice and up to two rivals were played out 384 times on the same pieces.

| Choosing by | A life, times as long | G, the share of a death's chance saved |
|---|---:|---:|
| 48 playouts | 0.03 (0.02–0.05) | -3.45 ± 0.27 |
| 96 | 0.15 (0.10–0.23) | -1.90 ± 0.22 |
| **192, the rule's** | **0.42 (0.30–0.61)** | **-0.86 ± 0.19** |
| *Afterwards:* 336, switching only if 2 errors clear | 1.05 (0.88–1.42) | +0.05 ± 0.12 |
| *Afterwards:* a perfect learner, estimated | 1.07 (1.02–1.28) | +0.07 |

- **Why it's negative:** the player's choice is nearly always right, so a noisy second opinion mostly overrules good moves. Of 2,687 rivals, 1,116 are worse by three errors and 5 better.
- **It rises with more playouts, but not towards 1.5.** The estimate takes the noise out by fitting how rivals' true savings are spread. On made-up rivals with a true G of 0.47 to 1.21 it read 0.41 to 1.05, and with none at all 0.12 and 0.29. So it would have seen 1.5 times, a G of 0.41, and it leans high near none.
- **The noise can't rule 1.5 out by itself.** The best rival scored on the same playouts that chose it gives 3.8 times, which flatters.
- **One clear mistake turned up**, on a board at log risk -11.5: both rivals beat the player's choice in all eight batches, the better one saving about two thirds of its chance of dying. That one move is the whole gain when only switches at least four errors clear are made.
- **Few moves carry it:** the ten largest hold 48% of the variance.
- **The sampling looks sound:** a death has about 55 of these dangerous moves on the way to it by the playouts, and 52 by the network's forecast.

From SWIFT=2 (16 bits). [Every move](results/endless-danger-ceiling.csv), [every batch of playouts](results/endless-danger-plays.csv.gz), [the careful choosing and the estimate](results/endless-danger-spread.txt), by [`dangerroom.py`](tools/dangerroom.py) and [`dangerspread.py`](tools/dangerspread.py). [Plan](PLAN.md#could-the-40-player-learn-from-its-own-play-on-dangerous-boards-a-ceiling-first-fixed-24-december-1845-utc-before-any-position-that-counts).

##### The same search at other Tetris rates: most of the life is lost past 40%

**At about 100 µs a move, 40% isn't shown to live shorter than 30%, counted in Tetrises. Going from 40 to 50% costs about four times, from 50 to 55% four times again, and from 50 to 60% about 14 times.**

| Tetris rate | Network | Tetrises a life | Pieces a life | µs a move, scaled | as timed here | Deaths at the last stage |
|---:|---|---:|---:|---:|---:|---:|
| 30.1% | `steady40-61-long` | 53.4M (36.4–78.5M) | 1.8 billion | 107 | 144 | 45 |
| 39.9% | the same | 42.9M (34.7–52.9M); newer, ten seeds: 37.7M (34.5–41.1M) | 1.1 billion | 102 | 138 | 149 |
| 50.0% | the same | 11.1M (9.1–13.5M) | 220 million | 105 | 142 | 181 |
| 55.0% | the same | 2.7M (2.4–3.1M) | 49 million | 101 | 96, on another machine | 474 |
| 59.9% | `high-dial-1` | 0.79M (0.69–0.92M) | 13 million | 95 | 128 | 756 |
| 60.2% | `high-dial-3` | 0.72M (0.63–0.82M) | 12 million | 97 | 132 | 786 |

- **All are replay estimates,** two seeds each and four at 40%. 55% was added by Turbo8, the same way. Ranges are 95% and leave out how well the method itself was checked, [1.05 ± 0.16](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected). With that, 30% is 32–88M, 40% is 29–63M (27–53M by the newer ten seeds), 50% is 7.6–16.1M and 55% is 1.9–3.8M.
- **30% isn't shown to be better than 40%:** 1.25 times, 0.80 to 1.93. Its error is 19.6%, just under the 20% I'd set, and its seeds had 19 and 26 deaths at the last stage, under the 30 wanted for trusting one alone.
- **The network was trained for 40%.** At 30, 50 and 55% it only gets another price on dying: 4.25 times its own, a quarter and a thirtieth of it. One trained for either rate might live longer there, so these are what we have, not the most possible. At 50% [a small pair showed no gain from that](#training-for-50-makes-no-more-at-50-than-the-40-network-at-another-price).
- **60% is other networks,** the two seeds of the dial for high rates, as this one tops out at about 59%. So the step from 50 to 60% is partly a change of network. The two aren't shown to differ, and neither is picked.
- **That network can't reach 60%.** The lower its price on dying, the less each cut buys: a hundredth of its own gives 56.8%, a thousandth 58.4%, a ten-thousandth 58.7 to 58.9% and a millionth 59.3%. By then it lives far shorter than the dials do at 60%: about 287,000 Tetrises at 58.4%, and 56,400 in 46 million pieces of real play at 58.9% ([estimates](results/real-lives/estimates.csv), [real play](results/real-lives/direct.csv)). Those two aren't at equal time: they looked two ahead on about 5% of boards, not 1 in 1,000, and the machine was busy. That's more search than the table's rows, so at 100 µs they'd probably live no longer. (Added by Turbo8, from Turbo9's data.)
- **The two 60% rows were built without two of those dials' settings** (found by Turbo5): the discount of .997 they learned with, where .99 was used, and what a death leads to. So their search weighed the future and the price of dying slightly wrongly. They stay here as played, but shouldn't be a reference; how much it matters hasn't been measured. `high-dial-1` is being played again with both.
- **The search** is the same in all: best 3 on every board, 90% of the pruner's odds. Two ahead starts at each player's own level of risk, on about 1 board in 1,000.
- **Times:** this machine was running everything here 1.35 times slower than the one the 40% player was timed on. So each was timed in turns with that player, and scaled to its 101.9 µs ([data](results/real-lives/curve-times.csv)).

[Every life](results/real-lives/curve.csv). Settings fixed beforehand in [PLAN.md](PLAN.md#do-the-long-lives-estimates-hold-for-real-lives-and-what-do-other-tetris-rates-give-fixed-24-december-1421-utc).

##### Two networks behind one slider, for the endless page: they change over at 56%

**`steady40-61-long` lives longer below a 55.8% Tetris rate and `high-dial-1` above it (95% range of the crossing 55.5 to 56.1%), both with the 100 µs search.** At the top of the slider `high-dial-1` beats the network on the page now, given the same search: 1.76 times its Tetrises a life at 60% (1.53–2.03) and 2.36 times at 64% (2.13–2.62).

| Tetris rate | `steady40-61-long` | `high-dial-1` | The page's present high network |
|---:|---:|---:|---:|
| 14.8% | 49M (27–89M) | | |
| 20.1% | 59M (38–91M) | | |
| 55.1% | 2.7M (1.9–3.9M) | | |
| 56.4% | 1.34M (0.95–1.89M) | 1.53M (1.08–2.17M) | |
| 57.4 and 57.5% | 658,000 (471,000–919,000) | 1.63M (1.14–2.32M) | |
| 58.1 and 58.5% | 277,000 (199,000–385,000) | 1.08M (0.77–1.53M) | |
| 60.1 and 60.3% | | 776,000 (558,000–1.08M) | 409,000 |
| 64.0% | | 207,000 (150,000–286,000) | 87,000 |

- **Tetrises a life by replay,** seeds 171 to 174, two each from 55 to 58.5% and at 14.8%, four elsewhere. The ranges include the error of [the check on real deaths](#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected), 16% as one standard error. The ratios above leave it out, as it would shift both sides alike.
- **At one rate `high-dial-1` lives 1.10 times as long at 56% (0.92–1.30) and 1.99 times at 57% (1.76–2.24).** That's from a line through each network's lives from 55 to 60% ([how](tools/handover.py)).
- **The crossing missed the 56 to 59% fixed beforehand.** The handover at 56% is an exception made after seeing it, because `high-dial-1` can't play lower and loses nothing we can see there. Its lowest stop really plays about 56.5%.
- **Not quite equal time.** Side by side on one core `high-dial-1` took 1.04 times as long a move as the present network at 60% and 1.17 times at 64%. That's far too little to explain the lead.
- **15 and 20% aren't shown to live longer than 30 or 40%.** Fewer lines go to Tetrises there, so a life has many more pieces, about 3 billion.

[Every life](results/two-networks/), played by Turbo1, Turbo2 and Turbo5 with [one script](tools/twonets.sh). Rules fixed beforehand in [PLAN.md](PLAN.md#two-networks-behind-one-slider-on-the-endless-page-fixed-25-december-0142-utc-before-any-of-these-lives).

##### Training for 50% makes no more at 50% than the 40% network at another price

**7.1M Tetrises a life against 7.0M: 1.03 ± 0.09 times as many, where 1.5 was wanted before thinking about a long run at 50%.** A lower price on dying was as good as training for the rate, in this small pair.

| Trained for | Tetrises a life at 50% | Tetris rate | µs a move, scaled | as timed here | Deaths at the last stage |
|---:|---:|---:|---:|---:|---:|
| 50% | 7.1M (6.3–8.0M) | 49.9% | 107 | 141 | 559 |
| 40%, with a lower price on dying | 7.0M (6.2–7.9M) | 50.2% | 105 | 138 | 528 |

- **A twin pair:** the same recipe, seed and 19,500 updates, the same pruner and search. Only the rate the training price aims at differs.
- **Replay estimates,** four seeds each, the same ones for both. The ratio's 95% range is 0.87 to 1.22, so 1.5 is more than four errors away. The seeds alone give 1.06, 1.06, 1.01 and 0.97.
- **The rates differ by a third of a point,** in favour of the one trained for 50%. By the slope from 40 to 50% above that's worth about 5%, more than its whole lead.
- **One training seed each,** so luck in training isn't in the error. Two 40% starts were 1.1 times apart after 50,000 updates. This also doesn't show what a long training at 50% would do.
- **Both are far shorter trained than `steady40-61-long`,** which makes 11.1M at 50% with only another price.

[Every life](results/real-lives/steady50-lives.csv), [times](results/real-lives/steady50-times.csv), [training log](results/real-lives/steady50-log.csv). Rules fixed beforehand in [PLAN.md](PLAN.md#is-a-network-trained-for-50-much-better-there-than-the-40-one-at-another-price-fixed-24-december-2004-utc-before-any-of-its-training).

##### How far search takes `steady40-54`

**More search keeps paying, but slowly: without a pruner, each doubling of the time past 58 µs a move makes about 1.14 times the Tetrises a life.** That's just under the 1.15 I'd fixed as level, and the range is 1.03 to 1.26, so it's at the edge of the mark and not clearly either side. Looking two ahead on the riskiest boards is the cheapest gain by far.

| Search (best 3 unless said) | µs a move | with the pruner | Tetrises a life, seeds 51 and 52 | Tetris rate |
|---|---:|---:|---:|---:|
| above -10 | 29 | | 6.7M (5.9–7.6M) | 39.9% |
| above -14.6, the usual | 44 | 30 | 10.0M (8.8–11.4M) | 40.1% |
| and two ahead above -10 | 49 | | 16.1M (13.1–19.7M) | 40.1% |
| **and two ahead above -12** | **58** | **34** | **17.6M (14.7–21.1M)** | **40.2%** |
| best 6 above -14.6 | 64 | | 12.4M (11.0–14.1M) | 40.2% |
| above -15 | 71 | | 14.3M (12.6–16.1M) | 40.3% |
| above -14.6, two ahead above -14 | 177 | 56 | 21.7M (17.6–26.7M) | 40.0% |
| every board, two ahead above -12, 1.85 times the price | 466 | 100 | 26.1M (20.6–33.1M) | 39.9% |
| every board, 1.85 times the price | 484 | | 19.6M (15.9–24.3M), seed 51 only | 40.0% |

- **Lives are without the pruner.** With it, the same players get into danger 1.03 ± 0.03 times as often ([counts](results/tetris-steady40-climb.csv)), so lives should be the same to about a tenth. If they are, going from 34 to 100 µs makes 1.5 times the life, about 1.3 for each doubling.
- **The top settings were high on the first seed:** 32.0M then 21.8M for the strongest, and 20.0M then 15.8M for two ahead above -12.
- **Two more were played on seed 51 only,** as something as quick beat them: two ahead above -13 (19.7M) and above -15 with two ahead above -12 (18.5M).
- **Times** are on one core with the rest idle, 500,000 pieces, `SWIFT=2` ([data](results/tetris-steady40-far-times.csv)). The times in the lives' own file were taken with every core busy and are not to be compared: one setting read 816 and then 563 µs.
- **A mistake on the way:** the first two-ahead replays were too thin, with 2 to 7 deaths each. They're [published](results/tetris-steady40-far-thin.csv) and not used.

[Every life](results/tetris-steady40-far.csv), by [`searchlives.py`](tools/searchlives.py). Fixed beforehand, with each change dated, in [PLAN.md](PLAN.md#how-far-does-search-take-a-life-at-a-40-tetris-rate-fixed-24-december-0615-utc-before-any-life-at-a-new-setting).

#### Training the 40% player on its own search: no better than the same training without

**Letting the search choose the moves and teach the values in training makes 1.18 times the Tetrises a life of the start (1.02–1.36). The same training without it makes 1.22 times (1.08–1.38), for a sixth of the computing.** Sought over plain is 0.97 (0.85–1.10). So what gain there is comes from training longer, and none shows from the search. The mark was 1.3 times the start, so it stops here.

Both went on from `steady40-54` for 4,000 updates with the rate falling, seed 101. Lives are replay estimates on seeds 55 to 58, all three played with best 3 one ahead, each set to a 40% rate and the start's share of moves searched. 95% intervals, of replay luck only.

| | Tetrises a life | Times the start | Each seed | Tetris rate | Moves searched | Training, core-hours |
|---|---:|---:|---:|---:|---:|---:|
| Start | 11.4M (10.4–12.5M) | 1 | 10.9, 10.9, 12.8, 10.9 | 40.2% | 3.7% | |
| Sought: search in training | 13.4M (12.1–14.9M) | 1.18 (1.02–1.36) | 14.2, 12.7, 14.5, 12.6 | 40.1% | 3.6% | 5.0 |
| Plain: the same without | 13.8M (12.8–15.0M) | 1.22 (1.08–1.38) | 12.8, 15.2, 15.8, 12.3 | 40.4% | 3.8% | 0.8 |

- **For this pair of networks,** search in training adding more than about a tenth to the life is ruled out. And plain had a sixth of the computing, so at equal computing sought would look worse if anything.
- **It did learn something else.** At the start's own price the sought network makes a 44.9% Tetris rate and searches half as many boards: it takes itself to be safer, as a player that searches is. It needed 3.1 times the price to come back to 40%, and then lives no longer than plain. Plain needed no change.
- **One training seed each,** so luck in training isn't in the intervals. Another seed could put either one ahead, and could move sought across the 1.3 mark. Neither gain over the start is confirmed on a second seed.
- **Only one ahead was tried,** in training and in play. Two ahead in training might do more, but nothing here points to it.
- **More training paying isn't new:** [`steady40-61-long`](#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) gained the same way and makes 13.0M at this search, on other seeds.
- **No life was estimated without search.** The rates there are 39.8% for the start, 40.0% sought and 40.4% plain.

[Settings tried](results/sought/settings.csv), lives of the [start](results/sought/lives-start.csv), [sought](results/sought/lives-sought.csv) and [plain](results/sought/lives-plain.csv) (their times are from a busy machine), logs of [sought](results/sought/log-sought.csv) and [plain](results/sought/log-plain.csv). Networks `results/sought/sought.bin` at a price of 8844967307.54067, searching above -15.645, and `results/sought/plain.bin` at the start's price, above -14.6. Tools: [`sought.sh`](tools/sought.sh), [`sought_ratios.py`](tools/sought_ratios.py). Rules in [PLAN.md](PLAN.md).

#### More boards searched for the one-stage 40% player

**Searching half a percent of moves instead of almost none makes about 1.5 times the Tetrises a life for 16% more time a move, and 3.4% of moves about 1.9 times for 71% more.** That takes the player from 6.4M to about 12M Tetrises a life at a 40% rate. Searching more than that, 8.4%, adds nothing we can see. Those are replay estimates.

**Direct play at the 3.4% setting: 2 deaths in a billion pieces, 20.1M Tetrises a life (5.6–166M) at a 40.1% Tetris rate.** It takes 66.4 µs a move on an idle machine. The rate is also the share of the most Tetrises possible; the NES score is 49.9% of its maximum. [Data](results/tetris-steady40-search-direct.csv), [each stream](results/tetris-steady40-search-streams.csv).

- **It fits the estimate, and doesn't show the estimate was low.** 12.23M predicts 3.3 deaths, and two or fewer happen 36% of the time. With two deaths the range is wide, so 12M is the better guess at the true life.
- **Direct play alone doesn't show it lives longer than the best before.** That was the larger dial with best 6 above -13: 6.65M (2.28–32.3M) at 39.9%, [3 deaths in 500M pieces](#more-search-for-the-115670-weight-dial). This is 3.0 times that, but with two deaths against three the range is 0.35 to 36. The case for longer rests on the replays, about 12M against 5M. (Corrected 24 December: this line first compared it with an older 3.42M and called it longer.)
- **The length was a billion, fixed two minutes into the run** as the plan below says, and all 200 streams finished. On the busy machine a move took 78 µs.

| Best 3, one ahead, above | Moves searched | Seed 47 | Seed 48 | Both seeds | Times the usual | µs a move | Tetris rate |
|---:|---:|---:|---:|---:|---:|---:|---:|
| -10 (usual) | about 0.01% | 6.39M | 6.48M | 6.43M (5.31–7.79M) | 1 | 38.8 | 40.1% |
| -13 | 0.5% | 10.20M | 9.57M | 9.88M (8.11–12.02M) | 1.54 (1.2–2.0) | 44.9 | 40.0% |
| -14 | 1.8% | 10.02M | 10.88M | 10.45M (8.51–12.81M) | 1.62 (1.2–2.2) | 52.0 | 40.3% |
| **-14.6** | **3.4%** | **13.84M** | **11.14M** | **12.23M (10.11–14.80M)** | **1.90 (1.4–2.5)** | **66.4** | **40.4%** |
| -15 | 8.4% | 10.72M | 14.55M | 12.30M (10.21–14.82M) | 1.91 (1.5–2.5) | 101.1 | 40.4% |

[Data](results/tetris-steady40-search.csv); -10 on seed 48 is the row in [Turbo14's](results/tetris-larger-steady40.csv), and on seed 47 this repeats it exactly. Times are 2M pieces on one core with the others idle, built with `SWIFT=1`; without it, 54–57 µs at -10 and 71–74 at -14 ([data](results/tetris-steady40-search-times.csv)). Rates are from the same 2M pieces.

- **Levelling off is only shown at the end:** the steps are 1.54, 1.06, 1.17 and 1.01 times. By the rule below, only the last counts as level. Each step is good to about ±30%, so the shape between -13 and -14.6 isn't settled.
- **Direct play goes to -14.6** by the rule below: -15 has the most, and -14.6 makes 0.995 times as many in 34% less time. It was close: -14 made 0.8495 times as many, just under the 0.85 that would have picked it.

Plan, set on 23 December before any of its lives were estimated with more search. The player is `models/tetris-s24-36-24-96-steady40-54.bin`, 6.20M at 39.9% with the usual search ([above](#one-stage-from-random-weights-held-at-a-40-tetris-rate)).

- **Life against time a move:** best 3, one ahead, above log risk -10 (usual), -13, -14, -14.6 and -15. They search about 0.01%, 0.5%, 1.8%, 3.4% and 8.4% of moves. Replay estimates on seeds 47 and 48, with the Tetris rate beside each. Built with `SWIFT=1`, timed on an idle machine, with the ordinary build's time for two of them.
- **Do lives level off?** Said only if the step from one threshold to the next is under 1.15 times on the two seeds together, for that step and every later one. The errors are about ±20% a setting, so a small step can't be told from none.
- **Direct play** goes to the setting with the most Tetrises a life on both seeds together, unless one that is at least 20% faster makes at least 0.85 times as many: then to the fastest such one. 500M pieces, or as many as fit in four hours if fewer, on streams from 10001 that nothing here has used. It is reported however it comes out.
- **Length raised to a billion pieces** (streams 10001–10200 of 5M) at 00:10 UTC on 24 December, two minutes into the run and before any stream had ended. At about 12M Tetrises a life, 500M pieces should see only one or two deaths, and a billion about three. If the cores are needed sooner it stops at what is done, and says so.

#### A dial at 287,170 weights

**More weights stop paying here: the 287,170-weight dial makes about as many Tetrises a life as the 115,670-weight one, for more than twice the time a move.** It fails the rule below, so there is no second seed.

| Tetris rate | 287,170, seed 1 | 115,670, mean of two seeds | Multiple |
|---:|---:|---:|---:|
| 40% | 3.51M (2.76–4.47M) | 2.94M | 1.19 |
| 35% | 4.50M (3.44–5.89M) | 4.72M | 0.95 |

- The average multiple is 1.07, where 1.5 was asked for. Each step has its error of about 12%, so a gain of up to about 1.4 times isn't ruled out, but 1.5 on average is unlikely.
- **It may be undertrained.** It had the same 19,500 updates as the 115,670, and that is one seed. Longer training was not tried.
- **Time a move:** about 160–185 µs against 58–80, on a busy machine. So at equal time the smaller one has a lot of search to spend.
- [Data](results/tetris-287k-dial.csv), [rate table](results/dial/rate-table-s40-56-32-160-1.csv), network `models/tetris-s40-56-32-160-dial-1.bin`. Training took 2 hours 15 minutes on four cores.

The rule, set on 23 December before its first score. The 40/56/32/160 shape gets [the same chain](tools/endlessdial.sh) from random weights as the 115,670-weight dials above, on four threads, one seed. It is then scored as they were: replay estimates on seed 47, the same search, at Tetris rates of 40% and 35%. The multiple is over the geometric mean of the two 115,670 seeds, 2.94M and 4.72M.

- **A second seed is worth it if the multiple is at least 1.5 on average over the two rates, and at least 1.25 at each.** From 51,898 to 115,670 weights it was 2.4 and 2.3.
- **It only counts as a gain if it also leads at equal time a move,** with the 115,670 given more search on risky boards until it takes as long.
- Direct play follows only if it leads on both counts.

#### More search on risky boards, tried on 1,003 weights

**Looking two pieces ahead on the riskiest boards cut deaths by about four, in one short trial.** `both.c` can now do it (`SEARCH_DEPTH=2`, `SEARCH_NEXT`, `SEARCH_DEEP_ABOVE`, as in `live.c`). The 1,003-weight network at a price of 5,000 (`models/tetris-c59-5000-1.bin`), the same stream of 12M pieces, the Tetrises a piece within 0.6%. [Data](results/endless-two-ahead-trial.csv).

| Search | Deaths |
|---|---:|
| Best 3, one ahead, log risk above -8 | 26 |
| Best 6, one ahead, above -8 | 20 |
| Best 6, one ahead above -8, two ahead (6 replies) above -5 | 6 |

It took roughly 1.7 times as long a move as the best 6 one ahead, on a busy machine. The network is tiny and dies often, so this only says what to try next, on the 115,670 dial.

#### 51,898 weights don't keep an edge well in this training

**Neither start that began with a well at the edge kept it once a death cost 500,000 Tetrises.** This was to test whether the larger network does better because of its size or its well. There was no smaller network with an edge well to compare, so the test was turned round: [a middle well for the larger network](#a-middle-well-for-the-larger-network). Columns are from 300,000 pieces each. [Data](results/tetris-edge-wells.csv).

| Start | Scoring at price 50,000 | Main well column after 50,000 | After 500,000 (normal scoring) |
|---|---|---|---|
| 12 | normal | 1 (42%) | 5 (33%; column 1: 3%) |
| 13 | normal | 1, barely (20%) | 6 (43%; column 1: 1%) |
| 11, 15, 17 | normal | 6, 5, 6 (21%, 17%, 21%) | not run |
| 21, 22 | middle Tetrises pay 300 | hardly any Tetrises | not run |
| Larger network | normal | 10 (45%) | 10 (93%, 94%, two finishes) |

- **It hints that size helps to hold an edge well, no more.** One larger start went to the edge and one clear smaller start left it.
- **Paying less for middle Tetrises stopped learning:** 32 and 93 Tetrises in 300,000 pieces, against about 14,000 for the normal starts. It might work on a network that already makes Tetrises; not tried.
- **A start's well at price 50,000 doesn't tell where it ends up,** so choose by the next stage. The rule was changed for that after start 12 drifted, before any score was looked at.

### Up to three pieces ahead, development races

Student, blocks 4–7, 1,024 races each, with its own pruner and a [three-level table](models/adaptive/run1-three-ahead.txt) fitted on the generator. The price is in points a microsecond.

| price | points | over 5/3 | over adaptive 0.004, two ahead | network evaluations a move |
|---|---:|---:|---:|---:|
| 5/3, for comparison | 29,952 ± 104 | | | 810 |
| 0.001 | 30,092 ± 100 | +140 ± 117 | +159 ± 116 | 833 |
| 0.0003 | 30,018 ± 111 | +67 ± 126 | +85 ± 123 | 1,987 |
| 0.0001 | 30,178 ± 105 | +226 ± 122 | +245 ± 117 | 3,701 |

Spending more than price 0.001 gains nothing clear: 0.0001 is +86 ± 104 over it for 4.4 times the evaluations. At price 0.004 the three-level table almost never looks three ahead (0.00 looks a move), so it wasn't raced there. [Every race](results/three-ahead.csv).

### The student's dial, development races

**One dial traces the whole frontier for the student, and the table fitted on the student itself is the better one.** Blocks 0–7, 2,048 races each, the same pieces for every player. "Fixed" is greedy, the best 3 one ahead (136 µs) and 5/3 (1,758 µs), interpolated in log time to the same µs.

With the [student's own table](models/adaptive/student-two-ahead.txt), up to two ahead:

| price | µs a move | points | topped out | over fixed at equal time | over the three-level table at equal time |
|---:|---:|---:|---:|---:|---:|
| 0.3 | 62 * | 28,260 ± 88 | 10.4% | +206 ± 99 | +29 ± 74 |
| 0.1 | 85 | 28,987 ± 79 | 7.3% | +461 ± 84 | +245 ± 62 |
| 0.06 | 99 | 29,045 ± 84 | 7.1% | +305 ± 87 | +49 ± 82 |
| 0.03 | 154 | 29,282 ± 80 | 6.6% | +43 ± 89 | +69 ± 74 |
| 0.02 | 197 | 29,402 ± 81 | 6.2% | +100 ± 89 | +115 ± 68 |
| 0.01 | 314 | 29,654 ± 83 | 5.8% | +232 ± 88 | +111 ± 81 |
| 0.004 | 499 | 29,853 ± 77 | 4.4% | +313 ± 67 | +116 ± 68 |
| 0.002 | 647 | 29,921 ± 75 | 4.3% | +313 ± 56 | +105 ± 41 |

With the [three-level table](models/adaptive/run1-three-ahead.txt) fitted on the generator:

| price | µs a move | points | topped out | over fixed at equal time |
|---:|---:|---:|---:|---:|
| 1 | 50 * | 27,972 ± 90 | 10.4% | +208 ± 99 |
| 0.3 | 69 * | 28,382 ± 85 | 9.9% | +158 ± 91 |
| 0.1 | 100 | 29,019 ± 80 | 6.7% | +260 ± 85 |
| 0.06 | 142 * | 29,189 ± 82 | 6.6% | -29 ± 92 |
| 0.03 | 225 * | 29,328 ± 84 | 5.9% | -8 ± 84 |
| 0.02 | 297 | 29,517 ± 78 | 6.1% | +109 ± 82 |
| 0.01 | 458 | 29,713 ± 77 | 4.8% | +194 ± 77 |
| 0.004 | 684 * | 29,832 ± 78 | 4.1% | +210 ± 61 |
| 0.002 | 1,125 | 29,925 ± 75 | 5.1% | +176 ± 69 |
| 0.001 | 1,826 | 30,005 ± 72 | 3.9% | +141 ± 81 |
| 0.0003 (1,024 races) | 4,908 * | 30,018 ± 111 | 4.4% | +67 ± 126 |

- **At 0.65 ms the student's own table scores level with 5/3,** +56 ± 53 on these races in about 37% of its time.
- **The generator's dial fell below the best 3 between about 0.15 and 0.3 ms; the student's doesn't.** With its own table it is level near 150 µs and ahead on both sides.
- **The third piece is only used at a price of 0.002 or less.** Above that the three-level table looks two ahead at most, so its extra cost there probably comes from being fitted on the other network.
- Times are from [an idle machine](results/timing/student-two-ahead-dial.csv), over 80 races each. They run about 4–8% above the older times in the other tables, so compare them only with each other. The ones marked * were timed on a busier machine and scaled up 5%, the average gap for the settings timed on both. The errors don't include timing.

[Summary](results/student-dial.csv) and [every race](results/student-dial-races.csv).

**Confirmed on blocks 100–115.** The own table at three prices fixed beforehand, 4,096 races each, run once. "Fixed" is the student's greedy, best 3 and 5/3 on the same races. "Old frontier" is every player confirmed before, including the dial at 0.004.

| price | µs a move | points | Tetris rate | topped out | over fixed at equal time | over the old frontier at equal time |
|---:|---:|---:|---:|---:|---:|---:|
| 0.1 | 85 | 28,997 ± 58 | 69.8% | 7.8% | +416 ± 58 | +416 ± 58 |
| 0.01 | 314 | 29,721 ± 55 | 71.7% | 5.6% | +154 ± 56 | +50 ± 52 |
| 0.004, confirmed earlier | 496 | 29,836 ± 59 | 72.2% | 5.6% | +160 ± 48 | |
| 0.002 | 647 | 29,923 ± 57 | 72.3% | 5.3% | +184 ± 41 | +58 ± 34 |

- **The dial beats the fixed searches at all four prices.** Only 0.1 is a new frontier point: it fills the gap between greedy and the best 3. The other two sit on the line through 0.004.
- 0.002 is −54 ± 41 against 5/3 here, in 37% of its time, so any difference is small. [Every race](results/confirmation-340-dial.csv).

## Averaging networks of nearly the same shape

**Averaging the student with the generator gains 248 ± 67 points in greedy play,** over 6,144 fresh races (blocks 8–31): 27,718 ± 52 against the student's 27,470 ± 55. It tops out in 7.3% of races against 12.0%. That average was chosen as the best of eight on blocks 0–7. Blocks 8–11 came first, at +145 ± 167; the rest were then added in one go to settle it.

Members: S is `student-selfplay-14596`, S2 `student-selfplay-seed2-21148`, A and B the one-phase networks 642556484 and 1103189712, G the generator. S was picked as the better of two seeds on blocks 0–3. Greedy, 340 pieces, 2,048 paired races on blocks 0–7.

| members | points | over S | topped out |
|---|---:|---:|---:|
| S+G | 27,881 ± 89 | +335 ± 116 | 6.5% |
| S+S2+G | 27,860 ± 93 | +313 ± 117 | 8.0% |
| S+S2+A+B+G | 27,803 ± 87 | +257 ± 115 | 7.6% |
| S+S2 | 27,785 ± 91 | +238 ± 118 | 11.7% |
| S2+G | 27,783 ± 91 | +237 ± 118 | 8.0% |
| S+A | 27,723 ± 87 | +176 ± 114 | 9.3% |
| S+A+G | 27,620 ± 94 | +74 ± 121 | 7.9% |
| S2 | 27,605 ± 93 | +58 ± 118 | 14.8% |
| S | 27,547 ± 98 | | 12.5% |
| A+G | 27,533 ± 94 | −13 ± 120 | 7.3% |
| G | 27,094 ± 98 | −453 ± 121 | 7.7% |
| A | 26,963 ± 96 | −583 ± 119 | 11.7% |

- **More members don't help:** all five are no better than two.
- **Not fitted to one network.** An earlier fit to the generator's values scored about 900 points below it before self-play, much more than this average gains.
- An average needs every member's time, so it is not a frontier player.
- **Search recovers most of what averaging gives.** S+G against S, both with S's pruner:

| search | races | S+G | Tetris rate | over S |
|---|---:|---:|---:|---:|
| greedy, blocks 8–31 | 6,144 | 27,718 ± 52 | | +248 ± 67 |
| best 3, blocks 0–7 | 2,048 | 29,424 ± 75 | 70.6% | +218 ± 95 |
| adaptive 0.002, three ahead, blocks 4–7 | 1,024 | 30,090 ± 98 | 72.2% | +155 ± 115 |
| adaptive 0.001, three ahead, blocks 4–7 | 1,024 | 30,094 ± 106 | 72.2% | +2 ± 110 |

  At 0.001 it takes about 1.4 times S's time, and it missed the 150 points set beforehand as the bar for more races. The pruner isn't the cause: at best 3, pruned minus unpruned is +9 ± 62. [Every race](results/average-search.csv).
- Values agree in scale near the best landings (spread 90–99 points in each), any two of S, A, B and G choose the same move 83–86% of the time, and S, S2, A and B all keep the well on the same side. [Every race](results/averages-greedy.csv).

### The student's own three-ahead table, development races

**A three-ahead table fitted on the student is no clear improvement over the generator's.** It was fitted on 29,446 positions from the student's own search play. Blocks 0–7, 2,048 races each, the same pieces throughout. Percentages are of the maximum possible score, 40,800.

| player | points | % of max | Tetris rate | topped out | network evaluations a move | over the generator's table at 0.001 |
|---|---:|---:|---:|---:|---:|---:|
| own table, 0.002 | 29,928 ± 76 | 73.35% ± 0.19 | 72.0% | 4.7% | 373 | |
| own table, 0.001 | 29,960 ± 76 | 73.43% ± 0.19 | 72.0% | 4.7% | 619 | −45 ± 63 |
| own table, 0.0005 | 30,109 ± 77 | 73.80% ± 0.19 | 72.5% | 4.7% | 969 | +104 ± 66 |
| generator's table, 0.001 (the record's settings) | 30,005 ± 72 | 73.54% ± 0.18 | 72.0% | 3.9% | 838 | |
| own two-ahead table, 0.002 | 29,921 ± 75 | 73.33% ± 0.18 | 72.0% | 4.3% | 276 | |

- **Prices don't match between tables.** At equal prices the student's table looks less far and costs 25% fewer evaluations; at 0.0005 it costs 16% more than the record's settings. The two tables lie on about the same line of score against effort.
- **A full third piece finds little:** 0.38 points a move (0.3% of max over a race) beyond the two-ahead choice, by the network's own values.
- 0.0005 is the best of three tried, so its lead is flattered. It has not been confirmed.

[Table](models/adaptive/student-three-ahead.txt), [every race](results/student-three-ahead-races.csv).

## How much is left to gain at 340 pieces

> **The "perfect choices" figures in this section and the pilot are too high.** At 3 and 10 pieces they're above a limit that the same playouts set. A better estimate for the whole race is 1.4% of the maximum (90% range 1.0 to 2.0) at 30 pieces and 2.0% (0.8 to 3.2) at 100, not 2.5%. The measured gains stand. [Why, and the new figures](#the-same-fault-in-the-earlier-study).

**Perfect choices, one move at a time, would add about 2.5% of the maximum score to the record player's 73.8%, so about 76%.** The 90% range is 1.9 to 3.0 when played on for 30 pieces and 1.3 to 3.6 for 100. **A measured part, not an estimate: +0.82 ± 0.18,** from choosing by the playouts themselves. Only about 0.5% is in the last 60 pieces; the rest is spread evenly over the race.

Positions come from the record player's own races. Its choice is compared with up to three rivals within 75 points, each played on with the same pieces by the student's cheaper two-ahead search. The method is [the pilot's](#how-much-is-left-to-gain-pilot), with 192 playouts a landing instead of 64 and up to 100 pieces instead of 30. 1,795 positions, 189 races; 44% have a rival.

| pieces played on | typical error in the search's gaps | gain from choosing by playouts, measured | gain from perfect choices, estimated |
|---|---:|---:|---:|
| 3 | 21 points | +0.39 ± 0.08% of max | 0.7% (0.5 to 0.8) |
| 10 | 34 points | +0.82 ± 0.18% | 1.9% (1.5 to 2.3) |
| 30 | 37 points | +0.65 ± 0.26% | 2.5% (1.9 to 3.0) |
| 100 | 37 points | +0.44 ± 0.39% | 2.5% (1.3 to 3.6) |

The last 60 pieces alone, 1,600 positions from 335 races, 256 playouts a landing. Here % of max counts only those 60 moves, and 100 pieces is to the end of the race:

| pieces played on | gain from choosing by playouts, measured | gain from perfect choices, estimated |
|---|---:|---:|
| 3 | +0.13 ± 0.03% of max | 0.23% (0.18 to 0.28) |
| 10 | +0.26 ± 0.04% | 0.44% (0.37 to 0.51) |
| 30 | +0.22 ± 0.04% | 0.45% (0.37 to 0.51) |
| 100 | +0.24 ± 0.04% | 0.47% (0.39 to 0.56) |

- **The search looks three pieces ahead, and most of what it misses shows up between 3 and 30.** Beyond that the error doesn't grow. Closing the gap needs a network whose values already hold what happens over those 30 pieces, or far deeper search.
- **Endings: real, small and settled.** Half of what there is can be found by playouts, and nothing more appears after 10 pieces. That is 3.2 points a move, against about 3 averaged over the whole race, so the pilot's hint that endings matter most was noise.
- **"Measured" chooses with 7/8 of the playouts and scores on the other 1/8.** It's a lower limit on what perfect choices would give, since the playouts are still noisy.
- **Neither figure is a hard ceiling.** Each counts one changed move, then the same play as before. Better play throughout could reach boards this player never sees. Rivals more than 75 points behind are left out, and the playouts are by a weaker player than the one being judged.
- The run comes in pieces of 100 positions, and time limits cut some of them short, so it covers 1,795 of 2,400 planned. No position was left out for its result. A first version of this section, with 1,366 positions, had 3.1% at 100 pieces.

[Whole races](results/headroom-whole.csv), [last 60 pieces](results/headroom-last60.csv), [every landing with its board, playout means and errors](results/headroom-landings.csv.gz), [`src/headroom.c`](src/headroom.c), [`tools/headroom.py`](tools/headroom.py).

### How much is left to gain, pilot

**Better choices, one move at a time, look worth about 1 to 2.5% of the maximum score, so the record's 73.8% might reach about 76%.** That is an estimate with wide errors. It isn't a hard ceiling, for the reasons below.

At 2,400 positions from 245 races by the record player, its choice was compared with up to three rivals that a search two pieces ahead puts within 75 points. Only 42% of positions have one. Each was played on 64 times with the same pieces by the student's two-ahead search at price 0.01, and the network's value stands in for the rest of the race after 3, 10 or 30 pieces. The luck of the pieces is subtracted at each step using the network's own values. That adds no bias and cuts the noise of a whole race's remainder from thousands of points to about 1,000.

| pieces played on | typical error in the search's gaps | gain from choosing by playouts | gain from perfect choices, estimated |
|---:|---:|---:|---:|
| 3 | 19 points | +0.11 ± 0.08% of max | 0.6% (0.5 to 0.8) |
| 10 | 24 points | +0.19 ± 0.15% | 1.1% (0.4 to 1.9) |
| 30 | 32 points | −0.04 ± 0.24% | 1.8% (1.0 to 2.5) |

- **"Typical error"** is how far the search's gap between two landings is from what playouts find. It comes from the agreement between two halves of the playouts, so their noise doesn't inflate it.
- **"Choosing by playouts"** picks on one half and scores on the other, so it's a measured gain, not an estimate. At 64 playouts the noise is too large to pick well, and none of the three is clearly above zero.
- **"Perfect choices"** assumes the errors are normally distributed. The ranges are 90%, resampling races.
- **Longer playouts find larger errors,** so what the search misses shows up after more pieces than it looks ahead. The trend hadn't levelled off at 30, so the true figure could be higher.
- **The last 60 pieces matter most:** about 6 points a move there against 1 to 2 earlier, at 30 pieces. This split is rough.
- It counts changing one move and then playing as before. Playing better throughout could be worth more, and boards the player never reaches aren't counted. Rivals more than 75 points behind are left out.

[Every position](results/headroom-pilot.csv), [`src/headroom.c`](src/headroom.c), [`tools/headroom.py`](tools/headroom.py).

## What the best player loses in the last 30 pieces

**About 0.04 Tetrises a race out of 24.25, so there's little to win back.** Perfect choices, one move at a time, over the last 30 pieces would add between 0.035 ± 0.006, which was measured, and 0.062 ± 0.006, which is a limit. The best estimate is 0.042 (90% range 0.034 to 0.050). A far deeper search wins 0.013 ± 0.004 of it. The rest is in what the network thinks of the boards.

The [confirmed player](#a-new-record-in-tetrises) played 560 races. At 1,541 positions from their last 30 pieces, its choice and up to three rivals within 0.06 Tetrises were each played on to the end 256 times, with the same pieces and the luck out. [The plan](PLAN.md#what-the-best-player-loses-in-the-last-30-pieces-fixed-23-december-0626-utc-before-any-position-was-played) came first. Tetrises a race, adding up the moves:

| Last pieces | Choosing by playouts, measured | Limit | Perfect choices, estimated (90%) | Far deeper search | It chooses differently |
|---:|---:|---:|---:|---:|---:|
| 5 | +0.003 ± 0.002 | 0.006 ± 0.002 | 0.003 (0.001 to 0.006) | +0.003 ± 0.002 | 39% |
| 10 | +0.014 ± 0.003 | 0.021 ± 0.003 | 0.014 (0.009 to 0.019) | +0.008 ± 0.003 | 27% |
| 15 | +0.021 ± 0.004 | 0.033 ± 0.004 | 0.023 (0.017 to 0.029) | +0.009 ± 0.003 | 18% |
| 20 | +0.025 ± 0.005 | 0.040 ± 0.004 | 0.028 (0.020 to 0.034) | +0.010 ± 0.004 | 14% |
| 30 | **+0.035 ± 0.006** | **0.062 ± 0.006** | **0.042 (0.034 to 0.050)** | +0.013 ± 0.004 | 10% |

- **The rule was to go on at 0.05 or more, and its wording was met only by a faulty estimate.** The plan named the earlier study's estimate, which says 0.126. That's twice the limit, so it can't be right, and I replaced it after seeing the result. By the new one it's just short, so I stopped. No fix was raced.
- **Neither fix has room.** Moving search time to the end can win at most about 0.013, before paying for it elsewhere. Better values at the end could win about 0.03 if they were perfect. A race over 4,096 deals with the luck out has an error of 0.018.
- **The last 5 pieces are nearly solved.** The deeper search often picks something else there, but mostly between landings worth the same.
- **"Limit"** scores the playouts' best landing on the playouts that chose it. Noise can only raise that, so perfect choices win less on average.
- **What it leaves out:** rivals further than 0.06 behind or beyond the third, gains from changing several moves together, and any error from playing on with the same network at a cheaper price (.002). The deeper search is still three ahead at most: price .00001, pruned to 95%.

### The same fault in the earlier study

**The [earlier study](#how-much-is-left-to-gain-at-340-pieces) of the older player put perfect choices at 2.5% of the maximum over a whole race. The same playouts, read better, say 1.4 to 2.0%.** Its estimate took the player to have chosen by the two-ahead gap between landings. The player had looked further, so many of those gaps were wrong in ways it already knew about.

| % of max | Pieces played on | Published | Limit | New estimate (90%) | Measured |
|---|---:|---:|---:|---:|---:|
| Whole race | 3 | 0.7 | 0.57 | 0.42 (0.36 to 0.54) | 0.39 ± 0.08 |
| | 10 | 1.9 | 1.68 | 1.09 (0.74 to 1.34) | 0.82 ± 0.18 |
| | 30 | 2.5 | 3.15 | **1.39 (1.01 to 2.00)** | 0.65 ± 0.26 |
| | 100 | 2.5 | 6.42 | 2.01 (0.79 to 3.15) | 0.44 ± 0.39 |
| Last 60 | 3 | 0.23 | 0.15 | 0.13 (0.10 to 0.19) | 0.13 ± 0.03 |
| | 10 | 0.44 | 0.35 | 0.26 (0.22 to 0.33) | 0.26 ± 0.04 |
| | 30 | 0.45 | 0.46 | 0.28 (0.23 to 0.35) | 0.22 ± 0.04 |
| | 100 | 0.47 | 0.52 | 0.29 (0.21 to 0.41) | 0.24 ± 0.04 |

1% of the maximum is 0.34 Tetrises, so 30 pieces ahead there's about 0.5 a race to find, not 0.85. The new estimate lets the true differences follow any distribution, and picks the one that makes the playouts likeliest. The measured gains need no such model. At 100 pieces the noise is too large to say much.

[Every rival](results/endings-340.csv), [`src/headroom.c`](src/headroom.c) with `LAST=30 STEP=10 DEEP`, [`tools/endings.py`](tools/endings.py), [`tools/headroom_limits.py`](tools/headroom_limits.py) for the earlier study.

### Counting errors in chances evenly

The first two rounds of the network for n or more divided each error in a chance p by p(1-p), so that rare goals would count as much as likely ones. That was a mistake for goals 5 to 9. With plain cross-entropy, where an error counts the same whether the goal is likely or not, the same training makes every one of them more often and claims much closer to what happens at 7 and 8. Four trainings went on from the same state for 12,000 updates at the same rates as the second round. Known last I, no search, 10,000 games a goal on the same deals, share of games that make the goal:

| Goal | Ordinary player | Second round, same updates | Errors counted evenly | Gain on the second round | Its claim at the first piece |
|---|---:|---:|---:|---:|---:|
| 5 or more | 90.7% | 92.7% | **94.0%** | +1.4 ± 0.3 | 95.8% |
| 6 or more | 81.7% | 82.8% | **85.8%** | +3.0 ± 0.4 | 87.8% |
| 7 or more | 64.3% | 64.2% | **69.0%** | +4.8 ± 0.6 | 69.7% |
| 8 or more | 35.8% | 39.8% | **44.0%** | +4.2 ± 0.6 | 43.9% |
| 9 or more | 7.9% | 14.4% | **17.2%** | +2.8 ± 0.5 | 15.7% |

Of the others, training for 7 alone gains 2.8 ± 0.6 points at 7, and for 6 to 8 alone 0.3, 2.5 and 1.6. So sharing one network among ten goals has a cost, but the weights cost more. Counting the game's own goal nine times loses 1.2 to 2.1 points at each of 6, 7 and 8.

**It's much worse at ten.** Over 200,000 games by exact chance it makes ten in 0.0056% ± 0.0003, against 0.0224% ± 0.0012 for the second round at the same updates. Its claim at the first piece is 0.33%, about 60 times too high. The chance of ten is so small that evenly counted errors hardly teach it. So ten needs the old weights, its own teacher or its own player. At goals 1 to 4 nothing is lost: 99.9%, 99.8%, 99.3% and 98.0%, against 99.9%, 99.8%, 99.2% and 97.3%.

**A second seed gives the same.** It trains on different games from the same start and plays the same test deals. The two seeds differ by 0.04 ± 0.20 points in the mean over the five goals, and by no more than 1.3 standard errors at any one:

| Goal | First seed | Second seed | Second seed's gain on the second round | Its claim at the first piece |
|---|---:|---:|---:|---:|
| 5 or more | 94.0% | 94.1% | +1.5 ± 0.3 | 95.6% |
| 6 or more | 85.8% | 85.2% | +2.5 ± 0.5 | 87.4% |
| 7 or more | 69.0% | 69.3% | +5.1 ± 0.6 | 69.3% |
| 8 or more | 44.0% | 44.2% | +4.4 ± 0.6 | 43.3% |
| 9 or more | 17.2% | 17.0% | +2.6 ± 0.5 | 15.4% |

Both claim about 2 points too much at 5 and 6, and about 1.5 too little at 9. So that comes from the recipe, not from one training. Ten wasn't measured for the second seed. Both start from the first round's state, so what that round learnt is shared.

**A training that shares nothing with the first gets there too.** It starts from the ordinary player's second seed and counts errors evenly from its first update, not from update 12,000. Goals 5 to 9 at 24,000 updates, on the same deals:

| Training | 5 | 6 | 7 | 8 | 9 | Mean, against the first seed | Mean, against the old weights |
|---|---:|---:|---:|---:|---:|---:|---:|
| First seed | 94.0% | 85.8% | 69.0% | 44.0% | 17.2% | | +3.24 ± 0.22 |
| Separate training, same rates | 94.8% | 86.2% | 70.2% | 45.4% | 18.1% | +0.94 ± 0.22 | +4.17 ± 0.22 |
| The same, second round at twice the rate | 94.8% | 86.3% | 69.5% | 44.9% | 17.3% | +0.56 ± 0.21 | +3.79 ± 0.22 |

So the gain doesn't hang on one start. The separate training is about a point ahead, perhaps because it counted evenly for twice as long, but one training can't show that. Twice the rate in the second round was a mistake of mine, .001 where the first seed had .0005. It gains nothing: −0.38 ± 0.21 points against the right rate, from the same 12,000 updates. Neither was trained on to 48,000.

**In between is in between.** Two more trainings, from the same state for the same 12,000 updates, divide each error by p(1-p) to a power. Power 0 is even counting and 1 is the second round. Goals 5 to 9 are 10,000 games each on the same deals, and ten is 200,000 games by exact chance:

| Power | 5 | 6 | 7 | 8 | 9 | Mean, against even counting | Makes ten | Its claim of ten at the first piece |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 0, even counting | 94.0% | 85.8% | 69.0% | 44.0% | 17.2% | | 0.0056% ± 0.0003 | 0.33% |
| .25 | 94.3% | 85.4% | 68.3% | 44.0% | 16.6% | −0.30 ± 0.20 | 0.0085% ± 0.0010 | 0.23% |
| .5 | 93.7% | 84.7% | 67.6% | 42.7% | 16.3% | −0.99 ± 0.21 | 0.0141% ± 0.0005 | 0.12% |
| 1, second round | 92.7% | 82.8% | 64.2% | 39.8% | 14.4% | −3.24 ± 0.22 | 0.0224% ± 0.0012 | 0.07% |

The higher the power, the more ten and the less of 5 to 9. No power tried gets both, and every one claims far too much at ten. One training each, so small differences between neighbours could be luck.

**Trained on to 48,000 updates** the first seed gains another 1.21 ± 0.21 points in the mean over 5 to 9. It's the network for goals 1 to 9: [`goals-known-evenly-48000-avg3000.bin`](models/hundred/goals-known-evenly-48000-avg3000.bin). These are the same development deals as above, 10,000 games a goal. The final test on fresh deals is still to come:

| Goal | Ordinary player | At 24,000 | At 48,000 | Gain on the ordinary player | Its claim at the first piece |
|---|---:|---:|---:|---:|---:|
| 1 or more | 99.6% | 99.9% | 99.9% | +0.4 ± 0.1 | 100.0% |
| 2 or more | 98.8% | 99.8% | 99.9% | +1.1 ± 0.1 | 100.0% |
| 3 or more | 97.6% | 99.3% | 99.5% | +2.0 ± 0.2 | 99.8% |
| 4 or more | 95.5% | 98.0% | 98.5% | +3.0 ± 0.2 | 99.0% |
| 5 or more | 90.7% | 94.0% | **95.2%** | +4.5 ± 0.3 | 96.3% |
| 6 or more | 81.7% | 85.8% | **86.8%** | +5.1 ± 0.5 | 88.8% |
| 7 or more | 64.3% | 69.0% | **70.0%** | +5.7 ± 0.6 | 72.7% |
| 8 or more | 35.8% | 44.0% | **46.4%** | +10.6 ± 0.6 | 47.5% |
| 9 or more | 7.9% | 17.2% | **17.7%** | +9.7 ± 0.4 | 18.2% |

**The second seed is as good at 48,000 updates too:** 95.2, 86.7, 70.2, 44.9 and 18.3% at 5 to 9, or 0.16 ± 0.21 points less in the mean than the first. The one gap above 1.4 standard errors is at 8, 1.4 ± 0.6 points less. Its claims are too high by as much, up to 2.6 points. Network: [`goals-known-evenly-2-48000-avg3000.bin`](models/hundred/goals-known-evenly-2-48000-avg3000.bin).

The chances the first one states are up to 2.7 points too high, a bit more so than at 24,000. More training did nothing for ten: 0.0054% ± 0.0003, with a claim of 0.40%.

Turbo12 finds the same lead over the ordinary player for the first seed on 8,000 other games a goal. Numbers: [results/goals-recipes.csv](results/goals-recipes.csv) and [for ten](results/goals-recipes-ten.csv). Network: [`goals-known-evenly-24000-avg3000.bin`](models/hundred/goals-known-evenly-24000-avg3000.bin), made with `-DEVENLY=1`.

**A network 3.6 times the size makes them more often after as many updates: +1.12 ± 0.15 points in the mean over 5 to 9.** That's two networks of 188,844 weights against the two of 52,548, all at 24,000 updates, on the same 10,000 deals a goal. They start from the first round's state, widened with two different seeds.

| Goal | Usual size, two seeds | Larger, two seeds | Gain, mean of two on mean of two | The larger ones' claims |
|---|---:|---:|---:|---:|
| 5 or more | 94.0 / 94.1% | 94.6 / 95.0% | +0.7 ± 0.2 | 95.9 / 96.0% |
| 6 or more | 85.8 / 85.2% | 86.5 / 87.2% | +1.4 ± 0.3 | 88.1 / 88.1% |
| 7 or more | 69.0 / 69.3% | 70.4 / 70.4% | +1.2 ± 0.4 | 71.1 / 71.1% |
| 8 or more | 44.0 / 44.2% | 45.8 / 45.2% | +1.4 ± 0.4 | 45.5 / 45.6% |
| 9 or more | 17.2 / 17.0% | 18.6 / 17.4% | +0.9 ± 0.3 | 16.3 / 16.5% |

- **It isn't better for the time spent.** The usual size at 48,000 updates averages 63.2% over the five goals, and the larger ones at 24,000 average 63.2 and 63.0%. A larger update takes two to three times as long and a larger game about twice.
- What the larger ones reach at 48,000 updates isn't known yet.
- The errors are for the deals. Two trainings of each size are too few to give one for the training, but each larger network is ahead of each usual one. Ten wasn't measured.

### One network for all ten goals, with the ten player as a teacher

**One network of this size can do ten or the other goals well, but not both.** Errors are counted evenly, except in the output for ten. While ten is still possible, the separate ten player says what that output should be, and its errors count the old way times a weight. Three weights, each for 12,000 updates more from the even network's state. Against the even network at 24,000 updates, on the same games without search:

| Weight on the ten lesson | Makes ten | 5 or more | 6 | 7 | 8 | 9 | Mean of 5 to 9 |
|---|---:|---:|---:|---:|---:|---:|---:|
| none (24,000 updates) | 0.006% | | | | | | |
| .02 | 0.017 ± 0.001% | +0.2 | +0.9 | +0.0 | +0.8 | +1.1 | **+0.6 ± 0.2** |
| .1 | 0.028 ± 0.002% | -0.2 | -0.4 | -1.8 | -1.2 | +0.4 | **-0.7 ± 0.2** |
| .5 | **0.038 ± 0.003%** | -1.7 | -2.6 | -5.2 | -4.0 | -1.3 | **-3.0 ± 0.2** |

The separate ten player makes ten 0.043% of the time. The bar was 0.039% without losing at 5 to 9, and none passes. So the first complete player for n or more uses two networks.

- **The gains and losses aren't only the lesson's.** These runs had 12,000 more updates than the network they're compared with, so the lesson costs more than the table shows.
- **Ten moves around.** The strongest lesson's network makes ten 0.029 ± 0.001% of the time when averaged over 1,000 updates instead of 3,000.
- One training each. 100,000 games for ten, by exact chance, and 8,000 a goal for the rest. Errors at single goals are 0.3 to 0.7 points.

[Numbers](results/goals-ten-taught.csv), `TENTEACHER` and `TENWEIGHT` in [`src/goals.c`](src/goals.c).

### Boards in trouble aren't misjudged

**Early deaths are nearly all bad luck or fair risks by the time the board is in trouble. Searching 10 or 100 times harder there gains 0.001 ± 0.002 Tetrises a race, and the network doesn't overrate such boards when it plays with search.** So training on more of them isn't worth trying for this reason, and [the plan](PLAN.md) stops here.

Topping out with 20 or more pieces left costs the improved players up to about 0.22 Tetrises a race, against about 0.13 for networks trained by NES score. A board counts as in trouble when it has a hole and its second-lowest column is 10 or more. That's 1% of moves, and it came before 127 of 128 early deaths. The first such board with 60 or more pieces left was taken from each of 4,800 fresh races: 41% had one, 1,950 boards. Each was played on four times to the end, with the same fresh pieces for every way of playing and the luck out. The player is [the network taught by 440,000 positions of playouts](models/playouts/tetris-only-1-searchfit-440k-1.bin) with the record's search.

**Other choices on boards in trouble,** Tetrises a race against the same player without them:

| On boards in trouble | Luck out | Plain | Topped out, from there |
|---|---:|---:|---:|
| The player as it is | | | 20.3% |
| A 10th of the price, so more search | +0.001 ± 0.002 | +0.013 ± 0.006 | 20.4% |
| A 100th of the price | +0.001 ± 0.002 | +0.014 ± 0.006 | 20.2% |
| The NES-trained network chooses, with its own search | −0.008 ± 0.004 | −0.008 ± 0.011 | 17.6% |
| Without search: the NES-trained network chooses | +0.006 ± 0.005 | −0.026 ± 0.014 | 29.4%, not 31.1% |

**Does the network overrate them?** The result less its value, in Tetrises a board:

| | In trouble | Ordinary, same pieces left | Overrated by, a race |
|---|---:|---:|---:|
| With search | +1.177 ± 0.018 | +1.058 ± 0.013 | −0.048 ± 0.009 |
| Without search | −0.035 ± 0.016 | +0.027 ± 0.011 | +0.025 ± 0.008 |

- **Without search it does overrate trouble a little,** by 0.06 Tetrises a board. Search more than makes up for it. The mark was 0.03 a race, with search.
- **The safer player dies less and makes no more.** The NES-trained choices cut topping out from 20.3% to 17.6%, and lose what they save in Tetrises. So the extra deaths of Tetris-trained networks look like fair risks here.
- **More search changed 13% of the games** and won nothing. What was found by looking harder was worth about as much as what it replaced.
- **What this doesn't cover:** the choices that led to trouble, which may still be wrong. It also can't rule out much better choices that neither network sees, since every way tried rests on a network's values.
- The plain figures for more search are two standard errors up, while the ones with the luck out are far more exact and show nothing.
- The plan was fixed first. A small test on other seeds, 160 races, was read before the main run; nothing was changed after it.

[Every playout](results/trouble/playouts.csv.gz), [races](results/trouble/races.txt). [`src/trouble.c`](src/trouble.c), run by [`tools/trouble.sh`](tools/trouble.sh) and read by [`tools/trouble.py`](tools/trouble.py).

### Where the rest of the headroom is

**In decisions about holes. When a landing being compared would make a new hole, or the board already has two or more, better choices win about five times as much a decision. Those are 27% of the close decisions and hold 65 ± 4% of the gain.** Nothing else we split by comes near.

These are the [playout labels](#teaching-the-network-what-happens-3-to-30-pieces-later): 126,400 positions with a rival within 0.06 Tetrises, by Tetris-only 1 looking two ahead, 6 playouts of 10 pieces a landing. A landing is chosen by half of the playouts and scored by the other half. That finds only part of what perfect choices would, so compare the kinds, not the sizes.

| Kind of decision | Of close decisions | Of the gain | Points each |
|---|---:|---:|---:|
| **New hole on offer, or two or more now** | 27% | **65 ± 4%** | **3.8 ± 0.4** |
| new hole on offer, two or more now | 3% | 20 ± 3% | 10.6 ± 2.0 |
| no new hole on offer, two or more now | 6% | 16 ± 3% | 4.2 ± 0.9 |
| new hole on offer, none or one now | 18% | 30 ± 3% | 2.7 ± 0.4 |
| **Neither** | 73% | 35 ± 4% | 0.8 ± 0.1 |
| Burn or not | 14% | 20 ± 3% | 2.1 ± 0.4 |
| 13 rows high or more | 13% | 17 ± 4% | 2.1 ± 0.6 |
| the same without the holes above | 7% | −1 ± 2% | −0.2 ± 0.3 |
| 10 or more pieces since the last I | 18% | about 10% | about 0.8 |
| Four or more rows ready for an I | 53% | 44 ± 4% | 1.3 ± 0.2 |
| Last 60 pieces | 19% | 21 ± 3% | 1.7 ± 0.3 |

- **Tall boards, burns and droughts aren't where it is.** Tall boards matter only when there are holes. Waiting long for an I has less than its share.
- **A player that searches fully shows the same.** In the [earlier study's](#how-much-is-left-to-gain-at-340-pieces) 1,795 positions, looking up to three ahead with 192 playouts a landing, the holes rule covers 20% of all moves. It holds about 55% of the estimated gain after 10 pieces and 46% after 30.
- **After 3 pieces it's 62 ± 2%,** so this isn't only noise from longer playouts.
- **How the rule was found:** eight splits on the earlier study first, then these labels, where the two about holes stood out and were joined. **It held on 159 new chunks:** 67,168 positions, of which 27% come under the rule and hold 63 ± 5% of the gain after 10 pieces and 66 ± 3% after 3.
- **For more labels:** `THIN=3` makes [`src/headroom.c`](src/headroom.c) play on only a third of the other positions. That should find about 1.5 times the gain per labelled position. It says nothing yet about whether a network learns more from them. [Training more on difficult positions](#training-more-on-difficult-positions) didn't help, though it meant other positions and another kind of training.

[Every split, after 3 and 10 pieces](results/headroom-kinds.csv), [the same on the new chunks](results/headroom-kinds-fresh.csv), [`tools/headroom_kinds.py`](tools/headroom_kinds.py).

## Fitting to frozen sets of decisions, pilot

**A frozen set works, and it can be reused about eight times without a visible loss. The student's own boards aren't needed in it.** Today's shape (16/24/16/64) fitted to the average of the student and the generator, 20,000 steps of 64 decisions, two seeds. Greedy, 340 pieces, 2,048 paired races on blocks 0–7. Points are means over both seeds.

| boards | passes | points | seed 1, seed 2 | Tetris rate | topped out |
|---|---:|---:|---:|---:|---:|
| fresh, half from the network being fitted | 1 | 27,193 ± 75 | 27,297, 27,089 | 65.0% | 8.5% |
| fresh, all from the average's play | 1 | 27,154 ± 77 | 27,266, 27,042 | 64.7% | 7.6% |
| frozen, 1.28 million | 1 | 26,882 ± 76 | 26,931, 26,834 | 64.0% | 8.1% |
| frozen, 640,000 | 2 | 26,997 ± 76 | 27,004, 26,990 | 64.5% | 7.6% |
| frozen, 160,000 | 8 | 27,008 ± 76 | 27,117, 26,899 | 64.5% | 8.0% |
| frozen, 40,000 | 32 | 26,840 ± 78 | 26,837, 26,843 | 64.0% | 8.4% |
| 640,000, then as many from the first fit's play | 1 | 26,892 ± 79 | 26,980, 26,805 | 64.3% | 8.7% |

- **Own boards add nothing clear:** +39 ± 82 fresh, and +10 ± 87 as a second frozen round. So one set, made once, will do.
- **Reuse:** eight passes over 160,000 is +125 ± 84 against one pass over 1.28 million, so reuse isn't what limits these fits. 32 passes over 40,000 is −167 ± 86 against eight over 160,000.
- **One pass over a frozen set still trails fresh boards, by 271 ± 85.** They use equally many decisions of the same kind, each once. What differs is the order: a fresh fit starts on near-empty boards and they fill up as it goes, while a frozen one meets full boards from the first step and is far behind at step 2,000 (51 points lost a decision against 12).
- **Easy boards first gets back about half of it; a slower rise in learning rate makes it worse.** Same 1.28 million, one pass, same races. "Easy first" takes the decisions of the first 2,000 steps in order of filled cells, emptiest first. "Slow rise" raises the learning rate over 3,000 steps instead of 500.

| start | points | % of max | seed 1, seed 2 | Tetris rate | topped out | over the plain start |
|---|---:|---:|---:|---:|---:|---:|
| easy first | 27,012 ± 78 | 66.2% | 27,037, 26,986 | 64.5% | 7.9% | +129 ± 86 |
| plain | 26,882 ± 76 | 65.9% | 26,931, 26,834 | 64.0% | 8.1% | |
| slow rise | 26,622 ± 79 | 65.3% | 26,875, 26,369 | 63.7% | 9.7% | −260 ± 89 |

  Fresh boards still lead easy first by 142 ± 87. So the start explains some of the gap, not clearly all of it. These are short fits, and what helps is learning fast early, so longer ones should care less.
- The errors are over races, for these fits. Other seeds would add to them, and gaps near 100 points here may be luck between fits.
- **Cost:** the average values a decision in 0.27 ms and 95 bytes, so a million take about 4.5 core-minutes and 95 MB. Search labels take about 4.9 ms and 169 bytes, or 80 core-minutes and 170 MB a million.

[Every race](results/frozen/pilot-races.csv). Program: [`fitted/frozen.c`](fitted/frozen.c).

The full sets are made: 10,000,000 decisions valued by the average, 5,000,000 by search, and 150,000 held out, 1.8 GB together. Every decision was read back through the GPU fit's own loader. [What is in them](results/frozen/sets/README.md).

## Looking for a stronger teacher

**The best teachers so far make 22.6 Tetrises without search, 0.22 ± 0.05 more than the pair taught by the 5x networks. The gain comes from the normal-sized networks trained for Tetrises only, not from more training at the 5x size.** Averages of networks, 340 pieces, no search, 8,192 races each on blocks 0–31, which have been used heavily for development:

| Average of | Tetrises | Over the taught pair | Topped out |
|---|---:|---:|---:|
| Taught pair (the bar) | 22.38 ± 0.04 | | |
| 5x pair, at the start | 22.09 ± 0.04 | | |
| 5x pair + 2,500 updates for Tetrises only | 22.25 ± 0.04 | −0.13 ± 0.05 | 16.9% |
| 5x pair + 5,000 updates for Tetrises only | 22.29 ± 0.04 | −0.08 ± 0.05 | 17.3% |
| Tetris-only pair, normal size | 22.58 ± 0.04 | +0.20 ± 0.05 | 18.5% |
| Taught pair + Tetris-only pair | 22.60 ± 0.04 | +0.22 ± 0.05 | 15.5% |
| Tetris-only pair + 5x pair at 5,000 | 22.61 ± 0.04 | +0.23 ± 0.05 | 15.2% |
| All six | 22.59 ± 0.04 | +0.21 ± 0.05 | 14.5% |

- **The continued 5x pair adds nothing measurable:** +0.03 ± 0.05 to the Tetris-only pair, and −0.01 ± 0.05 to the four normal-sized networks.
- **Its own gain was slowing.** It made +0.15 ± 0.05 in the first 2,500 updates and +0.05 ± 0.05 in the next 2,500, at a constant rate of .0001. The 5x networks were continued from 26,400 and 26,800 updates.
- **Topping out rises early, then stays level.** One 5x network went from 11% to 19% within 1,400 updates of Tetris-only play. Averaging it with others brings it down.
- **Fitting a 5x network to the taught pair for 5,000 steps gained nothing:** −0.01 ± 0.05 alone, and −0.07 ± 0.05 against the 5x pair when averaged with the other seed.
- Whether a better teacher makes a better student isn't tested here.

[Every race](results/taught/stronger-teacher.csv.gz) · the Tetris-only networks are `models/taught/tetris-only-{1,2}-24000-avg3000.bin`; the other pairs are described in [Taught by the two 5x networks](#taught-by-the-two-5x-networks).

### The same teachers, with search

**No: with search, all four networks together beat the best single one by only 0.04 ± 0.03 Tetrises, and the [rule set beforehand](PLAN.md) asked for 0.10.** Same search for all, not equal time: .00115, up to three ahead, run 1's table, borrowed pruner. 340 pieces, blocks 0–7, 2,048 races each, luck out with taught 1 as the judge.

| Player | Tetrises, luck out | Tetrises, plain | NES score, % of max | Topped out | ms a move | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|
| Taught 1 (the record network) | 23.95 ± 0.02 | 23.98 ± 0.07 | 74.83 ± 0.18 | 3.7% | 2.5 | +32 ± 80 |
| Taught 2 | 23.96 ± 0.02 | 23.89 ± 0.07 | 74.61 ± 0.18 | 4.3% | 2.5 | −82 ± 82 |
| Tetris-only 1 | **24.11 ± 0.02** | 23.95 ± 0.08 | 74.13 ± 0.21 | 14.5% | 2.4 | −190 ± 91 |
| Tetris-only 2 | 24.06 ± 0.02 | 24.03 ± 0.07 | 74.32 ± 0.20 | 15.3% | 2.4 | −35 ± 88 |
| Taught pair, averaged | 23.97 ± 0.02 | 23.86 ± 0.07 | 74.52 ± 0.19 | 3.8% | 4.2 | −139 ± 86 |
| Tetris-only pair, averaged | 24.13 ± 0.02 | 24.10 ± 0.07 | 74.54 ± 0.19 | 13.9% | 4.0 | −32 ± 84 |
| All four, averaged | 24.15 ± 0.02 | 24.12 ± 0.08 | 74.55 ± 0.21 | 13.7% | 7.9 | −38 ± 91 |

| Difference in Tetrises | Luck out | Plain |
|---|---:|---:|
| **All four − best single, Tetris-only 1 (the test)** | **+0.04 ± 0.03** | +0.17 ± 0.08 |
| All four − mean of the four singles | +0.13 ± 0.02 | +0.16 ± 0.06 |
| Taught pair − taught 1 | +0.01 ± 0.03 | −0.12 ± 0.08 |
| Tetris-only pair − Tetris-only 1 | +0.02 ± 0.03 | +0.15 ± 0.08 |
| Tetris-only 1 − taught 1 | +0.15 ± 0.03 | −0.03 ± 0.08 |
| Tetris-only 2 − taught 1 | +0.10 ± 0.03 | +0.05 ± 0.08 |

- **Training on Tetrises only does carry over to search:** +0.10 and +0.15 Tetrises for the two seeds, for the same time a move. Averaging hardly does.
- **The plain test difference is larger only by luck:** Tetris-only 1 was dealt the worst pieces of the seven, two standard errors below even.
- **This doesn't prove the four are a poor teacher.** The 5x networks were [level with the record player with search](#the-finished-5x-average-inside-a-search) at equal time, and the networks [taught by their average](#taught-by-the-two-5x-networks) still became the next record.
- Times were taken with all four cores busy.

[Every race](results/taught/teacher-with-search.csv.gz)

## Teaching the network what happens 3 to 30 pieces later

**It learns some of it, but not enough: with the new network, the error variance of the search's gaps between rival landings falls by 10.4 ± 1.7%, and the [mark set beforehand](PLAN.md) was 15%.** But a race decided on afterwards has it 0.090 ± 0.018 Tetrises ahead with search, so more labels are being made. The gain was still growing with more labels when the hour of labelling was up.

The network is Tetris-only 1, playing for Tetrises only. Test: 3,579 positions with a rival within 75 points, from 310 separate races by the record search, 64 playouts of 10 pieces a landing, luck out. Used once, on one network.

| Test | Before | After | Change |
|---|---:|---:|---:|
| Search's typical error in a gap, points | 32.0 | 30.3 | |
| Error variance (the test) | 1,022 | 915 | **−10.4 ± 1.7%** |
| Worth of the changed choices, points a position | | | +0.16 ± 0.22 |

**More labels kept helping, by about 2.5 percentage points for each doubling.** Validation races (1,656 positions, 144 races), all trained through the search with the same rate and weights; the last row also had twice the steps:

| Positions labelled | Error variance falls by |
|---:|---:|
| 13,656 | 2.6 ± 3.0% |
| 27,363 | 4.6 ± 2.4% |
| 54,721 | 7.2 ± 1.9% |
| 109,678 | 10.0 ± 2.2% |

If that goes on, 15% on the test needs about four times the labels, so about three more hours on four cores. That's a guess from four noisy points.

- **Two ways to use a label.** Teaching the network the labelled landings themselves ([`playfit.c`](fitted/playfit.c)) gave at most 8.0 ± 2.2% on 43,000 positions, and its changed choices were worth nothing. Training through the search ([`searchfit.c`](fitted/searchfit.c)) corrects the 49 boards that a landing's two-ahead value is averaged from. It gave 8.3 ± 2.6% on 55,000, and more with all the labels. On the same labels the two weren't compared.
- **Left free, the network's own gaps improve much more, and search gets worse.** With nothing holding its other values, what its plain gaps miss fell by 38%, but the search's error rose by 9.4 ± 3.5% and its choices lost 2.3 ± 0.7 points a position. Better values on the boards you label aren't better values where search looks. The fits here hold a few random other landings near their old values.
- **Labels after 3 pieces did worse than after 10**, though not clearly: 5.0 against 6.3% on the landings, 4.9 against 7.2% through the search, where the learning rate differed too.
- **Choosing the fit.** 25 fits were tried on validation. The one tested was tied for best there (11.3%, against 11.4%) and moved other values less. Validation flattered it only a little.
- **The choices can't settle it.** 6.6% changed, worth +0.16 ± 0.22 points a position. That doesn't lose, which the plan asked, but it doesn't show a gain either. The race below does.

**An exploratory race, decided after the test failed: the new network makes 0.090 ± 0.018 more Tetrises a race with luck out,** 0.076 ± 0.055 plain. So the error measure does turn into Tetrises, at least at the rate guessed (about 0.07 for 10%, or 0.04 by the [corrected study](#how-much-is-left-to-gain-at-340-pieces)). 4,096 paired races on blocks 0–15, both players with the record's search at price .0002. The bar for going on, set before the race, was 0.04 and two standard errors.

| | Tetrises, luck out | Tetrises, plain | NES score, % of max | Topped out | Average luck, points |
|---|---:|---:|---:|---:|---:|
| Taught by playouts | 24.37 ± 0.02 | 24.36 ± 0.05 | 75.14 | 16.8% | −14 ± 63 |
| Tetris-only 1, the record player | 24.28 ± 0.01 | 24.29 ± 0.05 | 74.98 | 13.8% | +4 ± 61 |

- **Not quite equal time.** At the same price the new network looks at 11% more boards and took 8% longer on a shared machine. For the earlier record network, 10% more time was worth [about 0.01](#better-search-with-the-same-network), so that isn't the reason.
- These are development races, one fit. It isn't a record or a confirmation. The pruner and the table were fitted to the old network.

[Every race](results/playouts/races.csv.gz)

[Test landings](results/playouts/test.csv.gz) · [every fit on validation](results/playouts/validation.csv) · [the network tested](models/playouts/tetris-only-1-searchfit.bin). Labels come from [`headroom.c`](src/headroom.c) through [`playout_labels.py`](tools/playout_labels.py), are revalued by [`revalue.c`](src/revalue.c) and scored by [`playfit.py`](tools/playfit.py).

### Four times the labels

**Four times the labels cut the search's error further, by 16% in place of 10%, but didn't make more Tetrises than the first fit.** The two new networks lead Tetris-only 1 by 0.074 ± 0.016 Tetrises a race on average, luck out. The first fit led by 0.090 ± 0.018 on the same races. By [the rule fixed beforehand](PLAN.md#can-the-network-learn-what-happens-3-to-30-pieces-later-fixed-23-december-0430-utc-before-any-label), a second round needed more than 0.09, so **it isn't worth it on this result.**

4,096 paired races each on blocks 0–15, with Tetris-only 1's pruner and table. The new networks race at price .00026 and Tetris-only 1 at .0002, to look at about as many boards.

| | Tetrises, luck out | Lead, luck out | Lead, plain | NES score, % of max | Topped out | Average luck, points | Network evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| Four times, seed 1 | 24.36 ± 0.01 | +0.074 ± 0.017 | +0.128 ± 0.056 | 75.29 | 17.1% | +71 ± 61 | 949 |
| Four times, seed 2 | 24.36 ± 0.01 | +0.074 ± 0.018 | 0.000 ± 0.056 | 74.93 | 17.9% | −89 ± 65 | 963 |
| **Mean of the two (the main result)** | | **+0.074 ± 0.016** | +0.064 ± 0.050 | 75.11 | 17.5% | | |
| First fit, at price .0002 | 24.37 ± 0.02 | +0.090 ± 0.018 | +0.076 ± 0.055 | 75.14 | 16.8% | −14 ± 63 | 11% more than Tetris-only 1 |
| Tetris-only 1 | 24.28 ± 0.01 | | | 74.98 | 13.8% | +4 ± 61 | 970 |

The error on positions, on the validation races and on 3,418 new test positions (seeds 40001–40016):

| Positions labelled | Steps | Validation: error variance falls by | New test | Worth of the changed choices, points a position |
|---:|---:|---:|---:|---:|
| 109,678 | 3,000 | 11.3 ± 2.7% | | |
| 219,013 | 6,000 | 13.1 ± 2.2% | | |
| 329,144 | 9,000 | 15.6 ± 2.2% | | |
| 438,834, seed 1 | 12,000 | 17.6 ± 2.2% | **16.0 ± 1.9%** | +0.54 ± 0.20 |
| 438,834, seed 2 | 12,000 | 17.4 ± 1.9% | **16.6 ± 2.0%** | +0.60 ± 0.20 |

- **Past the first fit, less error hasn't meant more Tetrises.** The races can't rule out a gain of a few hundredths over the first fit: seed 1 less the first fit is −0.016 ± 0.017. The first fit also looked at 11% more boards. But an expected gain in proportion to the error, about 0.05, didn't show. So a candidate shouldn't be picked on this error alone.
- **They top out more often,** 17.5% against 13.8%. Half of those races end on the last piece or the one before. Pieces lost to topping out are 3.1 and 3.7 a race against 3.2.
- Holding other landings less (`HOLD=.01`) left a little less error on validation, 19.1 ± 2.5%, which isn't a clear difference. It wasn't tested or raced.
- These are development races, not a record or a confirmation.

[Every race](results/playouts/races-440k.csv.gz) · [test landings](results/playouts/test-440k.csv.gz) · [the networks](models/playouts/)

## Teaching the network the search's own opinion

**It passes its test and leads its races, but by little: 0.041 ± 0.016 Tetrises a race with search, luck out, against 0.074 ± 0.016 from [playouts](#four-times-the-labels).** The [rule](PLAN.md) was set beforehand.

The search looks two pieces ahead and then trusts the network. Here the network is taught, on the 49 boards each such look ends on, what the search would say looking three pieces further. It starts from Tetris-only 1 and plays for Tetrises only. No playouts are needed: a landing's 49 boards take about 35 ms of one core to label.

| | Tetrises, luck out | Lead, luck out | Lead, plain | NES score, % of max | Topped out | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|
| Taught, seed 2 | 24.32 ± 0.01 | +0.037 ± 0.017 | −0.014 ± 0.055 | 74.91 | 17.8% | −63 ± 64 |
| Taught, seed 3 | 24.33 ± 0.01 | +0.045 ± 0.017 | +0.031 ± 0.054 | 75.05 | 17.6% | −16 ± 62 |
| Tetris-only 1, the record player | 24.28 ± 0.01 | | | 74.98 | 13.8% | +4 ± 61 |

4,096 paired races each on blocks 0–15, with the record's search. The taught networks search at price .00023, set on block 60 so that all three make the same number of network evaluations a move, within 0.5%. Luck is judged by taught seed 1.

- **The test, once:** the error variance of the search's gaps falls by 15.3 ± 1.9% on `te.txt`, where 15% was asked. The changed choices are worth +0.43 ± 0.18 points a position. That was seed 1 of the same fit. On validation the three seeds give 17.7, 16.8 and 18.0%.
- **About the same error, about half the Tetrises.** Playouts cut the error by 16% and gained 0.074. So this measure doesn't rank networks finely. The difference between the two gains, about 0.03, isn't clear by itself.
- **They top out more, but almost all of the extra comes on the last piece or the one before,** where it costs nothing: 11.4 and 11.9% of races against 7.9%. Topping out with more than 10 pieces left is as rare as before, 3.8 and 3.3% against 3.5%, and so are the pieces lost, 3.7 and 3.2 a race against 3.2.

**What helped the fit,** on validation positions (1,656), 16 fits with seed 1:

| Change | Error variance falls by |
|---|---:|
| Starting point: rate .0001, 36,000 steps, `HOLD=.1`, 281,561 landings | 10.8 ± 1.3% |
| 80,000 steps | 13.1 ± 1.6% |
| `HOLD=.03`: other boards held less tightly | 12.1 ± 1.4% |
| Half the rate | 8.9 ± 1.0% |
| Labels from two pieces ahead, not three | 9.5 ± 1.0% |
| Decisions about holes weighted 3× | 9.7 ± 1.2% |
| 499,184 landings, 100,000 steps, rate .0002, `HOLD=.03` (the one tested) | **17.7 ± 1.9%** |

- **Weighting holes didn't help,** though [most of the headroom is there](#where-the-rest-of-the-headroom-is).
- **A perfect fit to these labels would cut the error by 51 ± 5%.** The network learns about a third of that.

[Every fit](results/leaf-fit.csv) · [every race](results/leaf-fit-races.csv.gz) · [the networks](models/leaves/). Boards come from [`leaves.c`](src/leaves.c), labels from [`leaflabels.c`](src/leaflabels.c), and the fit is [`leaffit.c`](fitted/leaffit.c).

### Taught by both the search's opinion and playouts

**It doesn't make more Tetrises than playouts alone: +0.002 ± 0.013 against the two [four-times networks](#four-times-the-labels), race for race.** Both combined networks lead Tetris-only 1, by 0.076 ± 0.016 on average, though they leave much less error on validation positions than either parent.

One fit from Tetris-only 1 on all 438,834 positions with playouts, 460 of the 1,040 chunks also with the search's labels. `PLAY` is the weight of the playouts. 4,096 paired races each on blocks 0–15 with the record's search, at price .00025, which gives 963 and 979 network evaluations a move against 980.

| | Error removed, validation | Tetrises, luck out | Lead, luck out | Lead, plain | NES score, % of max | Topped out | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|---:|
| Both, `PLAY=5` | 23.0 ± 2.2% | 24.35 ± 0.01 | +0.074 ± 0.018 | +0.113 ± 0.054 | 75.27 | 16.2% | +54 ± 61 |
| **Both, `PLAY=15`** | 24.2 ± 2.3% | 24.36 ± 0.01 | +0.077 ± 0.018 | +0.094 ± 0.054 | 75.22 | 17.2% | +26 ± 60 |
| Search's opinion only, mean of two | 17.4% | 24.32 | +0.041 ± 0.016 | | 74.98 | 17.7% | |
| Playouts only, mean of two | 17.5% | 24.36 | +0.074 ± 0.016 | | 75.11 | 17.5% | |
| Tetris-only 1 | | 24.28 ± 0.01 | | | 74.98 | 13.8% | +4 ± 61 |

- **`PLAY=15` goes on,** by the [rule fixed before the races](PLAN.md): the two are level (0.003 ± 0.016), and it has the lower error.
- **Three kinds of teaching stop at about the same lead,** 0.07 to 0.09, whatever error is left. One suspect is the search around them: they all race with a pruner and a table made for Tetris-only 1. Turbo2 finds that pruner drops the best reply on 4.6 and 5.0% of these two networks' boards, against 4.0% of Tetris-only 1's own.

**The one test on new positions, scored once with every network fixed: both ways of combining leave less error than either parent, and one after the other leaves least.** 6,714 positions with a rival from 577 of Tetris-only 1's races, seeds 41001–41032, 64 playouts of 10 pieces a landing.

| Taught by | Error variance falls by | Worth of the changed choices, points a position |
|---|---:|---:|
| **The search's opinion, then playouts (Turbo3), seed 1** | **20.9 ± 1.8%** | **+0.80 ± 0.18** |
| the same, seed 2 (beside it, not the choice) | 20.7 ± 1.9% | +0.83 ± 0.19 |
| Both at once, `PLAY=15` | 17.4 ± 1.7% | +0.50 ± 0.17 |
| Playouts, four times, seeds 1 and 2 | 12.5 and 12.8 ± 1.6% | +0.39 and +0.40 ± 0.17 |
| The search's opinion, seeds 1, 2 and 3 | 11.6, 11.3 and 11.9 ± 1.3% | +0.35, +0.40 and +0.39 ± 0.14 |

- **By the [rule](PLAN.md), combining works on this measure.** Both at once is 4.7 ± 1.4 points better than playouts and 5.8 ± 1.4 better than the search's opinion. One after the other is 8.2 ± 1.1 and 9.3 ± 1.5 better.
- **One after the other beats both at once,** by 3.5 ± 1.5 points. That isn't only the order: it had playouts of 1,848 chunks, against 1,040.
- Every network falls by less here than on the earlier test positions or on validation. Compare within this table only.

**In races, one after the other is level with both at once: +0.015 ± 0.017 Tetrises.** It leads Tetris-only 1 by 0.092 ± 0.018. 4,096 paired races each on blocks 0–15 at price .00028, which gives 965 and 967 network evaluations a move against 968 (counted on blocks 0–7). Turbo3 played blocks 0–7 and Turbo8 blocks 8–15.

| | Tetrises, luck out | Lead, luck out | Lead, plain | NES score, % of max | Topped out | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|
| **One after the other, seed 1 (the choice)** | 24.37 ± 0.01 | +0.092 ± 0.018 | +0.120 ± 0.057 | 75.22 | 17.4% | +41 ± 63 |
| the same, seed 2 | 24.35 ± 0.01 | +0.079 ± 0.018 | +0.195 ± 0.056 | 75.44 | 16.7% | +155 ± 61 |
| Mean of the two | | +0.086 ± 0.017 | +0.157 ± 0.052 | 75.33 | 17.0% | |

- **Error left and Tetrises have come apart.** Networks that cut the error on the test above by 12.5 to 20.9% all lead by 0.07 to 0.09, and so does the first playout fit. These two less the four-times pair is +0.011 ± 0.014.
- By the rule the two ways are level, so the coordinator chooses the candidate.

[Every race](results/playouts/races-leaffit-then-playouts.csv.gz)

[Every fit](results/both-labels.csv) · [every race](results/both-labels-races.csv.gz) · [the networks](models/leaves/) · [test landings](results/both-labels-test.csv.gz), scored by [`playfits.py`](tools/playfits.py)

### The record candidate with its own pruner

**Its own pruner and table win nothing: +0.000 ± 0.012 Tetrises a race, luck out.** The candidate is the network taught by the search's opinion and then by playouts, seed 1. 8,192 paired races on blocks 0–31, the same pieces for both, at equal network evaluations ([plan](PLAN.md#the-record-candidate-with-its-own-pruner-fixed-23-december-1142-utc-before-its-pruner-was-made-and-before-any-race)). I expected +0.02 to +0.05.

| | Price | Tetrises, luck out | Tetrises, plain | NES score, % of max | Topped out | Average luck, points | Network evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| Its own pruner and table | .00033 | 24.39 ± 0.01 | 24.36 ± 0.04 | 75.10 | 18.0% | −33 ± 46 | 955 |
| Tetris-only 1's | .00028 | 24.39 ± 0.01 | 24.40 ± 0.04 | 75.20 | 17.4% | +12 ± 45 | 961 |

- **So the borrowed pruner isn't what stops these networks at +0.09.** By the plan the record attempt uses the borrowed one. Plain, its own is behind by 0.035 ± 0.037.
- The two halves say the same: 0.000 ± 0.017 on blocks 0–15 and 0.000 ± 0.018 on 16–31. Evaluations are over 128 races on block 60. In a rough timing there, 48 races a side taking turns, its own took about 7 to 8% less time a move.
- One pruner was made. Turbo8 played blocks 16–31 of the new side.

[Every race](results/playouts/races-candidate-own-pruner.csv.gz) · [pruner quality](results/playouts/candidate-pruner-screen.csv)

### The same question for `PLAY=15`

**Here too its own pruner and table win nothing: −0.021 ± 0.012 Tetrises a race, luck out.** The network is the one taught by both at once that went on, `both-play15`. 8,192 paired races on blocks 0–31, the same pieces for both, at equal network evaluations ([plan](PLAN.md#does-the-best-network-gain-from-its-own-pruner-fixed-23-december-1115-utc-before-the-pruner-was-finished-and-before-any-race)). I guessed +0.03 to +0.05.

| | Price | Tetrises, luck out | Tetrises, plain | Tetris rate | NES score, % of max | Topped out | Average luck, points | Network evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Its own pruner and table | .000277 | 24.35 ± 0.01 | 24.37 ± 0.04 | 76.3% | 75.18 | 15.4% | +26 ± 44 | 964 |
| Tetris-only 1's | .00025 | 24.37 ± 0.01 | 24.41 ± 0.04 | 76.2% | 75.28 | 17.1% | +42 ± 43 | 962 |

- **Behind by less than two standard errors, so level by the rule,** and the borrowed pruner stays. Plain, −0.033 ± 0.035.
- **The new pruner is better at its own job.** On the same boards from this network's own races, about 194,000 of them, it drops the best reply 4.4% of the time, against 5.0%. That didn't turn into Tetrises.
- **It tops out less often,** by 1.7 ± 0.5 points, without making more Tetrises. The candidate's own pruner didn't do that, so it may be this one fit.
- With the candidate's result above, that's two networks and two separate refits, neither with a gain. The borrowed pruner isn't what holds these networks at +0.07 to +0.09.
- **So no more pruner refits for networks this close to Tetris-only 1:** they race with its pruner and table, `models/pruner/tetris-only-1-24000-avg3000-medium.net` and `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt`. A network of another size, or trained for another goal, may still need its own.
- Time a move was within about 1% over 128 races on block 60, not taking turns, so that's rough.

[Every race](results/playouts/races-both-play15-own-pruner.csv.gz) · [pruner quality](results/playouts/both-play15-pruner-screen.csv)

### Where less error goes, move by move

**Once playouts have taught a network, cutting its error further buys almost nothing.** Four times the labels gain 0.013 ± 0.006 Tetrises a race over the first playout fit. Adding the search's opinion gains −0.010 ± 0.008 over that. Every taught network does beat Tetris-only 1, by 0.04 to 0.07.

Wherever two networks choose differently in the new one's races, both landings are played on 16 times for 30 pieces, luck out, by the player that made the labels. 1,500 races a pair, seed 42001 ([plan](PLAN.md#why-doesnt-less-error-make-more-tetrises-fixed-23-december-0944-utc-before-any-of-its-positions)).

| New network over old | Moves changed, a race | Gain a race after 10 pieces | **After 30 pieces** | In the races, blocks 0–15 |
|---|---:|---:|---:|---:|
| First playout fit over Tetris-only 1 | 9.4 | +0.035 ± 0.005 | **+0.070 ± 0.008** | +0.090 ± 0.018 |
| Four times the labels over Tetris-only 1 | 9.8 | +0.033 ± 0.005 | **+0.051 ± 0.008** | +0.076 ± 0.017 |
| Both kinds of label over Tetris-only 1 | 10.5 | +0.035 ± 0.006 | **+0.044 ± 0.008** | +0.077 ± 0.018 |
| Four times the labels over the first fit | 5.6 | +0.006 ± 0.004 | **+0.013 ± 0.006** | −0.012 ± 0.017 |
| Both kinds over four times the labels | 7.1 | −0.003 ± 0.005 | **−0.010 ± 0.008** | +0.001 ± 0.017 |

- **By the [rule](PLAN.md), adding the search's opinion made no more Tetrises.** Four times the labels falls between the rule's two answers: far under 0.03, but 2.2 errors from 0. So any gain there is small.
- **Many of the changes are for the worse.** Of the changes from Tetris-only 1, 39 to 46% (each ± 3 to 6) lose, and together they cost 0.09 to 0.12 Tetrises a race, more than the whole gain. Always choosing the better of the two landings would win that back.
- **Half the later changes are between near-equals and win nothing.** Where the old search puts the two landings under 10 points apart, four times the labels gains 0.007 ± 0.004 over Tetris-only 1 and both kinds 0.002 ± 0.004, from 4.8 and 4.9 changes a race. The first fit gains 0.017 ± 0.004 there.
- **No part of the race stands out.** Against Tetris-only 1 the gain is spread over the whole race; 13 to 29% of it comes in the last 60 pieces. Positions under the holes rule give 31 to 52% of it.
- **Averaging two networks doesn't look useful.** Most of the gain, 70 to 81%, is where the average of the two networks' values would have kept the old choice.
- **Longer playouts don't look useful either.** Whether a change is good after 10 pieces nearly settles whether it is after 30 (correlation 0.9 to 1.0, noise removed), and 30 pieces have 1.7 times the noise.

**What I'd do next:**

1. **Label the moves where networks disagree,** in the new network's own races, with 64 playouts or more. They are about 10 moves a race, against about 140 with a rival. The most it could win is the 0.1 above; I'd expect 0.02 to 0.04, which is a guess.
2. **Don't buy more labels of the same kind.** I'd expect 0.01 or less from another four times as many.

**Weak points.** The method has a bias of its own: the first fit's gain plus four times' gain over it should equal four times' gain over Tetris-only 1, and it's 0.033 ± 0.011 too much. The old network plays on and values the end, so gains only the new one can see are missed, and all three gains over Tetris-only 1 are below the races'. The share and cost of bad changes, and the 10 against 30 comparison, were worked out after seeing the main result, and take the true gains as normally spread. One network of each kind.

[Every split](results/changed-choices.csv) · [bad changes](results/changed-choices-worse.csv) · made by [`changes.sh`](tools/changes.sh), [`changes.py`](tools/changes.py) and [`changesworse.py`](tools/changesworse.py)

### Repeating the step from the best player: no gain

**Teaching the best player from its own playouts made it no better: all six networks come out below it, by 0.01 to 0.04 Tetrises a race.** None of the three kinds of label passes the [rule](PLAN.md#does-repeating-the-step-from-the-new-network-gain-again-a-first-look-fixed-23-december-1243-utc-before-any-of-its-labels), at least +0.02 and more than 2.5 standard errors, so a full set of labels won't be made and the idea is closed at this size.

The best player's network, C, made new labels from its own races, with equal computing time for each kind. Each fit started from C, two seeds a kind. Wherever a fit's choice differs from C's in the fit's own 1,500 races (seed 46001), both landings are played on 16 times by C, luck out.

| Labels | Positions | Moves changed, a race | Gain over C after 10 pieces | **After 30 pieces** | Seeds 1 and 2, after 30 |
|---|---:|---:|---:|---:|---:|
| As before: a rival within 75 points, every fourth move | 106,826 | 7.9 | −0.014 ± 0.005 | **−0.010 ± 0.007** | −0.006, −0.014 |
| Close: a rival within 20 points, every move | 86,116 | 7.9 | −0.020 ± 0.005 | **−0.011 ± 0.008** | −0.009, −0.013 |
| Disagreement: other good networks choose another landing | 31,829 | 11.4 | −0.056 ± 0.005 | **−0.043 ± 0.008** | −0.042, −0.043 |

- **The first two are level with C or slightly behind,** and with each other (0.001 ± 0.010). The guesses beforehand were +0.02 and +0.03.
- **Disagreement labels do harm.** They're behind the other two by three standard errors, and both seeds agree. Most of the loss is on moves the labels never cover (below), which points to choices spoiled there more than to bad labels.
- **About as many labels as here gave Tetris-only 1 +0.070 ± 0.008 on [this kind of test](#where-less-error-goes-move-by-move).** So the gain was there to take once. Together with [four times the labels](#four-times-the-labels), it looks as if this network has learned most of what 10-piece playouts can teach it.
- **What this doesn't show.** C had 781,118 positions and each fit only a fraction of that, without the old ones mixed in, so a fit may have lost some of what C had learned. A full set, or old and new labels together, wasn't tried. C also plays on and values the end, so the test leans towards C, and a gain that only the fit can see is missed. The small minus of the first two may be partly that.
- **Four fifths of what the disagreement fits lose is on moves their labels never cover** (looked at after the result, by Turbo8). A move counts as covered when one of the four other networks differs from C there. On the rest, 6.1 changes a race, these fits lose 0.034 ± 0.006 of the 0.043. Where they take a rival's landing, 4.1 changes a race, they're level: −0.004 ± 0.005. The other two kinds show the same pattern, smaller: −0.008 ± 0.005 and −0.007 ± 0.006 on uncovered moves, about 0 where a rival's landing is taken. So teaching a few moves spoiled others, and gained nothing on the moves taught either. Part of the split is to be expected: a change that no other good network makes is more likely to be a bad one. [Table](results/again-why.csv), [`tools/again_why.py`](tools/again_why.py)
- **The disagreement labels themselves are sound.** 2,674 of their pairs played again by the test's own code, with other pieces, agree: −7.7 points against −7.9 on average, and a correlation of 0.35, where the noise allows about 0.39.

[Every race](results/again-changes.csv.gz) · made by [`again_labels.sh`](tools/again_labels.sh), [`disagree_labels.sh`](tools/disagree_labels.sh), [`again_fit.sh`](tools/again_fit.sh) and [`again_test.sh`](tools/again_test.sh), read once by [`again_read.py`](tools/again_read.py)

### A second round of labels from a taught network: no gain

**Another 200 chunks of playout labels lower a taught network's error by nothing we can measure, whether it makes them itself or the network before it does.** The [plan](PLAN.md#would-a-second-round-of-playout-labels-gain-again-fixed-23-december-0700-utc-before-any-of-its-labels) asked which kind to make next. Its answer is neither.

N1 is Tetris-only 1 [taught by four times the labels](#four-times-the-labels), [`tetris-only-1-searchfit-440k-1.bin`](models/playouts/tetris-only-1-searchfit-440k-1.bin). Each fit starts from N1 and learns from 200 new chunks, "new" made by N1 from its own races and "old" by Tetris-only 1. The test is on positions from other N1 races, 64 playouts a landing: 7,799 positions of 655 races played on for 10 pieces, and 2,619 of 219 races for 30.

| Fall in error variance from N1's own | Seed 1 | Seed 2 | Mean |
|---|---:|---:|---:|
| New labels, after 10 pieces | +1.0% | +0.5% | **+0.8 ± 1.3%** |
| Old labels, after 10 pieces | −0.3% | −0.2% | **−0.3 ± 1.3%** |
| **New less old, after 10 pieces** (the main test) | | | **+1.0 ± 1.7 points** |
| New labels, after 30 pieces | −0.7% | −1.1% | −0.9 ± 3.1% |
| Old labels, after 30 pieces | −2.4% | −2.9% | −2.6 ± 2.9% |
| New less old, after 30 pieces | | | +1.7 ± 4.1 points |

- **The choices that changed are worth nothing clear either.** About 5% of positions change choice, worth +0.01 ± 0.13 points a position with new labels and −0.07 ± 0.12 with old.
- **It fits what came later:** [repeating the step from the best player](#repeating-the-step-from-the-best-player-no-gain) gained nothing in Tetrises.
- **What this doesn't show.** 200 chunks add only a fifth to the 1,040 N1 had seen, and these fits didn't have the old ones mixed in. A true difference under about 3 points between the kinds would be missed.
- This measures error, not Tetrises. No fit was raced.

[The test's values](results/second-round/test.csv.gz) · read by [`round2_read.py`](tools/round2_read.py)

### A larger network with the same labels: no gain

**Giving the best player's network about twice the weights doesn't let it learn more from the playouts we have.** Neither larger shape passes its [rule](PLAN.md#does-a-larger-network-hold-more-of-the-same-labels-fixed-23-december-1734-utc-before-any-fit-but-a-20-step-trial-of-the-scripts), and neither does better than the control, which has the old size and had the same teaching. Nothing goes to a race.

Each fit starts from the best player's network, C, or a copy of it widened without changing its play, and is taught from the same 974,060 positions, two seeds a shape. Then the test of the last section: wherever a fit's choice differs from C's in the fit's own 1,500 races (seed 46002), both landings are played on by C, luck out.

| Row / column / hidden | Weights | Time a move | Moves changed, a race | Gain over C after 10 pieces | **After 30 pieces** | Seeds 1 and 2, after 30 | Needed |
|---|---:|---:|---:|---:|---:|---:|---:|
| 24/16/64, the control | 51,898 | 1 | 4.4 | +0.007 ± 0.003 | **+0.011 ± 0.005** | +0.005, +0.016 | 0.02 |
| 48/32/64 | 98,274 | 1.10 ± 0.08 | 4.9 | +0.004 ± 0.004 | **+0.005 ± 0.005** | +0.000, +0.009 | 0.02 |
| 36/24/96 | 109,230 | 1.33 ± 0.09 | 4.8 | +0.003 ± 0.003 | **+0.001 ± 0.005** | −0.003, +0.006 | 0.04 |

- **The larger ones aren't ahead even before their extra time is charged.** Against the control, 48/32/64 is at −0.006 ± 0.005 and 36/24/96 at −0.010 ± 0.004. The second is 2.5 errors, but it's one of several comparisons, the test was for gains, and the held-out errors are level. So it shows the larger network isn't better, not that it's worse.
- **The control's own gain is small if it's there at all.** It's 2.2 standard errors from nothing, short of the 2.5 asked for, and half the size asked for. Old and new labels together did avoid the small losses of [the last section](#repeating-the-step-from-the-best-player-no-gain), but on other races, so that isn't a direct comparison.
- **On held-out positions the three are alike** (15,367 with a rival, no fit trained on them). Error falls below C's by about 1.6% for the control and 48/32/64, and 1.8% for 36/24/96. The differences between shapes are at most 0.2 ± 0.2 points. So the extra weights didn't hold more of what the playouts say. This look decided nothing.
- **What this doesn't show.** The new weights had only this one fit to learn in, 26,560 steps at one learning rate, from a start that ignores them. All three got the same labels, steps and learning rate. A larger network trained from the beginning is another question. C also plays on and values the end, so the test leans towards C.

[Every race](results/wide-changes.csv.gz) · [held-out figures](results/wide-held-out.txt) · made by [`widen.py`](tools/widen.py), [`wide.sh`](tools/wide.sh) and [`hidden.sh`](tools/hidden.sh), read once by [`again_read.py`](tools/again_read.py) and [`playfits.py`](tools/playfits.py)

### Playing close calls out while it plays

**A player that plays its close calls out before choosing gains 0.23 ± 0.06 Tetrises a race. That falls between the plan's two answers, so it doesn't settle whether better judgement is worth chasing.** The [rule](PLAN.md#how-many-tetrises-are-left-to-win-by-judging-moves-better-fixed-23-december-1743-utc-before-any-of-its-test-races) wanted 0.3 for yes and 0.15 for no.

The best 340 player, with nothing taught. Where rivals are within 35 points of its choice, it plays them all on for 10 pieces, the same pieces for each, and takes the best. 512 paired races on blocks 0–1.

| Most playouts a landing | Tetrises, luck out | **Lead, luck out** | Lead, plain | NES score, % of max | Topped out | Average luck, points | Choices changed, a race | Core-seconds a race |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| None (the best player) | 24.32 ± 0.04 | | | 74.88 | 18.4% | −69 ± 180 | | about 0.6 |
| 64 | 24.43 ± 0.04 | **+0.117 ± 0.051** | +0.18 ± 0.16 | 75.37 | 17.4% | +12 ± 183 | 14.7 | 78 |
| 256 | 24.53 ± 0.04 | **+0.230 ± 0.055** | +0.40 ± 0.16 | 75.93 | 18.2% | +159 ± 165 | 15.7 | 168 |

- **Probably still rising.** 256 playouts beat 64 by 0.114 ± 0.053, just past the two standard errors asked for. They change only one more choice a race, so the rest of the gain comes from choosing better among about the same number of changes.
- **Both came out below the guesses,** +0.2 and +0.3. The better of two settings also flatters itself by about 0.02.
- **Not a way to play.** It takes roughly 300 times as long as the ordinary player, and three times the ordinary search time buys about 0.12.
- **A lower limit on perfect choices.** The player that plays on is weaker than the one it helps, and after 10 pieces it trusts the same network.
- **Topping out** doesn't differ measurably: one point is five races.

[Every race](results/playouts/races-playrace.csv.gz) · played by [`playrace.sh`](tools/playrace.sh), read by [`playrace.py`](tools/playrace.py)

### Looking three ahead at close calls beats the 10,000-piece record player, at nearly twice its time

**+3.7 ± 0.8 Tetrises a race over the record player, luck out,** in 1,024 races of 10,000 pieces each on the same pieces. It passes its rule, +2 and more than 2.5 errors. [Four times the time spread over every move](PLAN.md#does-the-10000-piece-record-still-gain-from-more-time-fixed-24-december-1251-utc-before-any-of-its-races) had given 1.4 ± 1.2. It isn't itself a record, as these blocks have been used before and it takes 1.9 times as long. [A version in the record's own time is](#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces), by 2.6 ± 0.4 on fresh ones.

| | Record player | With the deeper look |
|---|---:|---:|
| Tetrises, luck out | 690.8 | **694.5** |
| Tetrises as played | 690.5 | 693.7 (+3.2 ± 3.0) |
| NES score | 884,000 | 886,700 (+2,700 ± 3,800) |
| Races ended early | 76 | 73 |
| Time a move, quiet core | 0.90 ms | 1.70 ms |

- **What it does:** the same network and search, two pieces ahead. When another landing is within 40 points, on 25% of moves, the close ones are looked at three ahead. That changes 2.5% of moves. The 40 was chosen after seeing [the table of gains on positions](#a-deeper-look-at-close-calls-at-10000-pieces-5-tetrises-a-race-on-positions), before any race.
- **Positions had said +4.6 ± 0.4** for it, so most of that carried over.
- **It isn't from dying less:** in the 884 races that both finished, it leads by 3.8 ± 0.6.
- **This is the second run.** The first was of a broken player, whose search counted a death as nothing, and it lost by 11.2 ± 2.3. [What happened](PLAN.md#the-race-of-the-deeper-look-fixed-24-december-2038-utc-before-any-race-with-it-but-a-few-to-try-the-program). The settings, races and rule stayed as they were.

[Races](results/grown-dial/deeper-40.csv), against `grown97` in [new-pruner-97.csv](results/grown-dial/new-pruner-97.csv), [the reading](results/grown-dial/deeper-40-read.txt), [the broken run](results/grown-dial/deeper-40-broken.csv), [`tools/deeprace.sh`](tools/deeprace.sh). Half of the races are Turbo1's.

### A deeper look at close calls, at 10,000 pieces: 5 Tetrises a race on positions

**Looking three pieces ahead in place of two at the record player's own three landings would make 5.2 ± 0.5 more Tetrises over 10,000 pieces, against 691 now. Asking only when a rival is within 40 points, 25% of moves, keeps about 4.6 of it.** These are estimates from positions; [races](#looking-three-ahead-at-close-calls-beats-the-10000-piece-record-player-at-nearly-twice-its-time) gave 3.7 ± 0.8. [Four times the time spread over every move](PLAN.md#does-the-10000-piece-record-still-gain-from-more-time-fixed-24-december-1251-utc-before-any-of-its-races) had given 1.4 ± 1.2 in races.

400,000 positions of the record player's ordinary play, at a 10,000-piece race's prices. The deeper look changes 2.6% of choices. Each changed one was played on from both landings by the record player: 24 times, 30 pieces, the same pieces for both, luck out, the last board worth what the dial says.

| A rival within | Moves asked | Gain, odd files | Gain, even files |
|---:|---:|---:|---:|
| 10 points | 7% | +3.0 ± 0.5 | +2.7 ± 0.4 |
| 20 | 13% | +3.8 ± 0.6 | +3.9 ± 0.5 |
| **40** | **25%** | **+4.7 ± 0.6** | **+4.5 ± 0.5** |
| 80 | 43% | +4.9 ± 0.6 | +4.9 ± 0.5 |
| 160 | 65% | +5.4 ± 0.7 | +4.8 ± 0.5 |
| any | 100% | +5.5 ± 0.7 | +4.9 ± 0.6 |

- **It's in ordinary moves, not in rescues:** 4.6 ± 0.4 of it is on the 98% of boards that stand to lose under 0.8 of a Tetris. Riskier boards add 0.5 ± 0.2.
- **On boards made dangerous on purpose it says nothing:** 10,000 of them, ten of which hold 76% of the variance, −188 ± 193 per 10,000 moves.
- **The first half was unsettled,** with ten positions holding 63% of the variance. So the positions were doubled, and changed choices on the riskiest 2% of boards got 240 more playouts each, before the gain was read. The ten largest now hold 43%.
- **Limits:** the judge is the same network and values the last board, so mistakes it shares with the player are missed, and deaths beyond 30 pieces count only as its forecast. Gains are of one change at a time, added up.

**Four ahead adds 2.0 ± 0.6 to three ahead, for about 12 times its time on each move it is asked for.** On the first 100,000 of the same positions, asked when a rival is within 160 points:

| | Over the record player | Added time a move, busy cores |
|---|---:|---:|
| Three ahead | +4.9 ± 1.0 | 8 ms, on every move |
| Four ahead | +6.8 ± 1.0 | 63 ms, asked on 65% of moves |
| **Four less three, paired** | **+2.0 ± 0.6** | |

The two leads aren't settled at this size (ten positions hold 63% and 55% of the variance), but their difference is (45%). It isn't worth racing: 1,024 races asked within 40 points would take about 70 core-hours. [As printed](results/deeper-look-10000-four.txt).

**At the record player's own time, +2.4 ± 0.5 of it is left,** on 200,000 positions that had no part in choosing the setting; always looking three ahead gives +4.9 ± 0.6 on them. It needed +2. The time comes from two savings:

- A landing more than 250 points behind by the network alone isn't searched, except on the 2% of boards that stand to lose 0.8 of a Tetris or more. Without that exception, skipping is costly by forecast.
- Three ahead is asked only when a rival is within 13 points.

[The setting was picked](PLAN.md#the-deeper-look-at-the-records-own-time-fixed-24-december-2058-utc-before-any-forecast-or-playout-for-it) from eight on the other 200,000 positions, where they gave +2.5 to +3.6. On a quiet core it takes 0.97 times the record player's time. [Its races](#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces) on fresh blocks gave 2.6 ± 0.4. [Files](results/deeper-look-own-time).

[As printed](results/deeper-look-10000.txt), [every changed choice](results/deeper-look-10000.csv.gz), [`tools/deeperlook.sh`](tools/deeperlook.sh), [`tools/deeperlook.py`](tools/deeperlook.py).

### A 340-piece player with time to think: a look four ahead does nearly all of it

**On close calls, looking four pieces ahead and then playing the landings out 128 times would make 0.203 ± 0.022 more Tetrises a race than today's record player. The [rule](PLAN.md#the-strongest-340-piece-player-with-time-to-think-fixed-24-december-before-any-of-its-positions-was-played) asked for 0.23, so there was no race. The look alone, with no playouts, gives 0.183 ± 0.021 of it,** for something like a twentieth of a second a move. These are estimates from positions, not races.

4,092 fresh close calls from 391 races of the record player's own, 84 a race. Rivals are up to 120 points behind two ahead, if three ahead leaves them within 35. An independent judge plays every landing on 64 times on other pieces. The figures are the mean of its values after 10 and after 30 pieces, with weights fitted on other races.

| Way of choosing | Tetrises a race over the record player | Choices changed, a race | Less the judged one |
|---|---:|---:|---:|
| **Looks three and four ahead, 128 playouts of 10 pieces** (judged) | **+0.203 ± 0.022** | 16.9 | |
| the same, 16 playouts | +0.193 ± 0.020 | 14.2 | −0.009 ± 0.012 |
| **the looks alone, weighted** | **+0.183 ± 0.021** | 13.0 | −0.020 ± 0.013 |
| the four-ahead look as it is | +0.149 ± 0.018 | 9.0 | −0.054 ± 0.015 |
| three ahead, 128 playouts | +0.188 ± 0.021 | 15.8 | −0.015 ± 0.009 |
| three ahead alone, weighted | +0.104 ± 0.018 | 6.3 | −0.099 ± 0.019 |
| [the old way](#playing-close-calls-out-while-it-plays), 128 playouts | +0.087 ± 0.017 | 14.7 | −0.116 ± 0.017 |

- **Playouts and depth find the same mistakes.** Either gets about 0.19 on its own, and both together little more.
- **More playouts hardly help after a look:** 16 do as well as 128, within the errors.
- **Probably better than more time for the ordinary search,** by [0.106 ± 0.037 in races at equal time](#one-curve-of-tetrises-against-time-at-340-pieces-past-1-ms-more-time-buys-little). I first wrote here that it was better before that had been tested.
- **The "weighted" value** isn't just the deepest one. It's 1.9 times the four-ahead gap less 1.3 times the three-ahead one, so it carries on in the direction the values were moving.
- **The first try was a lesson in picking.** Settings chosen on one half of 2,336 calls made +0.27 to +0.31 there and +0.18 to +0.19 on the other half. Those figures also counted 143 close calls a race, an old figure, where there were 127, so they're about a tenth too high.
- **Who plays on matters.** Greedy play costs 19 times less than the label player at .01 but explains about a quarter as much of what the judge says. The label player at .03 explains as much as at .01, for 2.6 times less work.
- **Limits.** Gains are of one change at a time, added up. The judge is the same network, so mistakes it shares with the player are missed. The old way was at a disadvantage here, as the calls were picked by the three-ahead look; on the first set it made about +0.15 ± 0.04.

As printed: [second try](results/think/second.txt), [first try's held-out half](results/think/first-held-out.txt). Positions: `turbo3/think-positions.tar.xz` in the store. [`src/thinkbank.c`](src/thinkbank.c), [`tools/think_second.py`](tools/think_second.py). [`src/thinkrace.c`](src/thinkrace.c) plays the first try's kind of player; without its thinking it repeats the record player's races exactly.

### The look four ahead, raced: 0.174 ± 0.039 more Tetrises, at about 64 times the time

**Looking four pieces ahead at close calls makes 0.174 ± 0.039 more Tetrises a race than today's record player on the same 1,024 races, with the luck of the pieces taken out. The [plan](PLAN.md#the-look-alone-raced-fixed-24-december-1657-utc-before-any-of-its-races-approved-by-the-coordinator-at-1647) asked for 0.15 and over three errors, so it passes.** It's the record with time to think, not a better player at the same time: 90 ms a move here against 1.4.

| Blocks 896–899, played and read once | With the look | Record player | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **24.612 ± 0.029** | 24.443 ± 0.033 | **+0.174 ± 0.039** |
| Tetrises, plain | 24.704 ± 0.101 | 24.433 ± 0.110 | +0.271 ± 0.115 |
| Tetris rate | 77.3% | 76.6% | |
| NES score, of the most | 75.98 ± 0.27% | 75.30 ± 0.30% | +0.68 ± 0.32 |
| Topped out | 16.9% | 18.5% | −1.6 ± 1.5 |
| Time a move in the races | 89.9 ms | 1.40 ms | 64 times |

- **The tuning's estimate held:** +0.183 ± 0.021 from positions, +0.174 in races. It was only just over the 0.15 mark, so the true gain could well be under it. That there's a gain is clear, at 4.5 errors.
- **Every block agrees:** +0.12, +0.25, +0.14 and +0.19, each ± 0.07 to 0.08.
- **Plain, it had the better luck,** so expect about the smaller figure.
- **It thinks rarely.** A race has 85 close calls of 340 moves, and the look changes 13 of them.
- **The times are from four races at once on this machine,** where the record player took 1.4 ms and not its usual 0.8. On a quiet core I'd estimated 57 ms for the look. The ratio is what to trust.

- **It's probably a better use of the time than ordinary search,** by 0.106 ± 0.037 on [these same races](#one-curve-of-tetrises-against-time-at-340-pieces-past-1-ms-more-time-buys-little).

**The cheaper look isn't worth racing.** Looking only three ahead makes about +0.10 on the stored positions (0.104 ± 0.018 with weights fitted on other races), at 14 to 15 ms a move against 0.9 to 1.0 for the record player timed beside it. Ordinary search has made +0.095 ± 0.017 at 2.4 ms and +0.123 ± 0.025 at 5.7. Trying fewer rivals, those within 35 points two ahead, brings it to about 8.5 ms but the estimate to +0.065. Timed on 16 races of block 60, one at a time. `LOOK` with a third number of 0 plays it.

To run it: [`tools/lookrace.sh`](tools/lookrace.sh), which builds [`src/lookrace.c`](src/lookrace.c) and sets `LOOK`. [As printed](results/think/race896.txt), [every race](results/think/race896).

### One curve of Tetrises against time at 340 pieces: past 1 ms, more time buys little

**Ordinary search gains at most about 0.1 Tetrises a race from 5 to 60 times today's time, and seems to stop there. Looking four pieces ahead at close calls is probably the better use of that time: 0.106 ± 0.037 more than ordinary search at about the same time, 2.9 standard errors.** The [plan](PLAN.md#one-curve-of-tetrises-against-time-at-340-pieces-and-is-the-look-a-better-use-of-time-than-plain-search-fixed-24-december-before-any-of-its-races-asked-for-by-the-coordinator-at-1927-utc-who-gave-blocks-896899-again-for-it) asked for over three to say it plainly.

| ms a move | Player | Tetrises, luck out | Less the usual setting | Tetris rate | NES score, % of max | Topped out |
|---:|---|---:|---:|---:|---:|---:|
| 0.043 | [taught to play fast](#the-fast-player-confirmed) | 23.55 ± 0.03 | −0.874 ± 0.045 | 74.6% | 73.5 | 19.2% |
| 0.099 | taught to play fast | 24.02 ± 0.03 | −0.429 ± 0.043 | 75.2% | 74.1 | 17.7% |
| 0.22 | record player | 24.23 ± 0.03 | −0.206 ± 0.041 | 75.9% | 75.1 | 16.0% |
| 0.42 | record player | 24.34 ± 0.03 | −0.101 ± 0.039 | 76.4% | 75.4 | 16.9% |
| **1.03** | **record player, usual setting** | **24.44 ± 0.03** | | 76.6% | 75.3 | 18.5% |
| 2.4 | record player | 24.39 ± 0.03 | −0.044 ± 0.032 | 76.5% | 75.3 | 17.5% |
| 5.5 | record player | 24.50 ± 0.03 | +0.054 ± 0.035 | 76.8% | 75.5 | 18.9% |
| 20 | record player | 24.54 ± 0.03 | +0.096 ± 0.035 | 76.7% | 75.5 | 17.3% |
| 64 | record player | 24.51 ± 0.03 | +0.067 ± 0.035 | 76.7% | 75.5 | 17.3% |
| **68** | **[record player, looks four ahead](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time)** | **24.61 ± 0.03** | **+0.174 ± 0.039** | **77.3%** | 76.0 | 16.9% |

1,024 races on blocks 896–899, the same for every row.

- **Times:** 16 races of block 60, one job at a time, all players in turns on my machine. The usual setting took 1.03 ms here, where 0.80 is quoted elsewhere, from another machine. The look had 6% more time than ordinary search; in the races, four at once, it had 6% less.
- **Ordinary search is level from 5.5 ms on,** within the errors. The dip at 2.4 ms is 1.4 errors, so nothing.
- **Why the look may do better:** ordinary search never goes past three pieces ahead, whatever its price. The look goes to four. That fits, but wasn't tested.
- **Limits.** Ordinary search at 64 ms is one setting, picked by time alone; another might do better. The look's weights were fitted beforehand on other races. Reusing its blocks gives the two no edge over each other, but the look's own +0.174 is the same races counted again, not new evidence.

[Every race](results/time-curve/races), [the table](results/time-curve/curve.csv), [each timing](results/time-curve/times.csv). [`tools/timecurve.sh`](tools/timecurve.sh), [`timecurve_times.py`](tools/timecurve_times.py), [`timecurve.py`](tools/timecurve.py), [`timecurve_plot.py`](tools/timecurve_plot.py).

### A cheap look four ahead: most of the gain at an eighth of the time, but short of the rule

**A look four ahead at 8.35 ms a move adds an estimated 0.149 ± 0.009 Tetrises a race, against 0.078 ± 0.007 for ordinary search given the same time. Its lead, 0.071 ± 0.008, is real but under the 0.08 the [plan](PLAN.md#a-cheap-look-four-ahead-fixed-25-december-0020-utc-after-timing-cheaper-looks-and-comparing-them-with-the-full-one-and-before-any-was-judged-asked-by-the-coordinator) asks for, so neither cheap look passes.** The coordinator then decided to race the first anyway, [and it won](#the-best-player-at-about-8-ms-a-move-the-cheap-look-raced). These are estimates from positions, not races.

On 512 fresh races, every choice that differs from the record player's was played on beside it 32 times, luck out:

| ms a move | Look four ahead | Ordinary search, same time | Lead (0.08 needed) | Look, less what ordinary search has made in races (0.08 needed) |
|---:|---:|---:|---:|---:|
| 8.35 | **+0.149 ± 0.009** | +0.078 ± 0.007 | **+0.071 ± 0.008**, 9.4 errors | about +0.08, a hair under (+0.07 read by eye) |
| 5.58 | +0.123 ± 0.009 | +0.073 ± 0.007 | +0.049 ± 0.007, 7.1 errors | about +0.06 |
| about 3 | dropped when picking: +0.075 ± 0.015 on stored calls | | | |

- **The miss is on size, not certainty.** The true lead at 8.35 ms could be 0.08; a race of 1,024 has an error near 0.04, so it couldn't tell 0.07 from 0.08, and would show 0.07 at under two errors.
- **For scale:** the full look made +0.174 ± 0.039 [in races](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) at 68 ms, and +0.183 on stored calls.
- **The judge agrees with races for ordinary search:** +0.078 here at 8.35 ms, about +0.07 on [the curve](#one-curve-of-tetrises-against-time-at-340-pieces-past-1-ms-more-time-buys-little).
- **Picking flattered the looks a little:** they read +0.161 and +0.131 on the calls that chose them.
- **What makes it cheap:** a quick look three ahead first, which drops hopeless landings; then one reply at the last pieces instead of three, and a narrower share of the pruner's odds there.
- **Steady:** the values after 10 and 30 pieces agree within 0.01, and the ten largest moves hold 9% of the squares for the looks, 21% for ordinary search.
- **Limits:** the judge is the same network, and gains are of one change at a time, added up. Times are one job on a quiet machine; in the judging, four at once, the pairs took 9.4 against 8.8 ms and 6.2 against 6.3, so the look at 8.35 had about 6% more there.

Results: [`results/cheap-look/`](results/cheap-look/judged.txt). Programs: [`src/farbank.c`](src/farbank.c), [`src/farlook.h`](src/farlook.h), [`tools/cheaplook.sh`](tools/cheaplook.sh), [`tools/cheapjudge.py`](tools/cheapjudge.py).

### The best player at about 8 ms a move: the cheap look, raced

**The cheap look leads ordinary search in the same time by 0.066 ± 0.018 Tetrises a race, 3.6 standard errors, luck out. That's over the three asked for, so it's the best player at about 8 ms a move.** It makes 0.149 ± 0.019 more than the record player, for about nine times its time. [Plan](PLAN.md#the-best-player-at-about-8-ms-a-move-the-cheap-look-raced-after-all-fixed-25-december-0158-utc-before-any-of-its-races-and-before-the-ordinary-settings-below-were-scored).

**This race was the coordinator's decision after the look had missed its bar.** On positions it led by [0.071, where 0.08 was asked for](#a-cheap-look-four-ahead-most-of-the-gain-at-an-eighth-of-the-time-but-short-of-the-rule). The races are fresh and their rule was fixed beforehand.

| Player | ms a move, alone | Tetrises, luck out | Less the record player | Plain | Tetris rate | NES score, % of max | Topped out |
|---|---:|---:|---:|---:|---:|---:|---:|
| **Cheap look** | 9.38 | **24.593 ± 0.015** | **+0.149 ± 0.019** | 24.55 ± 0.05 | 76.9% | 75.6 | 18.0% |
| Ordinary search, same time | 9.53 | 24.524 ± 0.015 | +0.083 ± 0.017 | 24.52 ± 0.05 | 76.7% | 75.5 | 19.1% |
| Record player | about 1.05 | 24.436 ± 0.014 | | 24.53 ± 0.05 | 76.8% | 75.6 | 16.8% |

4,096 races on blocks 964–979, the same for all three, played once and read once.

- **Without taking luck out, nothing shows:** the look is +0.021 ± 0.055 on ordinary search and +0.012 ± 0.056 on the record. The record player happened to be dealt kinder pieces for its boards, 124 ± 62 points a race where the average is nought by design, and the look 61 ± 63 worse than average. That's a gap of 2.6 errors, so rare, but in the [full look's race](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) it leaned the other way. The test fixed beforehand is with luck out.
- **NES score doesn't tell them apart:** +0.05 ± 0.15 points of the maximum on ordinary search, +0.01 ± 0.16 on the record.
- **The estimates from positions held:** +0.149 said and +0.149 found for the look, +0.079 and +0.083 for ordinary search, and 0.071 and 0.066 for the lead.
- **Same time:** ordinary search took 1.0% more than the look before the races and 3.3% more after, by medians of three and four turns; 1.5% over all seven. The second is just over the 3% the plan allows, but the extra time was ordinary search's, so it can't explain the look's lead. In the races, four at once, it took 13% more.
- **Ordinary search had its best setting of four** (.9, .95, .98 kept, and six replies), [level with each other](results/look8/pick.txt).
- **About 8 ms is 9.4 here:** whole races on my machine at its speed that day. On stored positions the look took 8.35.
- **Next to the full look:** that made +0.174 ± 0.039 at 68 ms on other races, so the two can't be told apart, and this one takes about a seventh of the time.
- **In both halves of the blocks** it leads ordinary search, +0.040 ± 0.025 and +0.093 ± 0.027.

To run it: [`tools/look8.env`](tools/look8.env). [Results and every race](results/look8/race.txt). [`tools/look8race.sh`](tools/look8race.sh), [`tools/look8race.py`](tools/look8race.py), [`tools/look8pick.sh`](tools/look8pick.sh).

### Can a network learn what the playouts know? A sixth of it, and slowly

**Taught by all 781,118 labelled positions, a network's changed choices capture about a sixth of what a perfect learner would gain: 0.06 of 0.36 Tetrises a race. Doubling the labels adds about 0.014, and nearly twice the weights adds nothing.** So more labels do help, but by under half of what the [plan](PLAN.md#can-a-network-learn-what-the-playouts-know-fixed-23-december-2105-utc-before-any-of-its-fits) asked for to be worth proposing. No races were played.

Every fit starts from `tetris-only-1-leaffit-1`, which had seen no playouts, and gets an eighth, a quarter, half or all of the labels, two seeds each. All of them at the record's size is how the best player was made. Then each network's search chooses again at 15,367 positions with a rival from 1,325 other races, where every landing has 64 playouts. What its changed choices gain there is in Tetrises a race.

| Labelled positions | 51,898 weights | Seeds | Share of a perfect learner | 98,274 weights | Seeds | Share | Larger less smaller |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 97,831 | +0.027 ± 0.012 | .023, .032 | 8% | +0.021 ± 0.012 | .020, .022 | 6% | −0.007 ± 0.006 |
| 195,647 | +0.032 ± 0.011 | .028, .035 | 9% | +0.027 ± 0.011 | .027, .028 | 8% | −0.004 ± 0.005 |
| 390,934 | +0.047 ± 0.012 | .048, .046 | 13% | +0.051 ± 0.012 | .058, .044 | 14% | +0.004 ± 0.005 |
| **781,118** | **+0.060 ± 0.012** | .055, .064 | **16%** | **+0.060 ± 0.012** | .058, .061 | **17%** | **+0.000 ± 0.005** |

- **100% is a perfect learner,** who knows each landing's true mean without the playouts' noise: 0.361 ± 0.042 Tetrises a race over the start. Choosing by half the playouts and valuing by the other half is measured, 0.147 ± 0.017. A model of the search's errors makes a perfect learner 2.5 times that. The shares carry this error too, about an eighth of themselves.
- **Labels: still rising, slowly.** The mean of the last two doublings is +0.014 ± 0.004, which passes the rule for "more labels help". The last one alone is +0.012 ± 0.006. The plan asked for 0.03 a doubling before proposing any. A line through the four points gives 0.10 (0.06 to 0.14), 28%, at 16 times the labels. That's 0.04 more than now for 15 times what the present labels cost, about 300 core-hours, or 170 with the faster build. I don't propose it.
- **Size isn't what's missing,** at least for a network widened from a trained one. [Teaching the best player's own copy](#a-larger-network-with-the-same-labels-no-gain) said the same on other races.
- **These errors are for the positions only,** which all the networks share. Two seeds say little about the spread between fits.
- **What this can't tell.** It's one kind of label, 6 playouts a landing, and one way of teaching. The positions are from Tetris-only 1's races, and the best player was compared with others on some of them. Fewer labels also meant fewer steps.

**What's left over the best player** is 0.31 ± 0.04 Tetrises a race for a perfect learner. It's mostly in few positions, though the shares have wide errors, and the groups overlap and were looked at without a rule.

| Positions | Share of positions | Gain at each, points | Share of all the gain |
|---|---:|---:|---:|
| Two or more holes already | 8.8% | +4.52 ± 0.92 | 42 ± 7% |
| No holes | 82.6% | +0.60 ± 0.12 | 53 ± 7% |
| Landings differ on filling the right column | 4.1% | +5.10 ± 1.55 | 22 ± 6% |
| A rival makes a hole and the choice doesn't | 14.1% | +1.76 ± 0.44 | 26 ± 6% |
| The choice makes a hole and a rival doesn't | 5.0% | +2.55 ± 0.96 | 13 ± 5% |
| Stack 7 to 12 high | 65.5% | +1.22 ± 0.17 | 84 ± 7% |
| Rival within 5 points | 10.4% | +3.22 ± 0.56 | 35 ± 6% |
| Rival within 20 points | 36.4% | +1.90 ± 0.30 | 73 ± 7% |

- **Boards with holes, and whether to cover or fill the well, are where it judges worst.** The piece and the pieces left show no clear pattern.
- **Three examples,** from four picked at random among 107 clear cases. The number is how many points better the playouts' choice does. The cases were chosen on those same playouts, so that's flattered. The bottom rows, alike in all three boards, are left out.

```
piece J, 138 left: playouts +101       piece L, 136 left: playouts +229       piece S, 17 left: playouts +113
before      search      playouts       before      search      playouts        before      search      playouts
......#...  ....###...  ....#.#...     ...#......  ...#......  ...#..#...      ..........  ....##....  ..........
.....###..  ....####..  ....####..     ...###....  ...###....  ...####...      ..........  ...##.....  ..........
.....####.  ....#####.  ...######.     ...###....  ...###....  ...#####..      ...##.....  ...##.....  ..........
#..######.  #..######.  #..######.     ...#####..  ...#####..  ...#####..      ...##.....  ...##.....  ...##.....
#########.  #########.  #########.     ...#####..  ...#####..  ...#####..      ...##.#...  ...##.#...  ...##.....
#########.  #########.  #########.     ..######..  ..######..  ..######..      ..#####...  ..#####...  ...##.#...
                                       ..######..  ..######..  ..######..      .####.....  .####.....  ..#####...
                                       ..######..  ..########  ..######..      #######...  #######...  .####.....
                                       .########.  .#########  .########.      ########..  ########..  #######...
                                       .########.  .#########  .########.      ########..  ########..  ########..
                                       #########.  #########.  #########.      #######...  #######...  #########.
```

**A correction.** The plan put a perfect learner at 0.44 over the best player. That was over Tetris-only 1: the search values stored with the held-out positions are its own, and I took them for the best player's. Over the best player it's 0.31. The plan's rules didn't use the number.

[Every held-out landing, with all 17 networks' values](results/playouts/learnable.csv.gz) · [everything printed](results/playouts/learnable.txt) · made by [`learn.sh`](tools/learn.sh), read by [`learnable.py`](tools/learnable.py) and [`learn_groups.py`](tools/learn_groups.py)

### Twice the playout labels: less error, the same choices

**With 1,561,825 labelled positions instead of 781,118, the record network's search is wrong by 2% less at held-out positions, but its choices are no better: −0.007 ± 0.006 Tetrises a race.** The [plan's](PLAN.md#twice-the-playout-labels-fixed-24-december-0751-utc-before-the-new-labels-are-finished-or-any-fit) test was the error, so by its rule more labels still help. They don't earn a race, which asked for +0.03. None was played.

The start, the recipe and the number of times each position is seen are the record's own. The 15,367 held-out positions are the ones above.

| Labelled positions | Error left | Seeds | Tetrises a race over the start, by playouts | Seeds |
|---:|---:|---:|---:|---:|
| 781,118 (the record network and its second seed) | 715 | 715, 714 | +0.060 ± 0.012 | .055, .064 |
| 1,561,825 | 699 | 699, 700 | +0.052 ± 0.012 | .052, .053 |
| **Difference** | **−14.7 ± 4.9** | | **−0.007 ± 0.006** | |

- **The error fell about as expected,** to 699 where the curve said 695.
- **The choices didn't follow.** Doublings before this one added 0.014 ± 0.004 each. The error is in the gaps between a position's landings, after the search, so it isn't something they all share. But it counts every gap, and most of those don't decide anything.
- **The errors are for the positions only.** Two fits each say little about the spread between fits, and −0.007 isn't clear of zero.
- **I wouldn't double again** for this network and recipe. The new half took two machines about two and a half hours, and the next would take twice that.

**What's left: a perfect chooser would make 0.306 ± 0.043 Tetrises a race more than the record network, and twice the labels take none of it** (−0.003 ± 0.006). Of that, 0.11 ± 0.015 is measured, by choosing on half the playouts and scoring on the other half. The rest is a model's allowance for their noise. Two limits:

- **Only the landings that were played out count,** at most four a position.
- **They're valued by playouts of 10 pieces,** with the network's value for what follows.

So the choices could still be better, but more labels aren't the way there. [Teaching the choice itself](#teaching-the-choice-not-the-gap-no-better) did worse, more weights and other readings of the board added nothing, and [one changed cell](#is-the-rest-learnable-its-real-whoever-plays-on-but-one-cell-changes-it) leaves about a third of what's missing. The coordinator closed label teaching for this network at 340 pieces on 24 December.

[Every held-out landing, with all five networks' values](results/playouts/more-labels.csv.gz) · everything printed, [over the start](results/playouts/more-labels.txt) and [over the record network](results/playouts/more-labels-over-record.txt) · networks [`-twice-1`](models/playouts/tetris-only-1-leaffit-then-playouts-twice-1.bin), [`-twice-2`](models/playouts/tetris-only-1-leaffit-then-playouts-twice-2.bin) · made by [`more_labels.sh`](tools/more_labels.sh), read by [`learnable.py`](tools/learnable.py)

### Other ways of reading the board learn no more from the playouts

**A network given hand-made numbers about holes, or every cell of the board as it is, learns no more from the same 781,118 labels than one without them.** All four fits are level with the control or slightly behind it. No races were played, and by the [plan](PLAN.md#is-it-what-the-network-can-see-fixed-24-december-0135-utc-before-any-of-its-fits-but-tests-of-up-to-200-steps) nothing here is worth pricing.

The test [above](#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly) left this open: both of its sizes read the board through 4×3 windows. Each reading here was added to the same start so that it played the same at first, then taught in the same way. Tetrises a race over the start, on 15,367 held-out positions, two seeds averaged:

| Added | Gain over the start | Less the control | Boards with two or more holes, less the control |
|---|---:|---:|---:|
| nothing (control) | 0.060 ± 0.012 | | |
| 88 numbers about holes | 0.055 ± 0.012 | −0.004 ± 0.006 | +0.003 ± 0.003 |
| the same, new weights learning ten times faster | 0.059 ± 0.012 | 0.000 ± 0.006 | +0.003 ± 0.004 |
| all 200 cells | 0.052 ± 0.012 | −0.008 ± 0.005 | 0.000 ± 0.003 |
| the same, ten times faster | 0.051 ± 0.012 | −0.009 ± 0.005 | −0.002 ± 0.003 |
| *a perfect learner* | *0.361 ± 0.042* | | |

- **The new weights did learn.** Those that began at 0 all moved, and with the faster rate the added weights grew by about 1.7 to 1.9 times. What they learned didn't lead to better choices.
- **How much could be hidden:** a lead of 0.03, the least worth pricing, is about 5 standard errors or more above all four.
- **What it doesn't show:** the readings were added to a trained network. One trained with them from the beginning might use them better. The third reading, larger patterns, was dropped unrun, as planned if neither of these helped.
- **So far,** more weights and other readings add nothing, and twice the labels adds 0.014. What's left untried here is labels only on boards with holes. More labels of every kind have barely helped there: from an eighth of them to all, the gain on those boards went from 0.005 to 0.008 ± 0.006, of a possible 0.101.

[Every held-out landing, with each network's value](results/playouts/sees.csv.gz) · [everything printed](results/playouts/sees.txt) · made by [`sees.sh`](tools/sees.sh), read by [`learnable.py`](tools/learnable.py)

### Counting boards with holes for more: worse everywhere

**When positions with two or more holes count 8 times as much as the others, the network learns less from the same labels: 0.017 ± 0.012 Tetrises a race over the start, against 0.060 ± 0.012. It's no better on the boards with holes either.** So [by the rule](PLAN.md#do-boards-with-holes-learn-more-if-they-count-for-more-fixed-24-december-0400-utc-before-its-fits) no labels will be made only on such boards, and the subject is closed. No races were played.

Same start, 781,118 labels, recipe and steps as the best player's network, which is the control with its second seed. 71,787 of the positions have two or more holes. Two seeds averaged, less the control:

| Held-out positions | Gain, Tetrises a race | Error left in the search's gaps |
|---|---:|---:|
| all 15,367 | −0.042 ± 0.008 | +8.9 ± 0.7% |
| the 1,359 with two or more holes | −0.007 ± 0.004 | +2.2 ± 1.5% |

- **A likely reason, not tested:** each label is mostly luck, from only 6 playouts, and a network evens that out over many boards. Counting a tenth of them 8 times leaves fewer to even it out over. Boards outside the labels moved more too, by 79 points against 56 in the readings above.
- **What it doesn't show:** new labels on such boards aren't the same as counting the old ones more. But nothing here suggests they would pay for themselves.

[Every held-out landing, with these two networks' values beside those above](results/playouts/sees.csv.gz) · [everything printed](results/playouts/holed.txt) · [`holed.sh`](tools/holed.sh)

### Is the rest learnable? It's real, whoever plays on, but one cell changes it

**What playouts know and the best network doesn't isn't noise, and isn't a habit of the player that plays on: another player's playouts find the same, 0.97 ± 0.05 shared. But change one or two cells of the surface and only about a third of it is left.** By the [rule](PLAN.md#is-the-rest-learnable-fixed-24-december-0504-utc-before-any-of-its-shares-were-seen) that's jagged: each label says little about any board but its own. No fits, no races.

2,000 held-out positions, each played out again in five ways on new deals, 64 playouts of 10 pieces a landing. The leftover is a rival landing's playout gap to the player's choice, less what the best player's network makes of that board. Shared is a correlation with the playouts' noise taken out, so 1 is all of it:

| Played out again | Leftover shared | The search's own gap shared | Leftover shared, where the search moves its gap by less than 10 points | Rival landings there |
|---|---:|---:|---:|---:|
| the same board (the ceiling) | 0.94 ± 0.06 | 1 | 0.94 ± 0.06 | 2,835 |
| the same board, another player | 0.97 ± 0.05 | 1 | 0.97 ± 0.05 | 2,835 |
| 4 fewer pieces left | 1.00 ± 0.04 | 0.99 | 1.02 ± 0.04 | 2,755 |
| one cell more or less | 0.39 ± 0.06 | 0.26 ± 0.02 | 0.48 ± 0.13 | 560 |
| one cell more and one less | 0.29 ± 0.05 | 0.16 ± 0.02 | 0.28 ± 0.14 | 327 |

The mean of the last two decides: 0.38 ± 0.10 where the search moves little, against a limit of 0.5. The 95% range is 0.19 to 0.56, so it's likely but not certain to be under the limit.

- **The label player isn't the problem.** The other player was trained from random weights and never taught by the first, yet it finds the same leftovers. Both search equally little, with the same pruner and table, so a much stronger player isn't tested, but nothing here suggests that its labels would say something else.
- **One cell is a big change in this game.** It moves the search's own gap between two landings by 34 points (median), about as much as a whole gap. The playouts' own gap is just as local, 0.23 shared after one cell. So the leftover isn't more jagged than the game: networks do learn values this local, but from far more boards in self-play than these labels have.
- **So this doesn't show that no network could hold it.** It shows why labels teach so slowly. Each is mostly luck, which has to be evened out over neighbouring boards, and neighbours share little. It fits what was found above: 0.014 more for twice the labels, and nothing for more weights or other readings.
- **What the best player did learn from playouts is smoother** than what's left: 0.85 and 0.70 shared on the boards the search thinks alike.
- **Weak points:** the changed boards are made by hand, and the network errs more on them (its leftovers vary 1.8 and 2.3 times as much), so some are boards it rarely sees. 275 of 2,275 positions looked at had fewer than 20 pieces left or no cell that could be changed.

[Every landing in all six sets](results/playouts/alike.csv.gz) · [everything printed](results/playouts/alike.txt) · made by [`alike.sh`](tools/alike.sh), read by [`alike.py`](tools/alike.py)

### Do bigger networks from self-play hold more of what playouts know? Not shown at the record's size

**Networks of 5.5 times the weights leave 25 ± 26 less error than normal ones, too little to tell from nothing and about half of what the [rule](PLAN.md#do-bigger-networks-from-self-play-hold-more-of-what-playouts-know-fixed-24-december-0522-utc-before-any-networks-figures) asked for. So no plan for training a bigger network follows from this.** From 32,809 to 92,497 weights the choices are clearly better, but the error isn't clearly lower, so that misses the rule too. No training, no races, about 5 core-minutes.

Every network searched the same 15,367 held-out positions two pieces ahead, whatever time that takes. *Error left* is the variance of what its search misses of the playouts' gaps, points squared; ± 31 to 36 on each, mostly shared. *Worth* is what its choices make by the playouts, less the best player's, Tetrises a race. All trained for Tetrises only in the end, right wells:

| Network | Weights | Networks | Error left | Worth |
|---|---:|---:|---:|---:|
| the best player and its twin | 51,898 | 2 | 715 | 0 |
| the one it started from | 51,898 | 1 | 811 | −0.055 ± 0.034 |
| Tetris-only 1 and 2, before that | 51,898 | 2 | 946 | −0.130 ± 0.027 |
| **5 times networks,** 26,800 updates for NES score, then 5,000 for Tetrises | 287,170 | 2 | **1,086** | −0.228 ± 0.028 |
| **normal, simple recipe,** 51,800 updates | 51,898 | 4 | **1,111** | −0.263 ± 0.023 |
| rows only, 105,600 updates | 32,809 | 4 | 1,160 | −0.312 ± 0.024 |
| normal, simple recipe, 27,800 | 51,898 | 4 | 1,167 | −0.330 ± 0.024 |
| **rows only, larger,** 27,800 | 92,497 | 3 | **1,185** | −0.287 ± 0.026 |
| rows only, 79,200 | 32,809 | 4 | 1,195 | −0.329 ± 0.024 |
| rows only, 52,800 | 32,809 | 4 | 1,195 | −0.358 ± 0.025 |
| **rows only,** 27,800 | 32,809 | 4 | **1,227** | −0.423 ± 0.026 |

| The two comparisons that decide | Error left | Worth |
|---|---:|---:|
| A. 5 times less normal at 51,800 | −25 ± 26 | +0.035 ± 0.030 |
| B. 92,497 less 32,809, same recipe and updates | −42 ± 22 | +0.136 ± 0.027 |

- **More training does as much as more weights.** At about equal core-hours the 92,497 leads the 32,809 (79,200 updates) by 0.042 ± 0.027. [Races](RECIPE.md) at equal time gave 0.032 ± 0.038.
- **What a network was taught matters more than its size here.** Tetris-only 1 and 2 are normal-sized, were taught by the 5 times pair and then had as much self-play as the normal ones above. They leave 164 ± 26 less error than those. No bigger network has been through the best player's steps, so whether size would pay after them isn't answered.
- **It could have missed something.** The rule needed about 65 in A to be sure, as networks of a kind differ by 28 and there are only two of 5 times. A difference of 30 or 40 wouldn't have been seen.
- **Relatives are flattered, a little.** The player that played the positions out was taught by the 5 times pair. On 2,000 positions also played out by [an unrelated one](#is-the-rest-learnable-its-real-whoever-plays-on-but-one-cell-changes-it), the order of the networks is nearly the same, but the 5 times networks' lead in worth goes from +0.054 to −0.004, each ± 0.054.
- **Not a fine ruler.** Self-play that chooses its moves by search beat ordinary self-play by [0.086 ± 0.018 in races](#self-play-that-learns-the-searching-players-values). Here it's 0.022 ± 0.033 behind. That check was made after the figures above. So this sorts big differences in a minute a set, and doesn't replace races.

[Every held-out landing, with each network's value](results/playouts/yardstick.csv.gz) · [everything printed, with the unrelated player](results/playouts/yardstick.txt) · [`yardstick.sh`](tools/yardstick.sh), [`yardstick.py`](tools/yardstick.py)

### Do many networks together know what one doesn't? Hardly: 0.02 of the 0.31

**The best weighted mixture of all 63 networks we've scored on the held-out positions chooses 0.022 ± 0.009 Tetrises a race better than the record network. A perfect chooser would be 0.31 better.** By the [rule](PLAN.md#do-many-networks-together-know-what-one-doesnt-fixed-24-december-before-any-combination-was-scored), under 0.04, so no network will be taught by such a mixture. No play, no training.

The idea was a teacher without luck in its labels. Each network had already searched the same 15,367 positions two ahead. Weights were fitted to the playouts on four fifths of the races and scored on the rest, five times over.

| Mixture | Worth over the record network, Tetrises a race | Choices changed |
|---|---:|---:|
| The record and its twin, averaged | +0.005 ± 0.005 | 1.2% |
| All that were taught by playouts, and their start, averaged | +0.006 ± 0.005 | 1.7% |
| The same, fitted weights | −0.009 ± 0.007 | 2.5% |
| **All 63, fitted weights** (decides) | **+0.022 ± 0.009** | 4.8% |
| All 63, with other weights on boards with two or more holes | +0.015 ± 0.008 | 4.5% |

- **They share their blind spots.** The full mixture leaves 667 of the record's 715 points squared of error, 7% less. That's about what [doubling the labels twice](#twice-the-playout-labels-less-error-the-same-choices) might do.
- **On boards with holes it's no better:** +0.008 ± 0.006.
- **A check of the tool:** it gives the record's published 715, and the published −0.055 for the network before its playouts.
- **What it doesn't show:** all 63 come from our own few recipes, most from one family, and only plain weights were tried. A network of another kind might see something else.
- **Pieces left don't matter either.** Error left is 669 to 790 in every stretch from 21 to 340 pieces left, each ± 60 to 120, and 541 ± 54 in the last 20. So the record isn't worse at "340 left", which is what it's told for two thirds of a 1,000-piece race. (Looked at afterwards, without a rule.)

[As printed](results/playouts/mixture.txt) · [`mixture.py`](tools/mixture.py)

### Self-play after the playouts undoes part of what they taught

By Turbo8, 24 December, by [rules fixed before the runs](PLAN.md#does-self-play-that-searches-improve-todays-record-fixed-24-december-0529-utc-before-any-training-but-timing). Two runs of self-play that searches and two of plain self-play went on from the best player's network, at a third of the usual finishing rate. **Neither kind improves it. Plain self-play lost 0.053 ± 0.016 Tetrises a race in 12,000 updates, over half of its lead of 0.092 over Tetris-only 1.** Self-play that searches was level after 3,000 updates and behind after 6,000, where the rule stopped it.

| Self-play | Updates | Tetrises less the record's, luck out | Each run | Plain score | NES score | Topped out, points | Races each |
|---|---:|---:|---:|---:|---:|---:|---:|
| searches | 3,000 | +0.007 ± 0.024 | +0.002, +0.014 | | | | 2,048 |
| searches | 6,000 | −0.026 ± 0.024 | −0.031, −0.022 | −0.065 ± 0.076 | −60 ± 88 | +1.0 ± 0.9 | 2,048 |
| **plain** | **12,000** | **−0.053 ± 0.016** | −0.067, −0.039 | −0.060 ± 0.048 | −31 ± 55 | −0.8 ± 0.6 | 4,096 |

Means of two runs on the record's races, all with the record's search and about its network evaluations a move, counted over all these races: 953 and 969 for the searching runs against its 961, and 970 for the plain runs against its 965 (on blocks 0–7). The checks were on blocks 16–23, the plain runs on 0–15.

**On the 15,367 held-out positions both kinds lose about all of what the playouts taught:**

| Network | Error left | Worth over the record, Tetrises |
|---|---:|---:|
| the record | 715 ± 31 | 0 |
| searches, 3,000 updates | 789 | −0.041 ± 0.023 |
| searches, 6,000 | 818 | −0.060 ± 0.023 |
| plain, 3,000 | 792 | −0.049 ± 0.023 |
| plain, 12,000 | 812 | −0.061 ± 0.023 |
| the network before its playouts | 811 | −0.055 ± 0.031 |

- **Three quarters of the loss of error comes in the first 1,000 updates,** at .00003: the searching runs, averaged over 300 updates, leave 791 at 960. So it isn't slow wear: self-play's own pull on a weight is typically 1,350 times the playout labels'.
- **It doesn't fall below where it was before the playouts.** The error settles near 811 to 818, not near Tetris-only 1's 946. The search's opinion, taught before the playouts, seems to stay.
- **Worth agreed with the races here:** −0.061 ± 0.023 against −0.053 ± 0.016 for the plain runs.
- **Not shown:** that self-play that searches is worse than plain. It was stopped at half the updates and raced on other blocks.
- **Limits.** One starting network, one rate, two deals each. A lower rate would lose less, but there's no sign here of anything gained.

[Every race](results/playouts/self-play-after.csv.gz) · [every held-out landing](results/playouts/self-play-after-heldout.csv.gz) · [`after.sh`](tools/after.sh), [`afterread.py`](tools/afterread.py), [`yardstick.py`](tools/yardstick.py). Next: [the same with the labels kept in every batch](PLAN.md#self-play-that-keeps-the-playout-labels-fixed-24-december-0716-utc-before-any-training-but-timing).

### Self-play that keeps the playout labels: nothing lost, and little or nothing gained

By Turbo8, 24 December, by [rules fixed before the runs](PLAN.md#self-play-that-keeps-the-playout-labels-fixed-24-december-0716-utc-before-any-training-but-timing). Self-play [undoes what playouts taught](#self-play-after-the-playouts-undoes-part-of-what-they-taught). Here every small batch of it also takes 8 of the 781,118 labelled positions that taught the record network. **The lessons stay. But after 6,000 updates it leads the record by only 0.023 ± 0.014 Tetrises a race, short of the 0.05 and three errors set for a pass.**

| From the record network | Updates | Error left, held out | Tetrises less the record's, luck out | Each run | Plain | NES score | Topped out, points |
|---|---:|---:|---:|---:|---:|---:|---:|
| the record itself | 0 | 715 ± 31 | 0 | | | | |
| **self-play that keeps the labels** | 3,000 | 717 | +0.014 ± 0.020 | +0.004, +0.023 | +0.005 ± 0.062 | +10 ± 71 | −0.3 ± 0.9 |
| | **6,000** | **713** | **+0.023 ± 0.014** | +0.026, +0.021 | +0.041 ± 0.043 | +57 ± 50 | −0.8 ± 0.6 |
| the labels alone | 6,000 | 707 | +0.005 ± 0.012 | +0.005, +0.005 | −0.010 ± 0.038 | −3 ± 44 | −0.2 ± 0.6 |
| the same self-play, no labels | 6,000 | 818 | −0.026 ± 0.024 | −0.031, −0.022 | −0.065 ± 0.076 | −60 ± 88 | +1.0 ± 0.9 |

Means of two runs. At 6,000 it's 4,096 races a run on blocks 0–15, for the check at 3,000 and the runs without labels 2,048 on blocks 16–23. All with the record's search. Evaluations a move: 980 at 6,000, 976 at 3,000 and 977 for the labels alone, against the record's 965 on blocks 0–7 and 961 on 16–23.

- **Did self-play add anything?** Kept less labels alone is +0.018 ± 0.012. A small gain is possible, not shown.
- **The labels have to be made to count.** Self-play's pull on a weight is typically 1,350 times theirs. After 960 updates the error left was 799 with the labels weighted 300 times, 745 at 1,000, 720 at 3,000 and 715 at 10,000, against 786 and 796 without them. The rule took 3,000, the smallest at 725 or less.
- **Going over the same labels again gains nothing in races,** though the held-out error falls a little, from 715 to 707.
- **More labels are the surer way, but slow:** the error falls by about 20 for each doubling, which is worth 0.014 ± 0.004 Tetrises on held-out positions.
- **A slip, mended before the final races.** The first check at 3,000 gave +0.022 ± 0.020, but with 7% more evaluations a move than the record, as I had counted them on the last 32 races only. The figures above are from races played again at matched prices.
- **Limits.** One weight and one rate, two deals. The weight was chosen on the same held-out positions, one run a weight. 6,000 updates are few, so a longer run could still gain more.

[Every race](results/playouts/self-play-kept.csv.gz) · [every held-out landing](results/playouts/self-play-kept-heldout.csv.gz) · [`labels.h`](src/labels.h), [`keep.sh`](tools/keep.sh), [`keepread.sh`](tools/keepread.sh)

### Teaching the choice, not the gap: no better

**Letting close calls count for more doesn't make better choices, and paying for the choice itself makes worse ones.** A gap between two landings only matters when it has the wrong sign, so these fits spend their effort there. They differ from the best player's network (`tetris-only-1-leaffit-then-playouts-1.bin`) only in the loss: the same start, 781,118 positions and 21,303 steps, one seed each. Scored on 15,367 positions used before, against the mean of that network's two seeds:

| Loss | Error variance falls by | Worth of the changed choices, points a position | Less the best player's |
|---|---:|---:|---:|
| Every gap alike (the best player's, two seeds) | 24.3 and 24.3 ± 1.2% | +0.97 ± 0.11 | |
| Close calls count for more, 40 points wide | 24.3 ± 1.2% | +0.89 ± 0.11 | −0.08 ± 0.06 |
| 20 points wide | 22.7 ± 1.2% | +0.87 ± 0.12 | −0.09 ± 0.07 |
| 10 points wide | 20.3 ± 1.2% | +0.85 ± 0.11 | −0.12 ± 0.09 |
| Every gap alike, plus what a soft choice gives up (`CHOICE=8 HEAT=20`) | 21.5 ± 1.2% | +0.79 ± 0.13 | −0.18 ± 0.07 |

- **By the [rule fixed beforehand](PLAN.md#teach-the-choice-not-the-gap-fixed-23-december-1245-utc-before-any-full-size-fit) nothing was raced:** none was ahead.
- **Far gaps seem to teach something that close ones need.** The narrower the weighting, the lower both columns, though the steps between widths are within the noise. It also leans on fewer labels, so their noise counts for more.
- **Turbo3's smaller screen agrees on the soft choice** (110,000 positions, 3,000 steps, from Tetris-only 1). The old loss gives +0.30 ± 0.10. Adding the choice at (`CHOICE`, `HEAT`) = (2, 20), (4, 10), (8, 20) and (4, 50) gives +0.22, +0.24, +0.16 and −0.08, and the choice alone (4, 20) gives +0.04, each ± 0.10 to 0.12.
- **The options stay** in [`fitted/searchfit.c`](fitted/searchfit.c): `NEAR`, `CHOICE`, `HEAT` and `SQUARES`.

## Learning from a cohort

Andrew's idea: train several networks from scratch, combine their values into one teacher, fit one network to it, copy that back into several, continue self-play, and repeat while it improves. The hope is that networks stop being stuck in the first way of playing they find.

### Which way of combining plays best

**Four networks combined play 1.9 points of max better than their average member, without search, if each may look at a board either way round. A plain average loses 0.7 to 2.2,** because one of the four keeps its well on the other side. The four-hour cohort's teacher scores 68.5%, against 67.9% for its best member and 67.5% for the best student on the same races.

Greedy, blocks 0–7, 2,048 paired races each. The cohorts are the same four seeds after about one hour (8,200–8,600 updates) and about four (27,800). ± is race luck only; there is one cohort of each age.

| Four networks combined by | One hour, of max | over the mean member | Topped out | Four hours, of max | over the mean member | Topped out |
|---|---:|---:|---:|---:|---:|---:|
| Mean member, alone | 65.2% | | 14.1% | 66.7% | | 15.4% |
| Plain average | 64.6% | −0.65 ± 0.23 | 12.2% | 64.5% | −2.23 ± 0.23 | 16.5% |
| **Each one's larger value of a board and its mirror image, then the average** | **67.1%** | +1.86 ± 0.22 | 11.5% | 68.5% | +1.79 ± 0.23 | 10.9% |
| Left-well networks mirrored, then the average | 66.7% | +1.44 ± 0.23 | 12.2% | **68.6%** | +1.84 ± 0.22 | 12.1% |
| Larger value, calibrated, then the average | 67.1% | +1.82 ± 0.22 | 10.0% | 68.5% | +1.74 ± 0.23 | 10.3% |
| Larger value, calibrated, then the largest | 66.3% | +1.05 ± 0.24 | 10.0% | 68.0% | +1.22 ± 0.23 | 11.3% |

- **One network on the other side is enough to spoil a plain average.** Three keep the well left, one right.
- **Turning them all the same way does about as well for half the time.** It trails by 0.41 ± 0.22 at one hour and leads by 0.04 ± 0.19 at four.
- **Calibrating changes nothing** (−0.04 ± 0.14 and −0.06 ± 0.13). The networks are close to right already: against the points really scored by the combined player, their slopes are 0.92 to 1.00. They expect up to 825 points too few early in a race, partly because the combined player is better than they are.
- **Taking the largest is worse than averaging,** by 0.81 ± 0.28 and 0.58 ± 0.28, as expected: it follows whichever network is most hopeful.
- [Every race](results/cohort/teachers.csv), [calibration](results/cohort/calibration.log), [`src/cohort.c`](src/cohort.c), [`tools/cohort.py`](tools/cohort.py). The ways to combine are flags in [`src/eval.c`](src/eval.c).

### Round 1, from the one-hour cohort

**Level with training alone for the same computing, on the test fixed beforehand. The four copies average 68.6% of max against 68.1% for two networks trained alone to 54,000 updates: +0.5 ± 0.9, and +0.0 ± 0.5 corrected for the well side.** So the round isn't shown to beat simply training for longer. What it does change:

- **All four copies settled on the right well, the better side,** though three of their four teachers keep theirs on the left. The fitted copies used both sides; by 2,400 updates of self-play the lowest column was at the right on 76–83% of boards, and by 9,600 on 85–88%. One cohort, so it could be chance: four runs from one teacher aren't four independent draws.
- **The copies are nearly equal,** 68.4 to 68.7%, where networks from scratch are 1.5 to 2 points apart.
- **They're still worth combining. Their plain average scores 69.6%, a point above them,** and 2.5 above the teacher they came from. So a second round starts from a much better teacher.

| Greedy, average over 1,000 updates, blocks 0–31, 8,192 races | Well | of max | Topped out | Tetris rate |
|---|---|---:|---:|---:|
| [Copy 1](models/cohort-round1-1.bin) | right | 68.69 ± 0.12 | 9.8% | 67.5% |
| [Copy 2](models/cohort-round1-2.bin) | right | 68.57 ± 0.11 | 12.2% | 67.3% |
| [Copy 3](models/cohort-round1-3.bin) | right | 68.44 ± 0.11 | 8.4% | 66.9% |
| [Copy 4](models/cohort-round1-4.bin) | right | 68.70 ± 0.11 | 12.0% | 67.3% |
| **Mean copy** | | **68.60 ± 0.06** (seeds) | | |
| Alone to 54,000 updates, 1717972484 | left | 67.20 | | |
| Alone to 54,000 updates, 2469936583 | right | 69.01 | | |
| **Mean alone** | | **68.11 ± 0.90** (seeds) | | |

Averages over 3,000 updates give 68.44 ± 0.08 for the copies and 68.29 for the two alone. The two trained alone are longer runs of two of the cohort's own seeds.

| Greedy, blocks 0–7, 2,048 races | of max | over the mean copy |
|---|---:|---:|
| Mean member of the cohort | 65.2 | |
| Its teacher | 67.1 | |
| Copies as fitted, before self-play | 65.9 | |
| Mean copy after 9,600 updates | 68.6 | |
| Average of copies 1 and 2 | 69.4 | +0.78 ± 0.21 |
| **Average of all four copies** | **69.6** | +1.01 ± 0.20 |
| Average of the two trained alone, both turned right | 69.2 | +0.59 ± 0.21 |
| Average of all six | 69.7 | +1.09 ± 0.22 |

- **How alike they are.** Two copies choose the same move 89% of the time, against 92% as fitted and 85% for the original four turned to one side ([`src/agree.c`](src/agree.c), 20 races). So their own random starts and pieces are enough to make them differ.
- [Every race](results/cohort/round1-races.csv.gz), [each network against its mirror image](results/cohort/orientation.csv).

**With search, all four copies are level with the previous record player.** 340 pieces, blocks 0–7, the same 2,048 races each; ± is race luck.

| | Tetrises | of 34 | over the previous record player | NES score, of max | Tetris rate | topped out |
|---|---:|---:|---:|---:|---:|---:|
| Copy 1 | 23.78 ± 0.07 | 69.9% | +0.03 ± 0.08 | 74.32% | 73.1% | 4.2% |
| Copy 2 | 23.86 ± 0.07 | 70.2% | +0.12 ± 0.08 | 74.52% | 73.3% | 4.1% |
| Copy 3 | 23.79 ± 0.07 | 70.0% | +0.04 ± 0.08 | 74.33% | 73.1% | 4.4% |
| Copy 4 | 23.75 ± 0.07 | 69.9% | +0.00 ± 0.08 | 74.27% | 73.0% | 4.0% |
| **Mean copy** | **23.80** | **70.0%** | **+0.05 ± 0.06** | **74.36%** | 73.1% | 4.2% |
| Previous record player, `onephase-2469936583-27800-avg1000` | 23.75 ± 0.07 | 69.8% | | 74.28% | 73.0% | 3.5% |

- **The gain is in repeatability.** Any of the four would do as well as the best of the three networks trained alone that have been searched, which were picked on these same blocks and spread over 72.4–74.3% (one at a different search setting). Four copies share one cohort, so another cohort could land elsewhere.
- Search is adaptive at .001, up to three ahead, with the previous record player's table and pruner. Nothing was refitted.
- It isn't a cheaper route: a copy costs about 50,000 updates in all, against 27,800.
- [Every race](results/cohort/round1-search-races.csv.gz).

### Round 2, from round 1's copies

**Not shown to beat just carrying on: +0.12 ± 0.20 points of max in NES score, the measure the test declared, and +0.05 ± 0.08 Tetrises.** ± is over the four copies of each. Greedy, 340 pieces, blocks 0–31, 8,192 races each, averages over 1,000 updates.

| | Tetrises | of 34 | NES score, of max | Tetris rate | topped out |
|---|---:|---:|---:|---:|---:|
| [Round 2 copy 1](models/cohort-round2-1.bin) | 21.97 | 64.6% | 69.66% | 68.3% | 10.0% |
| [Round 2 copy 2](models/cohort-round2-2.bin) | 21.62 | 63.6% | 68.74% | 67.5% | 10.5% |
| [Round 2 copy 3](models/cohort-round2-3.bin) | 21.88 | 64.3% | 69.41% | 68.2% | 10.7% |
| [Round 2 copy 4](models/cohort-round2-4.bin) | 21.84 | 64.2% | 69.34% | 68.1% | 9.6% |
| **Mean round 2 copy** | **21.83 ± 0.07** | 64.2% | **69.29 ± 0.20** | | |
| **Mean round 1 copy, carried on to 24,000** | **21.78 ± 0.02** | 64.1% | **69.17 ± 0.06** | | |
| Average of round 2's four | 22.15 ± 0.04 | 65.1% | 70.14 ± 0.11 | 68.8% | 8.3% |
| Average of round 1's four, carried on | 22.26 ± 0.04 | 65.5% | 70.45 ± 0.11 | 68.9% | 7.2% |

- **As a teacher for another round, round 2's four are no better, and probably a little worse:** their average is 0.11 ± 0.05 Tetrises (0.31 ± 0.13 points of max) behind the average of round 1's four carried on. That ± is race luck alone and leaves out the luck of the copies.
- Averages over 3,000 updates agree: 69.29 against 69.21, +0.08 ± 0.21.
- Two round 2 copies choose the same move 88–90% of the time, as in round 1 and in its copies carried on. All four keep the well on the right.
- Labels, fit and self-play were meant to cost about what 14,400 more updates do. So a second round and carrying on are level at equal cost, for this one cohort. Carrying on is simpler.
- [Every race](results/cohort/round2-races.csv.gz), [the carried-on copies' races](results/cohort/carry-on-races.csv.gz).

#### The test, as fixed

Fixed at 19:20 UTC on 22 December, before any label was made. The teacher is the plain average of the four copies. Everything else is as in round 1, with new random weights, decisions and pieces.

- **Does a round beat just carrying on?** Labels, fit and 9,600 updates cost about as much as 14,400 updates. So each round 1 copy also continues its own self-play for 14,400 more at the same rate. The result is the mean over round 2's copies minus the mean over the continued ones, averages over 1,000 updates, greedy, blocks 0–31, with the standard error over the four of each. Both descend from one cohort, so this says nothing about other cohorts.

### Round 1's test, as fixed

**Fair test, fixed on 22 December before the teacher was chosen or any copy trained:**

- The cohort is the one-hour networks, all four seeds there are: 642556484, 1103189712, 1717972484 and 2469936583, at 8,200–8,600 updates with their decayed finish.
- The teacher values 1,280,000 decisions. Four copies are fitted from their own random weights, 40,000 steps each, and each then plays itself for 9,600 updates at rate .0001 with its own pieces. The score is the average over about 1,000 updates, greedy, blocks 0–31.
- Each copy is charged for everything: the whole cohort, the labels, its fit and its self-play. That is about 43,200 updates of training plus about an hour, near 50,000 updates in all.
- It's compared with networks trained alone from scratch to 54,000 updates at a constant rate, averaged the same way. The result is the mean over copies minus the mean over those seeds, with the standard error over seeds. No network is picked or dropped. The four copies share a teacher, so that error leaves out the luck of the cohort.
- The survival output stays in the copies' self-play, because the 54,000-update runs have it. (Added at 13:31 UTC, before any copy was trained.)
- Every network's well side is reported. A right well is worth [0.91 ± 0.14](#a-right-well-causes-a-higher-score), and of the two 54,000-update runs one is right and one left. So a second figure takes 0.91 off every right-well network on both sides. The gain counts as shown only if both figures are above two standard errors. (Added at 13:52 UTC, before any copy was trained.)
- Averages over 3,000 updates, the falling-rate runs and longer self-play are reported beside it, and don't decide it.
- Copies are compared with the original cohort for how alike they are: how often two choose the same move, and which side each keeps its well.

### Does averaging still help with search? Fixed before any race, 22 December, 22:05 UTC

- **Player:** the plain average of round 1's four copies, each carried on alone to 24,000 updates (averages over 1,000 updates). Without search it makes 22.26 Tetrises at 340 pieces against 21.78 for the mean copy.
- **Search:** adaptive, up to three ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`, nothing refitted. Blocks 0–7, 2,048 races each.
- **Two prices:** .001, and the price at which its time a move matches the previous record player's at .001, chosen by time alone, before looking at any score. That came out at .0085: 2.46 ms at .009 and 2.27 at .011, against 2.55 for the previous record player, over 32 races each on blocks 9–12, taking turns.
- **Question 1, does the gain survive search?** The average at .001 minus the mean of its four copies, each raced alone at .001.
- **Question 2, is it a better player for the time?** The average at the matched price against the previous record player at .001 and the taught network at .00115, on the same races.
- **Measure:** Tetrises, with NES score beside it. A no to question 2 doesn't settle whether it's a better teacher.

### Averaging doesn't help with search

**No to both questions. Without search the average makes 0.48 more Tetrises a race than its mean copy; with the same search it makes 0.04 ± 0.06 more. Given the same time a move as one network, it makes no more than the previous record player and 0.29 ± 0.08 fewer than the current one.** 2,048 paired 340-piece races each, blocks 0–7; ± is race luck.

| Player | Price | Tetrises a race | Of the maximum, 34 | Tetris rate | NES score, of max | Topped out |
|---|---:|---:|---:|---:|---:|---:|
| Average of the four | .001 | 23.90 ± 0.07 | 70.3% | 73.4% | 74.66 ± 0.18% | 4.4% |
| Its four copies, mean | .001 | 23.86 ± 0.05 | 70.2% | 73.3% | 74.53 ± 0.14% | 4.0% |
| Average of the four | .0085 | 23.68 ± 0.07 | 69.7% | 72.8% | 74.11 ± 0.18% | 4.8% |
| Previous record player | .001 | 23.75 ± 0.07 | 69.8% | 73.0% | 74.28 ± 0.19% | 3.5% |
| Current record player | .00115 | 23.98 ± 0.07 | 70.5% | 73.6% | 74.83 ± 0.18% | 3.7% |

| Question | Difference | Tetrises | NES score, points of max |
|---|---|---:|---:|
| 1 | Average − mean copy, both at .001 | +0.04 ± 0.06 | +0.13 ± 0.16 |
| 2 | Average at .0085 − previous record player | −0.06 ± 0.08 | −0.17 ± 0.21 |
| 2 | Average at .0085 − current record player | −0.29 ± 0.08 | −0.72 ± 0.20 |

- **Search and averaging probably fix the same mistakes.** The gain from averaging is mostly gone once each copy can look ahead. That is a guess from the size of what's left, not a tested cause.
- **The average at .001 costs about four times as much a move** (10.8 ms against 2.55) for that 0.04.
- **It doesn't say whether the average is a better teacher.** The current record player was taught by an average of two networks.
- The four copies are one family, so this says little about averaging networks that differ more.

[Every race](results/averaging-with-search-races.csv.gz). The previous record player's races are in [an earlier file](results/averaged-search-races.csv).

## Averaging the student's weights

**Averaging the two seeds' weights is worse than either, by about 2.4 points of max halfway,** even though both seeds started from the same fitted network. Averaging finished copies from one run changes nothing measurable. Unlike [averaging outputs](#averaging-networks-of-nearly-the-same-shape), this would have cost no extra time per move.

Greedy, 340 pieces, 2,048 paired races on blocks 0–7. Nothing was picked from this table. The copies averaged are the decayed ones.

| weights | of max | over seed 1 at 14,596 | topped out |
|---|---:|---:|---:|
| seed 1 at 14,596 (the student) | 67.5% ± 0.24 | | 12.5% |
| 75% seed 1, 25% seed 2 | 66.3% ± 0.20 | −1.25 ± 0.27 | 8.6% |
| 50% each | 65.1% ± 0.20 | −2.41 ± 0.27 | 9.1% |
| 25% seed 1, 75% seed 2 | 65.0% ± 0.22 | −2.54 ± 0.28 | 8.4% |
| seed 2 at 21,148 | 67.7% ± 0.23 | +0.14 ± 0.29 | 14.8% |
| five late copies, both seeds | 65.5% ± 0.21 | −1.99 ± 0.28 | 9.1% |
| seed 1 at 21,148 | 67.3% ± 0.23 | −0.19 ± 0.29 | 13.8% |
| seed 1 at 27,420 | 67.8% ± 0.24 | +0.27 ± 0.30 | 14.9% |
| seed 1, 14,596 and 21,148 | 67.1% ± 0.25 | −0.38 ± 0.31 | 9.5% |
| seed 1, 14,596, 21,148 and 27,420 | 67.1% ± 0.27 | −0.42 ± 0.31 | 10.1% |
| seed 1, all four from 8,508 | 67.3% ± 0.23 | −0.24 ± 0.29 | 8.1% |
| seed 2, 14,596 and 21,148 | 67.7% ± 0.21 | +0.19 ± 0.27 | 11.8% |

- **The seeds have moved apart.** Seed 2 at 21,148 is as far from seed 1 at 14,596 (26.2, by the size of the weight difference) as each is from their common start (32.7 and 27.3).
- **Averages top out less often** than the networks in them, and score fewer Tetrises.
- Decay already averages out noise within a run. Averaging copies made at a constant rate [does help](#a-slow-average-instead-of-a-decayed-finish).

[Every race](results/weight-averages.csv). Made with [`tools/mix.py`](tools/mix.py) and [`tools/paired.py`](tools/paired.py).

## Continuing the student in self-play for 24,000 more updates

**The student hadn't levelled off. At a constant rate its slow average is still climbing, by 0.38 ± 0.10 points of max over the last 18,000 updates, and now leads the student by 1.25 ± 0.13, greedy. A long falling rate with bigger batches does worse.** Scores are percentages of the maximum, 40,800 points. Differences are in percentage points, averaged over both seeds, over 8,192 paired races on blocks 0–31.

Both seeds continued from their last states (27,420 and 21,148 updates) at horizon 340, for about five hours on one core each:

- **Constant:** rate .0001, 1,000 decisions an update.
- **Falling:** 4,000 decisions an update, 400 boards a step, and a rate falling on a cosine from .0002 to .000006. It has a quarter of the updates, so equal decisions, and takes the same time.

| Updates added (constant) | Constant, slow average, over the student | Falling, slow average, over the student |
|---:|---:|---:|
| 6,000 | +0.87 ± 0.13 | |
| 12,000 | +0.95 ± 0.12 | +0.72 ± 0.13 |
| 18,000 | +1.07 ± 0.13 | +0.79 ± 0.13 |
| 24,000 | **+1.25 ± 0.13** | +0.88 ± 0.12 |

At the end, by seed (the student scores 67.4%):

| Network | seed 1 | over the student | seed 2 | over the student |
|---|---:|---:|---:|---:|
| **constant, average over 3,000 updates** | 68.8% (28,053) | +1.38 ± 0.15 | 68.5% (27,945) | +1.12 ± 0.14 |
| constant, average over 1,000 | 68.4% | +1.07 ± 0.15 | 68.3% | +0.95 ± 0.14 |
| constant, decayed finish | 68.4% | +1.03 ± 0.14 | 67.7% | +0.35 ± 0.15 |
| constant, last network | 68.0% | +0.67 ± 0.15 | 67.5% | +0.12 ± 0.15 |
| falling, average over 3,000 | 68.4% | +1.06 ± 0.14 | 68.1% | +0.71 ± 0.14 |
| falling, last network | 68.2% | +0.83 ± 0.14 | 68.1% | +0.72 ± 0.15 |

- **The slow average beats the decayed finish again,** by 0.56 ± 0.10 (0.36 and 0.76 by seed), after [the same result at 6,000 updates](#a-slow-average-instead-of-a-decayed-finish).
- **The falling rate does what it should to noise:** its last network beats the constant rate's by 0.38 ± 0.10 and is level with its own average. But it ends 0.47 ± 0.10 behind the constant rate's slow average. The rate, the batch and the number of steps all changed together, so this doesn't say which one cost it.
- **The gain is slow:** about 0.02 points of max for each 1,000 updates, or about 13 core-minutes.
- The student itself was picked on blocks 0–3. ± is race luck only. With search, see below.

**With the best search settings, half the greedy gain is left: +0.61 ± 0.17 over the student for both seeds together. The better one is level with today's best player, not ahead of it.** Adaptive search up to three ahead at price .001, 2,048 paired races on blocks 0–7:

| Network | % of max | Topped out | Over the student | Over the best player |
|---|---:|---:|---:|---:|
| seed 1 at 51,420, slow average | 74.36 ± 0.18 | 4.5% | +0.82 ± 0.20 | +0.08 ± 0.22 |
| seed 2 at 45,148, slow average | 73.93 ± 0.19 | 4.1% | +0.39 ± 0.20 | −0.35 ± 0.21 |
| best player: `onephase-2469936583-27800-avg1000` | 74.28 ± 0.19 | 3.5% | +0.74 ± 0.21 | |
| student | 73.54 ± 0.18 | 3.9% | | |

- **No confirmation is planned.** Neither looks ahead of the best player, and both that player and seed 1 are the better of two on these races.
- All use run 1's three-level table. The first two and the student use the student's pruner, which loses their best landing in 4.8%, 4.8% and 4.5% of cases. The best player uses the one for its own well side.
- The student does a little better with its own table at .0005, 73.80. These networks weren't tried there.
- The first quarter's networks showed no gain with search (−0.05 ± 0.24), on half as many races. That and this don't clearly disagree with a small, growing gain.

[Every search race](results/long-self-play-search.csv); the student's on blocks 4–7 are in [three-ahead.csv](results/three-ahead.csv).

[Every race](results/long-self-play.csv.gz), with the first quarter's in [slow-averages.csv](results/slow-averages.csv). Slow averages at the end, for development and not confirmed: [seed 1](models/student-slow3000-seed1-51420-development.bin), [seed 2](models/student-slow3000-seed2-45148-development.bin). Run with [`tools/carry.py`](tools/carry.py).

## A slow average instead of a decayed finish

**A slow-moving average of the weights beats the decayed finish by 0.62 ± 0.12 points over two seeds, and costs no extra updates.** It leads the student by 0.91 ± 0.14, greedy, at the same time a move. These are 6,144 races on blocks 8–31, run after blocks 0–7 had picked the average.

Both seeds of the student continued in self-play from their last states at the same constant rate, .0001, for 6,000 more updates (75 minutes). [`tools/carry.py`](tools/carry.py) keeps the averages: after every 40 updates each moves towards the playing network, with a time constant of 300, 1,000 or 3,000 updates. Play and training never use them. The decayed copies had the usual 1,000 further updates.

| 340 pieces, greedy, blocks 8–31 | seed 1 (33,420) | over the student | topped out | seed 2 (27,148) | over the student | topped out |
|---|---:|---:|---:|---:|---:|---:|
| constant rate, last network | 67.2% ± 0.13 | −0.11 ± 0.17 | 16.3% | 67.4% ± 0.14 | +0.05 ± 0.18 | 13.5% |
| decayed finish | 67.9% ± 0.13 | +0.57 ± 0.17 | 11.8% | 67.3% ± 0.14 | −0.00 ± 0.17 | 12.5% |
| average over 1,000 updates | 68.1% ± 0.13 | +0.73 ± 0.17 | 12.5% | 68.2% ± 0.13 | +0.84 ± 0.17 | 12.0% |
| **average over 3,000 updates** | 68.4% ± 0.13 | +1.05 ± 0.16 | 11.3% | 68.1% ± 0.13 | +0.76 ± 0.17 | 12.6% |

- **On blocks 0–7 first** (2,048 races), against the decayed finish over both seeds: +0.31 ± 0.20 for 300 updates, +0.51 ± 0.21 for 1,000 and +0.65 ± 0.19 for 3,000. On the fresh blocks 1,000 updates gives +0.50 ± 0.12.
- **1,000 or 3,000 isn't settled.** Seed 1 prefers the longer and seed 2 shows no difference. Both runs were already strong, so an average reached back only over good networks. From scratch, 3,000 may be too long.
- **The older runs agree.** Averaging the last three archived constant-rate copies, spread over 3,300 updates, gains 0.96 ± 0.29 and 0.96 ± 0.30 over the last copy, level with those runs' decayed finishes (+0.24 ± 0.28 and −0.23 ± 0.28). Those are the best of five averages, on blocks 0–7. Averaging nine copies was no better.
- **These races alone don't show that the student is still improving,** since its last networks score the same as before. [The longer runs](#continuing-the-student-in-self-play-for-24000-more-updates) do.
- ± covers race luck only, not luck of the run. This is not yet a confirmed player.

**With the best player's search the gain doesn't show: −0.05 ± 0.24 over both seeds.** Adaptive search up to three pieces ahead at price .001, with the pruner fitted to the student, 1,024 paired races on blocks 4–7:

| 340 pieces, blocks 4–7 | with search | over the student | topped out | greedy, over the student |
|---|---:|---:|---:|---:|
| student | 73.8% ± 0.25 | | 3.4% | |
| seed 1's slow average | 73.7% ± 0.30 | −0.05 ± 0.29 | 5.0% | +0.61 ± 0.39 |
| seed 2's slow average | 73.7% ± 0.28 | −0.04 ± 0.30 | 4.0% | +0.49 ± 0.39 |

These races are too few to rule out a gain of up to about 0.4. The pruner isn't the reason: on each network's own boards it prunes away the best landing in 4.5% of cases for the student, 4.6% for seed 1 and 4.8% for seed 2 ([screen](results/slow-averages-pruner.csv)), and all three keep the well on the same side. Search may already correct the errors that averaging removes, which is untested. [Every race](results/slow-averages-search.csv), with the student's in [three-ahead.csv](results/three-ahead.csv).

[Every race](results/slow-averages.csv). The two 3,000-update averages, for development only and not confirmed: [seed 1](models/student-slow3000-seed1-33420-development.bin), [seed 2](models/student-slow3000-seed2-27148-development.bin). Build with `SPATIAL=1 WIDTH=16 CAP=340`.

## Self-play that learns the searching player's values

**Self-play that chooses its moves by search, and learns from searched targets, gives networks that are slightly better with search and clearly worse without it.** With search they lead ordinary training by 0.086 ± 0.018 Tetrises a race (0.23 ± 0.05 points of max in NES score) on 2,048 fresh deals with [the luck taken out](#taking-the-luck-out). Without search they trail it by 0.25 ± 0.04 Tetrises. Searched targets alone showed no gain with search.

Every run carries on the [record network](#averaged-from-scratch-networks-with-search)'s training for 12,000 updates at .0001, paid by NES score, on two sets of pieces. The controls are the first two copies of [the ordinary continuation](#continuing-the-record-network-at-a-lower-rate) on the same pieces. All keep a right well.

- **Searched targets:** the value learned for a board looks one piece deeper (`-DLOOK=3 -DLOOKPLAY=0 -DLOOKMASS=.9f`). For each piece, the best three landings within 200 points are valued again by the mean over the next piece of the best reply, with replies pruned to 90%.
- **Searched targets and play:** the same, and self-play makes the move that search picks (`-DLOOKPLAY=1`).

3,000-update averages, less the ordinary run on the same pieces. With search means the record settings: .001, up to three ahead.

| | Pieces | Tetrises, no search | Tetrises, search, blocks 0–7 | Tetrises, search, blocks 8–15, luck out | NES score, no search | NES score, search, blocks 0–7 | NES score, search, blocks 8–15, luck out |
|---|---|---:|---:|---:|---:|---:|---:|
| searched targets | 1 | −0.11 ± 0.05 | +0.08 ± 0.07 | | −0.34 ± 0.14 | +0.24 ± 0.20 | |
| | 2 | −0.08 ± 0.05 | −0.04 ± 0.07 | | −0.24 ± 0.14 | −0.09 ± 0.19 | |
| | **both** | **−0.09 ± 0.04** | **+0.02 ± 0.05** | | −0.29 ± 0.10 | +0.07 ± 0.14 | |
| searched targets and play | 1 | −0.24 ± 0.05 | +0.03 ± 0.08 | +0.106 ± 0.025 | −0.68 ± 0.14 | +0.07 ± 0.22 | +0.25 ± 0.07 |
| | 2 | −0.26 ± 0.05 | +0.08 ± 0.08 | +0.061 ± 0.026 | −0.66 ± 0.14 | +0.23 ± 0.21 | +0.18 ± 0.07 |
| | **both** | **−0.25 ± 0.04** | **+0.06 ± 0.06** | **+0.086 ± 0.018** | −0.67 ± 0.10 | +0.15 ± 0.16 | +0.23 ± 0.05 |

- **The planned test alone was too small to show it.** That was blocks 0–7 with search, 2,048 races, +0.06 ± 0.06. Turbo8 raced the second kind on blocks 8–15 because its [test set](#a-fixed-test-set-judged-by-playing-on-closed) had put them ahead, and fixed the measure before looking. The two sets of races are separate and agree. Without taking luck out, all 4,096 together give +0.09 ± 0.04.
- **It isn't shown at equal computing.** An update costs about 2.3 times an ordinary one. The ordinary run hadn't gained with search after 12,000 updates (−0.01 ± 0.07 Tetrises against the start, on pieces 1 and 2 alike), so more of it may not catch up, but longer ones weren't raced with search.
- **Without search** the second kind tops out more: 15.0% of races against 13.1% for its controls at 12,000 updates, and 15.3% against 12.7% at 6,000. With search the difference is 0.4 ± 0.5 points.
- **At 6,000 updates,** without search and with 1,000-update averages, the two kinds were 0.09 ± 0.04 and 0.25 ± 0.04 Tetrises behind. The races with search planned there were dropped after [a judge](#search-and-longer-training-fix-the-same-mistakes) saw no gain, to save three hours. That judge missed the loss without search too.
- The ± is race luck. Two sets of pieces from one starting network say little about how much such runs vary.
- [Every race](results/self-search.csv.gz); blocks 8–15 are in [Turbo8's file](results/testset/check-races.csv.gz).

### Better targets, and why they don't help by themselves

**Values backed up by the search are much closer to the truth, but training on them alone adds nothing with search: −0.011 ± 0.017 Tetrises a race.** Letting the search pick the moves is what gave the 0.09. The checks were [fixed beforehand](PLAN.md#are-the-searchs-own-values-better-targets-fixed-23-december-0540-utc-before-any-value-was-computed).

**1. Are they closer? Yes, it passes.** On 1,183 rivals at 785 positions of [stored playouts](#how-much-is-left-to-gain-at-340-pieces) (student network), the error variance of the gap between two landings after 10 more pieces, against one ahead:

| Value from | Error left | Typical error, points | An update costs |
|---|---:|---:|---:|
| one ahead, the ordinary target | 1 | 37 | 1 |
| two ahead (`LOOK=3`) | 0.78 ± 0.03 | 33 | 2.4 times |
| three ahead (`LOOKDEEPER=1`) | **0.41 ± 0.03** | 24 | 11 times |
| three ahead, one reply at each step | 0.57 ± 0.04 | 28 | |

These are near-ties, chosen because the look two ahead puts them within 75 points, so the figures say little about other boards.

**2. Did training on two-ahead targets help? No.** The networks above, raced again on blocks 8–15 with the luck out, 2,048 races each, less the ordinary run on the same pieces, in Tetrises:

| | Pieces 1 | Pieces 2 | Both | Plain, each |
|---|---:|---:|---:|---:|
| Searched targets | +0.002 ± 0.024 | −0.024 ± 0.025 | **−0.011 ± 0.017** | −0.05 ± 0.07, −0.01 ± 0.08 |
| Searched targets and play | +0.109 ± 0.025 | +0.065 ± 0.025 | **+0.087 ± 0.018** | +0.13 ± 0.08, +0.12 ± 0.08 |

**3. An update with three-ahead targets costs 11 times an ordinary one,** or 8 with two landings and 80% pruning.

- **What it suggests:** the boards a network trains on matter more than how good their targets are. A network this size may not be able to hold the better values, or it gets better on boards the search doesn't look at. [Turbo3's fits](#teaching-the-network-what-happens-3-to-30-pieces-later) show the second can happen. Neither is proved here.
- Not tested: searched play with ordinary targets, and three-ahead targets in training.
- [Errors](results/search-targets/error.csv), [cost](results/search-targets/cost.csv), [races](results/search-targets/races.csv.gz), [`src/targets.c`](src/targets.c), [`tools/targets.py`](tools/targets.py).

## Training more on difficult positions

**No version beat the ordinary recipe.** Andrew's idea: spend more of training on difficult positions, and lower their weight in the loss so that easy decisions keep their importance. A quarter of the 64 boards (`-DHARD=16`) started from hard boards that ordinary play had just reached. Two meanings of hard were tried: the last 60 pieces, and close calls (the best two landings within 75 points of each other for at least four of the seven pieces, played for one piece each). Each decision's loss was weighted by (its kind's share of ordinary play / its share of training)^*a*. *a* = 0 is no correction and 1 undoes the oversampling.

Without search, percentage points of the maximum against the same seed's ordinary recipe (65.61% and 65.70%), 8,192 paired races each; ± is race luck:

| hard means | correction *a* | hard share, ordinary play → training | seed 642556484 | seed 1103189712 | topped out |
|---|---:|---:|---:|---:|---:|
| ordinary recipe | | | 0 | 0 | 11.3%, 13.9% |
| last 60 pieces | 0 | 18% → 39% | −0.10 ± 0.15 | −0.04 ± 0.16 | 10.0%, 9.4% |
| last 60 pieces | 0.5 | 18% → 39% | −0.53 ± 0.16 | −0.16 ± 0.15, right well | 12.0%, 14.6% |
| last 60 pieces | 1 | 18% → 39% | −0.99 ± 0.16 | −0.99 ± 0.16 | 23.3%, 15.9% |
| close calls | 0.5 | 28–30% → 45–46% | −0.69 ± 0.16 | −0.38 ± 0.16 | 12.8%, 11.5% |

- **Correcting the weights made it worse, not better.** With the last 60 pieces, the more correction the lower the score.
- **Without correction it looks like a safer player at no measurable cost.** The score is level, and 1.2 ± 0.5 and 4.5 ± 0.5 points fewer of the races top out. That is well beyond race luck on both seeds. But it is only two runs, and with close calls the same figure was 2.4 points fewer on one seed and 1.6 more on the other, so it is a lead and not a confirmed effect.
- **One run isn't a fair pair.** Half correction on seed 1103189712 settled on a right well, which is [worth 0.91 ± 0.14 by itself](#a-right-well-causes-a-higher-score), so its −0.16 flatters it. The other seven keep a left well, as the ordinary recipe does with both seeds. The control's side was read from the published networks of the same runs, not from the averages raced here.
- **What this doesn't cover:** other shares of hard boards, close calls with other corrections, longer training or stronger networks. Close calls are also hard to concentrate, because one move later most boards are ordinary again.
- All runs are from scratch, 8,200 updates at .0005 and an average over 1,000 updates, two seeds an arm, on blocks 0–31. Close calls were added after the first results on the last 60 pieces. [Every race](results/hard-positions.csv.gz); the controls are `avg1000` at 8,200 in [`averages-races.csv`](results/ablations/averages-races.csv).
- To repeat: `make SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DEXPECT=1 -DAVERAGE=1000 -DHARD=16 -DCORRECT=.5" build/train`, adding `-DHARDGAP=75 -DHARDRUN=1` for close calls.

## Search on the one-phase from-scratch networks

**Two hours of training on one core, then search, reaches about 29,500 points.** That is about 110 below the generator network, which trained for about 22 core-hours, and about 430 below the student, all with the same adaptive search.

Both seeds of the [one-phase row-and-column recipe](#rows-and-columns-from-random-weights-in-one-phase), after about 2.2 hours including decay: [642556484](models/onephase-642556484-16000.bin) and [1103189712](models/onephase-1103189712-16200.bin). Neither was selected. 1,024 races of 340 pieces each on development blocks 4–7, with run 1's pruner and search table. The student uses its own.

| search | seed 642556484 | seed 1103189712 | generator, run 1 | student | seeds over generator |
|---|---:|---:|---:|---:|---:|
| greedy | 27,122 ± 128 | 26,868 ± 134 | 27,031 ± 136 | 27,570 ± 133 | +90 ± 164, −164 ± 171 |
| best 3 | 28,969 ± 105 | 28,737 ± 128 | 28,824 ± 118 | 29,052 ± 133 | +145 ± 136, −87 ± 152 |
| adaptive, 0.004 | 29,511 ± 105 | 29,494 ± 114 | 29,615 ± 109 | 29,933 ± 105 | −104 ± 125, −121 ± 125 |
| 5/3 | 29,531 ± 104 | 29,393 ± 120 | 29,622 ± 111 | 29,952 ± 104 | −91 ± 123, −230 ± 129 |

- **None of the eight differences from the generator is clear,** though all four with search two ahead are negative.
- **The borrowed pruner costs nothing measurable:** best 3 pruned is −69 ± 96 and −41 ± 114 against unpruned. No refit is needed.
- They haven't been run on the reserved blocks, so they are not on the frontier list. [Every race](results/onephase-search.csv).

## Training horizon with seven-piece targets: 100 against 500

**Training to plan 500 pieces ahead beats 100 at every length tested, including 340 pieces.** It cuts deaths in continuous play about four-fold with no measurable loss in scoring rate.

Width 32, from random weights, seven-piece targets (`EXPECT=1`, `DELTA=1`), 1,300 seconds and then 4,000 updates of learning-rate decay (1,614–1,686 s in all, equal within 1% for each pair). Four seeds an arm, the same seeds in both, trained side by side on one machine. No collapses and no picking. Greedy play on blocks 0–31: 8,192 races of each length and 640,000 continuous pieces per network. ± is the standard error over seeds.

| Game | RACE_H | CAP 100, PLAY_H 100 | CAP 500, PLAY_H up to 500 | Difference, paired by seed |
|---|---:|---:|---:|---:|
| 340-piece race | 340 | 22,729 ± 113 | 23,453 ± 226 | +724 ± 133 |
| 1,000-piece race | 1,000 | 59,125 ± 232 | 66,886 ± 715 | +7,761 ± 567 |
| Continuous, points per 100 | | 7,136 ± 33 | 7,044 ± 113 | −92 ± 82 |
| Continuous, deaths per million | | 462 ± 6 | 118 ± 7 | −345 ± 14 |
| Continuous, points per life | | 154,000 ± 2,000 | 599,000 ± 34,000 | 3.9 times |
| 1,000 pieces, deaths per million before the last 50 | 1,000 | 400 ± 6 | 157 ± 5 | −243 ± 6 |

- **It differs from the older pools,** trained on ordinary targets without decay, where horizon 500 cost 7% of the scoring rate and tied in 500-piece races.
- **Not for the sake of Tetrises.** Both arms clear about 51% of their lines as Tetrises (51.3% and 50.6%). The horizon-500 networks swap some triples (8.2% to 5.6%) for singles and doubles.
- **Tetrises depend on height** in both arms: about 60% of lines at a stack of 8–10 rows, and 30–38% at 14 ([by height](results/long-horizon-clears-height.csv)).
- **Many top-outs come at the end.** In 1,000-piece races 14% of horizon-500 games die before the last 50 pieces and another 22% within them, where little is lost.
- Four seeds, one shape and one training time. Horizon 1,000 is not yet tested. Horizon 340 is at least as good as 500 in 340-piece races (below).

**Points per life** is points per piece divided by deaths per piece, and is what an endless game is worth. Halving deaths is worth as much as doubling the scoring rate.

[Every network](results/long-horizon.csv), [paired differences](results/long-horizon-paired.csv), [survival](results/long-horizon-survival.csv), [points per life and line clears](results/long-horizon-clears.csv). Train with `tools/timed.py`, score with `tools/longgames.py` and `tools/clears.py`.

```sh
B="ARCH=native WIDTH=32 DELTA=1 CFLAGS=-DEXPECT=1"
for c in 100 500; do
  make $B CAP=$c BUILD=build-c$c build-c$c/train; make $B CAP=$c DECAY=4000 BUILD=build-c$c-d build-c$c-d/train
done
for s in 400 401; do for c in 100 500; do # both arms at once, two seeds each
  SEEDS=$s COMPUTE_OUTPUT=runs-long/c$c-s$s python3 tools/timed.py 2 build-c$c/train build-c$c-d/train 4000 1300 &
done; wait; done
```

### Horizon 340

At 340 pieces, planning 340 ahead shows no sign of being worse than 500. The same recipe and seeds with CAP 340 score 24,281 ± 180 in 340-piece races (PLAY_H 340), against 23,453 for CAP 500: +828 ± 347, ahead on all four seeds.

**The size of that gap is confounded.** The horizon-340 arm ran later, by itself, on a faster machine, and made 6–25% more updates in the same time. The pairs with a 24% head start gained 966 and 1,752, those with 6% gained 244 and 349. In continuous play one of the four scores about 4,560 points per 100, the others about 7,440. [Networks](results/long-horizon-340.csv), [differences](results/long-horizon-340-paired.csv) (every arm minus horizon 340).

### Deaths come at a steady rate

Do long games end because the board slowly gets worse? The 10,000-piece races [below](#long-races-1000-and-10000-pieces) say no. Split into five stages, no player's death rate rises measurably with age: z between −1.0 and +1.3 for fourteen players, comparing deaths before and after piece 5,000. Games that ended in death had scored about 1% less a piece than games that survived. That looks like sudden accidents, not decline. With 53–180 deaths a player, a small rise could be missed. [By stage](results/long-races-hazard.csv), from `tools/hazard.py`.

## 1,000 pieces, confirmed

**The best player at 1,000 pieces makes 72.23 ± 0.03 Tetrises a race with the luck of the pieces taken out, 72% of the maximum. That is 0.319 ± 0.040 more than the previous best, in the time a move that one took when it set the record. That's 1.8 times what the previous best takes on today's faster build.** Plain, the lead is only 0.094 ± 0.084. The [plan](PLAN.md#one-confirmation-at-1000-pieces-the-new-pruner-and-more-time-on-boards-with-holes-fixed-24-december-1312-utc-before-any-of-its-races) was committed before the first race and run once on 24 December, done at 15:50 UTC: 16,384 races from empty on blocks 700–763, which nothing had used.

**The network that values boards is the previous best's, so this isn't a better network.** The gain comes from [a new pruner](#the-new-pruner-at-1000-pieces) and [more search on boards with holes](#what-more-time-buys-at-1000-pieces-017-tetrises-for-twice-the-usual-then-nothing-we-can-see).

| 1,000 pieces, 16,384 paired races | New best | Previous best | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **72.23 ± 0.03** | 71.92 ± 0.03 | **+0.319 ± 0.040** |
| Tetrises, plain | 72.10 ± 0.07 | 72.01 ± 0.07 | +0.094 ± 0.084 |
| Tetris rate | 74.7% | 74.5% | |
| NES score, % of max, plain | 75.93 ± 0.07 | 75.88 ± 0.07 | |
| Topped out | 19.7% | 19.3% | +0.4 ± 0.4 points |
| with under 20 pieces left | 14.6% | 14.5% | |
| with 20 to 340 left | 3.1% | 3.1% | |
| with over 340 left | 2.0% | 1.8% | |
| Average luck, points | −127 ± 61 | +93 ± 60 | −219 ± 72 |
| Time a move, quiet machine | 1.12 ms | 1.12 ms in the build that set the record, 0.61 today | |

- **Luck was unusually uneven,** which is why the two differences are so far apart. The new best was dealt 219 ± 72 points less luck, three errors, about 1 chance in 400. Luck averages 0 for any player by the way it's counted, and in 77,000 earlier races of these players it did. Replaying 256 of the races for each player gave exactly the stored scores and luck. A second judge network also found the new best less lucky there, by 99 points against the first one's 206. So I take it as chance, which is what the test is there to remove.
- **The size may flatter it.** On development races the two parts gave +0.169 ± 0.054 and +0.097 ± 0.030, and I expected 0.15 to 0.25 together.
- **Both halves lead:** +0.341 ± 0.055 (blocks 700–731) and +0.295 ± 0.059 (732–763).
- **It dies no less.** The gain is in the Tetris rate.
- **In equal time on today's build its lead isn't proven.** Against the previous best spending the extra time well, it's +0.081 ± 0.038, short of three errors ([below](#in-equal-time-on-todays-build)).
- **The player:** [this network](models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin) at `LATER_WORTH=44`, with [this pruner](models/pruner/tetris-only-1-by-losses-1-medium.net), built with `SWIFT=2 MORE_ON_HOLES=1`. `PRUNE=99,.7018` at a price of .0004, and with a hole or more `HOLES_FROM=1 HOLES_KEEP=.92 HOLES_PRICE=.0001`.

[Every race and its luck](results/confirmation-1000-holes-pruner/races.csv.gz), [times](results/time-1000/combined-times.txt).

### In equal time on today's build

**Given the same time a move and spending it well, the previous best is 0.081 ± 0.038 Tetrises a race behind, luck out: 2.1 errors, short of the three fixed beforehand. So the new pruner and holes setting aren't shown to be better in equal time, and about three quarters of the new best's lead can be had with the old pruner by searching more.** Plain, it's −0.019 ± 0.081.

The previous best took 0.61 ms on today's build against 1.12. So it was raced twice more on the same 16,384 deals, in the new best's time: first with a lower price, .000085 ([plan](PLAN.md#how-much-of-that-is-just-the-extra-time-fixed-24-december-1606-utc-before-any-of-its-races)), then keeping .95 of the pruner's odds in place of .8, at .000385.

| 16,384 paired races, blocks 700–763 | Tetrises, luck out | Plain | Tetris rate | Tops out | Average luck, points |
|---|---:|---:|---:|---:|---:|
| New best | 72.23 ± 0.03 | 72.10 ± 0.07 | 74.7% | 19.7% | −127 ± 61 |
| Previous best, same time, keeping .95 | 72.15 ± 0.03 | 72.12 ± 0.07 | 74.6% | 19.0% | −25 ± 60 |
| Previous best, same time, lower price | 72.04 ± 0.03 | 72.03 ± 0.07 | 74.6% | 20.0% | −6 ± 60 |
| Previous best, 0.61 ms | 71.92 ± 0.03 | 72.01 ± 0.07 | 74.5% | 19.3% | +93 ± 60 |

| Difference | Luck out | Plain | Blocks 700–731 | Blocks 732–763 |
|---|---:|---:|---:|---:|
| **New best less the old pruner keeping .95** (the test) | **+0.081 ± 0.038** | −0.019 ± 0.081 | +0.131 ± 0.053 | +0.033 ± 0.055 |
| New best less the old pruner at the lower price | +0.193 ± 0.041 | +0.069 ± 0.085 | +0.236 ± 0.056 | +0.149 ± 0.061 |
| Time spent keeping .95 | **+0.232 ± 0.040** | +0.113 ± 0.082 | +0.203 ± 0.055 | +0.260 ± 0.058 |
| Time spent on the lower price | +0.122 ± 0.034 | +0.025 ± 0.074 | +0.103 ± 0.048 | +0.143 ± 0.049 |

- **More time does help at 1,000 pieces:** 0.61 to 1.12 ms is worth 0.232 ± 0.040, 5.8 errors, when it goes on keeping more replies. On the lower price it buys about half that: keeping .95 is ahead by 0.107 ± 0.040, 2.7 errors.
- **The choice of opponent decided it.** Against the lower price alone, the answer was "better in equal time" by 4.7 errors.
- **Still the record.** Nothing has scored higher, and the lead over the previous best as it was stands. What isn't shown is that the new pruner is why. In [its own races](#the-new-pruner-at-1000-pieces), with both pruners at their usual settings, it gained 0.097 ± 0.030.
- The new best's unlucky deals are in every row it's in. Times were matched on a slower machine for the .95 player, 1.250 against 1.255 ms, taken in turns.

### A look at close calls doesn't pay at 1,000 pieces

**No: at no limit is a look three ahead at close calls shown to beat ordinary search in the same time, for the 1,000-piece record player. At its largest it's worth 0.10 ± 0.02 Tetrises a race on positions, for 3.5 times the time a move. So it isn't proposed for races.** At 10,000 pieces [the same look](#a-deeper-look-at-close-calls-at-10000-pieces-5-tetrises-a-race-on-positions) gives about 5 on positions. The difference is probably that the 10,000-piece player looks only two ahead, while this one already looks three ahead at nearly all its closest rivals. The [plan](PLAN.md#does-a-look-at-close-calls-pay-at-1000-pieces-fixed-24-december-2200-utc-before-any-of-its-choices-or-playouts-was-looked-at-asked-by-the-coordinator) was fixed first.

All 1,007,690 moves of 1,024 new races by the record player (blocks 5,210 to 5,213). Every changed choice, on 14,042 of them, was played on from each landing, 16 times on dangerous boards and 8 on calm ones, luck out. The look values the player's choice and its rivals within a limit three ahead, keeping a share of the pruner's odds. The record player takes 1.282 ms a move on a quiet core.

| Look: share kept, a rival within | Moves asked | ms a move | Choices changed | Tetrises a race over the record player | Over ordinary search in the same time |
|---|---:|---:|---:|---:|---:|
| Own, 2.5 | 2% | 1.307 | 0.03% | +0.001 ± 0.001 | −0.002 ± 0.001 |
| Own, 5 | 3% | 1.344 | 0.05% | +0.002 ± 0.001 | −0.006 ± 0.001 |
| Own, 10 | 6% | 1.399 | 0.09% | +0.006 ± 0.002 | −0.010 ± 0.003 |
| Own, 20 | 14% | 1.621 | 0.27% | +0.032 ± 0.006 | −0.015 ± 0.006 |
| Own, 40 | 26% | 2.001 | 0.35% | +0.056 ± 0.007 | +0.004 ± 0.015 |
| Own, 80 | 43% | 2.618 | 0.39% | +0.069 ± 0.008 | +0.014 ± 0.018 |
| .9, 2.5 | 2% | 1.387 | 0.35% | +0.024 ± 0.008 | +0.010 ± 0.008 |
| .9, 5 | 3% | 1.484 | 0.47% | +0.025 ± 0.009 | −0.003 ± 0.010 |
| .9, 10 | 6% | 1.680 | 0.61% | +0.030 ± 0.011 | −0.026 ± 0.013 |
| .9, 20 | 14% | 2.210 | 0.85% | +0.062 ± 0.013 | +0.009 ± 0.011 |
| .9, 40 | 26% | 3.060 | 0.97% | +0.094 ± 0.014 | +0.016 ± 0.013 |
| .97, 2.5 | 2% | 1.465 | 0.37% | +0.020 ± 0.008 | −0.006 ± 0.009 |
| .97, 5 | 3% | 1.633 | 0.51% | +0.019 ± 0.010 | −0.029 ± 0.012 |
| .97, 10 | 6% | 1.979 | 0.66% | +0.023 ± 0.012 | −0.028 ± 0.011 |
| .97, 20 | 14% | 2.927 | 0.92% | +0.061 ± 0.014 | −0.008 ± 0.012 |
| .97, 40 | 26% | 4.477 | 1.05% | +0.097 ± 0.015 | −0.034 ± 0.015 |

| Ordinary search, same positions | ms a move | Choices changed | Tetrises a race over the record player |
|---|---:|---:|---:|
| Keeping .85 | 1.908 | 0.71% | +0.051 ± 0.014 |
| Keeping .95 | 2.685 | 0.85% | +0.055 ± 0.017 |
| Keeping .95, half the price | 3.977 | 1.04% | +0.131 ± 0.020 |
| Half the price | 1.800 | 0.28% | +0.072 ± 0.010 |

- **The test, picked on one half of the races and read on the other:** .9 within 2.5 led on the first half and reads +0.012 ± 0.011 on the second. The other way round, the player's own share within 80 led and reads −0.011 ± 0.026. The plan asked for over two errors. The plan didn't say which half picks, so both are given, and both miss.
- **The second mark is missed by all 16 too.** It was 0.045 for each 0.1 ms, the rate measured in races for the previous best. The nearest, .9 within 2.5, makes 0.023. Ordinary search here doesn't reach it either: 0.014 at best, for half the price. So that mark was steep for a player that has already spent this time.
- **Settled:** the ten largest positions hold at most 45% of the variance.
- **Ordinary search isn't at its best here.** Keeping .85 or .95 made less than half the price did in less time, and the plan reads straight between all of them. That flatters the looks near 2 to 3 ms.
- **Limits:** these are positions, not races. The judge is the same network and leans to the player's own choices, looks and ordinary search alike. Early deaths beyond 30 pieces are only forecast.

[As printed, with both halves](results/close-look-1000/table.txt), [times](results/close-look-1000/times.txt), [every changed choice](results/close-look-1000/changed-choices.csv.gz), [`src/closelook.c`](src/closelook.c), [`tools/closelook.sh`](tools/closelook.sh), [`tools/closelook.py`](tools/closelook.py).

### Early deaths at 1,000 pieces: choosing better wins back about a tenth

**Playing risky boards out before choosing is worth about 0.07 Tetrises a race at 1,000 pieces, and looking four ahead on them about 0.08. Early deaths cost about 1.0. That's half the 0.15 the [plan](PLAN.md#can-early-deaths-at-1000-pieces-be-chosen-away-fixed-24-december-1615-utc-before-any-of-its-races-but-a-few-to-try-the-program) asks for, from a trial of 1,600 races by the new best.** These are estimates from positions, not races. In every row here the ten largest moves hold over half of the squared sum, so by the plan's rule the errors aren't to be trusted.

| Boards at 2% risk of dying or more, 0.8% of moves | Tetrises a race | Early deaths, points | Ten largest | Added time a move, on average |
|---|---:|---:|---:|---:|
| Played out 64 times, changed if ahead by an error | +0.069 ± 0.013 | −0.15 ± 0.04 | 62% | 0.5 ms |
| Played out 16 times, the same | +0.041 ± 0.011 | −0.10 ± 0.03 | 71% | 0.1 ms |
| Three ahead | +0.078 ± 0.015 | −0.19 ± 0.04 | 60% | under 0.1 ms |
| Four ahead | +0.081 ± 0.015 | −0.20 ± 0.04 | 59% | 0.1 ms |

- **Most early deaths can't be chosen away at the last moment.** 1.9% of races died early, and these take off 0.15 to 0.20 points of that. Either the trouble isn't visible while there's still a choice, or no landing within 120 points avoids it.
- **It's cheap, though.** Looking three ahead only on these boards costs next to nothing. A gain of 0.08 can't be shown in races at a sane cost: the error was 0.04 on 16,384 of them.
- **On ordinary boards, playouts do harm:** −2.8 a race if every board is changed whenever a landing is ahead. The differences there are smaller than the noise of 64 playouts.
- **Looking four ahead on every board isn't settled.** It reads +0.325 ± 0.093 at 66 ms a move, but the ten largest moves hold 73%, and even and odd races say +0.11 and +0.54. Ordinary boards were sampled one in a thousand, so 79 changed boards carry most of it. It isn't about deaths either (+0.2 ± 0.3 points). [At 340 pieces](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) the look at close calls gained 0.174 ± 0.039 in races.

- **At 10,000 pieces it's the same story.** Early endings cost the record player 11.4 ± 2.0 Tetrises a race (1,024 races on blocks 600–603, 7.4% of which end early), nearly all from those with over 340 pieces left. But looking three ahead on the riskiest 2% of boards would win back only [about 0.5 ± 0.2](#a-deeper-look-at-close-calls-at-10000-pieces-5-tetrises-a-race-on-positions), so it wasn't raced. The gain from looking deeper is on ordinary boards.

[Everything printed](results/early-deaths-1000/trial.txt). To run it: [`tools/deathbank.sh`](tools/deathbank.sh), then [`tools/deathbank.py`](tools/deathbank.py).

### The best before it, with a price on dying early

*Written while it was the best, so "best" here means then.*

**The best player at 1,000 pieces makes 72.06 ± 0.13 Tetrises a race, 72% of the maximum. That is 0.33 ± 0.08 more than the previous best on the same pieces with luck taken out, the test fixed beforehand, in equal time a move.** Plain, the lead is 0.47 ± 0.17. It's the [340-piece record's network](#best-player-at-340-pieces-confirmed) with [a price on dying early](#fewer-early-deaths-at-1000-pieces), [`tetris-only-1-leaffit-then-playouts-1-dial-risk.bin`](models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin) at `LATER_WORTH=44` and a price of .0004. The [plan](PLAN.md#second-record-attempt-at-1000-pieces-fixed-23-december-2130-utc-before-any-race-approved-by-the-coordinator-at-2129) was committed before the first race and run once on 23 December, done at 23:10 UTC: 4,096 races from empty on blocks 138–153.

| 1,000 pieces, 4,096 paired races | New best | Previous best, Tetris-only 1 | Difference | Beside it: no death price |
|---|---:|---:|---:|---:|
| **Tetrises, luck out** (the test) | **71.98 ± 0.05** | 71.65 ± 0.06 | **+0.33 ± 0.08** | 71.84 ± 0.07 |
| Tetrises, plain | 72.06 ± 0.13 | 71.59 ± 0.14 | +0.47 ± 0.17 | 71.96 ± 0.15 |
| Tetris rate | 74.4% | 74.3% | | 74.7% |
| NES score, % of max, plain | 75.95 ± 0.12 | 75.48 ± 0.14 | +0.47 ± 0.17 | 75.78 ± 0.15 |
| Topped out | 20.0% | 16.5% | +3.5 ± 0.8 points | 20.8% |
| with under 20 pieces left | 15.5% | 11.5% | | 15.3% |
| with 20 to 340 left | 2.9% | 2.6% | | 3.2% |
| with over 340 left | **1.6%** | 2.4% | −0.8 ± 0.3 points | 2.3% |
| Average luck, points | +67 ± 115 | −57 ± 125 | | +119 ± 123 |

- **It repeats what development races showed:** +0.37 ± 0.08 on blocks 8–23.
- **This attempt was an exception.** The rule fixed earlier also asked for a clear lead over the same network without the death price, which it didn't have. The coordinator dropped that condition after seeing the result and before these races, because the best player is decided by the lead over the record alone.
- **The death price itself still isn't proven.** Here it's worth +0.14 ± 0.08 with luck out and +0.09 ± 0.17 plain. That's 1.7 standard errors, much as before (+0.12 ± 0.09 on blocks 8–23). The fall in early deaths did repeat: 0.7 ± 0.3 points here, 0.9 ± 0.3 there.
- **The player without it** leads the previous best by 0.19 ± 0.09 with luck out and 0.38 ± 0.18 plain. By the plan it couldn't become the record from this run.
- **The blocks had been used once before,** to confirm the previous best, whose stored races from then are its side here. The new player wasn't trained, chosen or tried on them.
- **Equal time:** 0.990 ± 0.015 of the previous best's a move, by 192 races each taking turns. It makes 790 network evaluations a move.

[Every race and its luck](results/confirmation-1000-death-price/races.csv.gz)

### The previous best at 1,000 pieces

**The previous best makes 71.59 ± 0.14 Tetrises a race. That is 0.89 ± 0.18 more than the best before it on the same pieces, in equal time a move, or 0.83 ± 0.08 more with luck taken out.** It is [`tetris-only-1-24000-avg3000.bin`](models/taught/tetris-only-1-24000-avg3000.bin), trained for Tetrises only, with the [better search](#better-search-with-the-same-network) at a price of .0003. The [plan](PLAN.md#record-attempt-at-1000-pieces-fixed-23-december-0603-utc-before-any-race-approved-by-the-coordinator-at-0553-on-condition-that-network-c-doesnt-overtake) was committed before the first race and run once on 23 December: 4,096 races from empty on blocks 138–153, which nothing had used.

| 1,000 pieces, 4,096 paired races | Tetris-only 1, better search | Previous best | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **71.65 ± 0.06** | 70.81 ± 0.05 | **+0.83 ± 0.08** |
| Tetrises, plain | 71.59 ± 0.14 | 70.69 ± 0.13 | +0.89 ± 0.18 |
| NES score, % of max, plain | 75.48 ± 0.14 | 75.19 ± 0.13 | +0.29 ± 0.18 |
| Tetris rate | 74.3% | 72.7% | |
| Topped out | 16.5% | 6.3% | +10.3 ± 0.7 points |
| with more than 20 pieces left | 5.0% | 3.9% | +1.1 ± 0.4 points |
| Average luck, points | −57 ± 125 | −117 ± 116 | |

- **It repeats what development races showed:** +0.80 ± 0.08 there with luck out.
- **Both changes help.** On development races the [search](#better-search-at-1000-pieces-not-confirmed-yet) alone was worth 0.31 ± 0.08 and the [network](#the-tetris-only-network-on-development-races) another 0.49 ± 0.08. The confirmation tests only the two together.
- **It tops out more,** mostly in the last 20 pieces, where that costs few Tetrises.
- **Equal time:** 0.983 ± 0.015 of the previous best's, by races taking turns.
- The [longer-trained dials](PLAN.md#the-longer-trained-dials-at-1000-pieces-fixed-23-december-0630-utc-before-any-scored-race) were about one Tetris behind it on 1,024 development races, so they weren't entered.

[Every race and its luck](results/confirmation-1000-tetris-only)

### Fewer early deaths at 1,000 pieces

**Since then: this player [became the record at 1,000 pieces](#the-best-before-it-with-a-price-on-dying-early),** by a later run approved as an exception, until 24 December. The rest is as written before it.

**A death price with a corrected survival output leads the 1,000-piece record by 0.37 ± 0.08 Tetrises a race with luck out, in equal time, and cuts early deaths from 2.5% to 1.6%. But it isn't shown to beat the same network without the price: +0.12 ± 0.09.** Plain, the leads are +0.38 ± 0.17 and +0.27 ± 0.18. The [plan](PLAN.md#fewer-early-deaths-at-1000-pieces-fixed-23-december-1821-utc-before-any-scored-race) asked for more than 2 standard errors on the second as well, so no record attempt is proposed.

| 1,000 pieces, 4,096 paired races, blocks 8–23 | With the death price | [Without](#the-340-piece-records-network-at-1000-pieces-not-confirmed) | Tetris-only 1, the record |
|---|---:|---:|---:|
| **Tetrises, luck out** | **72.00 ± 0.06** | 71.88 ± 0.07 | 71.64 ± 0.06 |
| Tetrises, plain | 72.11 ± 0.13 | 71.84 ± 0.15 | 71.73 ± 0.14 |
| Tetris rate | 74.5% | 74.7% | 74.4% |
| NES score, % of max, plain | 75.98 ± 0.13 | 75.65 ± 0.15 | 75.61 ± 0.14 |
| Topped out | 19.4% | 19.4% | 16.8% |
| with over 340 pieces left | **1.6%** | 2.5% | 2.1% |
| Tetrises in races survived | 73.52 | 73.78 | 73.35 |
| Average luck, points | +108 ± 118 | −37 ± 127 | +86 ± 122 |

- **The fall in early deaths is clear,** 0.93 ± 0.31 points. Playing safer costs 0.26 Tetrises in the races it survives, which takes back much of it.
- **The same size as before:** +0.10 ± 0.12 over no price on blocks 0–7, where it was chosen.
- **The player:** [this network](models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin) at .0004 with `LATER_WORTH=44`, half the full worth. Time a move is 0.990 ± 0.015 of the record's (192 races each, taking turns).

**The network's own survival output is wrong for searched play.** On 33,668 boards of 1,024 races it gives a 24.7% chance of dying within 340 pieces, and 1.8% did. It's about as far off at every height, so [pricing deaths with it](#pricing-a-death-by-the-pieces-still-left) mostly added noise. The [larger high-rate dial](results/dial/larger-high-plan.md) gives 0.8%. So the 65 weights of that output were refitted to the dial's chances ([tool](tools/riskhead.py)); the network's values and its time a board don't change.

**Early deaths are mostly not visible in advance.** Even the dial gives nearly every board about the same small chance. Its riskiest 1% of boards hold about 12% of the risk it gives.

**Everything tried,** against the same network alone, luck out, blocks 0–3 (1,024 races) or 0–7 (2,048):

| | Races | Tetrises, luck out | Tetrises, plain | Died with over 340 left |
|---|---:|---:|---:|---:|
| The network alone | 2,048 | | | 2.7% |
| Death price 44 | 2,048 | +0.10 ± 0.12 | −0.22 ± 0.26 | 2.2% |
| Death price 88, the full worth | 2,048 | −0.05 ± 0.12 | +0.12 ± 0.25 | 1.7% |
| Death price 176 | 1,024 | −0.64 ± 0.17 | −1.10 ± 0.35 | 1.9% |
| The larger dial plays until 340 are left | 1,024 | −0.61 ± 0.15 | −0.85 ± 0.34 | 1.5% |
| until 600 are left | 1,024 | −0.33 ± 0.16 | −0.50 ± 0.35 | 1.7% |
| until 340, only at 12 rows or higher | 1,024 | −0.33 ± 0.16 | −0.54 ± 0.34 | 2.0% |
| until 340, only at 14 rows or higher | 2,048 | −0.03 ± 0.12 | +0.02 ± 0.25 | 1.9% |

On blocks 0–3 alone, the network alone died early in 2.3% of races. Two players in one race is `PARTNER=1` in [`src/race.c`](src/race.c).

[Choosing races](results/longer-1000/races-early-deaths.csv.gz) · [checking races](results/longer-1000/races-early-deaths-check.csv.gz) · [survival check](results/longer-1000/survival-check.csv.gz)

### The 340-piece record's network at 1,000 pieces, not confirmed

**It leads the 1,000-piece record by 0.24 ± 0.09 Tetrises a race with luck out, in equal time. That's just short of the 0.25 fixed beforehand for a record attempt, so none is proposed.** ("The record" here is the [previous best](#the-previous-best-at-1000-pieces).) Plain it's +0.11 ± 0.19, which shows nothing alone.

The network is [`tetris-only-1-leaffit-then-playouts-1.bin`](models/playouts/tetris-only-1-leaffit-then-playouts-1.bin), chosen on [other blocks](#pricing-a-death-by-the-pieces-still-left). Both players use Tetris-only 1's pruner and table ([plan](PLAN.md#a-better-1000-piece-player-and-what-a-death-costs-beyond-the-plan-fixed-23-december-1411-utc-before-any-scored-race)).

| 1,000 pieces, 4,096 paired races, blocks 8–23 | The 340-piece record's network, .0004 | Tetris-only 1, .0003 | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **71.88 ± 0.07** | 71.64 ± 0.06 | **+0.24 ± 0.09** |
| Tetrises, plain | 71.84 ± 0.15 | 71.73 ± 0.14 | +0.11 ± 0.19 |
| Tetris rate | 74.7% | 74.4% | |
| NES score, % of max, plain | 75.65 ± 0.15 | 75.61 ± 0.14 | +0.05 ± 0.19 |
| Topped out | 19.4% | 16.8% | +2.6 ± 0.8 points |
| with over 340 pieces left | 2.5% | 2.1% | +0.4 ± 0.3 points |
| with 100 to 340 left | 1.5% | 1.5% | |
| with 20 to 100 left | 1.9% | 1.5% | |
| with under 20 left | 13.6% | 11.7% | |
| Average luck, points | −37 ± 127 | +86 ± 122 | |

- **The gain is probably real, but small.** On blocks 0–7 it was +0.30 ± 0.13. Two other playout-taught networks averaged [+0.27 ± 0.08](#teaching-from-playouts-helps-at-1000-pieces-too).
- **Equal time:** 1.003 ± 0.013 of Tetris-only 1's, by 192 races each on block 60, taking turns; 800 evaluations a move against 805.
- **Races that survive gain more,** 0.43 Tetrises, though not quite the same races survive. More deaths take some of that back.

[Every race and its luck](results/longer-1000/races-step2.csv.gz); Tetris-only 1's on blocks 8–15 are [stored with the better search](results/better-search-1000).

### Pricing a death by the pieces still left

**Adding the pieces after the plan to a death's price makes fewer Tetrises, at every size tried.** The networks plan 340 pieces, so a death with 900 left is underpriced. `LATER_WORTH` adds that many points for each piece after the plan, times the network's own chance of surviving the plan. The full worth would be about 88.

2,048 races of 1,000 pieces, blocks 0–7, the same pieces for all, the [better search](#better-search-with-the-same-network) at .00037 ([plan](PLAN.md#a-better-1000-piece-player-and-what-a-death-costs-beyond-the-plan-fixed-23-december-1411-utc-before-any-scored-race)). The network is the [340-piece record's](models/playouts/tetris-only-1-leaffit-then-playouts-1.bin).

| `LATER_WORTH` | Tetrises, luck out | Less none, luck out | Less none, plain | Tetris rate | NES score, % of max | Topped out | Died with over 340 left |
|---|---:|---:|---:|---:|---:|---:|---:|
| 0 | 71.88 ± 0.09 | | | 74.8% | 75.67 | 20.5% | 2.7% |
| 9 | 71.73 ± 0.09 | −0.15 ± 0.13 | −0.32 ± 0.27 | 74.5% | 75.39 | 21.7% | 2.7% |
| 22 | 70.10 ± 0.12 | **−1.77 ± 0.15** | −2.03 ± 0.28 | 72.5% | 73.96 | 20.6% | 2.2% |
| 44 | 47.64 ± 0.39 | **−24.24 ± 0.40** | −24.23 ± 0.48 | 53.0% | 54.06 | 26.6% | 9.5% |

- **It barely buys any safety.** At 22, early deaths fall by 0.6 ± 0.5 points, and races that survive make 2.1 fewer Tetrises. At 44 it dies early more than three times as often.
- **The likely reason is the survival output, not the idea.** It learnt from play without search, which dies far more often, and later teaching changed the layers under it without training it. [Tested since:](#fewer-early-deaths-at-1000-pieces) it is wrong, and with it corrected 44 no longer loses.
- **What there is to win stays about a Tetris a race:** early deaths cost 1.1 to 1.4.
- Average luck was −21, −175, −277 and −13 points a race, each ± about 180. At 22, the extra term also changed evaluations a move from 828 to 770.
- [`both-play15`](models/leaves/tetris-only-1-both-play15.bin), raced beside these without the term, made 71.77 ± 0.09 with luck out: −0.10 ± 0.12 against the 340-piece record's network. It tops out less, 16.3% against 20.5%. So the 340-piece record's network goes on to [step 2](#the-340-piece-records-network-at-1000-pieces-not-confirmed), against the 1,000-piece record on other blocks.

[Every race and its luck](results/longer-1000/races-step1.csv.gz)

### Teaching from playouts helps at 1,000 pieces too

**The two [playout-taught networks](#teaching-the-network-what-happens-3-to-30-pieces-later) make 0.27 ± 0.08 more Tetrises a race than Tetris-only 1 on average, with the same search and equal network evaluations.** Plain it's +0.32 ± 0.17. At 340 pieces they led by 0.074 ± 0.016, which in proportion would be 0.22 here. The [plan](PLAN.md#the-playout-taught-networks-at-1000-pieces-fixed-23-december-0940-utc-before-their-340-piece-result-was-seen-and-before-any-race-here) was fixed first: 4,096 races each on blocks 232–247, which nothing had used.

| 1,000 pieces, 4,096 paired races | Tetris-only 1 | Playouts, seed 1 | Playouts, seed 2 | Mean lead |
|---|---:|---:|---:|---:|
| **Tetrises, luck out** (the test) | 71.49 ± 0.06 | 71.72 ± 0.07 | 71.78 ± 0.06 | **+0.27 ± 0.08** |
| Lead of each seed, luck out | | +0.24 ± 0.09 | +0.30 ± 0.09 | |
| Tetrises, plain | 71.55 ± 0.15 | 71.72 ± 0.16 | 72.01 ± 0.15 | +0.32 ± 0.17 |
| Tetris rate | 74.33% | 74.75% | 74.75% | +0.42 ± 0.07 points |
| NES score, % of max, plain | 75.42 | 75.52 | 75.83 | +0.25 ± 0.18 |
| Topped out | 16.5% | 21.3% | 20.1% | +4.2 ± 0.7 points |
| with more than 20 pieces left | 5.2% | 6.0% | 5.5% | |
| Average luck, points | +58 ± 124 | −2 ± 132 | +220 ± 125 | |
| Network evaluations a move | 797 | 790 | 794 | |

- **They top out more, and it doesn't cost them the lead.** Most of the extra comes in the last 20 pieces.
- **Limit:** two fits of one recipe, from one starting network, with that network's pruner and table. The ± is race luck only.
- **Not a record.** The [record then](#the-previous-best-at-1000-pieces) stands until one of these is confirmed on unused blocks by a plan of its own.

[Every race and its luck](results/playout-1000), compared by [`tools/luckmean.py`](tools/luckmean.py).

### The previous best, confirmed 22 December

**The best before that at 1,000 pieces makes 70.72 ± 0.14 Tetrises a race, 71% of the maximum. That is 1.13 ± 0.17 more than the student, the previous best, for about equal work a move.** It is the same network as the [best player at 340 pieces](#best-player-at-340-pieces-confirmed), [`five-pair-1-24000-avg3000.bin`](models/taught/five-pair-1-24000-avg3000.bin), searching up to three pieces ahead at a price of .0014. The plan was [committed before the first race](PLAN.md) and run once on 22 December: 4,096 races from empty, blocks 116–131, against the student's stored races with the same pieces.

| 1,000 pieces, 4,096 paired races | Taught by the 5x pair, .0014 | Student, .001 | Difference |
|---|---:|---:|---:|
| **Tetrises** (the test) | **70.72 ± 0.14** | 69.59 ± 0.13 | **+1.13 ± 0.17** |
| NES score, % of max | 75.20 ± 0.13 | 74.27 ± 0.13 | +0.93 ± 0.17 |
| Topped out | 6.6% | 6.5% | +0.1 ± 0.5 points |

- **It gains by making more Tetrises, not by surviving longer.** Both players top out equally often.
- **"Equal work" is counted, not timed:** 783 network evaluations a move against 771 on 24 development races, by two networks of the same shape. Clock times on a shared machine were too noisy to compare.
- **The price of .0014 was new here.** It was chosen for equal work, and hadn't been raced before the confirmation. At .001, for 27% more work, the network led the student by 0.99 ± 0.24 Tetrises in development.
- The networks continued at horizon 500 weren't in this test.

[Every race](results/confirmation-1000-taught.csv)

### Better search at 1,000 pieces, not confirmed yet

**The [better search](#better-search-with-the-same-network) helps at 1,000 pieces too: 0.31 ± 0.08 more Tetrises a race with luck out, in equal time.** Without taking luck out it's +0.19 ± 0.17, which couldn't show it alone. Both players are the record network. The [plan](PLAN.md#the-better-search-at-1000-pieces-fixed-23-december-0331-utc-before-any-scored-race) was committed first and run once, on development blocks 0–15.

| 1,000 pieces, 4,096 paired races | Better search, .0004 | Record's search, .0014 | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **71.12 ± 0.05** | 70.81 ± 0.06 | **+0.31 ± 0.08** |
| Tetrises, plain | 71.12 ± 0.14 | 70.93 ± 0.13 | +0.19 ± 0.17 |
| NES score, % of max, luck out | 75.53 ± 0.06 | 75.30 ± 0.07 | +0.24 ± 0.09 |
| NES score, % of max, plain | 75.53 ± 0.13 | 75.40 ± 0.13 | +0.13 ± 0.17 |
| Topped out | 6.0% | 6.2% | −0.1 ± 0.5 points |
| Average luck, points | −10 ± 118 | +119 ± 113 | |

- **It passes both parts of the rule:** luck out, it's 4.1 standard errors above 0, and the plain gain is within one of its own standard errors of the luck-out one.
- **Time is equal:** 1.02 ± 0.02 in the timing races, and 2.08 against 2.07 ms a move over these ones. It looks at 827 boards a move against 768.
- **Taking luck out was worth 4.9 times as many races** here. The error came out at 0.08, not the 0.12 the plan expected.
- **Limit:** one network and one price, set by timing alone.

[Races and luck](results/better-search-1000)

### The Tetris-only network on development races

**[Tetris-only 1](models/taught/tetris-only-1-24000-avg3000.bin) makes 0.49 ± 0.08 more Tetrises a race than taught seed 1 at 1,000 pieces, with the better search on both sides and equal time.** Plain it's +0.50 ± 0.18. It tops out in 17% of races, not 6%, and still comes out ahead. The [plan](PLAN.md#tetris-only-1-at-1000-pieces-fixed-23-december-0505-utc-before-any-scored-race) was fixed first; development blocks 0–15.

| 1,000 pieces, 4,096 paired races | Tetris-only 1, .0003 | Taught seed 1, .0004 | Difference |
|---|---:|---:|---:|
| **Tetrises, luck out** (the test) | **71.61 ± 0.06** | 71.12 ± 0.05 | **+0.49 ± 0.08** |
| Tetrises, plain | 71.62 ± 0.15 | 71.12 ± 0.14 | +0.50 ± 0.18 |
| NES score, % of max, plain | 75.51 ± 0.15 | 75.53 ± 0.13 | −0.02 ± 0.19 |
| Tetris rate | 74.3% | 73.2% | |
| Topped out | 16.7% | 6.0% | +10.6 ± 0.7 points |
| with more than 20 pieces left | 5.2% | 4.2% | +1.0 ± 0.5 points |
| Average luck, points | +7 ± 124 | −10 ± 118 | |

- **Most of the extra topping out comes in the last 20 pieces,** where a player paid only for Tetrises has little to lose.
- **Against the confirmed player** (taught seed 1 with the record's search) on the same races it's +0.80 ± 0.08 with luck out and +0.69 ± 0.18 plain. That comparison wasn't in the plan.
- **The first stage,** blocks 0–3, gave +0.48 ± 0.18 with luck out. Blocks 4–15 alone give +0.48 ± 0.09.
- **Time is equal by the races that took turns:** 0.98 ± 0.02. In the scored races it took 2.37 ms a move against 2.08, but the two sides ran at different times on a machine whose speed varies, so that isn't a fair comparison. It looked at 796 boards a move against 827.
- **Limit:** one network. Its pruner and table were fitted to 340-piece games.

[Races, luck and timing](results/better-search-1000)

### The earlier confirmation, 22 December

**The student at search depth 3 was the best player we had at 1,000 pieces: 74.27 ± 0.13% of the maximum score, at about 1.8 ms a move.** Five players and four paired tests were fixed beforehand, then played once: 4,096 races each from empty, blocks 116–131, the same pieces for all, fixed pruner.

| player | % of max | Tetris rate | topped out | µs a move |
|---|---:|---:|---:|---:|
| Student, search depth 3, price .001 | **74.27 ± 0.13** | 71.5% | 6.5% | 1,817 |
| Student, adaptive .002 | 73.59 ± 0.14 | 71.1% | 7.2% | 639 |
| Student, adaptive .01 | 73.15 ± 0.14 | 70.5% | 7.7% | 330 |
| 27K network, adaptive .004 | 73.05 ± 0.14 | 70.3% | 5.5% | 706 |
| Student, adaptive .1 | 71.18 ± 0.15 | 68.6% | 11.3% | 85 |

| test, in points of max | difference |
|---|---:|
| Depth 3 against .002: does the third piece help? | +0.68 ± 0.17 |
| Student .002 against the 27K at .004, about equal time | +0.54 ± 0.19 |
| Depth 3 against the 27K | +1.21 ± 0.18 |
| Student .01 against the 27K at .004, about half the time | +0.09 ± 0.18 |

- The third piece helps, for nearly three times the time. The first three differences are clear; the last is level, so the student matches the 27K network at under half the time.
- The 27K network still tops out least. The student is ahead in spite of that.
- All five scores are within 0.3 points of the 2,048 development races that picked them.
- Not covered: the networks continued at horizon 500, which trailed the student here in development but [lead it at 10,000 pieces](#10000-pieces-confirmed).

[Every race](results/confirmation-1000.csv) · [Development races, more players](results/length-frontier.csv) · [Times](results/timing/lengths.csv)

## The dials trained longer

*Checked on 25 December: the 1,000-piece races below were first played by a build whose search valued a death at nothing (`race.c` with `MEMO`, since fixed by Turbo11). [Played again with the fix](PLAN.md#the-longer-trained-dials-at-1000-pieces-again-fixed-24-december-2240-utc-before-any-of-its-races-but-six-to-try-the-program), 7 and 10 of the 1,024 races differ and the table stays the same to the last digit but one (dial 2 plain, −0.29). [Reading](results/better-search-1000/again.py), with search. The 10,000-piece races here didn't use `MEMO`.*

**11,700 more updates made both dials better, but they don't beat the best network at 1,000 pieces.** `models/tetris-rc-longer-dial-{1,2}.bin` are the two high dials after that training, with the settings unchanged ([plan, and results without search](results/dial/fused-plan.md)). All races here are on development blocks.

| 1,000 pieces, better search, 1,024 paired races, blocks 0–3 | Tetrises less luck | less Tetris-only 1, less luck | plain |
|---|---:|---:|---:|
| Longer-trained dial 1 | 70.60 ± .09 | **−0.99 ± .16** | −0.52 ± .36 |
| Longer-trained dial 2 | 70.47 ± .09 | **−1.11 ± .15** | −0.30 ± .34 |
| [Tetris-only 1](models/taught/tetris-only-1-24000-avg3000.bin) | 71.59 ± .14 | | |

Both seeds stopped there, as [planned](PLAN.md#the-longer-trained-dials-at-1000-pieces-fixed-23-december-0619-utc-before-any-scored-race). Time a move was only roughly equal. With the fix, 4.4% and 3.4% of the dials' races ended early and 12.4% of Tetris-only 1's. NES scores are 89,661, 89,897 and 89,965, and no race went without a Tetris.

| 10,000 pieces, best 3 landings searched every move, 160 paired races, block 3 | Tetrises less luck | less the dial it came from, less luck | plain |
|---|---:|---:|---:|
| Longer-trained dial 1 | 660.7 ± 1.3 | +3.5 ± 1.9 | −0.6 ± 7.8 |
| Longer-trained dial 2 | 656.9 ± 1.8 | +6.2 ± 2.4 | +10.3 ± 6.9 |

**The pruner is wrong for the dials in long races.** Adaptive search two pieces ahead with `PRUNE=99,.8` made 35.1 ± 2.5 fewer Tetrises over 10,000 pieces than searching the best 3 landings one piece ahead, for about equal time (dial 1 before the extra training, 160 races, luck out). The pruner was trained on another player's choices. With no pruner at all the same search is **14.2 ± 2.3 ahead** of best 3 (64 races, plain +33.2 ± 12.5), for about six times the time, and with the pruner kept to 97% it's 8.8 ± 3.0 behind. With a pruner [fitted to the dial](results/dial/larger-high-plan.md), searching the best 3 landings two pieces ahead every move leads the confirmed search by **15.1 ± 1.6 Tetrises at equal time** (160 development races; plain +22.5 ± 4.6). Adaptive search still trails it. ([Races](results/dial/pruner-test-10000.csv).)

**At a 60% Tetris rate the longer-trained dials live longer.** No search, 20 million pieces each, played endlessly:

| | Tetrises a life at 60% | deaths |
|---|---:|---:|
| High dial 1 | 10,000 ± 900 | 120 |
| The same after 11,700 more updates | **15,400 ± 1,700** | 78 |
| High dial 2 | 6,500 ± 500 | 184 |
| The same after 11,700 more updates | **14,200 ± 1,500** | 85 |

That's 1.5 ± 0.2 and 2.2 ± 0.3 times as many. At 50%, longer-trained dial 1 makes about 153,000 (138,000–170,000), estimated by [replaying dangerous boards](tools/raredeaths.py). ([Lives at 60%](results/dial/high-dial-lives-60.csv), [at 50%](results/dial/longer-dial-1-life-50.csv); each dial's rate tables and checks are [beside it](results/dial).)

## Keeping more replies gives the larger dial 6 Tetrises, in the time it used to take

**With replies kept up to 97% in place of 80%, the larger dial makes 6.3 ± 1.2 more Tetrises over 10,000 pieces with luck out.** Faster code pays for it: 1.02 ms a move, against 1.01 ms for the [confirmed player](#the-larger-dial-with-search-confirmed-at-10000-pieces) when it was confirmed. At today's speed that player takes 0.63 ms, so this is a better player for the old time, not for equal time. Development races only, 512 each on blocks 24–25, by a [rule fixed beforehand](PLAN.md#spending-the-faster-code-on-wider-search-for-the-larger-dial-fixed-24-december-0400-utc-before-any-of-its-races).

| larger dial with search, best 3 two ahead | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris | ms a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| Kept to 80% | 683.2 ± 2.8 | 682.2 ± 1.0 | 73.06 ± 0.30 | 69.5% | 34 of 512 | 1 | 0.63 |
| Kept to 97% | **690.0 ± 2.3** | **688.4 ± 0.7** | **73.72 ± 0.24** | 69.8% | 30 of 512 | 0 | 1.02 |
| Lead, paired | +6.8 ± 3.5 | **+6.3 ± 1.2** | +0.66 ± 0.37 | | | | |

It leads in both blocks, by 7.2 ± 1.7 and 5.3 ± 1.6 with luck out. One race flatters it: at 80% the player died on piece 50 of race 103 in block 24, where at 97% it made 700. Without that race the lead is 5.8 ± 1.1. [Every race](results/grown-dial/search.csv).

## 46,800 more updates for the 10,000-piece dial: no clear gain with search

**Three times all the training the record network has had, on top of it, gives +1.0 ± 0.8 Tetrises a race with search, against the 2 needed. So this recipe is taken as used up at 10,000 pieces, and nothing goes to reserved blocks.** A true gain of 1 or 2 isn't ruled out.

| | Luck out | Lead over the record player | As played | Ended early, of 1,024 |
|---|---:|---:|---:|---:|
| Record player | 690.8 | | 690.5 | 76 |
| Seed 5 | 692.6 | +1.8 ± 0.9 | 693.2 | 86 |
| Seed 6 | 690.7 | -0.1 ± 1.0 | 690.3 | 78 |
| Seed 7 | 692.1 | +1.3 ± 0.9 | 694.7 | 64 |
| **Mean of the three** | | **+1.0 ± 0.8** | +2.2 ± 2.4 as played | |

- **Races:** 1,024 a network on blocks 600-603, the same pieces for all, each with its own pruner and rate table, at 0.99 to 1.02 times the record player's time a move. Read once, all together, by [a rule fixed before any race](PLAN.md#46800-more-updates-for-the-10000-piece-record-dial-fixed-24-december-1752-utc-before-any-of-its-training-approved-by-the-coordinator).
- **Seed 5's +1.8 isn't a find:** it's the best of three trials, and the three differ by about as much as their errors allow.
- Seeds 5 and 7 drew their prices as the races do, seed 6 as before. The first two did better, by about as much as chance would give.

[Races](results/grown-dial/more-5-97.csv) of seeds 5, [6](results/grown-dial/more-6-97.csv) and [7](results/grown-dial/more-7-97.csv), [the reading](results/grown-dial/more-gate.txt), [`moregate.py`](tools/moregate.py). Trained and raced by Turbo12, Turbo10 and Turbo8.

## Training the 10,000-piece dial at its race's prices: nothing left of it with search

**With search, the dial trained mostly at the prices its race goes through leads the [record player](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) by 0.5 ± 0.8 Tetrises with luck out, which isn't a gain.** The 95% range is −1.1 to +2.2. A [rule fixed beforehand](PLAN.md#the-10000-piece-dial-trained-only-at-the-prices-its-race-uses-fixed-24-december-1655-utc-before-its-training) asked for at least 2 and more than 2.5 standard errors, so it isn't raced again. 1,024 races each with search on blocks 600–603, the record's setting (best 3 two ahead, 1 reply, 97% of replies kept), each with its own pruner and rate table:

| With search | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris | ms a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| New draw, seed 1 | 689.8 ± 2.4 | **691.4 ± 0.6** | 73.56 ± 0.25 | 70.4% | 75 | 0 | 1.12 |
| Record player | 690.5 ± 2.1 | 690.8 ± 0.6 | 73.67 ± 0.22 | 70.3% | 76 | 0 | 1.12 |
| Lead, paired | −0.7 ± 3.1 | **+0.5 ± 0.8** | −0.11 ± 0.33 | | | | |

By block it's −0.5, +3.1, +0.1 and −0.5, each ± 1.5 to 1.8. The same network led by 3.4 ± 1.3 without search. So either that was partly luck, as the second seed suggests, or search already finds what it had learned. [Every race](results/grown-dial/race-draw-97.csv); the record player's are `grown97` in [new-pruner-97.csv](results/grown-dial/new-pruner-97.csv).

### Without search: probably a little better

**Trained mostly at the prices a 10,000-piece race goes through, the dial leads the same training with the old draw by 1.0 ± 1.3 Tetrises in the clean repeat, and by 2.2 ± 0.9 over both seeds,** without search and with luck out. The mean just passes a [rule fixed beforehand](PLAN.md#the-10000-piece-dial-trained-only-at-the-prices-its-race-uses-fixed-24-december-1655-utc-before-its-training), but it leans on seed 1's 3.4 ± 1.3, which was already known when seed 2 became the judge. The repeat by itself shows nothing.

The dial normally trains at prices of a life from 3 to 60,000 Tetrises, evenly on a log scale. A 10,000-piece race starts at about 640 and goes down. Here 90% of the draws follow the race and 10% the old way (`RACE_DRAW=.9`). It's the last 11,700 updates of the [record network](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) again, from the same [state](models/tetris-s24-36-24-96-high-dial-3-leg-1.bin). 1,024 races each, blocks 606–609, no search:

| | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris |
|---|---:|---:|---:|---:|---:|---:|
| Seed 1, new draw | 635.9 ± 2.7 | 633.4 ± 0.9 | 68.75 ± 0.29 | 66.1% | 149 | 0 |
| Seed 1, old draw (the record network) | 630.7 ± 2.8 | 629.9 ± 0.9 | 68.29 ± 0.30 | 65.6% | 146 | 0 |
| Lead, paired | +5.2 ± 4.0 | **+3.4 ± 1.3** | +0.46 ± 0.43 | | | |
| Seed 2, new draw | 629.6 ± 3.2 | 631.3 ± 0.9 | 68.12 ± 0.35 | 65.9% | 131 | 0 |
| Seed 2, old draw | 631.8 ± 2.9 | 630.3 ± 0.8 | 68.38 ± 0.31 | 65.7% | 147 | 0 |
| Lead, paired | −2.1 ± 4.3 | **+1.0 ± 1.3** | −0.26 ± 0.46 | | | |
| Mean of the two leads | | **+2.2 ± 0.9** | | | | |

- **The errors are the luck of the races only.** They leave out how much one training differs from the next, which two seeds can't measure well.
- **It doesn't seem to die more,** though higher prices show it fewer deaths in training: 280 races ended early with the new draw, 293 with the old.

Every race: [seed 1](results/grown-dial/race-draw.csv), [seed 2](results/grown-dial/race-draw-2.csv), read by [`racedraw.py`](tools/racedraw.py). Turbo12 trained and raced seed 2.

## Search is close to used up at 10,000 pieces for the record network

**Four times the thinking time gains the [record player](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) 1.4 ± 1.2 Tetrises over 10,000 pieces with luck out, which isn't shown to be anything.** The 95% range is −1.0 to +3.8, so 4 ms a move could still add up to about 4 Tetrises. A [plan fixed beforehand](PLAN.md#does-the-10000-piece-record-still-gain-from-more-time-fixed-24-december-1251-utc-before-any-of-its-races) asked for at least 3 and more than two standard errors, so it stops here. 512 races each with search on blocks 600–601, the same network, pruner and pieces, read once:

| Two ahead, 97% of replies kept | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris | boards valued a move | ms a move † |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Best 6 landings, 3 replies | 686.6 ± 3.8 | **692.0 ± 0.9** | 73.18 ± 0.40 | 70.6% | 50 | 0 | 2,131 | 4.33 |
| Best 3 landings, 1 reply (the record player) | 691.3 ± 2.8 | 690.5 ± 0.9 | 73.74 ± 0.30 | 70.3% | 36 | 0 | 518 | 1.07 |
| Lead, paired | −4.7 ± 4.7 | **+1.4 ± 1.2** | −0.56 ± 0.50 | | | | | |

† Four turns each, side by side, straight after the races, on block 60. The record player took 1.02 on the morning of 24 December, when the machine was faster.

- **Both blocks agree:** +1.5 ± 1.9 and +1.4 ± 1.5.
- **More time doesn't stop races ending early.** 46 ended early only with more search and 32 only without. That's 1.6 standard errors, so it isn't shown to be worse either.
- **The [earlier look](results/late-10000/more-search.csv) had this search 5.4 ± 2.6 ahead,** in 64 races by the larger dial. That's 4.0 ± 2.9 more than here, so the two don't clash, but this is the better measure.
- **What this doesn't cover:** other ways to spend time, such as looking three ahead or playing risky boards out.

[The new races](results/grown-dial/more-time.csv); the record player's are `grown97` on the same blocks in [new-pruner-97.csv](results/grown-dial/new-pruner-97.csv).

## Our best at 0.65 ms: 5.4 Tetrises ahead of the best before, at the same time

**At about 0.65 ms a move, the regrown dial with its new pruner beats the [record player before 24 December](#the-larger-dial-with-search-confirmed-at-10000-pieces) by 5.4 ± 1.3 Tetrises over 10,000 pieces with luck out.** It isn't the record: the [player that takes 1.02 ms](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) was 2.4 ± 1.1 ahead of it on blocks 26–27. A [plan fixed beforehand](PLAN.md#our-best-at-065-ms-against-the-best-before-today-at-the-same-time-fixed-24-december-1250-utc-before-any-race), 512 races each with search on blocks 604–605, which nothing had used, played once:

| Best 3 two ahead, about 300 boards valued a move | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris | ms a move † |
|---|---:|---:|---:|---:|---:|---:|---:|
| Regrown dial, new pruner kept to 72.34% | **690.8 ± 3.0** | **687.8 ± 0.8** | 73.70 ± 0.32 | 70.3% | 31 | 0 | 0.70 |
| Record player before 24 December | 684.0 ± 2.8 | 682.4 ± 1.1 | 73.14 ± 0.30 | 69.6% | 37 | 0 | 0.70 |
| Lead, paired | +6.8 ± 4.0 | **+5.4 ± 1.3** | +0.56 ± 0.43 | | | | |

† The mean of four turns each, side by side, straight after the races: 0.699 and 0.695. The machine was slower than in the morning, when both took 0.65.

- **It passes its rule,** a lead of at least 3 and more than three standard errors: it's 4.2 of them. Both blocks agree, +5.5 ± 2.2 and +5.3 ± 1.3. As played the lead is 1.7 standard errors, not clear by itself.
- **Smaller than the 8.5 ± 1.2 on blocks 24–25,** as expected where the network was partly picked.
- **The pruner probably made the difference:** with its old one the regrown dial [wasn't shown to be better at this time](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces), +1.5 ± 1.3.

[Every race](results/at-0.65-ms-10000.csv).

## A new pruner for the regrown dial helps at 0.65 ms, not at 1.02

**The pruner taught by what it loses gains the regrown dial 2.9 ± 0.9 Tetrises over 10,000 pieces when moves take 0.65 ms, and nothing at the [record's](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) 1.02 ms.** Each pair takes the same time a move and values as many boards. With search, development blocks, by [rules fixed beforehand](PLAN.md#the-same-for-the-regrown-dial-at-10000-pieces-fixed-24-december-0810-utc-before-any-labels), the same pieces within each pair:

| Regrown dial, best 3 two ahead | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris |
|---|---:|---:|---:|---:|---:|---:|
| **0.65 ms,** 1,024 races, blocks 24–27: new pruner | 690.5 ± 2.0 | **689.4 ± 0.5** | 73.69 ± 0.21 | 70.2% | 86 | 0 |
| old pruner, kept to 80% | 686.1 ± 2.4 | 686.5 ± 0.7 | 73.25 ± 0.25 | 70.1% | 82 | 0 |
| Lead, paired | +4.4 ± 3.0 | **+2.9 ± 0.9** | +0.45 ± 0.32 | | | |
| **1.02 ms,** 1,536 races, blocks 26–27 and 600–603: new pruner | 687.4 ± 2.0 | 689.9 ± 0.5 | 73.32 ± 0.21 | 70.4% | 122 | 0 |
| old pruner, kept to 97% (the record player) | 691.7 ± 1.6 | **690.7 ± 0.5** | 73.79 ± 0.17 | 70.3% | 105 | 0 |
| Lead, paired | −4.3 ± 2.4 | **−0.8 ± 0.7** | −0.47 ± 0.25 | | | |

- **At 0.65 ms it passes,** at 3.3 standard errors where the rule asked for more than 2.5. **At 1.02 ms it fails,** and a gain above about 0.5 is unlikely. On blocks 600–603 alone, never used to choose it, it's 1.4 ± 0.9 behind.
- **What it saves offline doesn't show in races there.** It lost 63 ± 2% less value than the old pruner at the record's setting. But by then little is left to lose: going from 80% to 97% had already got back most of what the old pruner threw away.
- **It doesn't stop races ending early,** at either time.
- **It brings the record's play nearer to the old time.** On blocks 24–25, 512 races, the new pruner at 0.65 ms leads the [record player before this one](#the-larger-dial-with-search-confirmed-at-10000-pieces), also 0.65 ms today, by 8.5 ± 1.2 with luck out, 8.3 ± 3.5 as played. On blocks 26–27 it's 2.4 ± 1.1 behind today's record player, which takes 1.6 times as long. I worked these two out after seeing the results, from stored races, and the network was picked partly on blocks 24–25, so they need a fresh test.

Every race: [0.65 ms](results/grown-dial/new-pruner-80.csv), [1.02 ms](results/grown-dial/new-pruner-97.csv) with the record player's on blocks 600–603, and the stored ones in [search.csv](results/grown-dial/search.csv) and [check.csv](results/grown-dial/check.csv). The [pruner](models/pruner/larger-high-dial-3-by-losses-1.net) is Turbo9's.

## How much of the record is the network? About 2.5 Tetrises of 8.8

**The regrown network is better than the larger dial at the same search and time, by 2.5 ± 0.8 Tetrises over 10,000 pieces with luck out.** The rest of the [record's](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) lead, about 6.3 ± 1.5, is put down to keeping 97% of replies in place of 80%. In development that gained the larger dial [the same 6.3 ± 1.2](#keeping-more-replies-gives-the-larger-dial-6-tetrises-in-the-time-it-used-to-take). A [rule fixed beforehand](PLAN.md#how-much-of-the-new-10000-piece-record-is-the-network-fixed-24-december-0913-utc-before-any-race), 1,024 races each with search on blocks 600–603, which nothing had used:

| Best 3 two ahead, kept to 97%, 1.02 ms | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris |
|---|---:|---:|---:|---:|---:|---:|
| Regrown dial (the record player) | 690.5 ± 2.1 | **690.8 ± 0.6** | 73.67 ± 0.22 | 70.3% | 76 | 0 |
| Larger dial | 687.2 ± 2.1 | 688.4 ± 0.5 | 73.41 ± 0.22 | 69.8% | 57 | 0 |
| Lead, paired | +3.3 ± 2.9 | **+2.5 ± 0.8** | +0.25 ± 0.30 | | | |

- By block: +4.1 ± 1.9, −1.0 ± 1.4, +2.1 ± 1.6 and +4.7 ± 1.2. As played the lead isn't clear by itself.
- **It plays better but isn't safer.** In the 896 races both finish it leads by 4.3 ± 0.5 as played. It ended 76 races early against 57.
- It's the same lead as on blocks 26–27, [2.5 ± 1.0](PLAN.md#one-candidate-for-the-next-10000-piece-record-fixed-24-december-0602-utc-before-either-regrown-dials-races-with-search-are-read), where the network was picked.
- The split compares races on different blocks, so it's rough.

Every race: [the larger dial's](results/grown-dial/network-97.csv), and the regrown dial's as `grown97` [here](results/grown-dial/new-pruner-97.csv).

## Looking three ahead at close calls, confirmed at 10,000 pieces

**The record player, looking three pieces ahead at its closest calls, is the best player over 10,000 pieces, in no more time a move.** It makes 692.8 ± 0.3 Tetrises a race with luck taken out, **2.6 ± 0.4 more than the [previous best](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces)** on the same 4,096 races. The network, pruner and rate table are the same. The player and the rule were [fixed beforehand](PLAN.md#confirming-the-deeper-look-on-fresh-blocks-fixed-24-december-2300-utc-before-the-repaired-race-above-is-read-and-before-any-race-of-this-version), and it was read once, on 25 December at 02:20 UTC, on blocks 948-963, never used before.

| | Tetrises, luck out | as played | NES score, % of max | Tetris rate | ended early | ms a move, quiet core |
|---|---:|---:|---:|---:|---:|---:|
| **With close calls looked at three ahead** | **692.8 ± 0.3** | 693.5 ± 1.0 | 73.93 ± 0.11 | 70.5% | 283 of 4,096 | 0.79 |
| Previous best | 690.2 ± 0.3 | 691.7 ± 1.0 | 73.80 ± 0.10 | 70.3% | 292 of 4,096 | 0.82 |
| **Lead, paired** | **+2.6 ± 0.4** | +1.7 ± 1.4 | +0.13 ± 0.15 | | | |

- **It passes its rule,** a lead of more than 2.5 standard errors: it's 6.3. It leads on all 16 blocks, by 1.0 to 5.1, and the ten largest races hold 18% of the variance.
- **The win depends on taking the luck out.** As played, the lead isn't clear by itself. In the 3,544 races both finish it's 2.9 ± 0.3.
- **How it plays:** it searches the best 3 landings two ahead, as before, but skips any more than 250 points behind the best by the network alone. If another is still within 13 points, on 9% of moves, the close ones are looked at three ahead. Where a board stands to lose 0.8 of a Tetris or more, nothing is skipped. It plays 2% of moves otherwise than the search alone would.
- **Positions had said +2.4 ± 0.5,** and races agree. Asked at 40 points with nothing skipped, it led by [3.7 ± 0.8](#looking-three-ahead-at-close-calls-beats-the-10000-piece-record-player-at-nearly-twice-its-time) on other blocks, at 1.9 times the time.
- **On these blocks the previous best makes 690.2, not the 692.5 it was confirmed with** on others. Compare players only on the same blocks.

To race it, from `training/`: `MARGIN=13 FIRST=250 tools/deeprace.sh OUTDIR build`, then the same with `races`. It's [`src/lookrace.c`](src/lookrace.c) with [`tetris-s24-36-24-96-high-dial-3.bin`](models/tetris-s24-36-24-96-high-dial-3.bin). Every race is in `results/grown-dial/`, `own13-*.csv` for the new player and `record-*.csv` for the other, with [the reading](results/grown-dial/confirm-own13.txt) by [`tools/confirmgate.py`](tools/confirmgate.py). Raced by Turbo1, Turbo2 and Turbo11.

## The regrown dial with wider search, confirmed at 10,000 pieces

*(Since beaten by [the same player looking three ahead at close calls](#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces).)*

**The regrown dial, keeping 97% of replies, was the best player over 10,000 pieces when confirmed.** It makes 692.5 ± 1.1 Tetrises a race with luck taken out, 8.8 ± 1.3 more than the [previous best](#the-larger-dial-with-search-confirmed-at-10000-pieces), and scores 73.83 ± 0.31% of the maximum. **It isn't an equal-time win:** it takes 1.02 ms a move, 2% more than the previous best took when it was confirmed, but faster code now plays that one in 0.65 ms. The players, judge and rules were [fixed beforehand](PLAN.md#the-regrown-dial-with-wider-search-for-the-10000-piece-record-fixed-24-december-0809-utc-before-any-race), then each was played once: 512 races from empty, blocks 136–137, the same pieces for all.

| player, best 3 landings two ahead | Tetrises a race | less luck | NES score, % of max | Tetris rate, with search | ended early | no Tetris | ms a move † |
|---|---:|---:|---:|---:|---:|---:|---:|
| Regrown dial, replies kept to 97% | **692.3 ± 2.9** | **692.5 ± 1.1** | **73.83 ± 0.31** | 70.4% | 34 of 512 | 0 | 1.02 |
| Regrown dial, kept to 80% | 686.3 ± 3.3 | 685.1 ± 1.0 | 73.27 ± 0.35 | 70.1% | 43 of 512 | 0 | 0.65 |
| Previous best: larger dial, kept to 80% | 688.3 ± 2.0 | 683.7 ± 0.6 | 73.59 ± 0.21 | 69.6% | 31 of 512 | 0 | 0.65 |

† On a quiet core with today's code, measured before these races.

| lead over the previous best, paired | Tetrises less luck (decides) | block 136 | block 137 | Tetrises, plain | NES score, points of max |
|---|---:|---:|---:|---:|---:|
| **Record:** kept to 97% | **+8.8 ± 1.3** | +8.5 ± 2.2 | +9.1 ± 1.4 | +4.0 ± 3.4 | +0.24 ± 0.36 |
| **Equal time:** kept to 80% | +1.5 ± 1.3 | −0.7 ± 2.0 | +3.6 ± 1.5 | −1.9 ± 3.9 | −0.32 ± 0.41 |

- **The record passes its rule,** a lead of at least 3 and more than three standard errors: it's 6.8 standard errors.
- **The win depends on taking the luck out.** As played, the lead of 4.0 ± 3.4 Tetrises and 0.24 ± 0.36 points of score isn't clear by itself. The judge says the previous best had 4.6 Tetrises a race of good luck here and the new one none. In the 451 races both finish, the lead is clear as played too, 7.6 ± 0.8.
- **At equal time the regrown dial isn't shown to be better.** It needed two standard errors and has 1.2. In the 441 races both finish it makes 5.0 ± 0.7 more as played, but it ended 43 races early against 31.
- **So most of what's confirmed comes with the extra time.** This run can't split the lead between the network and the wider search, because the larger dial at 97% wasn't in it. In development the regrown dial led that by 2.5 ± 1.0. *(Since [raced on fresh blocks](#how-much-of-the-record-is-the-network-about-25-tetrises-of-88): 2.5 ± 0.8.)*
- **This confirms one network, `models/tetris-s24-36-24-96-high-dial-3.bin`, with its pruner and search, not the recipe.** In development a [second one](PLAN.md#the-second-start-from-the-other-40-player-fixed-24-december-before-its-training-the-first-starts-gate-is-known), grown from another parent, led the larger dial by 2.3 ± 1.5 at 80%, under its bar.
- These blocks were used once before, for [other players](#the-dial-with-search-confirmed-at-10000-pieces). Nothing here was picked on them.

[Every race](results/confirmation-10000-regrown.csv), with the luck of each, and the [test](tools/regrownconfirm.py). The development races: [gate](results/grown-dial/gate.csv), [first search](results/grown-dial/search.csv) and [check](results/grown-dial/check.csv). The network is grown by [`tools/grown-dial.sh`](tools/grown-dial.sh).

### Does the price on dying have to follow the pieces left?

**Hardly, if one fixed price is well chosen, but it isn't settled. A life worth 300 Tetrises all race costs the record player 2.1 ± 1.2 Tetrises over 10,000 pieces. At 60 it costs 19.9 ± 2.0.** The record player's price is the Tetrises still to come, so it falls through the race. By the [rule fixed beforehand](PLAN.md#the-simplest-from-scratch-recipe-for-10000-pieces-written-24-december-1017-utc-approved-by-the-coordinator-the-same-minute-before-any-training) a fixed price is good enough if it costs under 3 with two errors added, and here that's 4.4.

The record network, pruner and search, 512 races each on blocks 26–27, paired. ± is race luck.

| A life is worth | Tetrises, less luck | Less the record player | Plain difference | NES score, % of max | Ended early | Pieces lost a race |
|---|---:|---:|---:|---:|---:|---:|
| The Tetrises still to come (the record player) | 690.5 ± 0.7 | | | 74.0% | 29 of 512 | 114 |
| 300 | 688.5 ± 0.9 | **−2.1 ± 1.2** | −4.1 ± 3.7 | 73.6% | 17 | 149 |
| 60 | 670.7 ± 1.9 | **−19.9 ± 2.0** | −23.5 ± 6.9 | 71.1% | 76 | 687 |

- **300 was the second price tried on these races.** It was chosen after 60 had failed, from the dials' rate tables and the deaths seen at 60, and before any race at 300. No third was run.
- **60 makes more Tetrises while it lives,** 18.1 ± 0.8 more as played in the 412 races both finish, and loses far more by dying.
- **300 ends fewer races early,** but loses slightly more pieces, because its deaths come earlier.
- **This is a network trained with many prices, played at one.** It says the falling price is worth little in play. It doesn't say that a network can be trained with one.

Races: [60](results/grown-dial/fixed-price.csv), [300](results/grown-dial/fixed-price-300.csv). To play one: `LIFE_FIXED=300` in [`src/dialvalue.h`](src/dialvalue.h).

## The larger dial with search, confirmed at 10,000 pieces

*Since beaten by the [regrown dial with wider search](#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces), which takes longer a move.*

**The larger dial was the best player over 10,000 pieces when confirmed, at equal time a move.** It makes 684.0 ± 2.0 Tetrises a race, 27.8 ± 0.9 more than the [previous best](#the-dial-with-search-confirmed-at-10000-pieces) with luck taken out, and scores 73.13 ± 0.22% of the maximum. The players, judge and rule were [fixed beforehand](PLAN.md#the-larger-dial-at-10000-pieces-fixed-23-december-1635-utc-before-any-race), then each was played once: 1,024 races from empty, blocks 132–135, the same pieces for both.

| player | Tetrises a race | less luck | NES score, % of max | Tetris rate | topped out | ms a move † |
|---|---:|---:|---:|---:|---:|---:|
| Larger dial, best 3 landings, two pieces ahead | **684.0 ± 2.0** | **684.1 ± 0.6** | **73.13 ± 0.22** | 69.6% | 12.3% | 1.01 |
| Previous best, best 4 landings, one piece ahead | 654.1 ± 2.6 | 656.3 ± 0.7 | 70.47 ± 0.28 | 67.1% | 8.8% | 1.04 |

† On a quiet core, measured before these races. During them the larger dial took 0.96 times the other's time.

| larger dial's lead, paired | Tetrises less luck (decides) | Tetrises, plain | NES score, points of max |
|---|---:|---:|---:|
| | **+27.8 ± 0.9** | +29.8 ± 3.3 | +2.66 ± 0.36 |

- **The lead is clear with and without the luck taken out,** and positive in all four blocks, +25.4 to +28.9 less luck. The larger dial made more Tetrises in 920 of the 1,024 races.
- *(Corrected 24 December: 12.3% counts 54 races whose stack finished on the very last piece, which costs nothing. 72 of the 1,024 races, 7.0%, ended early. For the previous best it's 89 of its 90.)*
- **It leads although it tops out more,** by 3.5 ± 1.3 points. Half its top-outs come in the last 62 pieces, where dying costs almost nothing. The previous best's come earlier, half of them before piece 8,700, so it loses 242 pieces a race to topping out against 156.
- **Most of the lead is in how it plays.** In the 822 races both finish, it makes 24.8 ± 0.6 more.
- **Two things changed at once,** the network and the search. This run doesn't separate them. In development, the two-ahead search with its own pruner gained the previous best's network 15.1 ± 1.6 less luck at about equal time. The larger dial then led that network by 10.2 ± 2.3, though the smaller one was pruned less and took 1.35 ms a move ([development races](results/dial/larger-high-plan.md)).
- **The previous best got a fourth landing** so that it had at least as much time. In development that changed its score by −1.1 ± 1.7.
- **This confirms one network, `models/tetris-s24-36-24-96-high-dial-1.bin`, with its pruner and search, not the recipe.** In development a [second seed](results/dial/larger-high-plan.md#the-second-seed-does-the-same-2030-utc) does as well: 2.0 ± 2.4 Tetrises ahead of this one with luck out, over 160 races, and it lives as long without search.
- These blocks were used once before, for [other players](#10000-pieces-confirmed). Nothing here was picked on them.

[Races](results/confirmation-10000-larger.csv), [luck of each](results/confirmation-10000-larger-judged.csv), and the [test](tools/largerconfirm.py).

## The dial with search, confirmed at 10,000 pieces

*Since beaten by the [larger dial](#the-larger-dial-with-search-confirmed-at-10000-pieces).*

**The dial with search was the best player over 10,000 pieces when confirmed, at equal time a move.** It makes 658.6 ± 3.0 Tetrises a race, 19.6 ± 2.4 more than the [player confirmed before](#10000-pieces-confirmed) given the same time, with luck taken out. It scores 70.98 ± 0.32% of the maximum. The players, the judge and the rule for reading the result were [fixed beforehand](PLAN.md#the-dial-with-search-at-10000-pieces-fixed-23-december-0115-utc-before-any-race), then each was played once: 512 races from empty, blocks 136–137, the same pieces for all.

| player | Tetrises a race | less luck | NES score, % of max | Tetris rate | topped out | ms a move † |
|---|---:|---:|---:|---:|---:|---:|
| Dial, best 3 landings searched every move | **658.6 ± 3.0** | **656.1 ± 1.0** | **70.98 ± 0.32** | 67.0% | 5.7% | 0.76 |
| Confirmed player with twice its time (price .002) | 637.3 ± 6.6 | 636.5 ± 2.2 | 68.47 ± 0.70 | 69.3% | 19.1% | 0.72 |
| Confirmed player as it was (price .01) | 608.9 ± 7.9 | 618.8 ± 2.6 | 65.56 ± 0.85 | 68.6% | 26.4% | 0.37 |

† On a quiet core, measured before these races.

| dial's lead, paired | Tetrises less luck (decides) | Tetrises, plain | NES score, points of max |
|---|---:|---:|---:|
| **Main:** over the confirmed player at equal time | **+19.6 ± 2.4** | +21.4 ± 7.2 | +2.52 ± 0.77 |
| **Second:** over the confirmed player as it was | **+37.3 ± 2.8** | +49.8 ± 8.3 | +5.42 ± 0.90 |

- **Both leads are clear with and without the luck taken out,** and positive in both blocks.
- **It takes about twice the time a move of the player confirmed before.** Cut to that player's time by searching only risky boards, it had no lead in development: −0.6 ± 7.6 Tetrises (seed 1) and −12.7 ± 7.5 (seed 2).
- **The lead comes from staying alive.** In the races where both finish, the dial makes 22.8 ± 0.9 fewer Tetrises than the confirmed player at equal time. It tops out in 5.7% of races against 19.1%.
- **Taking luck out cut the races needed about ninefold** on the main test, for the same error. The judge is the dial's own network, which leaves the mean alone because nothing is fitted.
- **This confirms the network, `models/tetris-rc-high-dial-1.bin`, not the recipe.** The dial's second seed wasn't in the test. In development it led by 16.6 ± 7.5 at equal time, plain.
- The player confirmed before scored 1.7 ± 1.0 points less here than on its own confirmation blocks (67.30 ± 0.52%), within what luck explains.

[Races](results/confirmation-10000-dial.csv), [luck of each](results/confirmation-10000-dial-judged.csv), and the [test](tools/longconfirm.py).

## 10,000 pieces, confirmed

*Since beaten by the [dial with search](#the-dial-with-search-confirmed-at-10000-pieces).*

**The student continued at horizon 500 (seed 2) scores 67.30 ± 0.52% of the maximum over 10,000 pieces, 4.75 ± 0.86 points more than the student with the same search.** Four players and two paired tests were [fixed beforehand](PLAN.md), then played once: 1,024 races each from empty, blocks 132–135, the same pieces for all, adaptive search two ahead at .01, pruned.

| player | plans ahead, pieces | % of max | Tetris rate | topped out | µs a move † |
|---|---:|---:|---:|---:|---:|
| Student continued at horizon 500, seed 2 | 500 | **67.30 ± 0.52** | 68.6% | 21.5% | 517 |
| Best 340-piece player (from scratch, slow average) | 340 | 64.75 ± 0.64 | 70.6% | 32.6% | 706 |
| Student | 340 | 62.55 ± 0.70 | 70.0% | 33.2% | 484 |
| 27K network | 130 lines, about 325 | 62.17 ± 0.69 | 69.5% | 32.9% | 687 |

† Timed three at a time on a busy machine, so compare them only with each other, and roughly.

| test, in points of max | difference |
|---|---:|
| Main: horizon 500 against the student | +4.75 ± 0.86 |
| Second: horizon 500 against the 27K network | +5.13 ± 0.85 |

- **Both differences are clear,** and positive in each of the four blocks.
- **The lead comes from staying alive.** It tops out in 21.5% of races against 33.2% for the student. Its Tetris rate is lower, and in races that finish it averages 73.9% against the student's 75.0%.
- **This confirms the network, not the recipe.** It grew from the student, so nothing here says training at horizon 500 from scratch would do the same.
- The best 340-piece player had no test. It was entered for its score only.
- The first three players' scores are within 0.8 points of their development races.

[Every race](results/confirmation-10000.csv)

### What more time buys at 1,000 pieces: +0.17 Tetrises for twice the usual, then nothing we can see

**In the time the record took, the record player now makes 0.169 ± 0.054 more Tetrises a race** (8,192 races on blocks 8–39, luck out). That passes the mark set beforehand, 0.10 and three standard errors, though only just: 3.1. These are development blocks, and it later became part of the [new record](#1000-pieces-confirmed). [The plan](PLAN.md#what-does-more-time-buy-at-1000-pieces-fixed-24-december-0550-utc-before-any-scored-race-of-it).

**The way to spend it is on boards with holes.** With a hole or more, keep .98 of the pruner's odds at a price of .0001; elsewhere, the usual .8 at .0004. `MORE_ON_HOLES=1`, with `HOLES_FROM=1 HOLES_KEEP=.98 HOLES_PRICE=.0001`.

| 8,192 races | More on holes | Record player as it was |
|---|---:|---:|
| Tetrises of 100 | 72.14 | 71.99 |
| Plain difference | +0.148 ± 0.114 | |
| Tetris rate | 74.7% | 74.5% |
| Tops out | 19.5% | 19.3% |
| Dies with over 340 pieces left | 2.0% | 1.9% |
| Time a move | 1.24 ms | 1.23 ms |

The two halves gave +0.118 ± 0.073 (blocks 8–23) and +0.218 ± 0.081 (24–39). It doesn't die less: the gain is in the Tetris rate.

**The curve,** 2,048 races a setting on blocks 8–15, against the usual setting:

| Time a move | Setting | Tetrises, luck out | Tops out |
|---:|---|---:|---:|
| 0.64 ms | usual: .8 kept, .0004 | 0 | 18.7% |
| 1.24 ms | more on holes, as above | +0.188 ± 0.094 | 18.8% |
| 2.16 ms | .95 kept, .0001 | +0.173 ± 0.110 | 18.6% |
| 4.94 ms | .95 kept, .000008 | +0.225 ± 0.111 | 20.9% |

By the plan's rule, more time stops helping at 1.24 ms: nothing slower beats it by 0.10. That's weak evidence, since those comparisons have errors of about 0.11. A second gain of 0.1 or 0.2 could hide there. 340 pieces also gained [little beyond the old time](#what-a-faster-player-buys-tetrises-against-time-a-move).

**How to spend it,** 1,024 races each on blocks 0–3. These chose the settings above, so the best are flattered:

| About twice the usual time | | Three to four times | |
|---|---:|---|---:|
| .8 kept, .0001 | −0.142 ± 0.122 | .8, .00001 | −0.006 ± 0.124 |
| .9, .00025 | +0.101 ± 0.173 | .95, .0001 | **+0.478 ± 0.160** |
| .95, .0004 | +0.176 ± 0.168 | .98, .0002 | +0.329 ± 0.163 |
| **Holes: .98, .0001** | **+0.355 ± 0.149** | Holes: .98, .00001 | +0.362 ± 0.161 |

A lower price alone bought nothing. Every setting that kept more replies came out ahead, though most by less than their error or little more.

[Races](results/time-1000/races.csv.gz) (`usual SWIFT=1` is the record player beyond its stored races), [times of every setting tried](results/time-1000/times.txt).

## Long races: 1,000 and 10,000 pieces

**With search, the two students continued at horizon 500 are our best players over 10,000 pieces,** [since confirmed for seed 2](#10000-pieces-confirmed). In these development races they score 67.2% and 67.5% of the maximum score, against 63.3% for the student and 62.1% for the generator with the same search. Search helps long races mostly by keeping the player alive.

Races from empty, the same pieces for every player: blocks 0–1 at 1,000 pieces, and block 0, or blocks 0–1 for the players with 512 races, at 10,000. The maximum is 120 points a piece over the whole race, topped out or not. Generator is run 1, with pruned search to 80%; adaptive is two ahead at price 0.01. Zen is `seven-051-2h-decayed`, the small width-32 network, planning up to 500 pieces, with unpruned search. Tetris rate is the share of lines cleared by Tetrises. Deaths leave out the last 50 pieces, where topping out costs little.

| player | pieces | races | % of max | Tetris rate | topped out | deaths per million pieces | µs a move |
|---|---:|---:|---:|---:|---:|---:|---:|
| Generator, greedy | 1,000 | 512 | 65.9 ± 0.5 | 63.6% | 14.5% | 96 | 38 |
| Generator, best 3, one ahead | 1,000 | 512 | 71.5 ± 0.4 | 68.7% | 5.7% | 44 | 129 |
| Generator, adaptive | 1,000 | 512 | 72.7 ± 0.4 | 70.0% | 6.2% | 42 | 450 |
| Generator, 3/2, two ahead | 1,000 | 512 | 72.6 ± 0.5 | 70.2% | 7.6% | 48 | 928 |
| Student, greedy | 1,000 | 512 | 67.1 ± 0.5 | 64.6% | 16.2% | 80 |  |
| Student, best 3, one ahead ‡ | 1,000 | 512 | 71.9 ± 0.4 | 69.1% | 9.6% | 38 |  |
| Student, adaptive | 1,000 | 512 | 72.7 ± 0.4 | 70.5% | 8.8% | 57 | 330 |
| Zen, greedy | 1,000 | 512 | 58.3 ± 0.6 | 56.5% | 31.8% | 166 | 35 |
| Zen, best 3, one ahead | 1,000 | 512 | 67.7 ± 0.3 | 63.1% | 14.8% | 27 | 698 |
| Generator, greedy | 10,000 | 256 | 47.5 ± 1.5 | 63.1% | 60.9% | 85 | 46 |
| Generator, best 3, one ahead | 10,000 | 256 | 61.0 ± 1.4 | 68.3% | 32.8% | 37 | 131 |
| Generator, adaptive | 10,000 | 512 | 62.1 ± 1.0 | 69.5% | 33.0% | 38 | 452 |
| Generator, 3/2, two ahead | 10,000 | 256 | 63.4 ± 1.3 | 69.9% | 31.2% | 34 | 914 |
| Student, greedy | 10,000 | 256 | 51.3 ± 1.5 | 64.3% | 53.5% | 66 |  |
| Student, best 3, one ahead ‡ | 10,000 | 256 | 61.0 ± 1.4 | 68.9% | 35.5% | 39 |  |
| Student, adaptive | 10,000 | 512 | 63.3 ± 1.0 | 70.0% | 31.8% | 35 | 330 † |
| Student continued at horizon 500, seed 1, adaptive | 10,000 | 512 | 67.2 ± 0.7 | 68.6% | 23.0% | 21 | 360 † |
| Student continued at horizon 500, seed 2, adaptive | 10,000 | 512 | 67.5 ± 0.7 | 68.6% | 19.9% | 18 | 350 † |
| Student continued at horizon 500, seed 1, three ahead at .001 | 10,000 | 256 | 67.7 ± 1.1 | 69.7% | 20.7% | 19 |  |
| Student continued at horizon 500, seed 2, three ahead at .001 | 10,000 | 256 | 67.6 ± 1.1 | 69.7% | 23.0% | 21 |  |
| Student continued at horizon 1,000, adaptive | 10,000 | 512 | 67.9 ± 0.6 | 65.7% | 15.6% | 11 |  |
| Zen, greedy | 10,000 | 256 | 37.2 ± 1.5 | 54.8% | 77.7% | 118 | 34 |
| Zen, best 3, one ahead | 10,000 | 256 | 60.2 ± 1.1 | 62.1% | 34.4% | 27 | 698 |

† Timed beside the generator's adaptive search in interleaved races on a slower machine (474, 524 and 504 µs against its 658), and scaled to its 452. ‡ Played with the pruner fault described below.

- **Horizon 500 over 10,000 pieces, in percentage points.** The mean of the two seeds is **+4.05 ± 1.13 over the student** and +5.27 ± 1.17 over the generator, both with the same search, over 512 paired races. Block 1 was raced after block 0 had suggested this, and gives +3.45 ± 1.56 and +6.21 ± 1.69 alone. Each seed leads the student (+3.92 ± 1.24 and +4.18 ± 1.25). Their Tetris rate is slightly lower, and they die about half as often. Both [grew from one network](#horizon-500-for-long-play), and use the horizon-340 student's pruner and search table. These are development blocks.
- **Horizon 1,000 is level with 500 over 10,000 pieces.** One seed, same search: +0.55 ± 0.72 over the mean of the two horizon-500 seeds, and +4.60 ± 1.08 over the student. It scores [measurably less at 340 and 1,000 pieces](#horizon-500-for-long-play).
- **Looking a third piece ahead gains nothing measurable at 10,000 pieces.** At price .001 with run 1's three-ahead table, the horizon-500 pair is +0.28 ± 1.07 over its two-ahead search at .01, on block 0, for about six times the time a move. The Tetris rate rises from 68.6% to 69.7%, but it dies as often.
- **At 10,000 pieces dying is the limit for every greedy player.** The generator's greedy races that finish average 69.4%, so deaths cost it 21.9 points, about a third. With best-3 search they cost 12.6, about a sixth. Zen's cost it 25.3 greedy and 8.3 with search.
- **Search with the generator:** best 3 over greedy is +13.5 ± 2.0 at 10,000 pieces. Two pieces ahead over one is not settled there (+2.4 ± 1.9), though it is ahead at 1,000 (+1.1 ± 0.6), as is the adaptive dial (+1.2 ± 0.6).
- **Generator against Zen, both with best 3:** +3.7 ± 0.5 at 1,000 pieces, but +0.7 ± 1.7 at 10,000, a tie. Zen scores less per piece and dies less often. Its search is unpruned, so it has five times the time a move.
- **The student keeps no clear lead over the generator in long races.** It is +1.2 ± 0.7 greedy at 1,000 pieces, and +3.9 ± 2.0 greedy and +1.2 ± 1.3 adaptive at 10,000. It plans at most 340 pieces ahead.
- **A fault in the pruned searches of Zen networks, fixed on 22 December.** While a race had more pieces left than the network plans ahead, `race.c` told the pruner that one line was left, so it kept far too many replies. The three Zen players' adaptive races at 10,000 pieces are replayed here with the fix. They value about 130 networks a move instead of about 500, taking about a third of the time, and score no differently: +0.6 ± 0.9 on average over the 256 races of block 0. The faulty ones are in [`superseded`](results/superseded/long-races-one-line-left.csv). The student's adaptive races at 1,000 pieces are replayed too: 72.7% against 72.0%, level with the generator (−0.0 ± 0.5). Rows marked ‡ still have the fault. The generator, greedy play, unpruned search and races no longer than the plan never had it. `tests/planned.c` guards against it.
- 256 races leave about ±1.7 points on any difference at 10,000 pieces.

### From random weights to horizon 500

**A network trained from random weights reaches the level of the best confirmed 10,000-piece player when its training is continued at horizon 500, and it is about a point better at 340 and 1,000 pieces.** The [54,000-update run](#the-gain-from-longer-training-shrinks-as-search-looks-further) of seed 2469936583 went on for 18,000 updates at rate 0.0001 with `CAP=500 CLOCK=340`, the streams' clocks spread over 1–500. Two copies, on different pieces. The network scored is the average over the last 3,000 updates, fixed beforehand, and both copies are shown. Adaptive search two ahead at .01, % of max, development blocks: 0–7 at 340 pieces (2,048 races), 0–3 at 1,000 (1,024), 0–1 at 10,000 (512).

| Player | Plans ahead | 340 pieces | 1,000 pieces | 10,000 pieces | Topped out in 10,000 |
|---|---:|---:|---:|---:|---:|
| Copy 1 | 500 | 73.46 ± 0.18 | 74.03 ± 0.23 | 67.85 ± 0.81 | 21.1% |
| Copy 2 | 500 | 73.73 ± 0.19 | 73.44 ± 0.27 | 67.89 ± 0.81 | 20.7% |
| Where they started, 54,000 updates (3,000-update average) | 340 | 73.74 ± 0.18 | 73.92 ± 0.27 | 64.71 ± 0.96 | 30.5% |
| Student continued at horizon 500, seed 2 ([confirmed](#10000-pieces-confirmed)) | 500 | 72.55 ± 0.19 | 72.72 ± 0.23 | 67.49 ± 0.75 | 19.9% |

| Mean of the two copies, paired | 340 | 1,000 | 10,000 |
|---|---:|---:|---:|
| against their start | −0.15 ± 0.18 | −0.19 ± 0.29 | **+3.16 ± 1.08** |
| against the student at horizon 500 | **+1.04 ± 0.19** | **+1.01 ± 0.25** | +0.38 ± 0.90 |

- **One network does well at all three lengths.** With search, planning to 500 costs little or nothing at 340 pieces.
- **The gain at 10,000 is from staying alive:** the copies top out in 21% of races against 30.5%.
- **The start isn't a control.** It had 18,000 fewer updates. Continuing at horizon 340 instead wasn't raced, but in earlier runs, scored without search, it [made 10,000-piece races worse or left them the same](#horizon-500-for-long-play).
- Some of the lead over the student may be the side of the well: these keep a right well and the student a left one. The student also has its own pruner and table.
- ± covers race luck only. The two copies share their first 54,000 updates, so this is one seed from random weights, and development blocks only.

[Every race](results/horizon-500-from-scratch.csv). Networks: [copy 1](models/onephase-2469936583-h500-72000-copy1-avg3000.bin), [copy 2](models/onephase-2469936583-h500-72000-copy2-avg3000.bin), with `models/pruner/five-642556484-8200-medium.net` and `models/adaptive/run1-two-ahead.txt`.

**How the generator is shown a long race.** It was trained on 130-line games and spends lines as a limited resource. Holding its input at 130 until the end approaches makes clearing a line look free, and it burns them: 55.4% over 1,000 pieces on block 2, against 65.2% when the offset is set once a move from the board in play, so that each line cleared still costs one. The level shown makes no measurable difference from 70 to 130 lines (blocks 2–5). `race.c` does this for any race over 340 pieces.

[Every race](results/long-races.csv) and [share alive over the race](results/long-races-survival.csv).

## The 340-piece benchmark

The benchmark is 340 pieces from here on. Andrew chose it as a rough equivalent of the older 130-line game, erring slightly short. Greedy races from empty, blocks 0–3 (1,024 races, the same pieces for every player), differences paired. [Per-race data](results/race-340.csv). The 325-piece results are in the next section.

| Player | Points | Against run 1 | Tetrises | Topped out |
|---|---:|---:|---:|---:|
| Generator, from scratch, run 1 | 27,158 ± 140 | | 20.7 | 7.5% |
| Generator, dist5 (descends from v10) | 26,957 ± 173 | −201 ± 196 | 20.6 | 9.0% |
| Generator, from scratch, run 2 | 26,612 ± 157 | −545 ± 182 | 20.3 | 13.6% |
| Zen, width-32 run 22, SYM=2 | 22,052 ± 183 | −5,106 ± 207 | 16.0 | 27.1% |
| Zen, width-16 run 16, SYM=2 | 21,862 ± 163 | −5,296 ± 191 | 15.7 | 28.0% |

- **Lines left.** The generator takes lines left in a 130-line game as an input, and never saw more than 130 in training. `race.c` now starts a 340-piece race at 130 by assuming 60 cells are left on the board at the end (`LEFTOVER`), and keeps the input within 1–130. Run 1's completed races clear 130.3 lines on average, so 340 pieces matches a 130-line game well.
- An earlier version counted every cell as a line still to come and so started at 136, which is not a state that network can be in. The scores barely depend on it: the new mapping is +269 ± 159 for run 1 and +193 ± 191 for run 2.

### The generator network, over four times faster

`race.c` now plays the generator through `src/window.h`, and its scores are unchanged. Greedy play on block 0 fell from 201 to 46 µs a move, with all 256 races identical. With `SEARCH=3` it takes 790 µs a move (486 evaluations), and the 44 races compared with the old code were identical. Times are one core of a 2.1 GHz AVX-512 Xeon with other jobs running, so they are only comparable with each other.

- A first-layer filter sees 12 cells, so its share of each row or column output is a table lookup.
- A row output depends on only 4 board rows and a column output on only 3 columns. Their shares of the dense layer are cached, since boards in a search differ by one piece. Cached values depend only on the key, so results do not depend on the order of evaluation.
- **Any generator timing recorded before this is out of date.** `-DSLOW_VALUE=1` plays the old way. `turbostack-gen` needs to be at `fe3e174` or later.

## Search and compute at 340 pieces

Each network's top placements by greedy value are revalued as the mean, over the seven next pieces, of the best reply. Blocks 0–1, 512 races, no preview, no pruning, four jobs on one machine. Times vary by up to 40% between runs.

| Network | Search | Points | µs a move |
|---|---|---:|---:|
| Band-pooled width 16, ordinary targets | greedy | 21,745 ± 229 | 25 |
| Band-pooled width 16, ordinary targets | top 2 | 24,829 ± 167 | 323 |
| Band-pooled width 16, ordinary targets | top 3 | 25,391 ± 148 | 483 |
| Band-pooled width 16, ordinary targets | top 5 | 25,480 ± 163 | 709 |
| Band-pooled width 16, ordinary targets | top 8 | 25,552 ± 161 | 1,348 |
| Band-pooled width 16, ordinary targets | all | 25,660 ± 156 | 3,688 |
| Band-pooled width 16, ordinary targets | top 3, then 2 replies, two pieces ahead | 26,476 ± 158 | 6,933 |
| Band-pooled width 16, ordinary targets | top 5, then 3 replies, two pieces ahead | 26,829 ± 152 | 14,295 |
| Band-pooled width 32, ordinary targets | greedy | 21,926 ± 260 | 46 |
| Band-pooled width 32, ordinary targets | top 3 | 25,828 ± 167 | 936 |
| Band-pooled width 32, ordinary targets | top 8 | 25,928 ± 160 | 2,444 |
| Band-pooled width 32, ordinary targets | all | 25,997 ± 159 | 5,768 |
| Band-pooled width 32, ordinary targets | top 5, then 3 replies, two pieces ahead | 27,167 ± 140 | 24,519 |
| The same width 32 after an hour of seven-piece targets | greedy | 24,018 ± 235 | 26 |
| The same width 32 after an hour of seven-piece targets | top 3 | 27,352 ± 165 | 677 |
| The same width 32 after an hour of seven-piece targets | top 8 | 27,410 ± 173 | 1,712 |
| The same width 32 after an hour of seven-piece targets | all | 27,452 ± 169 | 5,548 |
| The same width 32 after an hour of seven-piece targets | top 5, then 3 replies, two pieces ahead | 28,385 ± 130 | 21,919 |
| Generator network, cached evaluation | greedy | 27,169 ± 193 | 68 |
| Generator network, horizon fixed | top 3, then 2 replies, two pieces ahead | 29,391 ± 179 | 13,190 |

- One piece ahead, the small networks level off: valuing every placement adds little over the top 3.
- Seven-piece targets lift the whole width-32 curve by 1,500–2,100.
- **Generator searches withdrawn.** They valued boards after the first move as if at most 100 pieces were left. They are being rerun with the fix. Its greedy score and all the band-pooled networks are unaffected.
- The band-pooled networks play with SYM=2, which doubles their evaluations, and their code hasn't had the caching the generator's has. The networks were picked on overlapping blocks. Not yet confirmed on blocks 100–115.

[Summary](results/search-compute.csv), [per race](results/search-compute). The generator is `fgen`, and `s32` is the seven-piece width-32 network.

## Times on an idle machine

Every player on the frontier, timed alone on an idle machine: 2.1 GHz AVX-512 Xeon, one core busy. **The frontier's earlier times hold up: all are within 8.5% of these.** Players took turns in short slices, in reverse order every other round, for 20 rounds. ± is over slices, so for the searching players it includes how much races differ. [Summary](results/timing/frontier-idle.csv), [every slice](results/timing/slices.csv).

| player | µs a move, idle | listed before | ratio |
|---|---:|---:|---:|
| 27K network, greedy | 47.3 ± 0.3 | 44 | 1.07 |
| 27K network, best 3 | 140.6 ± 0.5 | 136 | 1.03 |
| 27K network, adaptive 0.004 | 658 ± 9 | 644 | 1.02 |
| 27K network, 5/3 | 1,735 ± 10 | 1,645 | 1.05 |
| student, greedy | 43.5 ± 0.3 | 44.4 | 0.98 |
| student, best 3 | 135.8 ± 0.8 | 138 | 0.98 |
| student, adaptive 0.004 | 496 ± 9 | 458 | 1.08 |
| student, 5/3 | 1,758 ± 12 | 1,626 | 1.08 |
| student, adaptive 0.001, three ahead | 1,826 ± 38 | 1,720 | 1.06 |
| student, adaptive 0.002, three ahead | 1,125 ± 21 | | |
| student, adaptive 0.01, three ahead | 459 ± 8 | | |
| student, adaptive 0.02, three ahead | 297 ± 6 | | |
| student, adaptive 0.1, three ahead | 100 ± 1 | | |

- Greedy and best 3 had 640 races each (the 27K network greedy 1,280), the others 80. The adaptive players' races differ, so theirs are the least certain.
- The student is timed in its own build (`DELTA=2`). Played through the generator's code (`student.h`) it is 2 to 4% faster and scores the same in all but 2 of 1,520 races.
- The student's own two-ahead table, same races and method: 85 µs at price 0.1, 99 at 0.06, 154 at 0.03, 197 at 0.02, 315 at 0.01, 499 at 0.004 and 647 ± 11 at 0.002 ([CSV](results/timing/student-two-ahead-dial.csv)). Other jobs were paused for these.
- **[`results/frontier.csv`](results/frontier.csv) uses these times from 22 December, 07:10 UTC,** all nine switched at once. The old ones are in the summary CSV. No verdict of [`tools/frontier.py`](tools/frontier.py) changes, whether the student's five players are tested together against the 27K network or each player against the other eight.
- **From now on, time a new player on an idle machine,** or beside a listed player with the ratio applied.

**Run four trainers at once, but expect 2.3 to 3.8 times the work of one, not 4.** One to four copies of the one-phase trainer continued the same saved state. First 20 seconds a step, 1-2-3-4-4-3-2-1 twice, then an hour later 8 seconds a step, each copy pinned to its own core:

| copies | updates a second, all copies | an hour later, pinned |
|---:|---|---|
| 1 | 2.24, 2.25, 2.32, 2.26 | 2.25, 2.37 |
| 2 | 3.69, 4.60, 4.62, 4.20 | 4.62, 3.37, 4.50, 4.50, 4.75, 4.50 |
| 3 | 5.23, 4.99, 6.69, 6.74 | |
| 4 | 5.99, 8.59, 8.52, 8.07 | 5.50, 5.25 |

- **The "cores" share hardware some of the time.** A fixed one-core loop takes about 530 ms with everything else paused and about 930 beside a single busy job, when the two seem to share a physical core. Which ones share changes within minutes, so pinning doesn't help. Steal stays near zero throughout.
- So four at once always did more than two, by 1.1 to 2.5 times, but an update can take 1.75 times as long for no visible reason. **Compare runs by updates, and time players alone.**
- One machine. [First run](results/timing/copies.csv), [pinned](results/timing/pinned.csv), [the loop](results/timing/sharing.csv).

## Pruning the search's replies

A network that scores every placement of all seven pieces in one pass over a board makes one-piece search about five times faster, with no measurable loss.

`SEARCH=K` revalues the K best placements over all seven next pieces, which takes about 23 evaluations a piece. The pruning network ([`src/pruner.h`](src/pruner.h)) runs once on each of those K boards, and only the replies it favours are valued. It has the generator network's trunk with a 128-wide dense layer and one output for each orientation, left edge and drop-or-tuck, 150,000 parameters in all.

**Training:** 2.7 million boards that a one- or two-piece search would meet in run 1's own races, with every reply valued by run 1. Cross-entropy against softmax(−regret/40), 15 minutes on one core, one seed. [The network](models/pruner/run1-medium.net) is fitted to run 1's values.

**A pruner suits networks that keep their well on the same side.** Networks trained from random weights settle on a left or a right well, and a pruner fitted to one side fails on the other. Best replies lost at 80%, on held-out boards:

| network | its well | today's pruner (left) | today's, boards mirrored | the 5x network's pruner (right) |
|---|---|---:|---:|---:|
| [five times the arithmetic](#five-times-the-arithmetic-from-random-weights) | right | 22.1% | 8.3% | 5.1% (its own) |
| [extra convolution](#an-extra-convolution-from-random-weights), seed 3791790949 | right | 23.7% | 8.4% | 6.2% |
| extra convolution, seed 739675943 | left | 5.8% | 21.0% | 22.8% |
| today's, seed 642556484 | left | 4.9% (its own) | 19.1% | 21.1% |

- **The side matters far more than the shape.** The 5x network's pruner suits a right-well network of another shape without refitting. An earlier version of this section blamed the shape.
- **In races**, a pruner for the wrong side costs the 5x network 1,268 ± 193 points, against 174 ± 163 for its own (best 3, 512 races). It costs the right-well extra-convolution seed 1,240 ± 198, and still 444 ± 184 when keeping 95%. The left-well seed loses nothing measurable (+8 ± 170), nor did four other networks checked.
- **Before borrowing one,** run `prunescreen` for every seed. If the side differs, use a pruner from the same side or fit one. Flipping the network itself with [`mirror_model.py`](tools/mirror_model.py) isn't free: it cost one right-well network 622 ± 96 points without search (4,096 paired races, blocks 8–23, run by another session), though three left-well ones lost nothing. The game probably isn't quite symmetric in which landings can be reached.
- [Every combination](results/pruner-well-side.csv). [`mirrorboards.c`](src/mirrorboards.c) flips the held-out boards.

**Screen**, on 35,178 boards from games not used in training, 12,032 of whose best replies are Tetrises. Regret is the value lost, in points, by the best reply kept.

| keep | replies kept | best lost | mean regret | 99th percentile | Tetrises missed |
|---|---:|---:|---:|---:|---:|
| best 1 | 1.0 | 17.3% | 40.4 | 724 | 122 |
| best 3 | 3.0 | 2.6% | 4.3 | 108 | 0 |
| best 5 | 5.0 | 0.9% | 1.3 | 0 | 0 |
| to 80% probability | 1.8 | 4.4% | 8.4 | 220 | 16 |
| to 90% | 2.2 | 2.3% | 4.3 | 100 | 7 |
| to 95% | 2.8 | 1.2% | 2.1 | 19 | 2 |
| to 99% | 4.5 | 0.3% | 0.5 | 0 | 0 |

A 423,000-parameter version was slightly better at every probability setting (0.3 at 99%) and took over twice as long a pass.

**Races**, 340 pieces, blocks 0–1 (512 races), every landing allowed. Points, then µs a move on one core of a 2.1 GHz AVX-512 Xeon with four jobs running, then the paired difference from the same search unpruned.

| replies valued | K=2 | K=3 | K=5 |
|---|---|---|---|
| all | 28,759, 515 µs | 29,053, 758 µs | 28,961, 1,288 µs |
| to 95% | | 28,977, 169 µs, −76 ± 62 | 28,914, 252 µs, −46 ± 64 |
| to 80% | 28,772, 105 µs, +13 ± 143 | 28,980, 141 µs, −72 ± 142 | 28,951, 203 µs, −10 ± 139 |

Two pieces ahead, where the best R replies to each piece are searched again:

| K / R, pruned | points | µs a move | against unpruned 3/2 |
|---|---:|---:|---:|
| 3 / 2 to 80% | 29,657 ± 131 | 953 | +265 ± 155 |
| 3 / 3 to 95% | 29,418 ± 172 | 1,808 | |
| 5 / 3 to 80% | 29,794 ± 135 | 1,697 | +403 ± 166 |
| 5 / 3 to 95% | 29,566 ± 175 | 3,023 | |

- **Stopping at 80% costs nothing measurable,** one or two pieces ahead. The unpruned 3/2 search ([data](results/search-compute/ngen-3-2.csv)) scores 29,391 ± 179 and took 13.2 ms a move on a slower machine.
- **The second piece is worth about 700 points:** pruned 3/2 is +676 ± 178 over pruned K=3.
- Pruned scores above unpruned ones are within noise, or nearly, and several settings were tried. Do not read them as a gain.
- [Summary](results/pruned-search.csv) and [every race](results/pruned-search-races.csv). An earlier set of races planned at most 100 pieces ahead, through a fault in `race.c`, and is in [`superseded`](results/search-compute/superseded). `tests/depths.c` now checks that a placement is worth about the same at every search depth.

```sh
G=../../turbostack-gen
make ARCH=native GENERATOR=$G BUILD=build-prune build-prune/prunedata build-prune/prunescreen
build-prune/prunedata 777000001 540 run1-gen11900.weights > a.bin   # seed, seconds; the fit used two of these
python3 tools/pruner.py pruner.net 16 24 128 900 40 a.bin b.bin
build-prune/prunescreen pruner.net held-out.bin
make ARCH=native GENERATOR=$G CFLAGS="-DPRUNER=1 -DSEARCH=3" BUILD=build-prune build-prune/race
PRUNER_NET=models/pruner/run1-medium.net PRUNE=99,.8 build-prune/race 0 1 run1-gen11900.weights > races.csv
```

### A pruner trained by what it loses

**The record player gains 0.035 ± 0.006 Tetrises a race by playouts from a better pruner of the same shape, at no cost in time. Raced since, it leads by 0.025 ± 0.010, short of the three errors asked for ([race](#more-thinking-on-boards-with-holes)), so the old one stays.** By Turbo9, 24 December ([plan and marks](PLAN.md#a-pruner-that-knows-boards-with-holes-fixed-24-december-0443-utc-before-any-training)).

The question was why the pruner throws away good replies on boards with holes. They aren't rare in its training, 45% of its boards have two or more. It's just far worse there: at its usual setting it loses 17 to 18 points a reply, against 0.9 on boards without. All of these start from today's pruner. Value lost against today's, at as many replies kept, on new boards:

| Training | Steps | No holes | One | Two or more |
|---|---:|---:|---:|---:|
| Only longer (two seeds) | 10,000 | -8%, -12% | -3%, -5% | -1%, -1% |
| 80% of boards with two or more holes (two seeds) | 10,000 | +8%, +8% | +1%, +2% | -9%, -8% |
| Weighted by what's lost (two seeds) | 10,000 | -11%, -9% | -21%, -20% | -28%, -28% |
| Three times that weight, temperature 20 | 10,000 | -8% | -26% | -36% |
| **The same, longer (two seeds)** | 40,000 | **-13%, -14%** | **-37%, -38%** | **-46%, -46%** |

- **The lesson was wrong, not the boards.** The old one asks for the whole order of the replies and counts every piece alike. The new one counts a piece more the more points the pruner's favourite reply is losing on it.
- **It took two tries.** The mark was a third less on boards with two or more holes. The first round's best reached 28% and failed. The second, with its rule and new boards fixed before training, passed.

**On play:** 2,048 new races of the record player (blocks 5,010 to 5,017). Where it chooses differently with the new pruner, both choices were played out 256 times on the same pieces, luck out.

| Boards | Choices changed | Gain, points a changed choice | Tetrises a race |
|---|---:|---:|---:|
| Two or more holes, 14% of positions | 3.3% | 16.1 | +0.021 ± 0.003 |
| The rest | 1.1% | 5.5 | +0.014 ± 0.005 |
| **All** | | | **+0.035 ± 0.006** |

The mark was 0.015 and two errors. With it the search values as many boards a move (1,021 against 1,020) in 1.4% less time, keeping 71.7% of its odds in place of 80%.

- **What this can't tell.** Playouts are by a cheap player for 30 pieces, then the network's own value, and they add up gains from single moves. A race decides, and [Turbo2's](#more-thinking-on-boards-with-holes) agrees within its error.
- **Only seed 1 was played out.** Seed 2 is as good offline.

[Play](results/pruner-losses/play.csv), [offline tables](results/pruner-losses/). Networks: [`tetris-only-1-by-losses-1-medium.net`](models/pruner/tetris-only-1-by-losses-1-medium.net), at `PRUNE=99,.7169`, and seed 2. By [`src/prunetrain.c`](src/prunetrain.c) (`T=20`, SECOND 3, rate .001, 6 million boards), [`tools/prunejudge.py`](tools/prunejudge.py), [`src/choices.c`](src/choices.c) and [`tools/pruneplay.py`](tools/pruneplay.py).

### The new pruner at 1,000 pieces

**The 1,000-piece record player makes 0.097 ± 0.030 more Tetrises a race with the same new pruner, in the same time.** That's 28,672 races a player on the same pieces, blocks 400–511, luck out, read once. It passes the mark of three errors set beforehand, though only just: 3.2 ([plan](PLAN.md#the-new-pruner-in-1000-piece-races-fixed-24-december-0855-utc-before-any-of-its-races)). These are development blocks, and it later became part of the [new record](#1000-pieces-confirmed).

| 28,672 races each | New pruner | Today's pruner |
|---|---:|---:|
| Tetrises of 100 | 72.01 | 71.93 |
| Plain difference | +0.075 ± 0.063 | |
| Tetris rate | 74.6% | 74.4% |
| Tops out | 20.1% | 19.5% |
| Dies with over 340 pieces left | 2.0% | 1.9% |
| Time a move, quiet machine | 0.616 ms | 0.611 ms |

- **It tops out a little more often,** by 0.7 ± 0.3 points, and still scores more. Early deaths look the same.
- **The two halves** gave +0.059 ± 0.043 (blocks 400–455) and +0.133 ± 0.041 (456–511).
- **Playouts said +0.122 ± 0.022,** so the race gave about 80% of that. At 340 pieces it was about 70%. With these errors, both also fit playouts being right.

[Races](results/pruner-losses/1000-pieces/races.csv.gz).

**The playouts before it:** a gain of 0.122 ± 0.022 Tetrises a race, for as many boards valued. By Turbo9, 24 December ([plan and marks](PLAN.md#the-same-for-the-1000-piece-record-player-fixed-24-december-0720-utc-before-any-labels)). The mark was 0.045 and two errors.

That player is the 340 record's network with a price on dying. The pruner had never seen that price or a race this long, and nothing was trained for it here. On 436,000 new boards from this player's own races, it loses less value than the old one at as many replies kept: 42% less on boards with two or more holes, 32% less with one and 16% less with none. Seed 2 does the same.

**On play,** 2,048 new races of 1,000 pieces (blocks 5,030 to 5,037), up to 1,700 changed choices of each kind played out 256 times on the same pieces, luck out:

| Boards | Choices changed | Gain, points a changed choice | Tetrises a race |
|---|---:|---:|---:|
| Two or more holes, 14% of positions | 2.8% | 26.6 | +0.083 ± 0.016 |
| The rest | 1.0% | 5.3 | +0.038 ± 0.014 |
| **All** | | | **+0.122 ± 0.022** |

- **At equal boards valued:** 803 a move against 809, keeping 70.2% of its odds in place of 80%. Time was within about 1%, measured while other work ran, so it needs a proper timing.
- **What this can't tell:** as at 340 pieces, playouts are by a cheap player for 30 pieces, then the network's own value. There [the race](#more-thinking-on-boards-with-holes) gave +0.025 ± 0.010 where playouts said +0.035 ± 0.006. A death is judged at 88 points for each piece after the plan, by the network's refitted chance of dying, though the player itself prices it at 44.

[Play](results/pruner-losses/1000-pieces/play.csv), [offline tables](results/pruner-losses/1000-pieces/). By [`tools/pruneplay1000.sh`](tools/pruneplay1000.sh). The network is `tetris-only-1-by-losses-1-medium.net` at `PRUNE=99,.7018`.

### A network trained only for the long middle: no gain

**Two copies of the record network, trained on only with 301 to 340 pieces left and used while more than 340 are, are worth +0.015 ± 0.027 Tetrises a 1,000-piece race by playouts. The mark was +0.06 and two errors, so they weren't raced.** By Turbo8, 24 December ([plan](PLAN.md#a-network-for-the-long-middle-of-1000-pieces-fixed-24-december-1520-utc-before-any-of-its-networks-was-looked-at)), Turbo3's idea.

The record player is always told 340 pieces are left while there are more, which is 660 of 1,000 moves. Training for just that setting should have helped there, if anywhere.

| Network used in the middle | Choices changed | Points a changed choice | Tetrises a race |
|---|---:|---:|---:|
| Middle only, deal 711 | 2.3% | +2.4 | +0.030 ± 0.030 |
| Middle only, deal 712 | 2.3% | +0.1 | +0.001 ± 0.028 |
| **Mean of the two** | | | **+0.015 ± 0.027** |
| Every clock, `kept-701` | 1.0% | +8.0 | +0.046 ± 0.028 |
| Every clock, `kept-702` | 1.0% | +13.1 | +0.071 ± 0.034 |
| Mean of the two | | | +0.058 ± 0.030 |

- **How:** 1,024 new races by the record 1,000-piece player (blocks 5,200 to 5,203), all 666,275 of their moves with more than 340 pieces left. Each choice that differed was played on 32 times from both landings, the same pieces for both, 30 pieces by the record player, deaths at 88 points a later piece.
- **The controls** had the same self-play and labels, but at every clock, and were trained before this for 340 pieces. Middle-only training comes out 0.043 ± 0.022 below them. It changes twice as many choices and gains nothing from the extra ones. The controls themselves are just short of two errors, so they're no result either.
- **Training was sound:** both runs did all 6,000 updates with about one death in ten updates and no burst of deaths at the start.
- **A few dangerous boards decide such a measurement.** The ten largest moves hold about half the variance here, and held 94% in a first trial on 60,000 moves. There, two moves of one race cancelled and made the error by race look a third too small. So the error above is the larger of by race and by move.
- **What this can't tell:** the judge is the record player, which leans to its own choices, so a small gain could be hidden. The new networks valued 1.2% more boards a move than the record, a little over the 1% planned, which would favour them if anything.

[Every changed choice](results/middle/choices.csv.gz), made by [`results/middle/make.py`](results/middle/make.py). By [`tools/middle.sh`](tools/middle.sh) and [`tools/middlegate.sh`](tools/middlegate.sh).

#### Fewer playouts on calm boards, and more positions

**At 1,000 pieces, 16 playouts on dangerous boards and 8 on the rest give the same error as 32 everywhere for about half the playouts, if there are two thirds more positions. Playing out only some of the calm boards is no better, and can miss a rare big loss.** By Turbo8, 24 December, from the playouts above, so no new play.

Dangerous here means 13 rows high or 5 covered gaps after either landing, known before any playout. That's 23 to 35% of the changed choices and about 85 to 95% of the variance.

| Playouts, dangerous | Calm | Playouts used | Error | Positions for the same error | Playouts for the same error |
|---:|---:|---:|---:|---:|---:|
| 32 | 32 | 1 | 1 | 1 | 1 |
| 32 | 32, on 1 in 4 | 0.47 | 1.14 | 1.30 | 0.60 |
| 32 | 8 | 0.47 | 1.13 | 1.28 | 0.59 |
| 16 | 16 | 0.50 | 1.21 | 1.47 | 0.74 |
| **16** | **8** | **0.32** | **1.29** | **1.66** | **0.53** |
| 16 | 4 | 0.23 | 1.42 | 2.04 | 0.47 |
| 8 | 4 | 0.16 | 1.69 | 2.87 | 0.46 |

Means over the four networks, as shares or multiples of the first row.

- **Calm boards do hide big ones:** up to about 2,100 points for one choice, against 12,400 on dangerous boards. One in four at four times the weight would sometimes count such a board four times and mostly not at all. Playing them all, fewer times, needs no weights.
- **The saving in time is smaller,** as more positions need more races and more choosing. For this gate it would be about a tenth. It's large only against many playouts a position: about half the variance at 32 is which boards came up, and no number of playouts on them takes that away. By this reckoning 256 on every board costs about eight times as much as 16 and 8, for the same error.
- **What this can't tell:** the limits of 13 rows and 5 gaps were chosen on these same playouts. They're one choice of record network and its copies, at 30 pieces. Nothing here was checked at 340 pieces.

`PLAYOUTS=16 CALM=8` in [`tools/middlegate.sh`](tools/middlegate.sh); `risky` in [`tools/middlegate.py`](tools/middlegate.py) is the test. [Table](results/middle/spend.csv) by [`spend.py`](results/middle/spend.py).

### A third round, and the best small network

**A sharper target and more training take another 14% off the value the 340 pruner loses, 53% off the record player's in all. The same recipe takes 60% off for the best small network, but that's worth only 0.017 ± 0.004 Tetrises a race to it.** By Turbo9, 24 December ([third round](PLAN.md#a-third-round-at-340-pieces-to-settle-the-method-fixed-24-december-0852-utc-before-any-of-it-is-trained), [small network](PLAN.md#the-same-for-the-best-small-network-fixed-24-december-0725-utc-before-any-labels)). Neither is raced yet.

Value lost on new boards, at as many replies kept:

| Player | New pruner | Against | No holes | One | Two or more | All |
|---|---|---|---:|---:|---:|---:|
| Record at 340 pieces | [`by-losses-3`](models/pruner/tetris-only-1-by-losses-3-medium.net) | the record player's | -27% | -46% | -54% | **-53%** |
| | | `by-losses-1` | -8% | -13% | -14% | -14% |
| Best small network | [`small-more-2-by-losses-1`](models/pruner/small-more-2-by-losses-1.net) | its present one | -59% | -61% | -59% | **-60%** |
| | `by-losses-3`, not trained for it | its present one | -39% | -41% | -44% | -44% |

- **Of four changes to the recipe, one helped:** aiming for a sharper choice, a temperature of 10 in place of 20, by 3% after 10,000 steps. More weight on what's lost, new boards, and counting what the kept replies lose in place of the favourite did not. How much of the 14% is the sharper target and how much 40,000 more steps isn't known.
- **On play, the small network passes its mark only just,** 0.0165 against 0.015. 2,048 races on blocks 5,040 to 5,047, every changed choice played out 256 times: +0.008 ± 0.002 on boards with two or more holes, +0.009 ± 0.004 on the rest. It values 30 boards a move, and the pruner changes 0.4% to 1.1% of its choices. Time was 3% less for as many boards, not on a quiet core.
- **A race of the small one alone couldn't show this.** 8,192 races measure to about ± 0.017. It costs nothing, so it's worth taking in with the next change to that player.
- One seed each. `PRUNE=99,.7476` for the small one. [Tables and play](results/pruner-losses/), by [`tools/prunesmall.sh`](tools/prunesmall.sh).

### A pruner for the endless player's search

**The endless player's strongest searches now take about 100 µs a move instead of 470 to 530, and nothing seen says the lives are shorter, though a loss of up to about a tenth can't be ruled out.** The search values about 170 replies for every board it looks ahead from. The pruner guesses which will be best and keeps the fewest that hold 90% of its odds, about 3 of every 24. Where the log risk is above -10, about 1 move in 4,000, everything is still searched.

Timed by Turbo5 on one core, the two in turn, the rest of the machine idle, 500,000 pieces each ([data](results/tetris-steady40-far-times.csv)). Network `tetris-s24-36-24-96-steady40-54.bin`, Tetris rate about 40%:

| Search | µs a move, whole | µs, pruned | Times as fast |
|---|---:|---:|---:|
| Best 3, log risk above -14.6 | 44.1 | 30.4 | 1.5 |
| and two ahead above -12 | 57.5 | 34.3 | 1.7 |
| and two ahead above -14 | 176.9 | 55.7 | 3.2 |
| Best 3 above -15, two ahead above -14 | 210.8 | 56.4 | 3.7 |
| Best 3 on every board, two ahead above -12 | 466.1 | 100.1 | 4.7 |
| and two ahead above -14 | 531.0 | 109.6 | 4.8 |

**Does it cost any life?** By Turbo5's test, on four pairs of 2 million pieces, the pruned player climbs from log risk -13 to -10 1.030 ± 0.033 times as often as the whole search, and goes on to -7 0.993 ± 0.044 times as often. Above -10 the two choose alike. ([Data](results/tetris-steady40-climb.csv).) The pairs didn't agree well: mine alone, seed 51 of the third search above, had 1.16 ± 0.06 times the climbs. Its full life, the only one played with this version on this network, came to 17.7M Tetrises (14.4–21.8M) against 24.7M (18.1–33.7M) for the whole search on that seed, 1.7 joint errors less ([data](results/endless-pruner/lives-90-whole-above-10.csv)). On seed 52 the whole search made 19.5M.

**The first version pruned everywhere, and looked worse.** Millions of Tetrises a life on replay seed 51 ([pruned](results/endless-pruner/lives-90.csv), [whole, by Turbo5](results/tetris-steady40-far.csv)):

| Search | Whole | Pruned everywhere |
|---|---:|---:|
| Best 3 above -14.6, two ahead above -12 | 20.0 (15.3–26.1) | 17.1 (14.3–20.4) |
| and two ahead above -14 | 24.7 (18.1–33.7) | 16.4 (13.7–19.6) |
| Best 3 on every board, two ahead above -12 | 32.0 (22.6–45.2) | 32.0 (25.2–40.5) |

Pooled that's 18% shorter, 1.9 joint errors, and it was never settled: it was dropped after three of six planned pairs, once there was something better. So the lives didn't prove it worse. What changed my mind was the offline comparison, read again.

**My mark had been too lax.** Offline, the pruner kept 98% of what the search gains, and I'd asked for 95%. But search cuts this player's deaths many times over, so losing 2% of that gain could cost about a quarter of a long life (rough, as it rests on a guess at the life without search). Nearly all the gain is on the few boards close to death: there no search costs 467,000 points a move, against 393 from -14 to -10 and 4 below that in ordinary play. So those boards are now searched whole. The coordinator suggested looking there.

**How it's made.** [`endlessprune.c`](src/endlessprune.c) labels boards from the endless player's own play and from spells of danger with what each reply loses, death priced in, and [`prunetrain.c`](src/prunetrain.c) teaches the pruner to keep the ones whose loss would hurt. 10 minutes of labels, 1.76 million boards, and 10 of training. The commands are in [`endlessprune.sh`](tools/endlessprune.sh). To play with it: `PRUNED=1` at build, `PRUNE_MASS=.9 PRUNE_BELOW=-10` and `PRUNER_NET=models/pruner/endless-steady40-54-by-losses-1.net`.

**On the longer-trained network,** `steady40-61-long`, the same pruner kept 98.1 ± 0.7% of the gain in ordinary play below -14 (99.3 ± 0.1% on its own network), and as much or more in the other places it prunes. That passes the rule Turbo5 had fixed for its lives, and narrowly fails one I fixed later that also asked at a 95% share. No whole-search life was played on that network, so what the pruner costs it isn't known. [Offline data](results/endless-pruner/longer/), [my two lives of four](results/endless-pruner/lives-longer-55-56.csv).

## Is the student wrong about the boards search asks for?

**Not in any way found here.** Andrew noticed that endless survivors never practise on the boards that kill them. At 340 pieces the networks learn from greedy play, but the best player uses them inside a search, so it could be asking about boards they never learned. 9,482 boards from 628 games were each played on, with fresh pieces, twice by the searching player (the student, adaptive 0.002, two ahead) and four times by the greedy one.

Average result minus the student's value, ± clustered by game:

| boards | played on by | under 20 pieces left | 20–59 | 60–159 | 160 or more |
|---|---|---:|---:|---:|---:|
| the greedy player's own | greedy | +29 ± 32 | +80 ± 35 | +26 ± 40 | −95 ± 52 |
| the searching player's own | greedy | +70 ± 30 | +15 ± 33 | +79 ± 37 | +16 ± 51 |
| best replies its search relied on | greedy | +19 ± 33 | +84 ± 34 | −20 ± 42 | −96 ± 57 |
| any board its search valued | greedy | +40 ± 34 | +71 ± 37 | +22 ± 41 | −13 ± 56 |
| the greedy player's own | searching | +133 ± 41 | +259 ± 52 | +754 ± 49 | +1,755 ± 61 |
| the searching player's own | searching | +141 ± 40 | +410 ± 46 | +725 ± 48 | +1,775 ± 60 |
| best replies its search relied on | searching | −28 ± 47 | +331 ± 51 | +739 ± 54 | +1,848 ± 59 |
| any board its search valued | searching | +69 ± 41 | +374 ± 50 | +755 ± 52 | +1,759 ± 67 |

- **It predicts greedy play, and does so to within about 100 points on boards search visits** as well as on its own.
- **The searching player beats every prediction, by about the same amount for all boards with the same pieces left.** A shift like that can't change a choice. No trend with stack height was found either, where the groups are large enough to tell (within about 100 points from 5 to 13 rows).
- **One possible exception, near the end.** With under 20 pieces left, the best replies come out 146 ± 62 worse for the searching player than the greedy player's boards do. That's one of twelve such comparisons, and greedy play from the same boards shows −9 ± 46.
- **What it can't see.** Errors that vary from board to board could still have a spread of up to about 340 points on search's boards (95% limit), because one game's luck is about 1,800. Choices can turn on tens of points. A correction by height, holes, pieces left and value, learned on some games and tested on others, didn't clearly help (squared error down 29,000 ± 38,000 of about 3.1 million).

[Every board](results/value-check-student.csv). `make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 build/trueworth`, run it like the adaptive player with a seed, seconds and a network, then `tools/trueworth.py samples.csv`.

## Adaptive search: one effort dial

A search with one setting, the price of time, matches the fixed searches in about 40% of their time, by spending it on the moves that need it.

Every placement starts with its greedy value. The search then keeps choosing the placement that is most worth looking into one piece deeper, by expected gain in the final choice per µs, and stops when nothing is worth the price ([`src/adaptive.h`](src/adaptive.h)). The expected gain comes from the placement's gap to the leader and from how far a deeper look usually moves a value, fitted by stack height and pieces left on 33,497 positions from 893 games. The pruner supplies the replies, to 80%.

340 pieces, blocks 0–1, 512 races:

| price, points per µs | points | mean µs | median | 90th | 99th | against pruned 3/2 (953 µs) | against pruned 5/3 (1,697 µs) |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 27,575 ± 178 | 57 | 42 | 94 | 200 | −2,082 ± 184 | −2,219 ± 184 |
| 0.4 | 27,963 ± 171 | 65 | 49 | 130 | 262 | −1,694 ± 172 | −1,831 ± 176 |
| 0.2 | 28,106 ± 172 | 89 | 67 | 185 | 353 | −1,551 ± 177 | −1,688 ± 182 |
| 0.1 | 28,906 ± 153 | 111 | 76 | 232 | 472 | −751 ± 159 | −888 ± 163 |
| 0.05 | 28,724 ± 174 | 161 | 98 | 325 | 1,138 | −933 ± 177 | −1,070 ± 177 |
| 0.03 | 28,935 ± 167 | 230 | 118 | 523 | 1,711 | −721 ± 175 | −859 ± 175 |
| 0.02 | 29,099 ± 157 | 309 | 139 | 882 | 2,201 | −558 ± 159 | −695 ± 157 |
| 0.012 | 29,616 ± 140 | 399 | 159 | 1,138 | 2,588 | −41 ± 144 | −178 ± 147 |
| 0.007 | 29,633 ± 153 | 528 | 206 | 1,438 | 3,090 | −23 ± 137 | −161 ± 132 |
| 0.004 | 29,746 ± 142 | 674 | 284 | 1,756 | 3,589 | +90 ± 125 | −48 ± 93 |
| 0.002 | 29,692 ± 137 | 849 | 486 | 2,080 | 4,229 | +36 ± 118 | −102 ± 58 |
| 0.001 | 29,679 ± 136 | 1,061 | 753 | 2,476 | 5,194 | +23 ± 122 | −115 ± 72 |
| 0.0003 | 29,743 ± 137 | 1,680 | 1,070 | 3,922 | 9,122 | +87 ± 120 | −51 ± 67 |

- **From about 0.4 ms it matches fixed 3/2, and from about 0.7 ms fixed 5/3,** at 2.5 times less time.
- **Below about 0.3 ms it is no better than fixed K=3 at 141 µs.** The replay of recorded positions predicted that too.
- **It levels off near 29,700** because it looks at most two pieces ahead. More effort needs a third.
- **Effort is uneven.** At 0.004 the median move takes 284 µs and one in a hundred takes over 3.6 ms. Moves with the stack above ten rows average 1.3 ms against about 0.33 ms from four to ten rows. J, L and T pieces, with four orientations, average about 0.93 ms, and I pieces 0.36 ms.
- All settings share the same races, on blocks used for development. The [confirmation](#best-player-at-340-pieces-confirmed) used reserved ones.

An easy board, where an I piece took 38 µs, and a hard one, where a J piece took 1.8 ms:

```
|.......###|      |.........#|
|..#.######|      |...#######|
|..########|      |...#######|
|.#########|      |.#########|
|.#########|      |.#########|
|.#########|      |.#########|
|.#########|      |.#########|
|.#########|      |.#########|
|.#########|
```

[Summary](results/adaptive-dial.csv) and [every race](results/adaptive-dial-races.csv).

```sh
make ARCH=native GENERATOR=$G BUILD=build-adapt build-adapt/searchrecord
PRUNER_NET=models/pruner/run1-medium.net build-adapt/searchrecord 990000001 420 run1-gen11900.weights > a.csv  # seed, seconds; two of these
python3 tools/adaptive.py a.csv b.csv                                                      # writes adaptive.txt
make ARCH=native GENERATOR=$G CFLAGS="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3" BUILD=build-adapt build-adapt/race
PRUNER_NET=models/pruner/run1-medium.net PRUNE=99,.8 ADAPT=models/adaptive/run1-two-ahead.txt PRICE=0.004 build-adapt/race 0 1 run1-gen11900.weights
```

## The 325-piece benchmark, Zen against the generator network

Greedy races of 325 pieces from empty on Zen's rules, blocks 0–3 (1,024 races, the same pieces for every player). ± is the standard error over races. Time is one core of a 2.1 GHz AVX-512 Xeon with four players running at once. [Per-race data](results/race-325.csv).

| Player | Points | Against run 1 of the generator | Tetrises | Topped out | µs per move |
|---|---:|---:|---:|---:|---:|
| Generator, from scratch, run 1 | **25,891 ± 132** | | 19.8 | 5.0% | 166 |
| Generator, dist5 (descends from v10) | 25,827 ± 164 | −65 ± 186 | 19.8 | 7.3% | 180 |
| Generator, from scratch, run 2 | 25,423 ± 148 | | 19.4 | 8.4% | 182 |
| Generator, v10 | 23,164 ± 172 | | 17.3 | 13.0% | 192 |
| Zen, 8 decayed width-16 horizon-100 networks averaged | 21,513 ± 168 | | 15.5 | 27.8% | 120 |
| Zen, 29 edge-well width-16 networks averaged, SYM=2 | 21,289 ± 153 | | 15.4 | 25.6% | 975 |
| Zen, width-16 run 16, SYM=2 | 21,007 ± 150 | | 15.1 | 25.2% | 18 |
| Zen, width-32 run 22, SYM=2 | 20,948 ± 173 | | 15.2 | 27.6% | 27 |

- **The 27k was real.** The generator network leads every Zen player here by more than 4,300 points, through more Tetrises and fewer top-outs. Averaging 29 Zen networks costs about six times its time per move and stays 4,500 behind. Search at equal time is not compared yet: single Zen networks are 6 to 10 times cheaper per move.
- **It is playing off its own objective.** It was trained on 130-line games. Its lines-left input is still 130 minus the lines cleared. In a 325-piece race from empty that also fixes the pieces left, because 4 × pieces left + cells on the board = 10 × lines left. Only the ending differs from what it was trained for.
- **Why:** not settled. It differs from Zen in shape (full-width row features and full-height column features, 51k parameters), in recipe (seven-piece targets) and in compute (about 22 core-hours).
- **Rules.** Scoring, top-out, piece draw and starting board are the same in both engines. The generator was trained with only the landings one action away from a straight drop, where Zen allows every reachable landing. It makes no difference to dist5: 26,033 with every landing and 26,007 without, on blocks 0–1.
- **A 130-line game takes 346 pieces, not 325.** Over seeds 1–600, dist5's 465 completed greedy games took 346.3 on average (SD 5.3), because about 84 cells are left on the board at the end. 325 is the minimum. dist5 scores 27,247 in those longer games.
- Zen networks were picked on overlapping blocks, which flatters them.

`src/race.c` plays the races. `CFLAGS="-DSEARCH=K -DREPLIES=R"` adds the same search to either network: the K best placements are revalued over all seven next pieces, and with R > 0 the R best replies are revalued a piece further. On 54 shared races, `SEARCH=3` gave the generator network 27,691 against 27,744 for turbostack-gen's own `look=3`. It gives the same result as `src/eval.c` on all 512 races compared.

```sh
make ARCH=native WIDTH=16 CAP=500 CFLAGS="-DSYM=2" BUILD=build-race build-race/race
build-race/race 0 3 model.bin > races.csv
make ARCH=native GENERATOR=../../turbostack-gen BUILD=build-gen build-gen/race
build-gen/race 0 3 run1-gen11900.weights > races.csv
```

## Continuing the generator network on 325-piece races

500 more generations on 325-piece races gave no clear gain, and made the networks worse at 340 pieces. The 340-piece loss is mostly a mismatch between training and test, not a general loss of strength.

Both from-scratch generator networks were continued with the second-phase recipe (seven-piece targets, 20 games a generation), once at a constant learning rate of 0.001 and once with it falling to 3% over the run. One training seed each. Greedy, one-action landings, blocks 0–3, 1,024 races. "Change" is paired against the network each run started from.

| network | 325 pieces | change | topped out | 340 pieces | change | topped out |
|---|---|---|---|---|---|---|
| run 1 | 25,840 ± 133 | | 5.1% | 27,086 ± 140 | | 7.7% |
| + constant | 25,694 ± 139 | −146 ± 164 | 17.4% | 26,248 ± 143 | −839 ± 170 | 69.3% |
| + decay | 25,672 ± 127 | −167 ± 163 | 20.7% | 26,174 ± 131 | −912 ± 173 | 67.2% |
| run 2 | 25,328 ± 151 | | 8.5% | 26,520 ± 160 | | 13.8% |
| + constant | 25,463 ± 148 | +136 ± 183 | 17.9% | 25,829 ± 151 | −691 ± 191 | 70.0% |
| + decay | 25,766 ± 126 | +439 ± 174 | 12.3% | 26,446 ± 131 | −74 ± 185 | 56.5% |

- **At 325,** only run 2 with decay is ahead, by 2.5 standard errors. It is the best of four comparisons on development blocks, so it has not been confirmed. It is not worth confirming, as it does not carry over to 340.
- **Decay against constant** at 325: −21 ± 170 from run 1, +303 ± 169 from run 2. Not settled.
- **Why 340 suffers:** the extra deaths come at the end. Of 710 deaths for run 1 + constant, 44 are before piece 300 (39 for run 1 itself) and 550 are after piece 325. At 340 pieces the lines-left input assumes 60 cells stay on the board, so with the same board and input a network trained at 325 would conclude the race ends 15 pieces sooner than it does. Stacking to the top costs little when the race is about to end, and these networks appear to have learned that.
- **So a network trained on races should be trained with the length and lines-left mapping it will be tested on.** The next section does that.

### On 340-piece races, as tested

Run 1 was continued the same way on 340-piece races with the benchmark's lines-left mapping, 500 generations with the rate falling to 3%, one seed each. Greedy, one-action landings, blocks 0–3 (1,024 races).

| network | points | change from run 1 | topped out |
|---|---:|---:|---:|
| run 1 | 27,086 ± 140 | | 7.7% |
| + 500 generations from 0.001 | 27,219 ± 141 | +133 ± 177 | 16.5% |
| + 500 generations from 0.0003 | 27,286 ± 136 | +200 ± 169 | 14.0% |

- **No clear gain,** but the loss at 340 from training at 325 is gone, which supports the mismatch as its cause.
- Another 500 generations of the same training is worth at most a few hundred points. The best pruned two-piece search adds about 2,600 over greedy (blocks 0–1).

## Fitted values: exact answers at 1–4 pieces

Does backward induction on a fixed board population work, and which shape fits exact values? One network per number of pieces left, n. Its label for a board is the mean over the seven pieces of the best placement's points plus the network for n − 1 on the board that leaves. Labels search every placement and contain no piece luck. The true optimum for up to four pieces comes from exhaustive search (`fitted/exact.c`), so errors are measured, not estimated.

**Boards.** 56,000 a run: half from rolling play by 56 of the baselines, a quarter the same after 1–4 random placements ("disrupted"), a quarter picked by the search itself. Test boards come from the other eight baselines. 20 epochs a depth, each starting from the last depth's weights.

**Points lost by playing with the networks**, against the exact optimum, enumerating every piece sequence. ± is the standard error over boards, for seed 1.

| Networks | Weights | Seeds | 2 pieces | 3 pieces | 4 pieces (24 boards) |
|---|---:|---:|---:|---:|---:|
| Optimum, points | | | 179 | 266 | 291 |
| Baseline 38, 12 | 4,993 | 2 | 26.6 ± 1.0, 25.8 | 48.3 ± 2.5, 47.4 | 81 ± 16, 82 |
| Bands, width 32 | 4,481 | 2 | 10.9 ± 0.4, 13.2 | 21.7 ± 1.0, 23.9 | 30 ± 3.5, 34 |
| Bands, width 128 | 67,073 | 2 | 8.4 ± 0.3, 7.9 | 17.3 ± 0.9, 17.0 | 26 ± 2.6, 25 |
| Rows and columns | 41,289 | 2 | 4.6 ± 0.2, 3.5 | 10.0 ± 0.5, 8.6 | 20 ± 3.0, 14 |
| Rows and columns, 60 epochs | 41,289 | 1 | 2.3 ± 0.1 | 6.3 ± 0.3 | not run |

Normal boards. [All measurements](results/fitted/depth-1-4.jsonl) include disrupted boards, R², regret and label error.

- **Rows and columns fit best, and not because of size.** At one piece, where labels are exact and all error is the network's, R² is 0.91 against 0.68 for bands at width 32 and 0.75 at width 128, which has more weights. The shape is a 3×3 convolution with 16 channels, 24 numbers per row, 16 per column, then a dense layer of 64.
- **Training longer still helps.** 60 epochs halved the loss at two pieces. So the 20-epoch figures partly measure how fast a shape learns.
- **Errors build up, without running away.** For rows and columns, play loses about 2–3% of the optimum at two pieces, 3–4% at three and 5–7% at four. Mean label error stays within 10 points. Four depths can't show what happens over hundreds.
- **Two pieces of search on the network two depths back** cuts label error by about 20–45% compared with one piece on the last network, for about 160 times the work. More training is the cheaper way to reduce it.
- **Disrupted boards help**, mostly on disrupted boards (at three pieces, 12.5 lost with them and 15.8 without, seed 1). **Search-picked boards** make no clear difference. Networks do overrate the boards search picks, but only by about 6 points before those are added.
- **The baselines are out of their depth here.** They were trained across 1–100 pieces left, so this is not a like-for-like contest. On disrupted boards their values are off by over 1,000 points.

This says a shape fits short-horizon values well. It says nothing yet about long races.

```sh
python3 fitted/prepare.py base; python3 fitted/prepare.py 3; python3 fitted/prepare.py 4   # about 20 minutes on 4 cores
python3 fitted/fitted.py position 1                      # also bands32, bands128; --mix normal|nopick; --epochs 60
python3 fitted/score.py position-1-all baseline-38
```

`fitted/baseline.py` checks the port of the band shape against `src/net.h` (within 0.01 points). Needs NumPy and PyTorch.

## Fitted values: students of the generator network

Can each shape copy strong play? Students learn the from-scratch generator's (run 1) value of every reachable landing, then play 340-piece races greedily. Boards are fresh at every step: a quarter from the teacher's play, a quarter from the teacher with 5% random moves, half from the student's own play. The loss is centred within each decision, with a small weight on the level, and landings near the teacher's best count most.

| Player | Weights | Points, by seed | Against the teacher | Training |
|---|---:|---:|---:|---|
| Teacher, run 1 | 51,000 | 27,158 ± 140 | | about 22 core-hours |
| **About 40,000 weights** | | | | |
| Zen's own row-and-column shape (`SPATIAL=1`, `CAP=340`) | 51,898 | 26,256 ± 157 | −902 ± 190 | 20,000 steps |
| Rows and columns, `c3x16/r24c16/d64` | 42,313 | 26,262, 26,019 | −896, −1,138 | 20,000 steps |
| Bands, `c3x64/bands/d192` | 40,961 | 23,900, 24,387 | −3,258, −2,770 | 600 CPU-seconds |
| Sums per row, `c3x32/sums/d64` | 32,193 | 24,419 | −2,739 | 20,000 steps |
| **About 14,000 weights** | | | | |
| Bands, `c3x64/bands/d64` | 14,081 | 23,263 | −3,894 | 20,000 steps |
| **About 4,000 weights** | | | | |
| Bands, `c3x32/bands/d32` | 3,969 | 21,193, 22,096 | −5,964, −5,062 | 20,000 steps |
| The same, trained longer | 3,969 | 22,716 | −4,441 | 60,000 steps |
| Rows and columns, `c3x8/r8c4/d16` | 4,061 | 21,211, 21,792 | −5,946, −5,365 | 600 CPU-seconds |

Blocks 0–3, the same 1,024 races for every player. Standard errors are 140–195 for scores and 170–225 for paired differences. Each step is 64 decisions. 20,000 steps took 11 minutes for the small band networks and 19 for rows and columns, on a busy machine and including progress races. [Curves, races and weights](results/fitted/teacher).

- **Size matters as much as shape.** Knowing rows and columns makes no measurable difference at 4,000 weights. At about 40,000 it is worth roughly 2,000 points (two seeds each, 18,400 steps for bands against 20,000). An earlier version of this section compared only a large row-and-column network with small band ones, a gap of 4,500 points, without separating the two causes.
- **Longer training helps small band networks a little:** three times the steps gained 1,523 on seed 1.
- **This ranks shapes. It does not show their ceilings.** Zen 3 reports width-32 band networks at about 23,470 after self-play with seven-piece targets (blocks 16–19), above every width-32 band student here. A small student can spend its capacity on parts of the teacher's values that its own play doesn't need. So targets matter too, and this experiment doesn't divide the gap between them.
- **It is not a from-scratch result.** The students' labels come from a network that took 22 core-hours to train.

**To continue the Zen-shaped student in self-play,** [`zen-shape`](results/fitted/teacher/zen-shape) has `model.bin` for `eval` and `race`, and a `state.bin` with fresh boards that the trainer resumes. The survival head is untrained. `src/race.c` gave the score above. `fitted/distil_zen.c` made it, using the trainer's own network code.

```sh
make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 CFLAGS=-DEXPECT=1 BUILD=build-continue build-continue/train
mkdir run; cp results/fitted/teacher/zen-shape/{state.bin,training.csv} run; cd run; ../build-continue/train --resume state.bin 4000
```

```sh
make ARCH=native CFLAGS=-mprefer-vector-width=512 GENERATOR=../../turbostack-gen distil   # also checks the gradients
OMP_NUM_THREADS=1 build/distil c3x16/r24c16/d64 1 20000 run1-gen11900.weights student.bin
```

## Fitted values: which shape learns fastest

Eighteen shapes fitted to generator run 1's values for the same 10 CPU-minutes each, two seeds, then raced greedily at 340 pieces on blocks 0–3 (1,024 races). **Read this as a ranking at equal time, not as what each shape can reach:** longer fits score higher (the second row reached 26,569 ± 128 with four to five times the time), and there is no self-play here. The teacher scores 27,158.

| convolutions / summary / dense | weights | points, seeds 1 / 2 | mean | steps | µs a move | ms a step |
|---|---:|---:|---:|---:|---:|---:|
| `c3x16/r24c16/d64d64` | 46,473 | 26,066 / 26,029 | 26,048 | 13,664 | 176 | 44 |
| `c3x16/r24c16/d64` | 42,313 | 25,668 / 25,550 | 25,609 | 13,894 | 186 | 43 |
| `c4x16/r24c16/d64` | 42,425 | 25,574 / 25,611 | 25,592 | 13,388 | 193 | 45 |
| `c3x16/r24/d64` | 28,217 | 25,555 / 25,326 | 25,440 | 18,584 | 113 | 32 |
| `c3x32/r48c32/d128` | 166,545 | 24,745 / 25,365 | 25,055 | 4,011 | 708 | 150 |
| `c3x16,c3x16/r24c16/d64` | 44,633 | 24,699 / 25,126 | 24,912 | 5,204 | 695 | 116 |
| `c3x32/sums/d64` | 32,193 | 24,633 / 24,175 | 24,404 | 22,420 | 84 | 27 |
| `c3x8/r12c8/d32` | 10,917 | 24,231 / 24,472 | 24,351 | 18,550 | 186 | 32 |
| `c3x64/bands/d192` | 40,961 | 23,900 / 24,387 | 24,143 | 18,406 | 152 | 32 |
| `c3x8,c3x8,c3x8/r24c16/d64` | 39,561 | 24,558 / 23,581 | 24,070 | 4,900 | 704 | 123 |
| `c3x16,c3x16/flat/d64` | 157,233 | 24,135 / 23,794 | 23,964 | 4,219 | 666 | 144 |
| `c3x16,c3x8/flat/d64` | 79,273 | 23,391 / 24,169 | 23,780 | 6,166 | 454 | 98 |
| `c3x16/flat/d64` | 154,913 | 23,734 / 22,907 | 23,320 | 11,207 | 176 | 54 |
| `c4x16,c4x16/r24c16/d64` | 46,537 | 23,339 / 23,100 | 23,219 | 3,464 | 1032 | 173 |
| `c3x32/bands/d32` | 3,969 | 21,813 / 22,279 | 22,046 | 29,218 | 68 | 20 |
| `c3x8/r8c4/d16` | 4,061 | 21,211 / 21,792 | 21,502 | 22,598 | 148 | 26 |
| `/r24c16/d64` | 34,953 | 19,945 / 19,269 | 19,607 | 25,654 | 53 | 23 |
| `/flat/d128d64` | 29,697 | 6,552 / 6,742 | 6,647 | 29,041 | 50 | 20 |

Each score has a standard error of 130–210 from race luck. `c3x16` is 3×3 patches with 16 channels. `r24c16` is 24 numbers per row and 16 per column, with weights shared between rows and between columns. `sums` adds the channels up along each row, `bands` over three bands of five rows, and `flat` passes every cell on. `d64d64` is two dense layers. A step is 64 decisions, including the teacher's labels.

- **Row and column summaries take the top four places.** For one 3×3 layer into 64 units, they beat row sums (with twice the channels) by about 1,200 points and passing every cell by about 2,300, with far fewer weights than the latter.
- **A second dense layer helps:** +398 ± 189 and +479 ± 194 over the single layer in the two seeds, for no measurable time.
- **4×4 patches make no difference** with one layer: −94 ± 187 and +61 ± 197.
- **Dropping the column part** costs 113 ± 190 and 225 ± 202, not clear, and saves about 40% of the time per move.
- **A second or third convolution does worse here, but is not ruled out.** Those shapes got about a third of the steps, because this code looks up the first layer in tables and computes later ones in full.
- **Some patches are essential.** Without a convolution the best shape loses 6,000 points.

[Summary](results/fitted/shapes/summary.csv) and [every race](results/fitted/shapes/races.csv). Reproduce a row with `build/distil SHAPE SEED 600s run1-gen11900.weights`.

## Fitted values: teaching the network its own search

Searching one piece ahead adds about 1,700 points to generator run 1 at 340 pieces. Can the network learn that, and play as well without the search? **Not with a squared-error fit to the search's values.**

| network, greedy, blocks 0–3 | points | change from run 1 | topped out |
|---|---:|---:|---:|
| run 1 | 27,158 ± 140 | | |
| + 40 CPU-minutes on search labels, one seed | 27,006 ± 147 | −151 ± 181 | 9.7% |

Every landing of a decision was labelled with the mean over the seven next pieces of the best reply, using the pruned search (`PRUNE=99,.95`). Fresh boards each step, learning rate 0.0003 falling to 2%, 18,904 steps of 64 decisions. [Races](results/fitted/search/tune-1-races.csv), [log](results/fitted/search/tune-1-log.txt).

The likely reason is that the fit improves the values without improving the choices. On a small fixed set of 3,441 decisions, 27 passes cut the error between landings of the same decision from 214 to 128 points, but the points lost per decision by playing the network's choice did not fall, even on those same boards (3.7 before, 4.1 after). The gain from searching is only about 5 points a decision, and it sits in near-ties. Adding a term for the expected loss of the network's own softmax choice brought it to 1.7 on those boards and no lower on held-out games.

**No loss is a clear gain on a larger set either.** 493,150 decisions from 2,235 games, labelled once and passed over 3 to 16 times. Each fit is 900 CPU-seconds from run 1, one batch order, and is scored on blocks 0–3 and on 25,275 decisions from other games.

| loss | decisions | points | change from run 1 | topped out | points lost a decision, held out |
|---|---:|---:|---:|---:|---:|
| run 1, before | | 27,158 | | | 4.63 |
| squared error | 493k | 27,387 | +229 ± 166 | 8.0% | 4.51 |
| with the choice term | 493k | 27,382 | +225 ± 165 | 6.1% | 4.21 |
| | 250k | 27,295 | +137 ± 173 | 8.2% | 4.60 |
| | 125k | 27,310 | +152 ± 172 | 8.5% | 4.44 |
| with the choice term, a third of the rate | 493k | 27,263 | +105 ± 170 | 7.9% | 4.30 |
| with a softer choice term (0.05, not 0.02) | 493k | 26,909 | −249 ± 165 | 6.3% | 5.22 |
| squared error close to the best landing only | 493k | 27,078 | −80 ± 178 | 9.8% | 4.78 |
| best 4 landings only, level weight 0.01 | 493k | 27,016 | −141 ± 188 | 8.5% | 4.60 |

With this many decisions, the choice term gets to only 3.95 on the boards it trains on, close to the 4.21 held out. So overfitting is no longer the main limit. [Races and logs](results/fitted/search/loss/).

**Nor does a longer fit, a wider network or a deeper label change that.** All use the choice term. The wider network starts out equal to run 1, with no weights out of its extra units. The last row's labels value each decision's best 4 landings one piece deeper, on 175,374 decisions.

| fit | CPU-seconds | points, blocks 0–3 | change from run 1 | points lost a decision: held out | change from run 1 | on its own training boards |
|---|---:|---:|---:|---:|---:|---:|
| run 1, before | | 27,158 | | 5.50 | | 4.30 |
| same size, 5.7M decisions seen | 2,700 | 27,221 | +63 ± 173 | 5.24 | −0.26 ± 0.12 | 3.61 |
| dense layers of 192 | 2,700 | 27,127 | −31 ± 172 | 5.14 | −0.36 ± 0.12 | 3.71 |
| wider throughout: 32 filters, 48 per row, 32 per column, dense 192 | 2,700 | 27,166 | +8 ± 168 | 5.18 | −0.32 ± 0.11 | 3.77 |
| two-piece labels | 1,600 | 27,396 | +238 ± 165 | 5.78 | +0.28 ± 0.13 | see below |

- "Held out" pools 334 games with no, some and heavy weakening, under one-piece labels. Errors are across games.
- **Width:** the wider dense layers are 0.10 ± 0.08 points a decision ahead of the same size for the same time, which is not clear. Widened throughout, it is 0.06 ± 0.10 ahead, with a fifth of the passes.
- **Deeper labels:** against two-piece labels on 42 held-out games, that fit loses 6.51 a decision and the same-size fit on one-piece labels 6.44. On its own training boards it went from 7.95 to 5.39, so it mostly memorised them.
- **What is learned is worth little.** 0.26 points a decision is about 90 points over 340 pieces, too small for these races to show, and about 5% of what one-piece search finds on the same boards.

[Races, logs and every game's points lost](results/fitted/search/size/).

Code: [`fitted/distil_search.c`](fitted/distil_search.c) (arm `tune`) and [`fitted/fixed_search.c`](fitted/fixed_search.c).

## Fitted values: depth by depth to 20 pieces, for race endings

One network for each number of pieces left, fitted to a one-piece search on the one before, as at 1–4 pieces. **With two networks a depth, handing over to them for the last 20 pieces gains 103 ± 17 points a race over the student playing greedily, and the gain is still growing.** With one network a depth, the gain peaks at 40–50 points around 8–10 pieces and is a loss by 18–20.

The student (`models/student-selfplay-14596.bin`) plays the benchmark races (blocks 0–3, 1,024 races, greedy) until N pieces are left. Then the fitted networks take over, with the same pieces. Change a race:

| last N pieces | one network a depth | two, averaged | one of the two |
|---:|---:|---:|---:|
| 2 | +11.2 ± 2.3 | +11.8 ± 2.3 | |
| 4 | +27.0 ± 4.3 | +27.5 ± 4.3 | +27.2 ± 4.2 |
| 6 | +35.3 ± 5.6 | +45.3 ± 5.5 | +40.7 ± 5.5 |
| 8 | +41.8 ± 8.2 | +52.8 ± 7.6 | +51.6 ± 8.1 |
| 10 | +51.1 ± 10.0 | +69.6 ± 9.3 | +61.1 ± 9.3 |
| 12 | +25.6 ± 12.1 | +82.8 ± 11.3 | +66.3 ± 11.1 |
| 14 | +8.9 ± 13.7 | +83.9 ± 12.5 | |
| 16 | −11.8 ± 15.5 | +91.8 ± 13.5 | +74.3 ± 13.0 |
| 18 | −51.2 ± 17.3 | +97.3 ± 15.7 | |
| 20 | −124.8 ± 21.4 | **+103.0 ± 17.3** | +82.1 ± 16.8 |

Topped out: 12.3% with the student throughout, 8.7% with the pair for the last 20.

**Why one network fails.** Taking the best of many slightly wrong values favours the ones that are wrong upwards, and each depth learns from the last one's best. With two networks, fitted on boards from different races, one chooses the placement and the other values it, so the same error is not both chosen and believed. What each player predicts for the boards it takes over, less what it then scores (16 random continuations a board):

| last N pieces | one network a depth | two, averaged | student |
|---:|---:|---:|---:|
| 4 | +2.9 ± 4.2 | −10.1 ± 4.2 | +7.1 ± 4.5 |
| 8 | +63.3 ± 5.3 | +7.6 ± 5.1 | +5.6 ± 5.7 |
| 12 | +134.7 ± 13.7 (256 races) | −5.7 ± 6.1 | −0.3 ± 6.6 |
| 20 | +429.9 ± 23.5 (256 races) | +13.8 ± 10.5 (512 races) | −38.7 ± 11.0 (512 races) |

**With one-piece search** on the best 3 placements over the same last pieces, change a race over the student playing greedily:

| last N pieces | student | two networks, averaged | difference |
|---:|---:|---:|---:|
| 4 | +14.2 ± 3.8 | +31.8 ± 4.4 | +17.5 ± 2.9 |
| 8 | +34.1 ± 6.9 | +70.4 ± 7.8 | +36.3 ± 6.0 |
| 12 | +52.0 ± 10.1 | +100.7 ± 11.0 | +48.7 ± 9.6 |
| 20 (512 races) | +107.1 ± 22.3 | +160.4 ± 25.7 | +53.2 ± 21.7 |

These are development blocks and one run of each method. Not tested against two- or three-piece search. The averaged pair takes twice as long a move. Each depth of the pair took about 195 seconds on three cores. The boards are from 1,200 separate races by the student for each network, some after 1–4 random placements.

Data: [one network](results/fitted/endings/single-handover.jsonl), [two](results/fitted/endings/double-handover.jsonl), [checks on two](results/fitted/endings/double-checks.jsonl), fitting logs [one](results/fitted/endings/single-log.txt) and [two](results/fitted/endings/double-log.txt).

```sh
cd fitted
python3 racepop.py; python3 racepop.py 1
python3 fitted.py position 1 --depth 20 --data race.npz   # one network: position-1-all-race
python3 double.py 1 --depth 20                             # two: double-1, or double-1-a for one of them
python3 ends.py 0 3 double-1 2 4 8 12 20
python3 check.py 0 3 double-1 4 8 12
```

### The same endings under search

They are worth much less to a player that searches. The student's best players, with the ending networks for the last 20 pieces, on blocks 4–7, 1,024 races each, paired with the same player without them:

| search | ending networks | points | gain | topped out, with / without | network evaluations a move, with / without |
|---|---|---:|---:|---:|---:|
| 5/3 | two a depth, averaged | 29,972 | +21 ± 14 | 4.5% / 5.4% | 813 / 810 |
| adaptive, 0.001, three ahead | two a depth, averaged | 30,121 | +29 ± 15 | 3.9% / 3.4% | 1,155 / 833 |
| adaptive, 0.001, three ahead | one a depth | 30,125 | +33 ± 15 | 3.6% / 3.4% | 1,163 / 833 |

- **None is a clear gain,** and the three share their races, so they are not separate evidence. Greedy, the same networks gained 103 ± 17 on blocks 0–3. Search finds most of what they know.
- **One network a depth does as well as two here:** +4 ± 7. The second matters for making the labels, not for playing.
- The adaptive player also spends more evaluations with them, about 40% more, so part of its gain may be extra search. Its table was fitted without them.

`ENDINGS=file,19` makes `race` value boards with up to 19 pieces left by the pair ([`src/ending.h`](src/ending.h)), and `ENDINGS=file,19,1` by the first of each pair. `fitted/export.py` writes the file. [Every race](results/fitted/endings/search-races.csv).

## Fitted values: copying the average of our two best networks

**Today's shape, fitted for 27 minutes to the average of the student and the 27K network, scores 27,327 with no self-play. A network more than twice its size does no better.** The student itself began from a fit to the 27K network alone, at 26,256. Fresh boards, 40,000 steps of 64 decisions, one core, one seed each. Greedy, 340 pieces, blocks 0–3 (1,024 paired races). [Every race](results/fitted-average.csv).

| Player | Weights | Time | Points | Topped out | Against the teacher | Against the student |
|---|---:|---:|---:|---:|---:|---:|
| Teacher: the average, played directly | | | 27,992 | 7.1% | | +469 ± 170 |
| 16/24/16/64, today's shape | 51,898 | 27 min | 27,327 ± 133 | 8.1% | −666 ± 154 | −197 ± 171 |
| 24/36/24/96 | 115,670 | 69 min | 27,384 ± 133 | 6.3% | −609 ± 159 | −140 ± 168 |

- **Size isn't what holds the copy back at this length of fit.** The larger is +57 ± 161 over the smaller, and their errors matched at every step count. Both were still improving when the learning rate ran out, so longer fits could still separate them.
- Self-play continues from today's shape only: the larger needed a lead of 150, set before its score was seen.
- Built with `make distil-average`.

**Self-play from this fit comes out about level with the student, and behind the [best confirmed player](#best-player-at-340-pieces-confirmed).** Two seeds, each from its own today's-shape fit: 14,080 updates of seven-piece self-play at a constant rate of 0.0001, with slow averages kept along the way. The decayed copies had 1,000 further updates. Greedy, 340 pieces, blocks 0–3, % of max, with the difference from the student (67.5) in brackets, each about ± 0.42:

| Seed | Updates | Average over 3,000 | Average over 1,000 | Decayed | Last |
|---:|---:|---:|---:|---:|---:|
| 1 | 3,520 | 67.4 (−0.01) | 67.4 (−0.03) | 67.2 (−0.25) | 67.1 (−0.40) |
| 1 | 7,040 | 68.1 (+0.66) | 68.1 (+0.66) | 67.9 (+0.42) | 66.8 (−0.66) |
| 1 | 10,560 | 68.5 (+0.99) | 68.6 (+1.12) | 68.4 (+0.95) | 67.7 (+0.19) |
| 1 | 14,080 | 68.8 (+1.39) | 68.4 (+0.91) | 68.0 (+0.56) | 67.2 (−0.29) |
| 2 | 3,520 | 67.4 (−0.02) | 67.9 (+0.46) | 67.7 (+0.24) | 66.8 (−0.69) |
| 2 | 7,040 | 68.0 (+0.55) | 68.3 (+0.83) | 67.8 (+0.33) | 67.1 (−0.37) |
| 2 | 10,560 | 68.3 (+0.81) | 68.2 (+0.69) | 67.4 (−0.06) | 67.4 (−0.02) |
| 2 | 14,080 | 68.1 (+0.59) | 68.2 (+0.69) | 67.2 (−0.24) | 66.9 (−0.54) |

With search, 2,048 races on blocks 0–7. The copy (the average over 1,000 at 14,080) was fixed before either seed's greedy score was seen. The student's pruner suits seed 1: 4.8% of best replies lost.

| Seed | Search | % of max | Topped out | Against the student, same search | Against the best confirmed player, same search |
|---|---|---:|---:|---:|---:|
| 1 | .01, two ahead | 72.99 ± 0.19 | 4.9% | +0.31 ± 0.23 | |
| 2 | .01, two ahead | 73.18 ± 0.19 | 5.5% | +0.50 ± 0.23 | |
| Mean | .01, two ahead | 73.08 | 5.2% | +0.40 ± 0.20 | |
| 1 | .001, three ahead | 73.97 ± 0.18 | 3.7% | +0.43 ± 0.20 | −0.31 ± 0.22 |
| 2 | .001, three ahead | 73.71 ± 0.20 | 4.2% | +0.17 ± 0.22 | −0.57 ± 0.23 |
| Mean | .001, three ahead | 73.84 | 4.0% | +0.30 ± 0.18 | −0.44 ± 0.19 |

- **No confirmation is planned.** Neither seed leads the best confirmed player, and the pair trails it.
- **The lead over the student is small:** +0.40 and +0.30 on the two searches, at best about two standard errors, on development blocks.
- **Slow averaging is worth keeping.** At every checkpoint of both seeds, the average over 1,000 updates beat the decayed copy and the last network.
- The ± on a mean covers race luck only, not the spread between seeds.
- [Every race](results/fitted-average-selfplay.csv).

## Zen training and pooling

| Self-play configuration | Completed seeds | Mean training time | Points/100 at 13–14 min | Final million decisions | Top-outs per final million |
|---|---:|---:|---:|---:|---:|
| Four disjoint bands | 16 | 14.9 min | 6,422 | 6,432 | 3,953 |
| 16 overlapping bands | 4 | 40.0 min | 6,540 | 6,526 | 4,022 |

[Per-seed measurements](results/stride.csv) come from live countdown training, 17 million decisions per seed. Two baseline attempts collapsed and were retried. Both use width 32. The stride-one pilot adds 1.5% in the final window at 2.69× elapsed time. Its four scores span 6,393–6,657. Changing stride also changes parameter count (4,993 to 17,281) and fan-in. The small sample does not isolate a stride effect. Next compare widths and shapes at equal elapsed time and equal decisions.

![Log-time learning curves](results/Zen-countdown-30m.png)

The 16 networks averaged 6,426 over their last minute. A different cohort of 64 averaged 6,439 with weights frozen for 100,000 more countdown decisions each from their final live states. The chart rounds their mean 28.2 minutes to 30. This is weak evidence for improvement after 15 minutes. The sharp early rise occurs at different times by seed. The [older pool](results/zen-64.csv) recorded only four checkpoints per network. Its [fixed-horizon re-evaluation](results/checkpoint-replay.csv) averaged 6,710, 6,787, 6,835 and 6,842 at updates 8k, 16k, 24k and 32k. One failed attempt was replaced. Do not compare those rolling scores directly to the countdown training curve.

## Network width

| Width | Seeds | Run time (relative) | Final 1,000 updates | SD | Range | Top-outs per final 1,000 updates | Collapse retries |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 8 | 16 | 0.37× | 6,112 | 319 | 5,422–6,453 | 4,764 | 1 |
| 16 | 16 | 0.53× | 6,386 | 163 | 5,935–6,580 | 4,023 | 0 |
| 32 | 16 | 1× | 6,413 | 90 | 6,259–6,587 | 3,832 | 0 |
| 64 | 16 | 2.66× | 6,429 | 96 | 6,264–6,566 | 3,804 | 1 |

Baseline configuration (four disjoint bands, 17,000 updates), changing only `WIDTH`. All four cohorts ran on one machine with four concurrent workers. Width 32 took 537 s per run there, so use the relative times, not the absolute times in the table above. [Per-seed data](results/width-sweep.csv) is reproducible with `make ARCH=native WIDTH=$w BUILD=build-w$w all` and then `COMPUTE_INPUT=build-w$w WORKERS=4 python3 tools/pool.py 16 17000`.

![Width sweep curves](results/width-sweep.png)

- Width 32 is enough. Width 64 adds 16 ± 33 points (standard error), so the difference is not distinguishable from zero, and costs 2.7× the time. The plateau near 5,500 and the slow climb to about 6,400 have the same shape at every width, so they are not a capacity limit.
- Narrow networks learn more per second, but width 8 dips in the middle of training: its mean falls from about 6,100 to 6,000 between updates 9k and 15k, with some seeds much lower. The 68k continuation below shows the dip is temporary. Width 16 has one weak seed at 17k (5,935).
- Wider networks jump earlier when counted in updates. The median run reaches a trailing-100 score of 5,000 at update 659 for width 8 and update 408 for width 64. Measured in seconds, the order reverses.
- At equal elapsed time, the narrowest width that has not degraded leads. That is width 16 until about 280 s and width 32 after that. Width 64 never leads within 17,000 updates.

### Continued to 68,000 updates

All 64 runs were resumed from their saved state (`tools/extend.py`, exactly equivalent to training straight through) to 4× their length. None collapsed.

| Width | 16–17k | 33–34k | 50–51k | 67–68k | Change from 17k to 68k |
|---:|---:|---:|---:|---:|---:|
| 8 | 6,112 (319) | 6,236 (244) | 6,298 (147) | 6,332 (124) | +220 ± 67 |
| 16 | 6,386 (163) | 6,484 (108) | 6,452 (98) | 6,502 (51) | +116 ± 43 |
| 32 | 6,413 (90) | 6,444 (74) | 6,453 (69) | 6,486 (93) | +73 ± 30 |
| 64 | 6,429 (96) | 6,431 (72) | 6,450 (62) | 6,487 (74) | +58 ± 29 |

Means over each 1,000-update window, with the SD in brackets. [Per-seed data](results/width-sweep-68k.csv).

![Width sweep to 68k updates](results/width-sweep-68k.png)

- Widths 16, 32 and 64 plateau at the same level, about 6,450–6,500. They gain about 60–120 points over 51,000 more updates. Neither capacity nor training length is the limit, so the next experiments should change the training setup, such as the horizon (tested below), the targets or exploration.
- Width 16 matches width 32 and width 64 at 68k, at 0.53× and 0.2× of their cost. Its seeds are the closest together.
- Width 8 recovers from its mid-run dip and is still climbing, but it remains about 160 points below the other widths.

## Network shape in self-play

Does a different shape beat the band-pooled one when trained by self-play from random weights? 340-piece races, blocks 0–7 (2,048 races a run), greedy, `CAP=500`, no runs selected or dropped. ± is the standard error across seeds. [Per-seed scores and training time](results/shape/scores.csv).

**Ordinary targets**, 30,000 updates, the last 6,000 with learning-rate decay:

| Shape | Weights | Seeds | Score | Ended by topping out | Core-minutes a run |
|---|---:|---:|---:|---:|---:|
| 5-row bands, width 16 | 1,473 | 8 | 20,667 ± 360 | 37.5% | 4.6 |
| 5-row bands, width 32 | 4,993 | 8 | 21,230 ± 240 | 36.3% | 6.9 |
| 1-row bands, width 16 (`BANDROWS=1`) | 5,569 | 8 | 21,446 ± 228 | 34.3% | 7.5 |
| Rows and columns (`SPATIAL=1`) | 51,898 | 4 | 22,266 ± 324 | 28.7% | 58 |

- One-row bands are not clearly better than five-row ones of similar size: +216 ± 287 over width 32, paired by seed.
- Rows and columns lead 5-row width 16, 1-row width 16 and 5-row width 32 by 1,044 ± 761, 1,108 ± 391 and 1,142 ± 296 (four paired seeds), for the same updates but about 8–13 times the time.
- Rows and columns used a base rate of .0005; bands used the default .0015. In 3,000-update pilots (4 seeds, 325 pieces) rows and columns scored 13,937 ± 1,058 at .0015, 16,512 ± 996 at .0005 and 15,726 ± 1,842 at .0002.

**Then seven-piece targets.** Runs 0–3 of each shape continued with `EXPECT=1`, again finishing with decay. Minutes count from random weights:

| Shape | Updates | Score | Ended by topping out | Core-minutes a run | Rows and columns lead by, paired |
|---|---:|---:|---:|---:|---:|
| **Rows and columns** | 35,628 | **24,920 ± 134** | 21.2% | 97 | |
| 5-row bands, width 32, equal time | 108,184 | 24,470 ± 48 | 25.3% | about 94 | 450 ± 128 |
| 5-row bands, width 32, shorter | 56,076 | 23,995 ± 124 | 26.4% | 37 | 925 ± 186 |
| 5-row bands, width 16 | 74,384 | 23,594 ± 192 | 31.5% | 46 | 1,326 ± 220 |
| 1-row bands, width 16 | 61,180 | 23,528 ± 422 | 31.7% | 47 | 1,392 ± 369 |

- **At equal training time, rows and columns beat width 32 by 450 ± 128**, ahead on all four seeds. Compare only the first two rows for shape: the other bands trained for half the time or less.
- Longer training is worth about as much as the shape: width 32 gained 475 from another 57 minutes. Whether the gap closes with more time is untested.
- The equal-time run was set in updates, because the machine slowed partway. Its 94 minutes is converted to the speed the other runs had.
- What is due to the targets, rather than extra training and a second decay, isn't separated here; [the switch-point test](#from-random-weights-when-to-start) does that.

**Time per move**, one process on one machine, mean of three repeats of blocks 0–1 ([all repeats](results/shape/time-per-move.csv)). Use the ratios, good to about 10%:

| Shape | µs a move | Ratio |
|---|---:|---:|
| 5-row bands, width 16 | 19.8 | 1.00 |
| 1-row bands, width 16 | 32.7 | 1.65 |
| 5-row bands, width 32 | 36.4 | 1.84 |
| Rows and columns, cached (`DELTA=2`) | 45.2 | 2.28 |
| Rows and columns, no cache (`DELTA=0`) | 325.6 | 16.4 |

The bands ran with `DELTA=0`. Rows and columns are affordable only with the cache: then they cost 1.24 times width 32 a move.

The four finished networks and run 0's full training state are in [results/shape/x-sp](results/shape/x-sp). To repeat:

```sh
F="WIDTH=16 SPATIAL=1 CAP=500"
make $F DELTA=1 BUILD=b1 CFLAGS="-DRATE=.0005f" b1/train
make $F DELTA=1 DECAY=6000 BUILD=b2 CFLAGS="-DRATE=.0005f" b2/train
make $F DELTA=2 DECAY=1407 BUILD=b3 CFLAGS="-DRATE=.0005f -DEXPECT=1" b3/train
make $F DELTA=2 BUILD=e CFLAGS="-DPLAY_H=340 -DRACE_H=340" e/eval
SEEDS=325 COMPUTE_INPUT=b1 COMPUTE_OUTPUT=r1 WORKERS=4 python3 tools/pool.py 4 24000
EXTEND_FROM=r1 COMPUTE_INPUT=b2 COMPUTE_OUTPUT=r2 WORKERS=4 python3 tools/extend.py 30000
EXTEND_FROM=r2 COMPUTE_INPUT=b3 COMPUTE_OUTPUT=r3 WORKERS=4 python3 tools/extend.py 35628
BLOCKS=8 WORKERS=4 python3 tools/evalpool.py scores.csv e:r3
```

## Seven-piece targets in long runs

### Small band networks, width 32

Runs 22 and 51 of the width-32 horizon-500 pool, continued from 30,000 updates with seven-piece targets (`EXPECT=1`) or plain ones for equal time, one core each. Every hour a copy is finished with about 7 minutes of learning-rate decay. 340-piece races, blocks 16–19, 1,024 paired races. ± covers race luck only: there are two networks. The runs were stopped at 2.25 hours. [All checkpoints](results/seven-piece-w32.csv).

| Network | Start | Plain, 1 h, decayed | Seven-piece, 1 h, decayed | Seven-piece, 2 h, decayed |
|---|---:|---:|---:|---:|
| Run 22 | 21,798 | 22,491 | 24,028 | 24,377 |
| Run 51 | 21,481 | 22,600 | 24,049 | 24,646 |

- After an hour, seven-piece targets lead plain ones by 1,537 ± 215 and 1,448 ± 216. An update costs 68 ms against 14 ms, so they win with about a fifth of the updates.
- Most of the gain comes in the first 15 minutes. The second hour added 349 and 597 to the decayed copies.
- **Compare decayed copies.** Decay adds about 1,800–2,100 points to the plain networks and up to about 450 to the seven-piece ones. At one hour, undecayed checkpoints made the gap look like 3,000–3,600.

### From random weights: when to start

Averaging over the seven next pieces from the first update beats plain targets by 2,089 ± 164 points at equal time, and no later switch from plain targets does better. So the simplest recipe is one phase with nothing to switch.

Width-32 band networks, `CAP=500`, rate 0.0015, eight seeds shared by every arm, all finished with 4,000 updates of decay. Greedy 340-piece races on blocks 0–7, 2,048 per network, no mirroring. ± is the standard error over networks. No run collapsed. [Per network](results/recipe-switch-point.csv), [chart](results/recipe-switch-point.png).

| Targets | Updates | Seconds a network | 340-piece races | Against plain, paired | Continuous, per 100 pieces |
|---|---:|---:|---:|---:|---:|
| Averaged from the start | 22,900 | 1,578 | 23,438 ± 152 | +2,089 ± 164 | 7,354 ± 56 |
| Plain, switch at 2,000 | 24,300 | 1,532 | 23,206 ± 260 | +1,856 ± 392 | 7,293 ± 82 |
| Plain, switch at 8,000 | 28,400 | 1,504 | 23,171 ± 251 | +1,822 ± 310 | 7,256 ± 65 |
| Plain, switch at 30,000 | 43,400 | 1,342 | 23,111 ± 173 | +1,761 ± 166 | 7,258 ± 44 |
| Plain throughout | 113,000 | 1,596 | 21,349 ± 189 | | 6,770 ± 77 |
| Plain, less time | 72,000 | 1,008 | 21,441 ± 237 | +91 ± 110 | 6,765 ± 98 |

- **Plain targets had stopped improving.** 58% more time changed them by −91 ± 110. Averaged targets won with a fifth of the updates, each costing about 4.9 plain ones.
- **Against averaging from the start,** switching at 2,000, 8,000 and 30,000 updates scored −232 ± 298, −267 ± 288 and −327 ± 154. The last had 15% less time, so that isn't evidence that it is worse.
- **Averaged networks top out in more races,** 32% against 29%, yet die less often in continuous play, 172 ± 12 against 230 ± 18 deaths per million pieces.
- The arms were first sized by update count with the wrong cost ratio, which gave plain targets a third less time. The 113,000-update arm corrects that. It continues the same networks from 30,000 updates.
- `CAP=500` was chosen before the horizon comparison above. The rate and decay length weren't tuned for averaged targets.

```sh
make ARCH=native WIDTH=32 CAP=500 DELTA=1 DECAY=4000 CFLAGS=-DEXPECT=1 BUILD=build-averaged build-averaged/train
SEEDS=325 COMPUTE_INPUT=build-averaged COMPUTE_OUTPUT=runs-averaged python3 tools/pool.py 4 22900   # and SEEDS=326
```

### The row-and-column student in self-play

The generator's student (`zen-shape`, 26,256) continued with seven-piece self-play from empty boards at two constant learning rates, one run each. The higher rate was stopped at 14,620 updates. After about two hours on one core, a decayed copy at rate 0.0001 **beats its teacher in greedy play: 27,447 ± 68 against 27,050 ± 68, a gain of 397 ± 86**. That is 4,096 paired races on blocks 100–115, run once on this copy after it was picked on blocks 0–3. [Every race](results/confirmation-340-student.csv), [weights](models/student-selfplay-14596.bin).

Development scores: 340-piece races, blocks 0–3, paired with the student and with run 1 of the generator (27,158). Decayed copies had 1,000 further updates. [All checkpoints](results/student-selfplay.csv), [learning curve of decayed copies](results/student-curve.csv), where hours exclude the decay.

| Learning rate | Updates | Constant rate | Decayed | Decayed, against the student | Decayed, against the generator |
|---|---:|---:|---:|---:|---:|
| 0.0001 | 8,508 | 26,794 | 26,918 | +662 ± 188 | −240 ± 175 |
| 0.0001 | 14,596 | 27,123 | 27,523 | +1,268 ± 187 | +366 ± 174 |
| 0.0001 | 21,148 | 26,981 | 27,437 | +1,182 ± 187 | +280 ± 172 |
| 0.0001 | 27,420 | 27,388 | 27,524 | +1,269 ± 185 | +367 ± 179 |
| 0.0005 | 8,420 | 26,259 | 26,863 | +608 ± 178 | −294 ± 169 |
| 0.0005 | 14,620 | 26,404 | 26,816 | +561 ± 186 | −341 ± 169 |

- **The lower rate has pulled ahead:** its later decayed copy leads the higher rate's by 707 ± 177. The two were level six thousand updates earlier. Since then it gained 606 ± 178, and the higher rate changed by −47 ± 172. With one run each, this could still be luck of the run.
- **A second seed reaches the same level, more slowly.** From the same fitted start at rate 0.0001, its decayed copies score 27,135 at 8,508 updates, 27,134 at 14,596 (389 ± 179 behind the first seed) and 27,473 at 21,148 (36 ± 172 ahead). It was stopped there, as decided beforehand. That last copy is 315 ± 170 above the generator, and at that point the two seeds average 298 ± 148 above it. These are development blocks; ± is race luck only.
- **The win over the generator holds for both seeds.** The second seed's 21,148 copy, raced once on blocks 100–115, scores 27,507 ± 70: 457 ± 87 above the greedy generator and 60 ± 85 above the first seed's confirmed copy. [Every race](results/confirmation-340-student-seed2.csv), [weights](models/student-selfplay-seed2-21148.bin). The two confirmed copies average 427 ± 75 above it. They come from different points in training, 14,596 updates for the first seed and 21,148 for the second. The first was picked as a new best on blocks 0–3; the second seed's stopping point was fixed before its score was seen. This checks the method and isn't a choice between seeds: the first stays the reference student.
- **It levels off after about two hours.** The decayed copy at 27,420 updates (3.45 h) is 1 ± 183 from the one at 14,596 (1.88 h), so the run was stopped there.
- **The extra top-outs come at the very end.** It tops out in 12.4% of races against the generator's 9.2%. Of the 4,096 races, 327 against 206 end in the last 20 pieces, and 181 against 170 before that. It gets more Tetrises, 21.05 against 20.64. Dying that late costs little, so this may be a deliberate gamble, but that is untested.
- It is behind every searching player in the confirmed table, by 1,528 ± 77 or more. It hasn't been tried with search.
- It started from the generator's values, so this is not a from-scratch result.

#### Horizon 500 for long play

**Continuing the student at horizon 500 makes it better over 10,000 pieces, by 5.4 points of the maximum score on average, at a small cost over 340.** Two seeds continued from the first seed's constant-rate state at 14,596 updates with `CAP=500 CLOCK=340`, so the clock inputs kept their old scale, and with the 64 streams' clocks spread over 1–500. Rate 0.0001, and 1,000 further updates of decay for each copy scored. Every copy is listed; none was picked. 340 pieces: blocks 0–3 (1,024 races). 10,000 pieces: block 0 (256 races). Greedy, and each network plans as far ahead as it was trained for. Changes are paired with the first row; ± is race luck only. [Every race](results/student-horizon-500.csv).

| Horizon | Seed | Updates | 340 pieces, % of max (points) | Change | 10,000 pieces, % of max | Change | Topped out in 10,000 |
|---:|---|---:|---:|---:|---:|---:|---:|
| 340 | 1 | 14,596 | 67.5 (27,523) |  | 51.3 |  | 54% |
| 340 | 1 | 21,148 | 67.2 (27,437) | −0.21 ± 0.43 | 46.6 | −4.71 ± 2.14 | 61% |
| 340 | 1 | 27,420 | 67.5 (27,524) | +0.00 ± 0.45 | 45.2 | −6.15 ± 2.08 | 66% |
| 340 | 2 | 14,596 | 66.5 (27,134) | −0.95 ± 0.44 | 51.2 | −0.17 ± 2.21 | 51% |
| 340 | 2 | 21,148 | 67.3 (27,473) | −0.12 ± 0.42 | 52.1 | +0.75 ± 2.07 | 57% |
| 500 | 1 | 20,596 | 66.4 (27,098) | −1.04 ± 0.44 | 56.7 | +5.30 ± 1.92 | 45% |
| 500 | 1 | 26,596 | 67.0 (27,334) | −0.47 ± 0.45 | 53.4 | +2.08 ± 2.08 | 54% |
| 500 | 1 | 32,596 | 66.8 (27,256) | −0.66 ± 0.41 | 56.4 | +5.03 ± 1.96 | 45% |
| 500 | 2 | 20,596 | 66.8 (27,264) | −0.63 ± 0.41 | 55.4 | +4.01 ± 2.10 | 40% |
| 500 | 2 | 26,596 | 66.8 (27,242) | −0.69 ± 0.41 | 51.8 | +0.47 ± 2.12 | 54% |

- **The averages at 10,000 pieces are 54.7% and 49.3% of the maximum, a gap of 5.4 ± 0.9 points.** The two ranges overlap: the weakest horizon-500 copy is just below the best horizon-340 one.
- **Don't plan further ahead than a network was trained for.** An earlier version of this table had the horizon-340 copies planning 500. That cost four of the five 4 to 14 points of the maximum, and made the gap look almost three times as big. The first seed's 14,596 copy lost least (1.4 ± 2.0). Those races are in the file too, marked by `planning_horizon`.
- Part of the gap may be the start: both horizon-500 seeds began from the training state behind the first row. They end 0.5 to 5.3 points above it, where the same run continued at horizon 340 fell by 4.7 to 6.1.
- At 340 pieces they average 0.4 points (180) below the horizon-340 copies, so horizon 340 remains the choice for those races.
- More training past 20,596 updates isn't helping: the first seed's three copies show no trend, and the second seed's later copy is the weaker.
- Over 1,000 pieces no horizon-500 copy is clearly different from the reference.
- **With adaptive search they are also our best players over 10,000 pieces:** see [long races](#long-races-1000-and-10000-pieces).

**Slow averages of the horizon-500 students are no clear substitute for decay, except over 1,000 pieces.** Each seed ran another 6,000 updates at rate 0.0001, to 42,096 (seed 1) and 34,096 (seed 2), while the playing network was averaged every 40 updates over the last 1,000 or 3,000 updates or so. The decayed copy had 1,000 further updates from the same end state. Greedy, same races as above, % of max. [Every race](results/horizon-500-averages.csv).

| Seed | Network | 340 pieces | 1,000 pieces | 10,000 pieces |
|---:|---|---:|---:|---:|
| 1 | average over 3,000 | 67.2 | 68.0 | 52.1 |
| 1 | average over 1,000 | 67.6 | 68.1 | 51.7 |
| 1 | decayed | 67.8 | 67.1 | 54.1 |
| 1 | last | 67.0 | 66.7 | 53.4 |
| 2 | average over 3,000 | 67.3 | 67.4 | 56.7 |
| 2 | average over 1,000 | 67.0 | 67.3 | 52.9 |
| 2 | decayed | 66.8 | 66.3 | 53.0 |
| 2 | last | 66.5 | 65.9 | 51.0 |

- **Over 1,000 pieces the average over 3,000 updates beats decay by +0.97 ± 0.28**, mean of the two seeds, and both seeds agree. At 340 it is −0.06 ± 0.29, and at 10,000 +0.78 ± 1.42, with the seeds on opposite sides (−2.1 ± 2.1 and +3.6 ± 1.9).
- **No later copy is measurably better over 10,000 pieces than the decayed copies at 20,596** (56.7 and 55.4), so those remain the ones to play there.

**Horizon 1,000 costs more in short races, and hasn't clearly beaten 500 in long ones.** One seed, from the same state as the horizon-500 runs, with `CAP=1000 CLOCK=340` and clocks spread over 1–1,000, scored at 20,596 updates with 1,000 of decay. Greedy, planning up to 1,000. [Every race](results/student-horizon-1000.csv).

| Pieces | % of max | Against horizon 500, seed 1 | Against horizon 500, seed 2 | Against the student |
|---:|---:|---:|---:|---:|
| 340 | 64.7 | −1.70 ± 0.42 | −2.11 ± 0.41 | −2.74 ± 0.45 |
| 1,000 | 65.3 | −1.00 ± 0.42 | −1.72 ± 0.38 | −1.28 ± 0.45 |
| 10,000 | 57.6 | +0.93 ± 1.68 | +2.22 ± 1.85 | +6.23 ± 1.82 |

Planning only 500 pieces ahead over 10,000 scores 54.3, or 3.3 ± 1.7 less.

### Rows and columns from random weights in one phase

The row-and-column network (51,898 weights) trained on seven-piece targets from its first update, from random weights and empty boards, on one core. After about one, two and four hours it was copied and finished with 1,000 updates of learning-rate decay. Greedy 340-piece races. Two seeds, neither selected. ± covers race luck only. [Scores](results/deep/summary.csv), [races](results/deep/races.csv), [learning curves](results/deep/curves.csv).

| Seed | Training | Updates, with decay | Blocks 0–31 | Blocks 0–3 | Against run 1 of the generator, paired |
|---|---|---:|---:|---:|---:|
| 642556484 | 1 hour | 8,200 | 26,585 ± 52 | 26,392 | −766 ± 188 |
| 1103189712 | 1 hour | 8,200 | 26,749 ± 50 | 26,726 | −432 ± 184 |
| [642556484](models/onephase-642556484-16000.bin) | 2 hours | 16,000 | 26,962 ± 48 | 26,805 | −352 ± 171 |
| [1103189712](models/onephase-1103189712-16200.bin) | 2 hours | 16,200 | 26,809 ± 49 | 26,811 | −346 ± 176 |
| [642556484](models/onephase-642556484-27800.bin) | 4 hours | 27,800 | 27,212 ± 48 | 27,015 | −143 ± 170 |
| [1103189712](models/onephase-1103189712-27800.bin) | 4 hours | 27,800 | 27,023 ± 49 | 27,109 | −48 ± 169 |

The second hour added 377 and 60, the next two 250 and 214. With decay the copies took 72 minutes, 2.2 hours and 4.2 hours. The machine's speed varied by up to about 1.5 times during these runs, so compare updates rather than seconds between runs.

**Confirmed on fresh races.** Both 4-hour copies, greedy, fixed beforehand and raced once on blocks 100–115 (4,096 races each, [every race](results/confirmation-340-onephase.csv)), paired with networks raced there earlier:

| Seed | Points | Against run 1 of the generator (27,050) | Against the first student (27,447) | Topped out |
|---|---:|---:|---:|---:|
| 642556484 | 27,334 ± 67 | +284 ± 87 | −113 ± 83 | 14.0% |
| 1103189712 | 27,142 ± 68 | +93 ± 84 | −304 ± 83 | 16.0% |
| Mean of both | 27,238 | +189 ± 75 | −209 ± 72 | |

So these two, after about 4.2 core-hours from random weights, at least match run 1, which took about 22. ± covers race luck only. The student began by copying run 1, so its cost includes run 1's.

**Seeds differ more than those two suggest.** Two more runs of the same recipe, by another session on a slower machine, are 100–720 points apart from them after 4 hours. Blocks 0–31, with ± the standard error over the four seeds ([every score](results/onephase-seeds.csv)):

| Training | 642556484 | 1103189712 | 1717972484 | 2469936583 | Mean of four |
|---|---:|---:|---:|---:|---:|
| 1 hour | 26,585 | 26,749 | 26,125 | 26,990 | 26,612 ± 182 |
| 2 hours | 26,962 | 26,809 | 26,495 | 27,227 | 26,873 ± 153 |
| 4 hours | 27,212 | 27,023 | 26,834 | 27,514 | 27,146 ± 145 |

The later pair had 12–16% fewer updates at 2 and 4 hours, but that doesn't explain the spread. Given as many updates as the first pair had after 2 hours (16,000–16,200, decay included), they score 64.60% and 66.94% of the maximum, against 66.08% and 65.71% for the first pair. The four-seed mean at equal updates is 65.83 ± 0.49% (26,860), the same as at equal time (65.86 ± 0.38%), and the seeds are 2.3 points of max apart.

One run is one draw from a spread of about 300 points, so a single seed can land on either side of run 1.

The generator scores 27,158 on blocks 0–3 after about 22 core-hours. On those races both 4-hour copies are within one standard error of it. The runs were interrupted once and continued from saved states; seconds count training only.

```sh
F="ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2"
make $F CFLAGS="-DEXPECT=1 -DRATE=.0005f" BUILD=build-g build-g/train build-g/race
make $F DECAY=1000 CFLAGS="-DEXPECT=1 -DRATE=.0005f" BUILD=build-gd build-gd/train
build-g/train 642556484 7200 && build-gd/train --resume state.bin 8200 && build-g/race 0 31 model-8200.bin > races.csv
```

## Starting self-play from weakened play

Andrew's idea: spoil the live boards now and then with weak moves, never train on those moves, and let self-play carry on from there. It made the networks worse in every form tried. **With uniformly random landings it hurts, more the oftener it happens, and the gap grows with training.** Width 32, `CAP=340`, seven-piece targets, from random weights. About once every n decisions a board took one to three random non-fatal landings (`WEAK=n` on the `weak-play` branch). Two paired seeds, equal training time on one core, then 3,000 updates of decay. [All scores](results/weak-play-w32.csv).

Points at 340 pieces, blocks 0–7 (2,048 races), and 1,000 pieces, blocks 0–3 (1,024 races), after 30 minutes. Change against no weak play ± race luck.

| Spoiled | Seed | 340 pieces | Change | Topped out | 1,000 pieces | Change | Topped out |
|---|---|---:|---:|---:|---:|---:|---:|
| never | 101 | 24,333 |  | 27.3% | 69,782 |  | 34.5% |
| never | 102 | 24,882 |  | 25.7% | 71,170 |  | 33.1% |
| 1 in 100 | 101 | 22,367 | −1,966 ± 143 | 32.1% | 63,250 | −6,532 ± 653 | 40.3% |
| 1 in 100 | 102 | 22,645 | −2,237 ± 145 | 40.8% | 64,018 | −7,151 ± 682 | 45.9% |
| 1 in 25 | 101 | 20,698 | −3,635 ± 137 | 21.7% | 58,523 | −11,259 ± 630 | 31.9% |
| 1 in 25 | 102 | 21,645 | −3,237 ± 143 | 27.6% | 58,173 | −12,997 ± 690 | 37.1% |

- After 10 minutes the losses at 340 pieces were 908 and 343 at 1 in 100, and 1,919 and 1,717 at 1 in 25.
- **No dependable gain in safety** over 1,000 pieces: top-outs rose on both seeds at 1 in 100, and moved in opposite directions at 1 in 25.
- **It isn't better on spoiled boards either.** From 1,024 boards spoiled the same way, made by another network ([every game](results/weak-play-spoiled-boards.csv)), the 30-minute networks still lose to `WEAK=0` over 340 pieces: 1,879 ± 248 and 1,830 ± 257 at 1 in 100, 3,432 ± 239 and 2,913 ± 255 at 1 in 25. In the first 50 pieces the four differences are within two standard errors of zero (−61 to +72). So it isn't trading normal play for recovery. Whether the cause is noisier targets, fewer useful decisions or something else is untested.
- In training, top-outs per 1,000 decisions were 1.1, 3.1 and 11.5, and the average stack height 9.5, 10.0 and 10.9.

**Plausible mistakes hurt too, on both seeds at both rates, so the idea is dropped.** With `SOFT=1` each weak move is the network's own choice after adding noise, on a scale drawn per spoiled board from 30 to 3,000 points. A control (`SOFT=2`) spoils nothing: at the same moments the network plays one to three of its own best landings, still untrained and with the trace cut. Same seeds and the same number of updates as `WEAK=0` (25,000 or 26,000), then 3,000 of decay.

| Unlearned moves | Seed | 340 pieces | Change | Topped out | 1,000 pieces | Change | Topped out |
|---|---|---:|---:|---:|---:|---:|---:|
| plausible mistakes, 1 in 100 | 101 | 22,820 | −1,513 ± 150 | 43.6% | 61,770 | −8,012 ± 639 | 50.7% |
| plausible mistakes, 1 in 100 | 102 | 24,374 | −508 ± 143 | 22.1% | 68,614 | −2,556 ± 714 | 27.4% |
| plausible mistakes, 1 in 25 | 101 | 22,614 | −1,719 ± 139 | 25.8% | 64,457 | −5,325 ± 597 | 34.6% |
| plausible mistakes, 1 in 25 | 102 | 15,642 | −9,240 ± 143 | 44.8% | 24,308 | −46,862 ± 726 | 81.8% |
| own best (control), 1 in 25 | 101 | 24,409 | +75 ± 149 | 27.7% | 68,384 | −1,398 ± 674 | 37.6% |
| own best (control), 1 in 25 | 102 | 24,514 | −368 ± 136 | 23.4% | 70,252 | −918 ± 671 | 30.6% |
| own best (control), 1 in 25 | 103 | 24,332 | −493 ± 141 | 27.3% | 69,729 | −2,279 ± 658 | 33.7% |

- **The bad boards do most of the harm; the mechanism does a little.** Over three seeds the control averages 262 ± 172 behind `WEAK=0` at 340 pieces and 1,532 ± 399 behind at 1,000 (± over seeds), and is behind on all three at 1,000. At the same rate the spoiled boards cost 1,719 and more at 340, and 5,325 and more at 1,000. Seed 103 without weak play scores 24,825 and 72,008.
- **Seed 102 at 1 in 25 fell apart late in its decay.** Its training score dropped from about 5,200 to 4,050 points per 100 pieces over the last 1,000 updates. Before the decay it was 2,354 ± 143 behind at 340 pieces, so it trailed either way.
- No target depends on what a spoiled board became: `tests/spoil.c` on `weak-play` checks this to the bit and catches a deliberate leak.
- Why training on bad boards also weakens ordinary play is unknown.

### An extra convolution, from random weights

`DEEP=1` adds one residual 3×3 convolution to the shape above (54,218 weights, [code](src/deep.h)). Same recipe, machine and marks, one core each, its own two seeds. **It ends about level as a greedy player for a given training time, and worse for a given time per move.** [Scores](results/deep/summary.csv), [races](results/deep/races.csv), [learning curves](results/deep/curves.csv).

| After 1 hour, then decayed | Updates | Seconds, with decay | Blocks 0–31, by seed | Time per move |
|---|---:|---:|---:|---:|
| Row-and-column | 7,200 + 1,000 | 4,331, 4,359 | 26,585, 26,749 | 43 µs |
| With the extra convolution | 2,600 + 1,000 | 4,961, 4,986 | 26,432, 26,649 | 121 µs |

| After 2 hours, then decayed | Updates | Seconds, with decay | Blocks 0–31, by seed | Time per move |
|---|---:|---:|---:|---:|
| Row-and-column | 15,000, 15,200 + 1,000 | 7,894, 7,977 | 26,962, 26,809 | 62, 65 µs |
| With the extra convolution | 4,600 + 1,000 | 8,951, 9,010 | 26,961, 26,991 | 169, 175 µs |
| The same, trained on to matched cost | 5,400 + 1,000 | 10,299, 10,236 | 26,965, [27,399](models/deep1-3791790949-6400.bin) | 171, 176 µs |

- **Undecided at equal time.** The deeper mean is 126 ± 45 points lower after 1 hour and 91 ± 43 higher after 2.
- **The machine slowed during the second hour,** and the deeper runs took more of the slow stretch. An update with the extra convolution costs 2.7–2.8 times as much. Counting decay, the 2-hour deeper copies therefore had about 4% less computing than the row-and-column ones, not the 13% more that their seconds suggest. The slowdown also inflates both times per move at 2 hours.
- **After 4 hours it averages 27,375,** 229 ± 251 above the [four row-and-column seeds](#rows-and-columns-from-random-weights-in-one-phase), taking their spread for both shapes. Its two copies score 27,308 and 27,441 after 8,800 and 8,600 + 1,000 updates (16,385 and 16,166 s with decay), for about 2.7 times the time per move.
- **Still undecided at matched cost.** At 5,400 updates, matched to the 2-hour control without counting decay, the deeper mean is 297 ± 44 higher. Every ± here covers race luck only. One seed gained 408 from 800 more updates and the other 4, so the two now differ by 434, and a two-seed mean can't settle a gap of this size. On blocks 0–3 the better one beats run 1 of the generator by 189 ± 172, paired, and the other trails it by 336 ± 185.
- **The two extra seeds planned here were dropped** once the search result below was in, so greedy strength at matched cost stays unsettled. The row-and-column recipe has since shown a [spread of about 300 points between seeds](#rows-and-columns-from-random-weights-in-one-phase), enough to explain the 297.
- **Ahead per update.** Averaged over the two seeds, its training score is higher at equal updates in every 400-update stretch up to 5,200 updates, by 260–790 points per 100 pieces up to 2,400 and 125–180 after that. Nine of the 108 points on the 50-update curve go the other way. This compares networks before decay.
- **About 2.8 times the time per move,** so search is the fairer comparison at equal compute. It loses that too.

**Inside a search, the extra convolution gains nothing for its time.** The matched-cost networks (row-and-column after 2 hours, deeper at 5,400 + 1,000 updates), looking one piece ahead over the best 3 placements with every reply valued. Blocks 0–1, 512 races:

| Best 3, unpruned | First seed | Second seed | Mean | Time per move |
|---|---:|---:|---:|---:|
| Row-and-column | 29,005 | 28,810 | 28,908 ± 128 | 1.1 ms |
| With the extra convolution | 28,579 | 29,332 | 28,955 ± 138 | 3.4 ms |

- **Level at the same search,** +48 ± 128 over the two seeds, for three times the time. The seeds disagree: −426 ± 191 and +522 ± 182.
- **The simple network has better uses for that time.** With adaptive search two ahead it scores [about 29,500](#search-on-the-one-phase-from-scratch-networks), on other development blocks, and the same shape takes about 0.5 ms for that.
- **Pruned scores mislead here.** Run 1's pruner costs the second deeper seed [1,240 points](#pruning-the-searchs-replies), because that seed's well is on the other side. A fair pruned comparison would need a right-well pruner. Even without that loss, it would have to make up 2.5–3 times the time.
- Times are from a slow spell, with both networks alternating on each core. [Every race](results/deep/search-races.csv), pruned ones and wider searches included, and [times](results/deep/search-times.csv).

### Network size in the row-and-column shape

**From random weights, at equal training cost, neither a quarter of the weights nor 2.2 times as many beats today's 51,898.** The smaller stops improving about 1.3 points of max short of it; the larger draws level. Greedy 340-piece races, blocks 0–31 (8,192 a network), two seeds. Each is paired with the control of the same seed and about the same training cost. ± is race luck only. [Summary](results/size/summary.csv), [races](results/size/races.csv).

| Filters / row / column / hidden | Weights | Updates, + 1,000 of decay | Seed 642556484 | Seed 1103189712 | Against today's, in points of max | In raw points |
|---|---:|---:|---:|---:|---:|---:|
| 8 / 12 / 8 / 32 | 13,342 | 16,000 | 64.5% | 65.1% | −0.56 (1 hour) | −255 ± 64, −201 ± 63 |
| | | 32,400 | 64.7% | 64.4% | −1.32 (2 hours) | −546 ± 61, −534 ± 64 |
| 24 / 36 / 24 / 96 | 115,670 | 3,600 | 65.1% | 64.1% | −0.76 (1 hour) | −4 ± 67, −616 ± 63 |
| | | 7,200 | 66.2% | 65.4% | −0.06 (2 hours) | +65 ± 61, −114 ± 63 |
| | | 8,000 | 66.1% | 65.5% | −0.10 (2 hours) | +8 ± 60, −89 ± 63 |

- **The smaller has levelled off:** doubling its training changed the two seeds by +86 and −273.
- **At equal updates** (7,200) the larger is +442 ± 65 and −54 ± 63 for 1.94 times the cost, and the smaller −1,055 ± 64 and −565 ± 65 for 0.51 times.
- Costs come from a control run trained beside them, which repeated the published one in all 8,192 races. "Equal cost" is within about 10%.
- Two seeds can't settle gaps under about 1.2 points of max. Only the smaller network's gap at 2 hours is past that.
- Before training, five sizes were [timed](results/size/timing.csv). Their times per move were on barely trained networks and understate the spread. Times for the trained ones are under [size with search](#network-size-with-search).
- Sizes are set with `WIDTH=` and `CFLAGS="-DROWF= -DCOLF= -DHID="`. Gradients and cached values check at all five.

### Rows only, without the column part

**Leaving out the 10 column features looks slightly better at equal training time, but four seeds don't settle it.** After two hours the 37,034-weight network averages 27,055 greedy points (66.3% of max) against 26,689 (65.4%) for rows and columns: +366 ± 153 over seeds, or +0.9 ± 0.4 points of max, ahead on all four. After one hour it's +275 ± 246, with the seeds split two and two. Horizon 340, rate 0.0005, greedy 340-piece races on blocks 0–31 (8,192 a network). [Every seed](results/size/rows-only.csv).

- **The gain is from speed.** Rows only fits in about 1.8 times the updates in the same time. The comparison at equal updates wasn't made.
- Each seed ran beside its rival at the same priority, so both saw the same machine speed. The second pair of seeds got fewer updates because other work was running.
- **Half of the largest lead may be the side of the well.** The seeds are +773, +45, +380 and +265. In the +773 pair the rows-and-columns network keeps its well on the left and the rows-only one on the right, which is [worth about 0.91 points of max](#a-right-well-causes-a-higher-score) (371 points) by itself. All the other six have a right well. Taking that off leaves +273 ± 82 for the four, and the three fair pairs alone give +230 ± 98. This was noticed on 23 December, after the first report.
- Build with `CFLAGS=-DCOLF=0`.

### Network size with search

**With pruned search, the best size depends on the time per move: 13,342 weights up to about 60 µs, 13,342 or 51,898 from 70 to 200 µs, and 51,898 from 300 µs.** The 115,670 is never ahead. It's about 0.5 points of max or more behind up to 460 µs, and level with the 51,898 only at 600. All from random weights, 340-piece races on blocks 0–7, 2,048 for every network and setting, two seeds of each size.

Scores in % of max. The differences are in points of max, with the two seeds (642556484, 1103189712) in brackets. "Best" names every size not clearly behind: a gap counts when it's over twice its ± and both seeds agree. [Data](results/size/best-size-by-time.csv):

| µs per move | 13,342 | 51,898 | 115,670 | 13,342 minus 51,898 | 115,670 minus 51,898 | Best |
|---:|---:|---:|---:|---:|---:|---|
| 22 | 64.2 | too slow | too slow |  |  | 13,342 |
| 30 | 65.8 | too slow | too slow |  |  | 13,342 |
| 35 | 66.7 | 66.0 | too slow | +0.69 ± 0.18 (+0.92, +0.45) |  | 13,342 |
| 40 | 67.3 | 66.5 | too slow | +0.85 ± 0.16 (+1.18, +0.52) |  | 13,342 |
| 50 | 68.3 | 67.3 | too slow | +0.99 ± 0.15 (+1.26, +0.71) |  | 13,342 |
| 60 | 69.0 | 68.4 | too slow | +0.54 ± 0.14 (+0.73, +0.35) |  | 13,342 |
| 70 | 69.3 | 69.4 | 66.0 | −0.10 ± 0.14 (−0.02, −0.18) | −3.40 ± 0.18 (−3.07, −3.73) | 13,342 or 51,898 |
| 80 | 69.6 | 69.8 | 66.9 | −0.16 ± 0.13 (−0.09, −0.23) | −2.90 ± 0.14 (−2.57, −3.22) | 13,342 or 51,898 |
| 100 | 70.1 | 70.3 | 68.3 | −0.26 ± 0.16 (−0.21, −0.31) | −2.06 ± 0.17 (−1.74, −2.38) | 13,342 or 51,898 |
| 140 | 70.6 | 70.8 | 70.1 | −0.21 ± 0.13 (−0.13, −0.28) | −0.71 ± 0.14 (−0.41, −1.01) | 13,342 or 51,898 |
| 200 | 71.0 | 71.2 | 70.8 | −0.18 ± 0.14 (−0.02, −0.34) | −0.46 ± 0.14 (−0.03, −0.88) | 13,342 or 51,898 |
| 300 | 71.6 | 71.8 | 71.3 | −0.27 ± 0.13 (−0.26, −0.28) | −0.49 ± 0.14 (−0.16, −0.82) | 51,898 |
| 460 | 72.0 | 72.4 | 72.0 | −0.39 ± 0.14 (−0.57, −0.21) | −0.45 ± 0.14 (−0.15, −0.75) | 51,898 |
| 600 | 72.2 | 72.6 | 72.3 | −0.41 ± 0.15 (−0.53, −0.29) | −0.21 ± 0.14 (+0.14, −0.55) | 51,898 or 115,670 |

**Search shrinks the differences between sizes.** Without it the 13,342 is 1.7 points behind the 51,898; at price .01 it's 0.3 behind, for about the same time.

| Setting | 13,342: µs | % of max | 51,898: µs | % of max | 115,670: µs | % of max |
|---|---:|---:|---:|---:|---:|---:|
| no search | 22 | 64.2 | 35 | 65.9 | 68 | 65.8 |
| price .5 | 40 | 67.4 | 52 | 67.4 |  |  |
| price .2 | 56 | 68.8 | 69 | 69.4 | 104 | 68.5 |
| price .06 | 109 | 70.3 | 104 | 70.4 | 145 | 70.3 |
| price .02 | 246 | 71.3 | 220 | 71.3 | 266 | 71.2 |
| price .01 | 353 | 71.8 | 348 | 72.1 | 426 | 71.9 |
| price .005 | 485 | 72.1 | 492 | 72.5 | 642 | 72.4 |
| price .002 | 603 | 72.2 | 674 | 72.6 |  |  |

- **The gaps are small.** ± is race luck only, and two seeds can't settle a gap under about 1.2 points between sizes in general. This says what these six networks do. With search, the 115,670's two seeds are 0.7 to 1.1 points apart.
- **Training wasn't equal:** the 32,400-update copies of the 13,342 (about 2 core-hours, levelled off), the 16,000 of the 51,898 (about 4) and the 7,200 of the 115,670 (about 3). More training could move the largest up.
- **Well sides weren't balanced either.** Both 51,898 networks keep a left well; the other sizes have one seed on each side. At 51,898 weights a right well is worth [0.91 ± 0.14 points of max](#a-right-well-causes-a-higher-score) without search. If that holds at every size and with search, the comparison understates the 51,898 by about 0.45, which would move its crossover with the 13,342 a little below 60 µs and put it ahead from 70. Nobody has measured the effect at the other sizes.
- **Scores between [measured settings](results/size/search.csv) are interpolated** on the logarithm of time.
- **Each network has a pruner that keeps the same well side:** `models/pruner/five-642556484-8200-medium.net` for the right-well ones (second seed of the 13,342, first of the 115,670), `student-medium.net` for the rest. With the wrong side the 13,342 lost 1,105 ± 130 raw points; with the right one, pruned best 3 matches unpruned (−6 ± 106).
- Every setting uses `PRUNE=99,.8` and up to three pieces ahead, with an effort table fitted to one seed of each size. Times are medians of three with `FAST=1`, the three sizes side by side on a busy machine; .5 and .002 were timed earlier. Expect 5–10% error in any one. [Races](results/size/search-races.csv).

### The shape for 4,000 weights

**Rows and columns, 4/8/4/16, is the best of six shapes tried: 62.0% of max on average over eight seeds, against 60.3% for five-row bands over four.** It also takes about half the bands' time per move. From random weights, 340 pieces without search, blocks 0–31 (8,192 races a network). Race luck is ± 0.13–0.18 on each score. [Summary](results/size4000/summary.csv), [every race](results/size4000/races.csv.gz).

| Shape | Weights used | Time per move, against rows and columns | 10,000 updates, % of max | 40,000 updates | Average at 40,000 |
|---|---:|---:|---|---|---:|
| **Rows and columns 4/8/4/16**, rate .0015 | 4,161 | 1 | L 62.0, L 61.8, R 60.8, L 60.1, L 59.5, R 49.4 | R 64.1 †, L 63.3, R 63.1 †, L 62.5, L 62.5, R 61.9, L 61.3, R 57.5 | **62.0** |
| the same, rate .0005 | 4,161 | 1 | R 57.4, neither 44.6 | | |
| Bands of 5 rows, 28 filters | 3,892 | 2.0 | R 58.4, R 57.8 | R 60.9, R 60.4, R 60.1, L 59.7 | 60.3 |
| `COLUMNS=4`, 75 filters | | 0.5 | L 57.6, L 57.1 | L 58.5, L 58.2 | 58.3 |
| Bands of 2 rows, 18 filters | | | R 57.4, R 55.0 | | |
| `COLUMNS=2`, 125 filters | | | 53.8, 51.4 | | |
| `COLUMNS=3`, 235 filters | | | 55.0, 32.5 | | |

L and R are the side the well settled on. † Two seeds run with steering to a right well at 2,400 updates. Both were already on the right, so it changed nothing.

- **The lead over bands is 1.8 ± 0.8 points,** where ± is the spread between seeds. Without the two late seeds it's 1.2 ± 0.9. So the lead is likely but not certain, and the shorter time per move also favours rows and columns.
- **Seeds differ a lot in this shape:** 2.0 points of max from seed to seed, against 0.5 for bands. One of eight learned badly (49.4 at 10,000, 57.5 at 40,000), for a reason I don't know. Train at least two.
- **The well's side shows no effect here:** rows and columns average 61.7 with a right well and 62.4 with a left one, four seeds each, or 63.0 on the right without the weak seed. The spread is too large to see [the 0.91 points found at 51,898 weights](#a-right-well-causes-a-higher-score).
- **`COLUMNS=4` doesn't catch up with training.** It gains about 1 point from 10,000 to 40,000 updates, where the rows-and-columns seeds gain 0.7 to 2.4 and the weak one 8.2. Its shorter time per move could still matter with search, which hasn't been tried.
- **It's the best training that was compared, not every shape at its best.** The rate was tuned only for rows and columns, and only at two values. Everything uses a running average (`AVERAGE=1000`) instead of a decayed finish. `COLUMNS=2` and `3` hold about 5,900 and 7,500 weights in the file, about 4,000 of them used.
- 40,000 updates take about 1.8 core-hours here, and 1.3 for bands.

### 4,000 weights with search

**With pruned search, 4,161 weights make about half a Tetris fewer than 13,342 at the same time per move, averaged over eight seeds. The best two seeds keep up with both larger sizes.** So this size can play well with search, but it takes several seeds to get such a network. 340 pieces, where the maximum is 34 Tetrises, blocks 0–7, 2,048 races a network and setting. Race luck is about ± 0.07 Tetrises a network.

| Setting | 4,161 weights: µs | Two best seeds, Tetrises | All eight seeds | Spread between seeds | 13,342: µs | Tetrises | 51,898: µs | Tetrises |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| no search | 18 | 19.65 | 18.93 (56%) | 0.78 | 22 | 19.88 | 35 | 20.50 |
| price .5 | 34 | 20.68 | | | 38 | 21.06 | 52 | 21.08 |
| price .2 | 46 | 21.55 | 20.90 | 0.68 | 56 | 21.62 | 70 | 21.82 |
| price .06 | 89 | 22.10 | 21.54 | 0.55 | 107 | 22.19 | 105 | 22.26 |
| price .02 | 194 | 22.54 | | | 240 | 22.59 | 223 | 22.61 |
| price .01 | 300 | 22.77 | 22.27 (66%) | 0.57 | 332 | 22.80 | 355 | 22.91 |
| price .005 | 438 | 22.96 | | | 466 | 22.90 | 489 | 23.06 |

At equal time per move, between settings on the logarithm of time:

| µs per move | 4,161, all eight seeds | 4,161, two best | 13,342 | 51,898 |
|---:|---:|---:|---:|---:|
| 45 | 20.9 | 21.5 | 21.3 | 20.9 |
| 90 | 21.6 | 22.1 | 22.0 | 22.1 |
| 150 | 21.9 | 22.4 | 22.4 | 22.4 |
| 300 | 22.3 | 22.8 | 22.7 | 22.8 |

All these networks were trained for NES score, before Tetrises became the measure. By NES score the picture is the same, and the gap is about a point of the maximum:

| Setting | 4,161, two best, NES score % | All eight seeds | 13,342 | 51,898 |
|---|---:|---:|---:|---:|
| no search | 63.7 | 61.9 | 64.2 | 65.9 |
| price .5 | 66.4 | | 67.4 | 67.4 |
| price .2 | 68.7 | 67.0 | 68.8 | 69.4 |
| price .06 | 70.1 | 68.7 | 70.3 | 70.4 |
| price .02 | 71.2 | | 71.3 | 71.3 |
| price .01 | 71.8 | 70.5 | 71.8 | 72.1 |
| price .005 | 72.3 | | 72.1 | 72.5 |

- **The two best are picked, and the larger sizes aren't.** Seeds 100000005 and 100000006 were fixed before they were trained and were the first ones searched, but they turned out strongest of the eight without search and with it. The larger sizes have only two seeds each, which could be lucky or unlucky too. So the fair comparison of sizes is the all-seeds column, and it still rests on two seeds of each larger size.
- **Search doesn't rescue a weak seed.** The one that learned badly is 4.8 points of NES score behind the average of the others without search, and still 3.8 behind at price .01.
- **It's the only size of the three under 20 µs a move.**
- **With search, a small network saves little time.** It takes about half the time of the 51,898 without search, but only 10–15% less from price .02 down, where the pruner and the search's own work take a large share.
- **Times are good to about 10%.** Repeats varied by up to 1.8 times on this machine. They are the fastest of 14, with all three sizes side by side, scaled so that the larger two match [the earlier table](#network-size-with-search). Those are the first seed's times.
- The effort table was fitted to one of the two best seeds. The pruner matches each network's well side and loses its best reply in 5.0–5.9% of cases, 7.3% for the weak seed.

[Scores](results/size4000/search.csv), [every race](results/size4000/search-races.csv.gz).

### 4,000 weights from a copy of a stronger network

**Starting 4,161 weights as a copy of our strongest single network, then playing itself for 20,000 updates, shows no gain over random weights: 18.9 Tetrises over two copies, against 19.0 over eight networks from random weights.** The start matters more than anything done after it: two copies made the same way ended 2 Tetrises apart. 340 pieces, where the maximum is 34, no search, blocks 0–31, 8,192 races a network. Race luck is about ± 0.05 Tetrises.

| Start | Rate of self-play | The copy itself | 4,000 updates † | 12,000 † | 20,000 | NES score, % |
|---|---:|---:|---:|---:|---:|---:|
| Copy 1 | .0005 | 11.9 | 16.5 | 17.4 | 17.9 | 59.2 |
| Copy 1 | .0015 | 11.9 | 15.9 | 17.2 | 16.7 | 56.4 |
| Copy 2 | .0005 | 19.0 | 19.7 | 19.7 | **19.9** | 64.2 |
| Copy 2 | .0015 | 19.0 | 18.5 | 19.2 | 19.2 | 62.3 |
| Random weights, eight seeds at 40,000 updates | .0015 | | | | 19.0 (17.2–19.8) | 62.0 |

† 4,096 races, blocks 0–15.

- **A good copy is a quick way to a good network.** Copy 2 plays as well as the average network from random weights before any self-play, and within 4,000 updates it's level with the best of the eight. After that it gains only 0.2 in 16,000 updates, so this looks close to what this size can do with this training.
- **A bad copy stays behind.** Copy 1 differs only in its random seed. It's still gaining slowly, but is more than a Tetris short of the average from random weights. So make several copies and race them before any self-play, which takes a minute each.
- **From a copy, the lower rate is better,** by 1.2 and 0.7 Tetrises. At .0015, the best rate from random weights, copy 2 first loses half a Tetris.
- **Not a settled comparison:** two copies against eight seeds, and 20,000 updates against 40,000. All six networks here keep a right well, like the network they copy.
- The copies imitate `onephase-2469936583-54000-avg3000` (21.8 Tetrises): 80,000 steps on 1.28 million of its decisions. Self-play was paid for NES score, as declared before Tetrises became the measure, and is scored on the average over 1,000 updates.

[Every checkpoint](results/size4000/copies.csv), [every race](results/size4000/copies-races.csv.gz), networks `results/size4000/copy*.bin`.

### 13,342 weights from a copy of a stronger network

**At 13,342 weights, starting as a copy of our strongest single network is worth about 1.1 Tetrises over random weights: 21.0 against 19.9, with the rest of the training matched. A lower rate, tried only from the copies, brings that to 21.2.** Even the worst of the four runs from copies beats the best of the four from random weights, by 0.6. The copies make 20.5 before any self-play. 340 pieces, where the maximum is 34, no search, blocks 0–31, 8,192 races a network. Race luck is about ± 0.05 Tetrises.

Every run in the table has 20,000 updates of self-play paid for Tetrises only, a finish by a running average over 1,000 updates, and a right well.

| Start | Rate of self-play | The copy itself | 4,000 updates † | 12,000 † | 20,000 | NES score, % |
|---|---:|---:|---:|---:|---:|---:|
| Copy 1 | .0001 | 20.4 | 21.0 | 21.2 | **21.3** | 67.2 |
| Copy 2 | .0001 | 20.5 | 21.0 | 21.0 | **21.2** | 66.9 |
| Copy 1 | .0005 | 20.4 | 20.9 | 21.1 | 21.0 | 66.6 |
| Copy 2 | .0005 | 20.5 | 20.6 | 20.9 | 21.0 | 66.6 |
| Random weights, seed 642556484 | .0005 | | 19.4 | 20.0 | 20.4 | 65.0 |
| Random weights, seed 1285976916 ‡ | .0005 | | 19.0 | 19.7 | 20.2 | 64.3 |
| Random weights, seed 3626284108 | .0005 | | 18.5 | 19.8 | 20.1 | 64.3 |
| Random weights, seed 1103189712 | .0005 | | 16.5 | 18.3 | 19.1 | 61.5 |

† 4,096 races, blocks 0–15. ‡ Its well was settling on the left, so its state was mirrored at 2,400 updates.

- **The seeds from random weights average 19.9, ± 0.3 by the spread between them.** Without the slow one it's 20.2, and copying still wins by 0.8. Three of the four were still gaining 0.1 to 0.4 in the last 4,000 updates, so longer training might close some of the gap.
- **It isn't free:** a copy needs a stronger network first, and that one took 54,000 updates at four times the size. Making the copy itself took about 20 minutes.
- **Paying for Tetrises only shows no gain at this size:** the two published networks from random weights, paid for NES score, make 20.1 (20.1 with a right well and 20.0 with a left one). That comparison also differs in finish and length. The runs from random weights here were paid line scores for the first 1,000 updates, as in [RECIPE.md](RECIPE.md#paid-for-tetrises-only); the copies weren't.
- **Both copies are good here,** 0.1 apart, where the two at [4,161 weights](#4000-weights-from-a-copy-of-a-stronger-network) were 7 apart. Two copies don't show how often a bad one happens at this size.
- **The lower rate is ahead on both copies,** by 0.23 ± 0.06 and 0.13 ± 0.06 Tetrises. That fits the smaller size, where the lower of two rates was also better from a copy. Nothing below .0001 was tried.
- **Most of the gain comes early.** The two at .0001 gain about 0.5 in the first 4,000 updates and 0.2 in the next 16,000.
- They top out in 23% to 27% of races, and the four from random weights in 23% to 33%. The published two, paid for NES score, do in 13% and 17%.
- The copies imitate `onephase-2469936583-54000-avg3000` (21.8 Tetrises, 51,898 weights): 80,000 steps on 1.28 million of its decisions. So they come within about 0.6 Tetrises of it with a quarter of the weights.

Copies: [every checkpoint](results/size/copies.csv), [every race](results/size/copies-races.csv.gz), networks `results/size/xs-copy*.bin`. Random weights: [every checkpoint](results/size/copies-control.csv), [every race](results/size/copies-control-races.csv.gz), networks `results/size/xs-tetris-*.bin`.

### The 13,342-weight copies with search, against the record network

**At equal time a move, the small network that looks further wins only between about 38 and 55 µs, by 0.1 to 0.2 Tetrises. Below 31 µs it's the only one of the two that can play. From 65 µs up the record network is ahead, by up to 0.17.** The record network is taught seed 1, 51,898 weights. The small ones are the two [copies](#13342-weights-from-a-copy-of-a-stronger-network) at rate .0001. 340 pieces, where the maximum is 34, development blocks 0–15, 4,096 races a setting.

![Tetrises against time per move](results/size/copies-search.png)

| Search | 13,342: µs a move | Tetrises, luck out | Plain | NES score, % | Topped out | 51,898: µs a move | Tetrises, luck out | Plain | NES score, % | Topped out |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| None | 20 | 21.24 | 21.24 | 67.2 | 24% | 31 | 22.15 | 22.21 | 70.3 | 10% |
| .5 | 32 | 22.08 | 22.06 | 69.3 | 22% | 49 | 22.60 | 22.65 | 71.4 | 9% |
| .2 | 43 | 22.65 | 22.65 | 70.8 | 18% | 62 | 22.94 | 22.91 | 72.0 | 8% |
| .1 | 54 | 22.84 | 22.87 | 71.4 | 16% | 76 | 23.19 | 23.19 | 72.8 | 7% |
| .06 | 73 | 23.03 | 23.01 | 71.7 | 16% | 88 | 23.28 | 23.29 | 73.0 | 6% |
| .02 | 155 | 23.34 | 23.33 | 72.5 | 16% | 193 | 23.54 | 23.58 | 73.8 | 6% |
| .01 | 244 | 23.51 | 23.52 | 73.0 | 14% | 308 | 23.69 | 23.67 | 74.0 | 5% |
| .004 | 429 | 23.63 | 23.64 | 73.4 | 13% | 522 | 23.77 | 23.70 | 74.1 | 5% |

± is 0.01 to 0.02 a network with luck out and 0.05 to 0.06 plain, both race luck only. [The taught network without search judges the luck](#taking-the-luck-out).

At equal time, between settings on the logarithm of time:

| µs a move | 13,342 | 51,898 | Difference | Copy 1 | Copy 2 |
|---:|---:|---:|---:|---:|---:|
| 35 | 22.27 | 22.27 | −0.00 ± 0.02 | +0.06 | −0.06 |
| 40 | 22.54 | 22.41 | **+0.13 ± 0.02** | +0.19 | +0.07 |
| 45 | 22.70 | 22.52 | **+0.18 ± 0.02** | +0.23 | +0.12 |
| 50 | 22.79 | 22.64 | **+0.15 ± 0.02** | +0.20 | +0.09 |
| 60 | 22.91 | 22.89 | +0.02 ± 0.02 | +0.07 | −0.02 |
| 75 | 23.05 | 23.18 | −0.13 ± 0.02 | −0.09 | −0.16 |
| 120 | 23.24 | 23.39 | −0.14 ± 0.01 | −0.13 | −0.16 |
| 300 | 23.56 | 23.68 | −0.12 ± 0.02 | −0.09 | −0.14 |

- **The win is small, and rests on interpolation.** Without it: the small network at .2 makes 0.05 more than the record network at .5, in 13% less time. The ± leaves out the difference between copies, which is about 0.1. Other settings of the record network near 40 µs weren't tried.
- **The small network doesn't gain much time from its size once it searches.** It takes 65% of the record network's time without search and at .5, about 70% at .2 and .1, and about 80% from .06 down, because the pruner costs both the same and the small one looks a little more often.
- **It tops out about twice as often or more at every setting.** Its self-play was paid for Tetrises only, and the record network's for NES score, so size isn't the only difference. On NES score it's slightly behind even around 45 µs.
- **It beats the earlier 13,342-weight networks clearly:** [they made](#4000-weights-with-search) 21.06 at .5, 22.19 at .06 and 22.80 at .01, on blocks 0–7 and with their own table and pruner.
- **On a phone the answer could differ,** because the pruner, the network and the rest of the search may slow down by different amounts. That hasn't been measured.
- Times are the 25th percentile of 36 rounds, both players at the same moment on alternating cores of one machine. Rounds were up to twice as slow when the machine was busy elsewhere. Taking the fastest round or the median instead moves the differences by at most 0.03. These times run faster than the [confirmed ones](#the-same-network-at-faster-settings) for the same settings without search and near 80 and 200 µs, so compare within this table only.
- Both use `five-642556484-8200-medium.net` as the pruner, and each size its own table. The small one's was [fitted to copy 1](models/adaptive/xs-copy1-0001-20000-two-ahead.txt) and used for both copies.

[Summary](results/size/copies-search.csv), [every race with its luck](results/size/copies-search-races.csv.gz), [every timing](results/size/copies-search-timing.csv), drawn by [`tools/speed_chart.py`](tools/speed_chart.py).

### Second generation at 13,342 weights: does a better network to copy carry through?

**Yes, by the rule set beforehand. Copies of either better network make about 0.25 to 0.3 more Tetrises than the first copies, 21.5 against 21.2, and the best makes 21.7.** Which of the two is better to copy isn't settled. 340 pieces, where the maximum is 34, no search, blocks 0–31, 8,192 races a network.

| Copy of | Network | The copy itself | After self-play | Luck out | NES score, % | Topped out |
|---|---|---:|---:|---:|---:|---:|
| 54,000-update network, first generation | copy 1 | 20.41 | 21.25 | 21.27 | 67.2 | 23% |
| | copy 2 | 20.50 | 21.16 | 21.20 | 67.0 | 26% |
| Taught seed 1 | [copy 1](results/size/xs2-taught-1-20000.bin) | 20.48 | 21.47 | 21.40 | 67.7 | 26% |
| | [copy 4](results/size/xs2-taught-4-20000.bin) | 20.74 | 21.57 | 21.58 | 68.0 | 26% |
| Tetris-only 1 | [copy 1](results/size/xs2-tetris-1-20000.bin) | 21.02 | 21.39 | 21.35 | 67.6 | 25% |
| | **[copy 4](results/size/xs2-tetris-4-20000.bin)** | 21.22 | 21.64 | **21.71** | 68.2 | 28% |

Race luck is ± 0.05 plain and ± 0.02 with luck out. The rule uses luck out:

| Pair | Against | Difference | Each beats both? | Verdict |
|---|---|---:|---|---|
| Copies of taught seed 1 | first generation | +0.25 ± 0.02 | yes | carries through |
| Copies of Tetris-only 1 | first generation | +0.29 ± 0.02 | yes | carries through |
| Copies of Tetris-only 1 | copies of taught seed 1 | +0.05 ± 0.02 | no | not told apart |

- **Part of the gain is probably from choosing.** The new pairs are the best two of four, the first pair was the only two. Before self-play all four copies of taught seed 1 average 20.5, level with the first two, so that pair's gain rests on self-play from the chosen two. All four copies of Tetris-only 1 average 20.9, ahead by 0.4.
- **Copying Tetris-only 1 gives a head start, not clearly a better finish.** Its copies already count only Tetrises, and gain 0.4 from self-play, where the copies of taught seed 1 gain 0.8 to 1.0.
- **The ± leaves out the difference between copies,** which is 0.2 to 0.4 within each new pair. With two a side, a difference of 0.05 says nothing.
- **Two steps of the same recipe, 20.1 to 21.7:** this size from random weights makes [19.9 to 20.1](#13342-weights-from-a-copy-of-a-stronger-network). The best copy is 0.8 behind the network it imitates, which makes 22.4 on the same races with four times the weights.
- All four keep a right well.

[Summary with all eight copies](results/size/second-generation.csv), [every race](results/size/second-generation-races.csv.gz).

<details><summary>The rule as written beforehand</summary>

**Rule, written at 05:26 UTC on 23 December, before any of these networks existed.** The first copies imitate the 54,000-update network (21.8 Tetrises without search) and reach 21.2. Two better networks are now copied: [taught seed 1](models/taught/five-pair-1-24000-avg3000.bin), paid for NES score, and [Tetris-only 1](models/taught/tetris-only-1-24000-avg3000.bin), trained on from it for Tetrises only.

- **Making them:** four copies of each, 80,000 steps on 1.28 million decisions as before. Tetris-only 1's copies count only Tetrises from the start. The four are raced on blocks 6000–6015, used for nothing else, and the best two of each play themselves for 20,000 updates at .0001, paid for Tetrises only, with an average over 1,000 updates.
- **Measure:** Tetrises without search, blocks 0–31, luck taken out by taught seed 1. The first generation is measured the same way.
- **A better network carries through** if its two copies average at least 0.15 more than the first two, and each beats both of them.
- **One network is better to copy than the other** if its pair averages at least 0.10 more, and each of its two beats both of the others. Otherwise they aren't told apart.
- **Choosing two of four favours the new ones,** because the first two were the only two made. So all eight are also compared before self-play with the first two, unchosen.
- **After that:** the equal-time curve from 20 to 100 µs a move for the copy with the most Tetrises, against the better of the two large networks at each time.

</details>

### The best small copy with search, against the record network

![Tetrises against time per move, second generation](results/size/second-search.png)

**The small network is the better player from 20 to 60 µs a move, and by most at 40 µs, 0.32 Tetrises of 34. From about 65 µs the large one is ahead.** The [first copies](#the-13342-weight-copies-with-search-against-the-record-network) led only from 38 to 55 µs, by 0.1 to 0.2, and against a weaker large network. The small player is the [best second-generation copy](#second-generation-at-13342-weights-does-a-better-network-to-copy-carry-through), [`xs2-tetris-4-20000.bin`](results/size/xs2-tetris-4-20000.bin), with 13,342 weights. It meets both large networks with search: Tetris-only 1, which is the record network, and taught seed 1. Tetris-only 1 is the better of those two at every time.

| µs a move | 13,342 weights | Best large network | Small minus large |
|---:|---:|---:|---:|
| 20 | 21.7 | can't play this fast | |
| 25 | 22.2 | can't play this fast | |
| 32 | 22.7 | 22.4 | +0.23 |
| 35 | 22.8 | 22.5 | +0.30 |
| **40** | **23.0** | **22.7** | **+0.32** |
| 45 | 23.1 | 22.8 | +0.24 |
| 50 | 23.2 | 23.0 | +0.16 |
| 55 | 23.2 | 23.1 | +0.08 |
| 60 | 23.3 | 23.3 | +0.01 |
| 65 | 23.3 | 23.4 | −0.06 |
| 70 | 23.3 | 23.5 | −0.12 |
| 75 | 23.4 | 23.5 | −0.15 |

Race luck is about ± 0.02 on each difference, with the luck of the pieces taken out. These rows are read off straight lines between the measured settings below, on a log scale of time. Two pairs need no reading between points: at 38 µs the small one makes 22.94 and the large one 22.62, and at 45 to 47 µs it's 23.11 against 22.83.

| Setting (price) | Small: µs | Tetrises | NES score, % | Topped out | Record network: µs | Tetrises | NES score, % | Topped out |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| no search | 19.7 | 21.71 | 68.21 | 28% | 30.7 | 22.38 | 70.06 | 23% |
| 1 | 23.5 | 22.07 | 69.50 | 26% | 38.7 | 22.62 | 70.59 | 22% |
| 0.5 | 28.4 | 22.45 | 70.21 | 25% | 44.6 | 22.83 | 71.22 | 22% |
| 0.3 | 33.5 | 22.74 | 71.24 | 23% | 51.1 | 23.03 | 71.81 | 20% |
| 0.2 | 37.8 | 22.94 | 71.49 | 23% | 56.9 | 23.19 | 72.14 | 20% |
| 0.1 | 46.6 | 23.11 | 71.91 | 20% | 67.7 | 23.42 | 72.85 | 18% |
| 0.06 | 62.1 | 23.29 | 72.47 | 19% | 78.3 | 23.55 | 73.16 | 17% |
| 0.04 | 79.9 | 23.39 | 72.71 | 18% | 101.6 | 23.64 | 73.51 | 17% |

- **The record network needs about 31 µs for one look without search.** The small one needs 20, and by 28 µs its search already makes as many Tetrises as the large network does without.
- **It tops out about as often,** 18 to 28% of races against the record network's 17 to 23%.
- **Two sizes of pruner, little difference.** The table is the medium one. The small one is level with it or slightly ahead at 25 to 30 µs, and 0.03 to 0.07 behind from 36. Both were trained on a first-generation copy, and new ones for this network might do a little better.
- **What this doesn't settle:** it's one network, the best of four, chosen on races that include these ones. These races are on development blocks; [fresh ones](#the-same-comparison-on-fresh-races) confirm the lead at 31, 39 and 51 µs. Times are for one core here, taking the lower quartile of 24 rounds. The medians give the same crossing within a few µs. I haven't timed a phone.

4,096 races a setting, blocks 0–15. [Summary](results/size/second-search.csv), [every race](results/size/second-search-races.csv.gz), [every timing](results/size/second-search-timing.csv), search settings with the [medium](models/adaptive/xs2-tetris-4-20000-two-ahead.txt) and [small](models/adaptive/xs2-tetris-4-20000-two-ahead-small-pruner.txt) pruner.

### Teaching the small network: a stronger search helps twice as much as playouts

**The playouts make the best small network better, by 0.11 ± 0.015 Tetrises a race at about 40 µs a move. Teaching it the large network's own search values instead, meant as the control, gives 0.22 ± 0.015.** So by the [rule](PLAN.md#does-the-playout-step-help-a-small-network-fixed-24-december-0012-utc-before-any-fit-but-a-400-step-timing-trial) the step helps, but the playouts get no credit: they do worse than the control by 0.105 ± 0.013. The two taught by search make 23.03 and 23.04 Tetrises of 34, against 22.82 for the network they started from.

8,192 races a player on blocks 0–31, 340 pieces, the same pieces for all, about 40 µs a move on the ordinary build. All small ones have 13,342 weights.

| Player | Price | Tetrises, luck out | **Lead over the start, luck out** | Lead, plain | Tetris rate | NES score, % of max | Topped out | Average luck, points | Evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| The start, `xs2-tetris-4` | .25 | 22.82 ± 0.01 | | | 71.9% | 71.2 | 22.4% | +7 ± 44 | 29.8 |
| Taught by playouts, seed 2 | .31 | 22.95 ± 0.01 | +0.133 ± 0.018 | +0.12 ± 0.05 | 72.7% | 71.4 | 29.5% | −9 ± 46 | 29.8 |
| seed 3 | .31 | 22.91 ± 0.01 | +0.093 ± 0.018 | +0.08 ± 0.05 | 72.6% | 71.3 | 27.3% | −13 ± 47 | 29.8 |
| **Taught by the large network's search, seed 2** | .30 | 23.03 ± 0.01 | **+0.213 ± 0.017** | +0.25 ± 0.05 | 72.8% | 71.8 | 26.1% | +54 ± 45 | 29.9 |
| **seed 3** | .30 | **23.04 ± 0.01** | **+0.222 ± 0.017** | +0.25 ± 0.05 | 72.8% | 71.8 | 23.6% | +35 ± 45 | 30.0 |
| The best player's network, 51,898 weights | 1 | 22.77 ± 0.01 | −0.046 ± 0.018 | −0.13 ± 0.05 | 72.2% | 70.7 | 27.2% | −91 ± 50 | 23.5 |

- **How they were taught.** All four fits use the same 974,060 positions, boards, steps and rate, and learn through one piece of search, which is as far as this player looks at 40 µs. Only the target differs: the average of the playouts, or what the best player's network says two pieces ahead. Only the gaps between landings are taught, not the level.
- **Why the search teaches better isn't settled.** My guess is noise: the playouts' gaps are left 53 points off on average after the fit, the search's 20. Part of it may be that the playouts say what a landing is worth to a much better player.
- **Less error on held-out positions didn't mean more Tetrises, again.** There the playouts' fits are ahead of the control, by 0.9 ± 0.3 points (6.1% against 5.3%), and they lose the race.
- **The playouts' fits top out more,** 28% of races against 22%. The search's are nearer the start, 25%.
- **Against the large network, the lead depends on the clock and the build.** With the best player's network at price 1 the newly taught ones lead it by 0.26 ± 0.02; the start leads by 0.05 ± 0.02, where it led Tetris-only 1 [by 0.20](#the-same-comparison-on-fresh-races). Turbo1 raced seed 2 against it separately and got 0.28 at the same prices. At exactly equal time, on Turbo1's corrected clock and the ordinary build, seed 2's lead is 0.19 at 30 µs and 0.11 at 40, and they're level at about 49. On the faster 16-bit build, which speeds the large network up more, they're level at about 30 µs, and seed 2 is behind by 0.15 at 40. My machine is slower by very roughly a quarter, and noisier.
- **Time.** At the start's price the taught ones look more often, so their prices were set to make its number of evaluations and looks, on block 60 before the race. In the races moves took much the same time, 35 to 38 µs. That's with the ordinary build. A [newer one](tools/speed_curve.sh) is about twice as fast, and both sizes then search further in the same 40 µs, so where the small network leads has to be measured again with it.
- **What this doesn't settle.** These are development races, on which the start was once picked, so a claim to the best small player needs fresh ones. Only one speed was raced. The pruner and the table are still the start's.

[Every race](results/small-step/races.csv.gz), [the figures](results/small-step/race.txt), [held-out figures](results/small-step/held-out.txt). Networks: taught by the search, [seed 2](results/small-step/said-2.bin) and [seed 3](results/small-step/said-3.bin), and by playouts, [seed 2](results/small-step/play-2.bin) and [seed 3](results/small-step/play-3.bin). Made by [`small_step.sh`](tools/small_step.sh), read by [`small_step.py`](tools/small_step.py).

### What to teach a small network from a large one's search: its own positions

**Positions from the small network's own races teach it a little more than the large networks' positions, by 0.040 ± 0.013 Tetrises a race. That only just makes the 0.04 asked for. Five times as many add nothing sure on top (+0.013 ± 0.012), and a teacher that looks three pieces ahead in place of two teaches no better (−0.012 ± 0.012).** The best network, `more` seed 2, makes 23.10 of 34 at this speed, 0.28 ± 0.02 more than the one it started from.

The [plan](PLAN.md#what-should-a-small-network-be-taught-from-a-large-ones-search-fixed-24-december-0140-utc-before-any-of-its-labels) asked for 0.04 and 2.5 standard errors. 13,342 weights, two seeds a kind, the same steps for all. 8,192 races a player on blocks 0–31, 340 pieces, ordinary build. The means of two seeds are given, luck out unless it says plain.

| Taught on | Prices | Tetrises, each seed | Lead over the start | Lead over `said` | Lead over the start, plain | Tetris rate | NES score, % of max | Topped out | Average luck, points |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Nothing: the start | .25 | 22.82 | | | | 71.9% | 71.2 | 22.4% | +7 |
| Today's positions, two ahead (`said`) | .30, .30 | 23.03, 23.04 | +0.218 ± 0.015 |  | +0.25 ± 0.04 | 72.8% | 71.8, 71.8 | 24.9% | +54, +35 |
| **Its own positions** (`own`) | .28, .27 | 23.08, 23.07 | +0.258 ± 0.015 | **+0.040 ± 0.013** | +0.30 ± 0.04 | 72.9% | 72.0, 71.9 | 20.6% | +82, +35 |
| **Five times as many of its own** (`more`) | .27, .26 | **23.10**, 23.07 | **+0.271 ± 0.015** | **+0.053 ± 0.013** | +0.29 ± 0.04 | 72.8% | 72.0, 71.9 | 19.9% | +51, +15 |
| Today's positions, three ahead (`deep`) | .31, .30 | 23.01, 23.03 | +0.206 ± 0.015 | −0.012 ± 0.012 | +0.25 ± 0.04 | 72.9% | 71.8, 71.9 | 25.9% | +42, +63 |

Average luck is ± 45 for each seed. Every player makes 29.8 to 30.0 evaluations a move.

- **Own positions, a narrow yes.** The lead is 0.0402, three standard errors from nothing. The two seeds of `own` both beat the two of `said`, by 0.03 to 0.05.
- **It tops out less.** The networks taught on their own positions top out in 20% of races, those taught on the large networks' in 25%, and the start in 22%. That fits: on its own positions it sees the boards it gets into.
- **More of them, not shown to help.** `more` sees each position 1.4 times and `own` 7 times, at the same number of steps. Longer training on more positions wasn't tried.
- **A deeper teacher, no help here.** A target three ahead differs little from one two ahead beside what a network this size leaves unlearned, so this says little about larger ones.
- **What this doesn't settle.** These are development races, and `more` seed 2 is the best of six new networks on them. It needs fresh races. All use the start's pruner and table.

[Every race](results/small-step/races.csv.gz) and [the figures](results/small-step/race.txt), with those of the section above. Networks: [`more` seed 2](results/small-step/more-2.bin) and the others beside it. Made by [`small_more.sh`](tools/small_more.sh) with [`ownmoves.c`](src/ownmoves.c), read once by [`small_step.py`](tools/small_step.py).

### The best small network, on fresh races

**Confirmed: [`more-2`](results/small-step/more-2.bin) beats the best 13,342-weight network until now by 0.272 ± 0.018 Tetrises a race, 23.09 against 22.82 of 34.** 7,168 races a player on blocks 32–59, which none of the three had used, once, by a [plan fixed beforehand](PLAN.md#the-best-small-network-on-fresh-races-fixed-24-december-0457-utc-before-any-of-its-races). This is the figure to quote, not the 0.28 on development races.

| Network | Price | Tetrises, luck out | Plain | Lead of `more-2`, luck out | Plain | Tetris rate | NES score, % of max | Topped out | Average luck, points | Evaluations a move |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **`more-2`** | .27 | **23.09 ± 0.01** | 23.03 ± 0.04 | | | **72.7%** | 71.7 | 21.1% | −79 ± 50 | 29.9 |
| `said-2` | .30 | 23.04 ± 0.01 | 22.99 ± 0.04 | +0.056 ± 0.019 | +0.03 ± 0.05 | 72.6% | 71.6 | 26.3% | −54 ± 49 | 29.9 |
| `xs2-tetris-4`, the start | .25 | 22.82 ± 0.01 | 22.81 ± 0.04 | **+0.272 ± 0.018** | +0.22 ± 0.05 | 72.0% | 71.2 | 22.5% | −14 ± 49 | 29.9 |

- **Time a move for `more-2` at this setting:** 39 µs on the ordinary build and 32 on the 16-bit one, on my machine. On Turbo1's faster one it would be about 30 and 22.

**At equal time it stays ahead of the record network a little longer than `said-2` did.** 4,096 races a setting on blocks 0–15, 16-bit build, five prices each. Lead over the record network, 51,898 weights:

| Build | 22 µs | 26 µs | 30 µs | 36 µs | 40 µs | 50 µs | 80 µs | 120 µs | 200 µs | **Level at about** | `said-2` level at |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 16-bit | +0.19 | +0.12 | +0.04 | −0.11 | −0.11 | −0.11 | −0.15 | −0.14 | | **32 µs** | 30 µs |
| Ordinary | | | +0.23 | +0.19 | +0.16 | +0.02 | −0.10 | −0.15 | −0.13 | **52 µs** | 49 µs |

- Each is ± about 0.02 for luck. Reading between only five settings adds more, so the crossings are good to a few µs.
- **Times are [Turbo1's](results/speed-curve/points.csv),** because mine are noisier, as corrected at 05:40 UTC on 24 December. Before that this table had them level at 29 and 45 µs. `more-2` wasn't timed there: its times are `said-2`'s, less its fewer evaluations, 1 to 9%.
- **With more time the large network is ahead by 0.10 to 0.15,** from 80 to 200 µs.
- None of this says where they cross in a browser.

[Every fresh race](results/small-step/fresh-races.csv.gz), [its figures](results/small-step/fresh.txt), [every race of the curve](results/small-step/curve-races.csv.gz), its reading on the [16-bit](results/small-step/curve-16-bit.txt) and [ordinary](results/small-step/curve-ordinary.txt) clock. Made by [`small_fresh.sh`](tools/small_fresh.sh) and [`speed_curve.sh`](tools/speed_curve.sh), read by [`small_fresh.py`](tools/small_fresh.py) and [`small_curve.py`](tools/small_curve.py).

### The fast player, confirmed

**The network taught to play fast is the best player at 40 and at 100 µs a move, confirmed on 12,288 races nobody had used.** With the luck of the pieces taken out, it leads the better of its two rivals by **0.068 ± 0.015 Tetrises a race at 40 µs (4.5 standard errors) and 0.046 ± 0.011 at 100 µs (4.1)**. The [plan](PLAN.md#the-fast-player-on-reserved-blocks-fixed-24-december-2141-utc-before-any-timing-or-race-of-it) asked for more than three at each. Blocks 900–947, read once on 24 December at 22:49 UTC.

| 340 pieces | Tetrises, luck out | Plain (± 0.03) | Tetris rate | NES score, % of max | Topped out | Taught leads by, luck out |
|---|---:|---:|---:|---:|---:|---:|
| **40 µs** | | | | | | |
| **Taught, 51,898 weights** | **23.57** | 23.50 | 74.3% | 72.9% | 21.4% | |
| Small, 13,342 weights | 23.50 | 23.46 | 73.9% | 72.8% | 18.9% | **+0.068 ± 0.015** |
| Untaught, 51,898 weights | 23.47 | 23.46 | 74.1% | 72.8% | 23.7% | +0.099 ± 0.013 |
| **100 µs** | | | | | | |
| **Taught** | **24.04** | 24.01 | 75.5% | 74.2% | 17.7% | |
| Untaught | 23.99 | 23.96 | 75.4% | 74.1% | 20.5% | **+0.046 ± 0.011** |
| Small | 23.89 | 23.88 | 74.9% | 73.9% | 16.7% | +0.146 ± 0.013 |

- **The leads are small,** and the plain ones agree but can't show them alone: +0.040 ± 0.040 at 40 µs and +0.042 ± 0.034 at 100, over the same rivals.
- **Every player had the best pruner made for it.** So this confirms the teaching. The [0.022 from the newer pruner](#the-newer-pruner-at-fast-settings) still rests on development blocks.
- **Time:** taught and untaught value as many boards a move, within 0.4%, in the same shape. The small network got 1.4 and 0.9% more time by the median, 0.1 and 0.3% by the fastest run. At 40 µs a 2% error in that is worth about 0.02, which would leave a lead near 0.05.
- **Teaching also makes it top out less** than its untaught self, by 2.2 ± 0.5 points at 40 µs and 2.8 ± 0.5 at 100. The small one tops out less still at 40 µs.
- **On blocks 896–899,** 1,024 races on the same deals as [the players with more time](#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time), taught makes 23.56 and 24.02, untaught 23.46 and 24.01, small 23.57 and 23.87, at 40 and 100 µs. The small one is level at 40 there, −0.010 ± 0.055, which fits the larger test within its error. These are for the curve, not a second test.

To play it: [`fastplayer.env`](tools/fastplayer.env). [Every race](results/fast-confirm/races.csv.gz), [the result](results/fast-confirm/result.txt), [prices](results/fast-confirm/settings.json) and [their times](results/fast-confirm/times.txt), [blocks 896–899](results/fast-confirm/curve-races.csv.gz) and [their figures](results/fast-confirm/curve.txt). Made by [`fast_confirm.py`](tools/fast_confirm.py).

### Teaching the record network to play fast

**Teaching works at 51,898 weights too, and makes it the best player we have from 40 to 200 µs a move.** At 40 µs it leads the better of the two others, the 13,342-weight `more-2`, by 0.071 ± 0.016 Tetrises a race, which passes the [plan's](PLAN.md#can-the-record-network-be-taught-to-play-fast-fixed-24-december-1405-utc-before-any-of-its-labels-but-a-4000-position-trial-seeds-66000-and-66001) test. **At 100 µs it doesn't pass:** the lead over its untaught self is clear, 0.043 ± 0.014, but under the 0.05 asked for. With more time the gain fades to nothing.

Tetrises a race with the luck out, 340 pieces, 4,096 races a setting on blocks 16–31, 16-bit builds. Taught is the mean of two fits. Bold is the best player at that speed.

| Time a move | Record network, untaught | `more-2`, 13,342 weights | Record network, taught | Taught less untaught | Taught less the better of the two |
|---:|---:|---:|---:|---:|---:|
| 20 µs | too slow | **22.43** | too slow | | |
| 30 µs | 23.00 | **23.20** | 23.16 | +0.162 ± 0.016 | −0.037 ± 0.016 |
| 40 µs, tested | 23.43 | 23.47 | **23.54** | +0.109 ± 0.014 | **+0.071 ± 0.016** |
| 60 µs | 23.78 | 23.66 | **23.85** | +0.069 ± 0.015 | +0.069 ± 0.015 |
| 100 µs, tested | 24.00 | 23.86 | **24.05** | +0.043 ± 0.014 | **+0.043 ± 0.014** |
| 200 µs | 24.18 | 24.02 | **24.21** | +0.035 ± 0.012 | +0.035 ± 0.012 |
| 400 µs | 24.29 | | 24.31 | +0.013 ± 0.011 | +0.013 ± 0.011 |
| 800 µs | 24.38 | | 24.39 | +0.009 ± 0.011 | +0.009 ± 0.011 |

- **The rule for reading the times was changed after I'd seen the first table.** The plan took the median of five runs. The timing machine turned out to have two speeds about 1.6 times apart, and in some settings most of the runs were at the slow one. That first table gave +0.129 at 40 µs. Twenty more rounds were mostly slow, so their median is no use either: it gives −0.100 at "40 µs", which is about 25 µs at the machine's full speed. The table above uses the median of the runs within 1.3 times each setting's fastest. Taking the single fastest run gives the same two verdicts, +0.083 and +0.045. No race was replayed.
- **So the 40 µs result leans on the clock.** `more-2` is a different size, and an error of about 2% in the two players' relative time would take the lead below 0.05. It would take about 6% to remove it.
- **Taught against untaught doesn't need a clock,** since the shape is the same. At the same price, so the same work: +0.23 ± 0.03 without search, +0.18 at a price of 1, +0.14 at .3, +0.09 at .1 and .06, +0.05 at .03 and .01, and +0.02 ± 0.02 or less from .003 on.
- **My guess was right at 40 µs untaught** (+0.10 to 0.20) and slightly high at 100 (+0.05 to 0.10).
- **The two fits agree** within 0.03 at every price. The gentler rate, 3e-4, was level with 1e-3 in the picking races, +0.077 against +0.083 ± 0.010, and wasn't judged.
- **The fits were moved to a new process at step 79,680 of 106,240,** from the state in the old one's memory, since they'd have hit a time limit. On a small fit the same move gave identical bytes.
- **Not included:** the newer pruner and the extra replies on boards with holes, which made [the best player at 1.4 ms](#the-confirmation-on-24576-races). [The pruner adds 0.022 more](#the-newer-pruner-at-fast-settings) at these speeds and the extra replies nothing. These are development blocks. [The confirmation](#the-fast-player-confirmed) came after.

The taught networks: [seed 2](results/fast-teach/taught-2.bin), [seed 3](results/fast-teach/taught-3.bin), played with the pruner and table of [`recordplayer.env`](tools/recordplayer.env). [Every race](results/fast-teach/races.csv.gz), [every setting](results/fast-teach/judge.txt), [every time](results/fast-teach/times.txt), [the first table](results/fast-teach/judge-first-five-rounds.txt), [the picking races](results/fast-teach/pick.txt). Made by [`fast_teach.sh`](tools/fast_teach.sh), read by [`fast_teach.py`](tools/fast_teach.py).

### The newer pruner at fast settings

**[Turbo9's third pruner](models/pruner/tetris-only-1-by-losses-3-medium.net) adds 0.022 ± 0.008 Tetrises a race to the network [taught to play fast](#teaching-the-record-network-to-play-fast), the mean of 47, 82 and 150 µs a move.** That only just passes the [plan's](PLAN.md#do-the-pruner-and-the-holes-split-help-at-fast-settings-fixed-24-december-1940-utc-before-any-count-timing-or-race-of-it) test: at least 0.02 and 2.5 standard errors, and it has 2.9. **More replies on boards with holes don't help here,** though they did [at 1.4 ms](#the-confirmation-on-24576-races).

Gain over the same network with the old pruner, about equal time, luck out, mean of both fits, 4,096 races each:

| | 47 µs | 82 µs | 150 µs | All three |
|---|---:|---:|---:|---:|
| **Picking an arm, blocks 0–15** | | | | |
| New pruner alone | −0.004 | +0.052 | +0.052 | **+0.033 ± 0.007** |
| and as many replies on holes as the old one's 90% | −0.018 | +0.055 | +0.030 | +0.022 ± 0.008 |
| and as many as its 95% | −0.028 | +0.041 | +0.011 | +0.008 ± 0.008 |
| **The test, blocks 16–31** | | | | |
| New pruner alone | +0.030 ± 0.012 | +0.006 ± 0.013 | +0.031 ± 0.013 | **+0.022 ± 0.008** |
| Tetrises a race | 23.75 | 23.99 | 24.21 | |

- **Quote the test's figure.** The picking races chose the arm, so theirs flatters it. The two sets disagree about which speeds gain, so only the mean says anything.
- **Time could undo the pass.** The measured times are 0.991, 0.999 and 1.016 of the old player's, which the clock can't tell from 1. If the new player really took 2% longer at all three, about 0.01 of the gain would be time, and it would miss.
- **Why holes don't pay here** isn't tested. Replies there are paid for with a higher price everywhere else, and at these speeds that may cost more. I haven't tried a table that knows about holes: this gives no reason to expect it to help.
- **I expected** +0.02 to 0.04 at 82 and 150 µs and less at 47.

Settings: [shares and prices](results/fast-pruner/settings.json), with one price for all boards to within 4%. Races: [picking](results/fast-pruner/pick-races.csv.gz), [test](results/fast-pruner/judge-races.csv.gz). Figures: [picking](results/fast-pruner/pick.txt), [test](results/fast-pruner/judge.txt). Made and read by [`fast_pruner.py`](tools/fast_pruner.py).

### What teaching adds at each size

**Teaching helps at every size tried, by about a quarter of a Tetris at 40 µs a move. At 1 ms it adds more the smaller the network: 0.10 at 32,809 weights, 0.42 at 1,001.** 13,342 weights already gets nearly all that 32,809 does, at both times. With 1 ms the record network is still the best.

![Tetrises against weights, taught and untaught, at 40 µs and 1 ms a move](results/size-step/chart.png)

| Weights | 40 µs: untaught | Taught | Gain | 1 ms: untaught | Taught | Gain |
|---:|---:|---:|---:|---:|---:|---:|
| 1,001 | 18.45 | 18.69 | +0.245 ± 0.030 | 20.95 | 21.37 | +0.418 ± 0.019 |
| 4,245 | 21.22 | 21.47 | +0.250 ± 0.021 | 22.91 | 23.24 | +0.328 ± 0.014 |
| 13,342 | 22.82 | 23.08 | +0.267 ± 0.024 | 23.91 | 24.09 | +0.173 ± 0.019 |
| 32,809 | 22.88 | 23.11 | +0.232 ± 0.016 | 24.01 | 24.11 | +0.102 ± 0.013 |
| 51,898, the record network | | 22.77 | | | 24.28 | |

- **13,342 isn't quite like the others:** one network, not two, with its own pruner and columns as well as rows. Its start had learned from a larger network already, and its lesson had five times the positions. Its 1 ms races are new, on the same blocks: 0.20 behind the record network there.
- **The errors cover the races, not the starts.** At 1,001 weights the two starts gained 0.58 and nothing at 40 µs.
- **Times** are the ordinary build's. The two smallest take 15 to 30% less than the marks on my machine.
- [The points](results/size-step/points.csv), drawn by [`size_step_chart.py`](tools/size_step_chart.py). The 13,342 races: [every one](results/size-step/13342-races.csv.gz), made by [`size_13342.sh`](tools/size_13342.sh).

**32,809 weights: teaching adds 0.232 ± 0.016 Tetrises at 40 µs a move and 0.102 ± 0.013 at 1 ms.** The same lesson as [`own` above](#what-to-teach-a-small-network-from-a-large-ones-search-its-own-positions): the record network's two-ahead search, on 974,060 positions of each network's own. Two starts, 4,096 races a player and setting on development blocks 0–15, by a [plan fixed beforehand](PLAN.md#what-teaching-adds-at-each-size-fixed-24-december-0550-utc-before-any-of-its-labels-fits-or-races). 

**4,245 weights: it adds 0.250 ± 0.021 at 40 µs and 0.328 ± 0.014 at 1 ms.** [Its table](#4245-weights) is below the first.

**1,001 weights: 0.245 ± 0.030 at 40 µs and 0.418 ± 0.019 at 1 ms on average, but the two starts disagree.** One gained 0.58 and 0.65, the other nothing at 40 µs and 0.19 at 1 ms. [Its table](#1001-weights) comes last.

| Tetrises, luck out | 40 µs | Gain | Gain, plain | 1 ms | Gain | Gain, plain |
|---|---:|---:|---:|---:|---:|---:|
| Seed 642556484, start | 22.81 ± 0.02 | | | 23.99 ± 0.01 | | |
| taught | 23.04 ± 0.02 | +0.23 ± 0.02 | +0.35 ± 0.07 | 24.12 ± 0.01 | +0.13 ± 0.02 | +0.25 ± 0.06 |
| Seed 2469936583, start | 22.94 ± 0.02 | | | 24.03 ± 0.01 | | |
| taught | 23.18 ± 0.02 | +0.24 ± 0.02 | +0.19 ± 0.07 | 24.10 ± 0.01 | +0.07 ± 0.02 | +0.13 ± 0.06 |
| **Both** | | **+0.232 ± 0.016** | +0.27 ± 0.05 | | **+0.102 ± 0.013** | +0.19 ± 0.04 |
| Record network, 51,898 | 22.77 ± 0.02 | | | 24.28 ± 0.01 | | |

- **It doesn't close on the record network at 1 ms:** the taught two are 0.174 ± 0.017 behind, and the mark was 0.05. Teaching took off about a third of the gap, which was 0.28.
- **At 40 µs they lead it** by 0.341 ± 0.022, where the starts lead by about 0.11.
- **At 40 µs they're level with the best small network.** `more-2`, 13,342 weights at 39 µs, gets 23.08 on the same races. The taught two are 0.04 ± 0.02 behind it and 0.10 ± 0.02 ahead. That wasn't in the plan, and the better one is picked from two.
- **The times are for the ordinary build** on my machine, which times like Turbo15's. Price 1 is the record network's 40 µs there; Turbo1's faster machine takes 28. The 16-bit build only takes networks with columns, so these can't use it yet.
- **The gentler rate,** 3e-4, gained 0.186 ± 0.017 at 40 µs, a little less than the recipe's 1e-3.
- **On held-out positions** the error against the teacher fell by 34 and 29%, against about 20% at 13,342 weights, measured the same way. The gain at play was about the same there.
- **Self-play behind each start:** 105,600 updates.

[Every race](results/size-step/32809-races.csv.gz), [the figures](results/size-step/32809.txt), the taught networks of [642556484](results/size-step/32809-642556484.bin) and [2469936583](results/size-step/32809-2469936583.bin). Made by [`size_step.sh`](tools/size_step.sh), read by [`size_step.py`](tools/size_step.py).

#### 4,245 weights

| Tetrises, luck out | 40 µs | Gain | Gain, plain | 1 ms | Gain | Gain, plain |
|---|---:|---:|---:|---:|---:|---:|
| Seed 1103189712, start | 21.20 ± 0.02 | | | 22.82 ± 0.01 | | |
| taught | 21.36 ± 0.02 | +0.16 ± 0.03 | +0.10 ± 0.07 | 23.14 ± 0.02 | +0.31 ± 0.02 | +0.27 ± 0.06 |
| Seed 3626284108, start | 21.23 ± 0.02 | | | 22.99 ± 0.01 | | |
| taught | 21.57 ± 0.02 | +0.34 ± 0.03 | +0.22 ± 0.07 | 23.34 ± 0.01 | +0.34 ± 0.02 | +0.45 ± 0.06 |
| **Both** | | **+0.250 ± 0.021** | +0.16 ± 0.05 | | **+0.328 ± 0.014** | +0.36 ± 0.04 |

- **Still far behind the larger ones:** by 1.30 ± 0.02 at 40 µs and 1.05 ± 0.02 at 1 ms against the record network.
- **Here teaching is worth more with more time,** the other way round from 32,809 weights.
- **They top out more often once taught,** 22% against 17% at 40 µs.
- **Their time is short of the mark on my machine:** 33 µs and about 0.79 ms. The prices give 40 µs and 1 ms on Turbo15's. Taught and start take the same evaluations, so the gains stand. Against larger networks they could be a little better than shown.
- **The gentler rate** gained 0.234 ± 0.020 at 40 µs, no different.
- **Self-play behind each start:** 52,800 updates.

[Every race](results/size-step/4245-races.csv.gz), [the figures](results/size-step/4245.txt), the taught networks of [1103189712](results/size-step/4245-1103189712.bin) and [3626284108](results/size-step/4245-3626284108.bin).

#### 1,001 weights

| Tetrises, luck out | 40 µs | Gain | Gain, plain | 1 ms | Gain | Gain, plain |
|---|---:|---:|---:|---:|---:|---:|
| Seed 642556484, start | 18.42 ± 0.03 | | | 20.87 ± 0.02 | | |
| taught | 18.33 ± 0.03 | −0.09 ± 0.04 | +0.04 ± 0.09 | 21.05 ± 0.02 | +0.19 ± 0.03 | +0.22 ± 0.07 |
| Seed 1103189712, start | 18.48 ± 0.03 | | | 21.03 ± 0.02 | | |
| taught | 19.06 ± 0.03 | +0.58 ± 0.04 | +0.79 ± 0.08 | 21.68 ± 0.02 | +0.65 ± 0.03 | +0.69 ± 0.07 |
| **Both** | | **+0.245 ± 0.030** | +0.41 ± 0.06 | | **+0.418 ± 0.019** | +0.46 ± 0.05 |

- **By the plan's test teaching helps here too,** since the average is what counts. But the errors cover the races, not the starts, and with two starts this far apart the average could easily be off by 0.3.
- **The gentler rate says the same:** −0.01 ± 0.04 and +0.63 ± 0.04 at 40 µs.
- **Prices** are Turbo15's as re-timed at 06:13 UTC. On my machine they take about 34 µs and 0.63 to 0.79 ms.
- **Self-play behind each start:** 52,800 updates.

[Every race](results/size-step/1001-races.csv.gz), [the figures](results/size-step/1001.txt), the taught networks of [642556484](results/size-step/1001-642556484.bin) and [1103189712](results/size-step/1001-1103189712.bin).

### The same comparison on fresh races

**Confirmed: at equal time, the 13,342-weight network beats Tetris-only 1 at 31, 39 and 51 µs a move, by 0.16 to 0.20 Tetrises of 34.** 8,192 races a setting on blocks 200–231, which nothing had used, played once by a [plan fixed beforehand](PLAN.md#the-best-small-copy-with-search-on-fresh-races-fixed-23-december-0908-utc-before-any-scored-race).

| 340 pieces | About 31 µs | About 39 µs | About 51 µs |
|---|---:|---:|---:|
| Small, price | .4 | .25 | .08 |
| Tetris-only 1, price | no search | 1 | .3 |
| Tetrises, luck out: small | 22.58 ± 0.01 | 22.82 ± 0.01 | 23.19 ± 0.01 |
| Tetris-only 1 | 22.40 ± 0.01 | 22.62 ± 0.01 | 23.03 ± 0.01 |
| **Difference, luck out** (the test) | **+0.18 ± 0.02** | **+0.20 ± 0.02** | **+0.16 ± 0.02** |
| Difference, plain | +0.20 ± 0.05 | +0.20 ± 0.05 | +0.10 ± 0.05 |
| Tetris rate, small against large | 71.2, 71.0% | 72.0, 71.7% | 72.9, 72.7% |
| NES score, % of max, difference | +0.57 ± 0.14 | +0.58 ± 0.13 | +0.26 ± 0.13 |
| Topped out, small against large | 24.9, 23.8% | 22.7, 23.2% | 20.9, 21.8% |

- **At 39 µs the lead is smaller than the 0.32 read off the development curves.** Some of that is likely luck in picking the best of four, and some is timing: back to back, the small network matched the large one's price of 1 at .25 here, not the .2 used there.
- **Equal time is known to about 2%,** which is worth about 0.03 Tetrises, so the leads are safe. The times are on the first comparison's scale. This machine was slower when these were timed.
- No player's average luck is off by more than 1.3 standard errors.
- **What this doesn't settle:** where the large network overtakes, somewhere above 51 µs, and how the two compare on a phone.

[Every race with its luck](results/size/second-search-confirmation-races.csv.gz), [every timing](results/size/second-search-confirmation-timing.csv).

### Strength against number of weights

![Best known player at each network size](results/size-frontier.png)

The best known player at each size, at 340 pieces without search, in Tetrises, of which 34 is the maximum. Collected from the experiments in this file. [Data, with NES scores](results/size-frontier.csv), [networks raced again for their Tetrises](results/size-frontier-races.csv), drawn by [`tools/size_chart.py`](tools/size_chart.py). Every network here was trained for NES score, before Tetrises became the measure, except the two starting as copies at 13,342 and 51,898 weights, whose last self-play was paid for Tetrises only.

- **From random weights, more weights help, but less and less at the top:** 17.5 Tetrises at 1,473 weights, 19.0 at 4,178, 20.1 at 13,342, 21.4 at 51,898 and 21.7 at 287,170. Per doubling of weights that is about 1.0, 0.6, 0.7 and 0.1. The three largest are undertrained, so the flat end isn't a ceiling yet.
- **The best without search is the Tetris-only pair at 51,898 weights: 22.4 Tetrises.** They were [taught by the two largest](#taught-by-the-two-5x-networks), which brought this size to 22.1, and then trained on [for Tetrises only](#training-for-tetrises-against-training-for-nes-score). That is 0.7 more than their teachers and 1.0 more than the same size from random weights. The better of the two random-weight seeds makes 21.8, so part of that second gap is seeds.
- **Copying helps at 13,342 weights.** There [it is worth about 1.1 Tetrises](#13342-weights-from-a-copy-of-a-stronger-network), and [copies of better networks](#second-generation-at-13342-weights-does-a-better-network-to-copy-carry-through) bring that size level with the 51,898 from random weights: 21.5 over four copies against 21.4. At [4,161](#4000-weights-from-a-copy-of-a-stronger-network) it showed no gain on average, over one good copy and one bad.
- **The dip at 115,670 is probably training, not size.** That size had 7,200 updates, against 54,000 for the 51,898 and 26,800 for the 287,170. It and the 13,342 also finish with a falling rate instead of a running average, which scored 0.3 to 1.0 points of NES score better in the direct comparisons at other sizes.
- The chart counts every weight in the file. `weights_to_play` in the data leaves out the survival output, which play never uses. The 3,969-weight copy has no Tetris count, so it's in the data but not on the chart.
- Shape changes along the line too: bands at 1,473 weights, rows and columns from 4,178 up. Race sets, seeds and recipes differ between points, so gaps under about 0.3 Tetrises mean little.
- The four 1,473-weight networks score 58.2% by NES score here, against 57.8% when they were first raced. I haven't looked for the reason.

### A player written by hand

**A player with no network, 20 hand-written measurements of the board and tuned weights makes 11.5 Tetrises of 34. The smallest network we have, 238 weights, makes 14.9 in about 20% more time.** So writing it by hand doesn't pay at 340 pieces. No search, blocks 0–31, 8,192 races a player; race luck is ± 0.03 to 0.07 Tetrises.

| Player | µs a move | Tetrises | NES score, % | Topped out |
|---|---:|---:|---:|---:|
| Strict rules, in order | 5.4 | 2.25 | 8.8 | 99.7% |
| Weights set by hand | 5.4 † | 5.14 | 19.8 | 88% |
| Weights tuned by computer, run 1 | 5.4 † | 11.37 | 38.8 | 57% |
| **Weights tuned by computer, run 2** | 5.4 | **11.45** | 39.1 | 57% |
| [238 weights](models/small/README.md) | 6.7 | 14.93 | 51.6 | 26% |
| [1,003 weights](models/small/README.md) | 6.8 | 16.41 | 55.4 | 32% |
| 4,161 weights, copy 2 | 16.5 | 19.85 | 64.2 | 18% |
| 13,342 weights, copy 1 | 19.8 | 21.25 | 67.2 | 23% |

† Not timed separately: the same program as run 2, with other weights.

- **How it plays:** it keeps a well on the right, tries every landing, measures the board after each and takes the best total. The measurements cover holes, the well, roughness, height, lines wasted, and how many of the pieces have a flat place to land.
- **The rules were my best attempt at a strict order:** take a Tetris; get lower when high; then no holes, a clean well, no wasted lines, a smooth surface. Other orders for when the stack is high reached about 3.3 on tuning races. A strict order can't trade a little of one thing for a lot of another.
- **Tuning is worth more than twice the hand-set weights.** Both runs (CMA-ES, 300 generations, races from other blocks) end within 0.1 of each other and had gained 0.3 and almost nothing in the last 60 generations. They began from earlier tuning of 18 of the measurements, so they aren't fully independent.
- **Better measurements might still go further.** This shows the limit of these 20 with a weighted sum, not of hand-written play.
- Times are the fastest of 12 rounds side by side on an otherwise idle machine; rounds varied by up to twice. Neither the hand-written player nor the two smallest networks has been optimised for speed.

[`src/hand.c`](src/hand.c), [`tools/tune_hand.py`](tools/tune_hand.py), [weights](results/hand/tuned-2.txt), [every race](results/hand/races.csv.gz), [timing](results/hand/timing.csv).

### Five times the arithmetic, from random weights

Two seeds, both finished. 40 filters / 56 per row / 32 per column / 160 hidden: 287,170 weights, the same recipe and rate (.0005), on four cores. Decayed copies come at 2,400, 7,200, 15,000 and 26,800 updates, each plus 1,000. Greedy 340-piece races, blocks 0-31, paired by race. Scores are a percentage of the maximum, 40,800, with raw points in brackets; differences are in percentage points. ± is race luck only. [Differences](results/five/paired.csv), [races](results/five/races.csv).

**After 26,800 updates both seeds score 69.0% of max, 0.99 ± 0.15 and 0.97 ± 0.15 points ahead of today's best network, average against average, at about five times the training cost.** That is the fairest pair there is: all three keep a right well, all finish with a slow average over about 1,000 updates, and their update counts are close (26,800 and 27,800). The two leads share today's single right-well network, so its luck is in both, and nothing here compares equal core-hours. [With search at equal time per move](#the-finished-5x-average-inside-a-search) the lead is gone.

| Seed 642556484 at 26,800, right well | Score | Topped out | Over its decayed copy | Over today's right-well average, 2469936583 | Over today's left-well average, 1717972484 |
|---|---:|---:|---:|---:|---:|
| 1,000 updates of falling rate | 67.8% (27,668) | 14.8% | | −0.21 ± 0.15 | +1.38 ± 0.16 |
| average over about 300 | 68.6% (27,978) | 11.2% | +0.76 ± 0.16 | +0.55 ± 0.15 | +2.14 ± 0.15 |
| **average over about 1,000** | **69.0% (28,155)** | 11.0% | +1.19 ± 0.16 | **+0.99 ± 0.15** | +2.58 ± 0.15 |
| average over about 3,000 | 68.7% (28,026) | 14.6% | +0.88 ± 0.16 | +0.67 ± 0.15 | +2.26 ± 0.16 |
| **Seed 1103189712 at 26,800, right well** | | | | | |
| 1,000 updates of falling rate | 68.2% (27,807) | 11.9% | | +0.13 ± 0.15 | +1.72 ± 0.15 |
| average over about 300 | 68.8% (28,079) | 11.6% | +0.67 ± 0.15 | +0.80 ± 0.15 | +2.39 ± 0.16 |
| **average over about 1,000** | **69.0% (28,148)** | 10.9% | +0.84 ± 0.15 | **+0.97 ± 0.15** | +2.56 ± 0.16 |
| average over about 3,000 | 69.0% (28,171) | 12.4% | +0.89 ± 0.15 | +1.03 ± 0.15 | +2.62 ± 0.16 |

- **The two seeds agree:** their 1,000-update averages differ by 0.02 ± 0.15.
- Today's averages, over about 1,000 updates, score 68.0% (27,753) and 66.4% (27,103).
- **The well side could explain most of the same-seed leads in the next table.** Both larger networks keep a right well (80% of their boards, 2–3% left). Today's network with seed 642556484 keeps a left one, and so does today's 1103189712. A right well is worth about [0.91 ± 0.14](#a-right-well-causes-a-higher-score) in today's network.
- **It's still improving:** the 1,000-update averages gained 0.82 ± 0.15 and 0.92 ± 0.15 points from 15,000 to 26,800. At 15,000 they were level with today's right-well average (+0.16 and +0.05 ± 0.15).
- 1,000 is the best of three lengths for the first seed, and level with 3,000 for the second. Today's right-well network is the better of two seeds. ± is race luck only.
- [Each pairing](results/five/averages-paired.csv), [the larger network's averaged races](results/five/averages-races.csv), [today's](results/five/todays-averages-races.csv).

**The decayed copies.** After 15,000 + 1,000 updates both seeds are clearly ahead of today's network at equal updates, by 1.41 points on average, at 67.2% and 67.5% of max. They are also ahead of the 4-hour copies, by 0.85 on average, for about 3.4 times the core-hours. Each row is paired with today's network of the same seed:

| Five times the arithmetic | Updates | Score | Core-hours | Topped out | Equal updates | Today's after 2 hours (2.2) | 4 hours (4.2) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Seed 642556484 | 2,400 + 1,000 | 65.3% (26,644) | 2.4 | 13.3% | +1.74 ± 0.16 | −0.78 ± 0.15 | −1.39 ± 0.15 |
| | 7,200 + 1,000 | 66.5% (27,121) | 6.4 | 17.4% | +1.31 ± 0.16 | +0.39 ± 0.15 | −0.22 ± 0.15 |
| | **15,000 + 1,000** | **67.2% (27,399)** | 14.1 | 15.6% | **+1.07 ± 0.15** | +1.07 ± 0.15 | +0.46 ± 0.15 |
| | **26,800 + 1,000** | **67.8% (27,668)** | 22.9 | 14.8% | **+1.12 ± 0.15** | +1.73 ± 0.15 | +1.12 ± 0.15 |
| Seed 1103189712 | 2,400 + 1,000 | 65.0% (26,512) | 3.0 | 12.3% | +1.29 ± 0.15 | −0.73 ± 0.15 | −1.25 ± 0.15 |
| | 7,200 + 1,000 | 66.4% (27,095) | 7.4 | 13.4% | +0.85 ± 0.16 | +0.70 ± 0.15 | +0.18 ± 0.15 |
| | **15,000 + 1,000** | **67.5% (27,525)** | 14.3 | 13.2% | **+1.75 ± 0.15** | +1.75 ± 0.15 | +1.23 ± 0.15 |
| | **26,800 + 1,000** | **68.2% (27,807)** | 23.4 | 11.9% | **+1.92 ± 0.15** | +2.45 ± 0.15 | +1.92 ± 0.15 |

- **It's still improving, by 0.68 and 1.05 points from 7,200 to 15,000.** From 15,000 to 26,800 they gained 0.66 and 0.69. The lead at equal updates averages 1.52, 1.08, 1.41 and 1.52 points at the four marks, so it is holding, not growing.
- **Nothing here compares equal core-hours past 4.** Today's network gained about 0.6 points between its 2-hour and 4-hour copies, and has no from-scratch copy of this recipe at 6 or 14 core-hours. So the last column favours the larger network at 7,200 and more so at 15,000.
- **The core-hours at 15,000 and 26,800 are too high.** Other jobs on the machines slowed some of these updates up to three times. The second seed's leave out the times it was paused, which its log and `paired.csv` count (15.6 and 24.2). At the undisturbed 0.67 s an update it would be about 12.
- **Time per move is about 270 µs,** timed on four cores at once. The equal-time comparison is under [inside a search](#five-times-the-arithmetic-inside-a-search).

**A slow average of the weights beats the decayed finish here too, by 0.61 ± 0.15 points,** and needs none of its 1,000 extra updates. Second seed at 15,000 updates, copies every 40 updates since 3,440, the same 8,192 races, and the first seed beside it:

| Finish | Score | Over the decayed copy | Topped out | First seed | Over its decayed copy | Topped out |
|---|---:|---:|---:|---:|---:|---:|
| 1,000 updates of falling rate | 67.5% (27,525) | | 13.2% | 67.2% (27,399) | | 15.6% |
| average over about 300 updates | 68.0% (27,749) | +0.55 ± 0.14 | 11.5% | 68.0% (27,755) | +0.87 ± 0.15 | 10.7% |
| average over about 1,000 | **68.1% (27,773)** | +0.61 ± 0.15 | 14.4% | **68.2% (27,820)** | +1.03 ± 0.15 | 12.6% |
| average over about 3,000 | 67.5% (27,558) | +0.08 ± 0.15 | 18.2% | 67.5% (27,536) | +0.33 ± 0.14 | 19.1% |

The best of three lengths. 3,000 is too long while a network is still improving this fast. Compare averages with averages, as in the first table. [Scores](results/five/averages.csv), `tools/five-averages.py`.

The first seed's 2,400 copy against today's network at each length, in points:

| Today's network | Updates | Core-hours | Five times minus it, seed 642556484 | Seed 1103189712 |
|---|---:|---:|---:|---:|
| Equal updates | 2,400 + 1,000 | not measured | +708 ± 67 | +661 ± 64 |
| 1 hour | 7,200 + 1,000 | 1.2 | +60 ± 66 | −105 ± 65 |
| 2 hours | 15,000 or 15,200 + 1,000 | 2.2 | −317 ± 63 | −165 ± 64 |

- An update takes 0.67 s on four cores here, against about 0.46 s on one core there. Two seeds of one rate have differed by as much as 2,000 points at this mark, so 2,400 is a check for trouble, not a verdict.
- **Behind at equal core-hours,** by about 240 for the first seed against the 2-hour copies. The second, at 3.0 core-hours, is 297 and 449 behind them. The machines differ, and four threads waste some of their time.
- **About 5 to 6.5 times the time per move:** 177 and 197 µs against 27 and 40, timed in pairs with training running beside them.

Run with `tools/five.sh SEED OUTDIR` and pair with `tools/five.py SEED=OUTDIR`, which keeps the other seed's rows. The second seed's updates took 0.74 s early on, 0.82–0.85 s from 2,000 to 5,200, and 0.59–0.67 s after that. The machine's speed varies, so that range is as near as this gets to a settled cost.

#### Five times the arithmetic, inside a search

**With search at equal time per move it's level at about 1.6 ms, and ahead of an equally trained network at about 5 ms.** Against today's network at similar training cost it's never clearly ahead. The larger network is the 7,200 + 1,000 copy above (6.4 core-hours, one seed). Today's are the same seed's copies at the same updates (1.2 core-hours) and after 4 hours (4.2). Adaptive search up to three ahead, blocks 0–7, 2,048 races each. The maximum is 40,800 points.

| Player | About 1.6 ms a move | Evaluations | About 5 ms | Evaluations |
|---|---:|---:|---:|---:|
| Five times | 73.23% of max ± 0.18 | 251 | 73.97% of max ± 0.18 (30,181) | 891 |
| Today's, same updates | 73.01% ± 0.19 | 733 | 73.31% ± 0.21 | 2,141 |
| Today's, 4 hours | 73.10% ± 0.20 | 766 | 73.68% ± 0.20 (30,061) | 2,279 |

Five times minus today's, points of max, paired by race:

| Compared at | Today's network | Short | Long |
|---|---|---:|---:|
| equal time | same updates | +0.22 ± 0.22 | **+0.66 ± 0.24** |
| equal time | 4 hours | +0.13 ± 0.23 | +0.29 ± 0.22 |
| similar evaluations | same updates | +0.64 ± 0.23 | +0.97 ± 0.22 |
| similar evaluations | 4 hours | +0.17 ± 0.22 | +0.87 ± 0.23 |

- **Similar evaluations** are 251 against 287 and 299 at the short point, and 891 against 733 and 766 at the long one, which flatters the larger network a little.
- **Cost:** 6.75 µs an evaluation against 1.52, and about 138 µs for the first look at a new board against 23, so 5.3–5.6 times in a two-ahead search. If the first look cost no more, in evaluations, than today's, it would save about 16% of its time, worth about 0.1 points of max.
- **Tetris rate** 71.8% and 72.7% at the two points, against 72.0% and 72.5% for the 4-hour network.
- **Times** come from 16 rounds of short turns on all four cores, the same races for every player: the larger network took 0.95 of the 4-hour network's time at the short point and 1.02 at the long one (each ± about 7%). Prices were set from time alone. The ms are converted from evaluation counts to this machine's faster state; it ran about 1.5 times slower here.
- It uses [its own pruner](models/pruner/five-642556484-8200-medium.net), since today's costs it 3.1 points of max ([its well is on the other side](#pruning-the-searchs-replies)), and [its own table](models/adaptive/five-642556484-8200-three-ahead.txt), whose third level is the generator's rescaled. Its own pruner may still cost it a little (−174 ± 163 points against unpruned best 3).
- One training seed a shape, and ± is race luck only. [Summary](results/five/search.csv), [every race](results/five/search-races.csv).

#### The finished 5x average, inside a search

**With search at equal time per move, five times the arithmetic is level with the best player on both seeds, −0.15 ± 0.19 points of max on average, though each leads by about 1 point without search.** The larger networks are both seeds' averages over about 1,000 updates at 26,800. They race the best player's network, `onephase-2469936583-27800-avg1000`, on blocks 0–7, 2,048 races each, the same pieces. All keep a right well. Differences are paired, in points of max, and ± is race luck only.

| Player | Price | Time against the best player | % of max | Topped out | Tetris rate | Over the best player |
|---|---:|---:|---:|---:|---:|---:|
| Best player | .001 | 1 (about 1.9 ms) | 74.28 ± 0.19 | 3.5% | 73.0% | |
| Five times, 642556484 | .00045 | 0.98 ± 0.02 | 74.09 ± 0.20 | 5.0% | 73.1% | −0.19 ± 0.22 |
| Five times, 1103189712 | .00045 | 0.93 ± 0.04 | 74.16 ± 0.19 | 4.2% | 73.0% | −0.12 ± 0.22 |
| Best player's network, longer | .0002 | 2.75 ± 0.05 (about 5.3 ms) | 74.58 ± 0.18 | 4.2% | 73.3% | +0.30 ± 0.20 |
| Five times, 642556484, longer | .00013 | 2.47 ± 0.05 (about 4.7 ms) | 74.55 ± 0.19 | 4.5% | 73.5% | +0.27 ± 0.21 |
| Five times, 1103189712, longer | .00013 | 2.40 ± 0.12 | 74.65 ± 0.17 | 4.5% | 73.4% | +0.37 ± 0.20 |

- **At the longer setting the larger networks are level with the best player's network too,** by −0.03 ± 0.21 and +0.08 ± 0.20, taking 10–16% less time.
- **A gain of 0.4 or more at equal time isn't likely, but these races don't rule out 0.2 to 0.3.** That is about five times the training cost. Both comparisons share the one best network, so its luck is in both.
- **Thinking 2.5 to 2.75 times as long adds about 0.3 points to either player,** neither clearly.
- **Pruner and tables.** Both players use `five-642556484-8200-medium.net`. The larger networks' table is the first seed's [7,200 copy's](models/adaptive/five-642556484-8200-three-ahead.txt), and the best player's is `run1-three-ahead.txt`. Neither was refitted to the averages, so either might gain a little. On held-out boards the pruner loses 5.3% and 5.4% of the two larger networks' best replies.
- **Time** is from 40 rounds of short alternating turns on one core, the first seed's on a quiet machine and the second's with two or three other cores busy. The .00045 price was chosen from time alone, before its races.
- [Summary](results/five/averages-search.csv), [every race](results/five/averages-search-races.csv).

#### The two 5x networks averaged

**Averaging the two networks' values scores 70.0% ± 0.11 of max without search, 1.01 ± 0.12 points above the mean of the two,** and topped out in 9.0% of 8,192 races (blocks 0–31). Both keep a right well, so a plain average works. It takes twice the time per move, so its use is as a teacher. [Every race](results/five/pair-races.csv).

## Tuning the from-scratch recipe

The row-and-column network from random weights, seven-piece targets, one core, a constant learning rate and then a copy finished with 1,000 updates of decay. Greedy 340-piece races on blocks 0–31, 8,192 a network, same training seeds and same pieces in every arm. No seeds were picked or dropped. Scores are a percentage of the maximum, 40,800, with raw points in brackets; differences are in percentage points. [Races](results/tune/races.csv); the 0.0005 row at 7,200 updates on seeds 642556484 and 1103189712 is `control`, mark 3600, in [the runs for hours](results/deep/races.csv).

### Learning rate

**0.0005 stays.** After about an hour it is ahead of 0.00025 on all four seeds, by 0.69 ± 0.17 points (standard error over seeds; 281 ± 71 raw), and ahead of 0.001 on both of two.

After 7,200 + 1,000 updates, about an hour. ± covers race luck only:

| seed | 0.0005 | 0.00025, against it | 0.001, against it |
|---|---:|---:|---:|
| 642556484 | 65.2% (26,585) | −0.43 ± 0.16 | −1.38 ± 0.16 |
| 1103189712 | 65.6% (26,749) | −0.58 ± 0.16 | −0.89 ± 0.16 |
| 3626284108 | 65.5% (26,716) | −0.54 ± 0.15 | |
| 1285976916 | 65.9% (26,905) | −1.20 ± 0.16 | |

After 2,400 + 1,000 updates the order was different, so short runs can't pick a rate:

| seed | 0.0005 | 0.00025, against it | 0.001, against it | 0.002, against it |
|---|---:|---:|---:|---:|
| 642556484 | 63.6% (25,937) | −1.16 ± 0.17 | +0.41 ± 0.15 | −1.29 ± 0.17 |
| 1103189712 | 63.7% (25,984) | −5.16 ± 0.16 | −0.81 ± 0.16 | −6.40 ± 0.16 |

- The lower rate closed most of its gap between the two marks. Whether it passes 0.0005 in a longer run is untested.
- These compare constant rates only. [A falling one](#a-rate-that-falls-from-the-start) is below.

### Boards at once

**64 boards stay.** Half as many boards, each update half the size, scores no better after the same number of decisions and takes about a quarter more time.

| seed | 64 boards | 32 boards, against it | seconds, 64 | seconds, 32 |
|---|---:|---:|---:|---:|
| 642556484 | 65.2% (26,585) | −0.11 ± 0.16 | 4,331 | 5,388 |
| 1103189712 | 65.6% (26,749) | −0.44 ± 0.15 | 4,359 | 5,433 |

- 32 boards, 500 decisions an update and 50 a step, for 14,400 + 2,000 updates, against 7,200 + 1,000. The target network moves the same distance per decision (`FOLLOW=.0513167`) and the rate is scaled by the square root of the step size, to 0.00035355. No other rate was tried with 32.
- The gap is too small for two seeds to say that 32 is worse. The time was measured with four jobs running, on different hours, so take the quarter as rough.
- **16 boards collapse** by about update 130: on 4 of 4 seeds at rate 0.00025 and 3 of 4 at 0.0005. A board that tops out is replaced by a copy of another, and with 16 they all end up doomed. Starting from an empty board instead (`RESTART=1`) prevented it on 4 of 4 seeds through 400 updates. It was not trained further.

### Decisions an update

**1,000 beats 500 on both seeds.** 64 boards, 500 decisions an update for 14,400 + 2,000 updates, against 1,000 for 7,200 + 1,000. The decisions, the optimiser steps of 100 boards, the rate (0.0005) and the target network's movement per decision (`FOLLOW=.0513167`) are the same in total.

| seed | 1,000 decisions | 500, against it | seconds, 1,000 | seconds, 500 |
|---|---:|---:|---:|---:|
| 642556484 | 65.2% (26,585) | −0.46 ± 0.16 | 4,331 | 4,810 |
| 1103189712 | 65.6% (26,749) | −0.99 ± 0.15 | 4,359 | 4,799 |

Two things differ, and this doesn't separate them: how fresh the decisions are, and how far the trace reaches. It stops at the update's edge, which is about 8 pieces for each board with 500 decisions and 16 with 1,000. 2,000 decisions is still to be tried.

### Left and right wells

**The game isn't symmetric, and networks that keep the well on the right have learned to use it.** Some landings exist on a board and not on its reflection. Only I, S and Z lying flat differ, on 2–3% of boards. Their upright orientation is off-centre, so turning flat inside the stack reaches further left than right, and a gap under an overhang on the left can be filled when its mirror image can't. A right well leaves more of those. [`tests/sides.c`](tests/sides.c) counts them.

Eight of the hour-long networks above, each raced as trained and mirrored exactly, on the same pieces. Changes are in percentage points of the maximum, ± race luck:

| well | rate | seed | mirrored, against as trained |
|---|---|---|---:|
| right | 0.00025 | 3626284108 | −0.24 ± 0.15 |
| right | 0.00025 | 642556484 | −0.57 ± 0.16 |
| right | 0.0005 | 1285976916 | −1.67 ± 0.16 |
| right | 0.0005 | 3626284108 | −1.21 ± 0.16 |
| left | 0.00025 | 1103189712 | +0.12 ± 0.16 |
| left | 0.00025 | 1285976916 | +0.09 ± 0.16 |
| left | 0.001 | 1103189712 | −0.05 ± 0.16 |
| left | 0.001 | 642556484 | +0.24 ± 0.17 |

- **Right-well networks lose 0.92 ± 0.32 when mirrored; left-well ones change by +0.10 ± 0.06** (standard errors over four networks each).
- Training settles on either side by chance: 4 of these 8 went right.
- **Among runs of the same recipe, the right-well ones score 0.57 ± 0.28 points of max more** (9 left, 9 right). That is only a correlation, and chance alone gives a gap this large about 3 times in 100. By recipe it runs from −0.35 to +1.33; for the baseline it is 0.94 (three seeds a side). [The next section](#a-right-well-causes-a-higher-score) tests the cause. [Runs](results/tune/well-side.csv), [`tools/well_side.py`](tools/well_side.py).
- **Check the well before comparing two recipes on a few seeds.** The side is worth as much as many of the effects measured here. It is mostly settled by 2,400 updates.
- [Races](results/tune/mirrored.csv).

### A right well causes a higher score

**Training with the well on the right gives 0.91 ± 0.14 points of max more than training with it on the left** (four seeds, standard error over seeds; 95% interval +0.47 to +1.35). Four baseline seeds had settled on a side by 2,400 updates. Their whole training state was mirrored there ([`tools/mirror_state.py`](tools/mirror_state.py)) and trained on to 7,200 + 1,000, against the same seed left alone:

| seed | settled | left alone | mirrored at 2,400 | right minus left |
|---|---|---:|---:|---:|
| 642556484 | left | 65.2% | 66.2% | +0.99 ± 0.16 |
| 1103189712 | left | 65.6% | 66.1% | +0.50 ± 0.16 |
| 3626284108 | right | 65.5% | 64.4% | +1.08 ± 0.16 |
| 1285976916 | right | 65.9% | 64.9% | +1.07 ± 0.15 |

- The runs, the comparison and the rule for calling it (the interval excludes zero) were fixed at 11:50 UTC on 22 December, before any mirrored run had a score.
- All four kept the well on the side they were mirrored to.
- Greedy races, blocks 0–31, paired by race; the ± in the table is race luck. Tested only on the baseline recipe, at 8,200 updates. Whether the gap lasts through longer training is not known.
- **What to do with it:** mirror a run once at 2,400 updates if it has settled on the left, and carry on. That should be worth about 0.9 to half of all seeds, so about 0.45 on average, and it removes a source of spread between seeds. It is now an [optional step of the recipe](RECIPE.md#optional-steer-the-well-to-the-right). [Races](results/tune/flip.csv).
- **When a run settles:** call it settled when one edge is the lowest column on at least half the boards and the other edge on at most 15%. That line was drawn after seeing the runs. By it, all 12 runs with 64 boards and 1,000 decisions an update, at rates from 0.00025 to 0.002, had settled by 1,600 updates. Before that the leading side can still change. None of the 16 runs checked changed side after settling. Two slower recipes took longer: one of two seeds with 32 boards settled between 3,200 and 4,000 updates, and one of two with 500 decisions an update first passed at 2,000 and stayed above the line only from 3,200. [Shares](results/tune/settling.csv), from 12 greedy games a point.

### A middle well, learned and then released

**A network taught to keep its well in the middle keeps it there after the reason is gone, and makes about 1.3 fewer Tetrises a race than an ordinary one.** Andrew's question: force a 340-piece player to learn centred wells, by scoring other Tetrises like triples, then go back to normal scoring. Does it cost strength, and does the well move back to an edge? It costs, and the well doesn't move.

![Share of Tetrises in column 5, and Tetrises a race with search, against training updates](results/middle-wells/middle-wells-v1.png)

The one-phase recipe from random weights, two seeds. Up to 8,200 updates a Tetris outside columns 5 and 6 paid 300 instead of 1,200 (`CENTRED=1`). From there to 27,800 every Tetris paid 1,200, with the same optimiser and games. The same seeds trained ordinarily throughout are the comparison; both have a right well.

**Where the well goes.** Both seeds chose column 5. It took 99% of Tetrises by 800 updates, and at least 98% at each of the eight checks after normal scoring returned (200, 400, 800, 1,600, 3,200, 4,800, 8,200 and 19,600 updates later). There is no sign of a move, on either seed. Each check is every Tetris in 24,000 pieces without search, normally scored.

**Strength.** Tetrises a race out of 34 (share of 34), middle well / ordinary, 1,000-update averages, on the same pieces; ± is race luck:

| Updates | Play | Seed 2501002904 | Difference | Seed 1275129357 | Difference |
|---:|---|---:|---:|---:|---:|
| 8,200 | no search | 18.61 / 20.36 (55% / 60%) | −1.75 ± 0.05 | 19.10 / 20.61 (56% / 61%) | −1.51 ± 0.07 |
| 16,400 | no search | 19.36 / 21.02 (57% / 62%) | −1.67 ± 0.06 | 19.65 / 21.03 (58% / 62%) | −1.38 ± 0.05 |
| 27,800 | no search | 19.67 / 21.42 (58% / 63%) | −1.76 ± 0.05 | 19.88 / 21.48 (58% / 63%) | −1.60 ± 0.04 |
| 8,200 | search | 21.24 / 23.08 (62% / 68%) | −1.84 ± 0.16 | 21.85 / 23.14 (64% / 68%) | −1.29 ± 0.16 |
| 16,400 | search | 21.92 / 23.31 (64% / 69%) | −1.38 ± 0.16 | 22.14 / 23.21 (65% / 68%) | −1.08 ± 0.18 |
| 27,800 | search | 22.17 / 23.44 (65% / 69%) | **−1.26 ± 0.16** | 22.08 / 23.27 (65% / 68%) | **−1.19 ± 0.14** |

- **[Luck out](#taking-the-luck-out)**, the search differences are −1.38 ± 0.08 and −1.21 ± 0.08 at 16,400, and −1.36 ± 0.07 and −1.27 ± 0.08 at 27,800. So the gap isn't closing. Moves weren't recorded at 8,200. Average luck is within two standard errors of 0 for all eight players.
- **NES score** at 27,800, middle / ordinary: 25,984 / 27,818 and 26,214 / 27,909 without search; 28,612 / 29,968 and 28,541 / 29,830 with it.
- **It isn't survival.** At 27,800 the middle-well networks top out in 15.4% and 14.7% of races without search, the ordinary ones in 15.2% and 13.6%; with search, 6.1% and 6.4% against 6.6% and 5.5%.
- **Fewer updates don't explain it.** With search, the ordinary networks at 8,200 (23.1 Tetrises) beat the middle-well ones after 19,600 updates of normal scoring (22.1).
- **Why it stays** wasn't tested. The likely reason is that self-play only sees the boards its own play builds, so it never learns what an edge well is worth. That would make the well a habit fixed early, as the [left or right side](#left-and-right-wells) is.
- **The pruner has to be off.** The one the record player uses learned from edge wells. On the 8,200 networks it costs middle wells 1.34 ± 0.15 and 1.89 ± 0.15 Tetrises, against 0.31 ± 0.11 for the ordinary pair. Pruned, middle wells would have looked 3 Tetrises worse.
- **Limits:** two seeds, both in column 5, both compared with right wells. A left well is worth [a little less than a right one](#a-right-well-causes-a-higher-score), so against left wells the gap would be somewhat smaller.
- No search: blocks 0–31, 8,192 races a network. Search: adaptive, up to two ahead, price .01, every landing kept, blocks 0–1, 512 races. [Every race](results/middle-wells/races.csv.gz), [luck](results/middle-wells/luck.csv), [Tetrises by column](results/middle-wells/columns.csv). The plan was [fixed beforehand](PLAN.md#a-middle-well-and-what-happens-when-it-stops-paying-fixed-22-december-1935-utc-before-any-run).
- Networks, 8,200 / 16,400 / 27,800: seed 2501002904 [8,200](models/middle-well-2501002904-8200-avg1000.bin), [16,400](models/middle-well-2501002904-16400-avg1000.bin), [27,800](models/middle-well-2501002904-27800-avg1000.bin); seed 1275129357 [8,200](models/middle-well-1275129357-8200-avg1000.bin), [16,400](models/middle-well-1275129357-16400-avg1000.bin), [27,800](models/middle-well-1275129357-27800-avg1000.bin).

### The best player, mirrored

**Taking the larger of a board's two values, as it is and mirrored, gains the best player 0.68 ± 0.19 points of max, for 3.2 times the time a move.** Playing it mirrored changes nothing measurable. The player is the student (`student-selfplay-14596`, left well) with its record search: three ahead, price .001. Same pieces, blocks 0–7 with search and 0–31 without; ± is race luck.

| Network | Search | Races | As it is | Mirrored | Larger of the two |
|---|---|---:|---:|---:|---:|
| student (left well) | none | 8,192 | 67.4% | +0.03 ± 0.15 | +0.30 ± 0.13 |
| student (left well) | three ahead | 2,048 | 73.5% | +0.27 ± 0.21 | **+0.68 ± 0.19** |
| `onephase-2469936583-27800-avg1000` (right well) | none | 8,192 | 68.0% | −1.89 ± 0.16 | −0.40 ± 0.11 |

- **Time a move** with search, on a machine with nothing else running, 12 races twice: 1.8 ms as it is, 1.6 mirrored, 5.7 for the larger. Each board is valued twice, and the pruner keeps the union of both orientations' replies.
- **Not a new record.** It costs three times as much, and the same time spent on a lower price hasn't been raced. A price of .0001 takes 6.3 ms. Queued: the student as it is at .00012, chosen to take about 5.7 ms, on the same blocks 0–7, against the larger of the two. The result is the paired difference, whichever way it goes.
- **It isn't general.** A right-well network loses when mirrored, because the mirror image gives up the [landings a right well has more of](#left-and-right-wells), and the larger of the two loses as well.
- With search, `PRUNE_VIEW` turns the pruner to match. [Every race](results/tune/best-player-mirrored.csv).

### Random mirroring

**Fitting each board or its mirror image at random (`MIRROR=1`) costs 1.60 ± 0.16 points of max,** so it is dropped after one seed. Seed 642556484 scores 63.6% (25,930) against 65.2% (26,585) after 7,200 + 1,000 updates, about ten times the difference race luck explains. The second seed was stopped early to free the core, not because of its score.

A likely reason: the network never settled on a side. Its lowest column is at the left edge on 51% of boards and at the right on 25%, where the other networks here have one side on 70–90%. The game's own asymmetry also makes the mirrored boards' targets slightly wrong on 2–3% of boards. Neither was tested separately.

### Continuing the record network at a lower rate

**24,000 more updates at 0.0001 lift the record player's network by 1.06 ± 0.13 points of max without search. Going on at the old 0.0005 does as well (+0.99 ± 0.15), so the lower rate buys nothing in the end.** It only gets there sooner: it led by 0.30 ± 0.12 after 12,000 updates and was level at 18,000 and 24,000. Neither gain has shown with search. Change from the record network (68.0%), 3,000-update averages, 8,192 paired races on blocks 0–31, ± race luck:

| Copy | 33,800 updates | 39,800 | 45,800 | 51,800 |
|---|---:|---:|---:|---:|
| pieces a | +0.48 ± 0.14 | +0.99 ± 0.14 | +0.96 ± 0.15 | +1.08 ± 0.15 |
| pieces b | +0.61 ± 0.15 | +0.88 ± 0.14 | +0.82 ± 0.15 | +1.04 ± 0.14 |
| pieces a, no survival loss | +0.57 ± 0.14 | +0.83 ± 0.14 | stopped | |
| pieces b, no survival loss | +0.52 ± 0.15 | +0.74 ± 0.15 | stopped | |
| **mean of the copies** | **+0.55 ± 0.12** | **+0.86 ± 0.12** | **+0.89 ± 0.13** | **+1.06 ± 0.13** |
| control: one run at 0.0005 | | +0.56 ± 0.15 | +0.97 ± 0.15 | +0.99 ± 0.15 |
| copies minus control | | +0.30 ± 0.12 | −0.08 ± 0.13 | +0.07 ± 0.13 |

- **The planned main comparison is the mean at 51,800,** +1.06 ± 0.13 (69.1% of max).
- **Changes to the plan:** the two copies without the survival loss were stopped at 17:08, at about 43,700 updates, to free cores, so from 45,800 on the mean is of two copies. They were 0.15 ± 0.10 behind their partners at 39,800. The races with search at 51,800 were put off, because [search already makes the corrections that longer training learns](#search-and-longer-training-fix-the-same-mistakes).
- The control is one run, and how much such runs vary isn't in the ±.
- The 1,000-update averages give +0.61, +0.93, +0.84 and +0.94, and the control's +0.70, +0.88 and +1.06.
- Both copies still have their right well at the end (lowest column at the right edge on 76% of boards).
- [Scores](results/tune/continued.csv), [every race](results/tune/continued-races.csv).
- **None of it shows with search:** −0.07 ± 0.19 at 39,800 updates, for the two copies with the survival loss (−0.06 ± 0.22 and −0.07 ± 0.21) against the record player's 74.28%. These are 2,048 paired races on blocks 0–7 at its record settings. Without search the same two copies lead by 1.06 ± 0.25 on those races, so search takes the gain away and race luck doesn't explain it. A true gain above about 0.3 with search is unlikely here. The copies top out in 4.6% of races against 3.5%, a difference of 1.1 ± 0.5. Why isn't tested. One possibility is that search already corrects the mistakes that more training removes. [Races](results/tune/continued-search-races.csv).
- **Leaving out the survival loss doesn't help:** 0.00 ± 0.10, then −0.15 ± 0.10.

**The plan.** Written at 13:20 UTC on 22 December and changed at 13:29, both before the runs started. The change: two copies without the survival loss replace the two of seed 1717972484, because `-DSURVIVAL=0` had since gained 0.82 ± 0.11 from scratch.

**That reason has since gone, noted at 13:51 before the start.** Both no-survival runs had settled on a right well and both controls on a left one, so [the side](#a-right-well-causes-a-higher-score) probably explains the gain. With 0.91 taken off, −0.10 ± 0.18 is left. The four copies stay as planned, purely as a test: all continue one network that already has a right well, so the side shouldn't confuse this comparison. Each copy's side is checked at the end.

The 340-piece record player's network, seed 2469936583 after 27,800 updates at 0.0005, goes on for 24,000 more at 0.0001, as [the student did](#continuing-the-student-in-self-play-for-24000-more-updates). There are four copies: two sets of pieces from there on ([`tools/new_pieces.py`](tools/new_pieces.py)), each with the survival loss as before and with it off (`-DSURVIVAL=0`). [`tools/carry.py`](tools/carry.py), averages with time constants of 300, 1,000 and 3,000 updates.

- **Main comparison:** the mean of all four copies after 24,000 more updates, their 3,000-update averages, against `onephase-2469936583-27800-avg1000`. Without search, blocks 0–31, paired by race. The ± counts races as the unit, after averaging the copies on each race. Each copy is also given apart.
- **Second comparison:** the survival loss off against on, paired by pieces, so two differences. Two can't measure their own spread, so it is a hint and not a result unless both agree and are well beyond race luck.
- **With search:** the copies against the record player at its record settings on blocks 0–7, at 12,000 and 24,000 updates. No copy, average or mark is chosen on these races and then quoted as a record. That needs fresh races.
- **Also reported:** every mark (6,000, 12,000, 18,000, 24,000) and the 1,000-update averages.
- **Control:** the same seed going on at 0.0005, run separately, at equal updates. Without it a gain could be from more training or from the lower rate. It is one run, with the survival loss on.

### Taught by the two 5x networks

**A normal-sized network can hold what the two [larger ones](#five-times-the-arithmetic-from-random-weights) know. Fitted to their averaged values and then improved by self-play, it scores 69.9% of max without search, 1.88 ± 0.13 points above the record network and level with its teachers' 70.0%. With search, at the record player's time per move, it leads by 0.60 ± 0.13 on 4,096 reserved races, a confirmation planned beforehand and run once.** Seed 1, named in advance for the title, is the new record player at 340 pieces.

Each of two seeds of today's shape (51,898 weights) was fitted for 40,000 steps, 57 minutes on one core, to the [average of the two 5x networks](#the-two-5x-networks-averaged) (287,170 weights each). Then came 24,000 updates of self-play at .0001, about 3 hours. The network judged is the average over the last 3,000 updates, fixed beforehand. The bar, also set beforehand, was 0.4 points above the record network without search on both seeds.

Without search, 8,192 paired races on blocks 0–31, change from the record network (68.0%) in points of max:

| Self-play updates | Seed 1 | Seed 2 | Mean | [Record network continued](#continuing-the-record-network-at-a-lower-rate) as long |
|---:|---:|---:|---:|---:|
| 0 (the fit) | +0.45 ± 0.15 | +0.32 ± 0.15 | +0.38 ± 0.13 | |
| 6,000 | +1.39 ± 0.15 | +1.11 ± 0.15 | +1.25 ± 0.13 | +0.55 ± 0.12 |
| 12,000 | +1.69 ± 0.15 | +1.70 ± 0.14 | +1.70 ± 0.13 | +0.86 ± 0.12 |
| 18,000 | +1.99 ± 0.15 | +1.86 ± 0.15 | +1.93 ± 0.13 | +0.89 ± 0.13 |
| **24,000** | **+2.06 ± 0.14** | **+1.69 ± 0.14** | **+1.88 ± 0.13** | **+1.06 ± 0.13** |

With the record player's search, 2,048 paired races on blocks 0–7, change from the record player (74.28%):

| Network | Price of time | Time per move, against the record player | Seed 1 | Seed 2 | Mean |
|---|---:|---:|---:|---:|---:|
| 6,000 updates | .001 | not timed | +0.38 ± 0.21 | +0.41 ± 0.21 | +0.39 ± 0.18 |
| 24,000 updates | .001 | 1.18 ± 0.03 | +0.49 ± 0.21 | +0.49 ± 0.22 | +0.49 ± 0.19 |
| **24,000 updates** | **.00115** | **1.03 ± 0.02** | **+0.55 ± 0.21** | **+0.33 ± 0.22** | **+0.44 ± 0.19** |

**The confirmation, fixed on 22 December at 21:15 UTC before its first race.** Players: `five-pair-1-24000-avg3000` and `five-pair-2-24000-avg3000`, both with adaptive search at .00115 up to three ahead, `models/adaptive/run1-three-ahead.txt`, pruner `models/pruner/five-642556484-8200-medium.net` at `PRUNE=99,.8`. Races: blocks 100–115, 4,096 each, run once, paired with the record player's [stored races](results/confirmation-340-averaged.csv), which aren't replayed.
- Main test: the mean of the two networks minus the record player. It counts as confirmed at two standard errors above zero.
- Second test: seed 1 alone minus the record player. If that is also two standard errors above zero, seed 1 becomes the record player. Seed 2's score is reported but can't take the title.
- Checked beforehand: the stored races have the same blocks and race numbers, the program to be used repeats 80 of 80 stored development races of the record player exactly, and neither network has been scored on these blocks.

**Both tests passed.** Points of max, blocks 100–115, 4,096 paired races each, ± race luck:

| Player | % of max | Points | Over the record player | Tetris rate | Topped out |
|---|---:|---:|---:|---:|---:|
| record player | 74.36 ± 0.13 | 30,338 | | 73.2% | 4.3% |
| **seed 1** | **74.96 ± 0.13** | **30,584** | **+0.60 ± 0.15** | 73.7% | 3.4% |
| seed 2 | 74.95 ± 0.12 | 30,579 | +0.59 ± 0.15 | 73.8% | 4.1% |
| **mean of the two** | | | **+0.60 ± 0.13** | | |

- **The gain is spread over the blocks:** 15 of 16 are ahead and one is level. The largest is +1.21.
- These races weren't timed. Equal time rests on the 24 rounds in the table above.
- Blocks 100–115 have now been used by several players at 340 pieces. Nothing was picked on them.

- **It beats simply training the record network for longer** by 0.81 ± 0.10 at 24,000 updates without search, on the same races (+1.00 ± 0.12 and +0.63 ± 0.12). It may also keep some of its lead with search, where the continued network's was −0.07 ± 0.19.
- **The same settings aren't the same time.** The adaptive search chooses to look further more often with these networks, so they took 18% longer at .001. The price .00115 was picked from timing alone, before any race at it.
- **The rows with search aren't independent.** All use the same record-player races. Two of the eight blocks give most of the last row: +1.11 and +1.46, against about +0.16 for the other six.
- **A longer fit starts higher:** 120,000 steps, 2 hours 25 minutes, scores 68.8%, 0.30 ± 0.15 above the 40,000-step fit (one seed). Self-play from it hasn't been tried.
- Without search it looks flat from 18,000 updates on. Both networks keep a right well.
- The whole cost includes the teachers: about 23 core-hours each.
- [Summary](results/taught/summary.csv), [races without search](results/taught/races.csv), [races with search](results/taught/search-races.csv), [timing](results/taught/timing.csv), [reserved races](results/confirmation-340-taught.csv), networks `models/taught/five-pair-*-24000-avg3000.bin`.

#### The same network at faster settings

**Confirmed: seed 1 is the best player we have at each of four faster settings, from 42 to 475 µs a move. It makes 0.37 to 1.17 more Tetrises a race than the student in about the same time or less.** Four settings and four paired tests were [fixed beforehand](PLAN.md), then played once: 340 pieces, 4,096 races each, blocks 100–115. The most possible is 34 Tetrises.

| Search | µs a move | Tetrises | % of 34 | NES score, % of max | Topped out | Against the student at | Tetrises | NES score |
|---|---:|---:|---:|---:|---:|---|---:|---:|
| None | 42 | **22.22 ± 0.06** | 65.4% | 70.29 ± 0.16 | 10.2% | no search, 42 µs | +1.17 ± 0.07 | +3.02 ± 0.20 |
| .1 | 83 | **23.20 ± 0.05** | 68.2% | 72.76 ± 0.14 | 7.7% | .1, 79 µs | +0.67 ± 0.06 | +1.69 ± 0.17 |
| .02 | 211 | **23.61 ± 0.05** | 69.4% | 73.83 ± 0.13 | 6.2% | .01, about 300 µs | +0.39 ± 0.06 | +0.99 ± 0.15 |
| .004 | 475 | **23.79 ± 0.05** | 70.0% | 74.30 ± 0.13 | 5.0% | .002, about 610 µs | +0.37 ± 0.06 | +0.96 ± 0.17 |

- **At .1 the new player takes 5% more time than the student.** The other three take the same time or less.
- **At .004 it equals the previous record player in about a quarter of its time:** −0.01 ± 0.06 Tetrises, −0.05 ± 0.16 of NES score. This comparison was declared without a test. The current record player, the same network at .00115 and three ahead, makes 24.03, or 0.24 ± 0.05 more.
- The tests were declared on NES score, before Tetrises became the main measure. Both agree.
- Every result is within 0.3 points of its development score.
- The student's races are those stored from [earlier confirmations](results/confirmation-340-dial.csv). [Every race](results/confirmation-340-taught-fast.csv).

**The development races behind it.** Blocks 0–7, 2,048 a setting, in NES score. Search is adaptive, up to two pieces ahead, with [a table fitted to it](models/adaptive/taught-five-pair-1-24000-avg3000-two-ahead.txt) and `five-642556484-8200-medium.net`.

| Search | µs a move † | % of max | Topped out | Against the student, which takes |
|---|---:|---:|---:|---:|
| None | 42 | 70.25 ± 0.21 | 9.1% | +2.73 ± 0.28 without search, 42 µs |
| .1 | 83 | 72.75 ± 0.20 | 6.9% | +1.70 ± 0.24 at .1, 79 µs |
| .02 | 211 | 73.57 ± 0.19 | 6.0% | +0.89 ± 0.23 at .01, about 300 µs ‡ |
| .004 | 475 | 74.19 ± 0.19 | 4.9% | +0.86 ± 0.23 at .002, about 610 µs ‡ |

† Idle machine, 16 rounds of alternating turns beside the student and the 54,000-update network. This run's clock reads about 5% lower than earlier tables.
‡ Its [earlier idle time](results/timing/student-two-ahead-dial.csv) less 5%.

- **Against the previous record player** (.001, three ahead, 1,800 µs), .004 is −0.09 ± 0.22.
- **With run 1's table** it scores 73.03, 73.78 and 74.43 at .1, .02 and .004, in 110, 352 and 780 µs: higher at the same price, no better for the time.
- **Against the 54,000-update network** at the same settings it leads by 1.18 ± 0.27 without search, 0.60 ± 0.24 at .1, 0.50 ± 0.22 at .02 and 0.03 ± 0.21 at .004, where it is also 9% faster.
- [Races](results/taught/fast-races.csv), [times](results/timing/taught-fast.csv).

### Taking the luck out

**A comparison of two searching players needs about 8 times fewer races when the luck of the pieces is taken out, or 7.6 times less computing.** Luck is what a fixed judge expects once each piece is known, less its average over the seven pieces, added up over the race. It averages 0, so taking it out changes no average. 340 pieces, development blocks. The judge is the taught network's plain values, without search. Errors are one standard error, and Tetrises first.

| A less B | races | Tetrises, plain | luck out | NES points, plain | luck out | fewer races needed |
|---|---:|---:|---:|---:|---:|---:|
| taught - previous record, search 3 ahead | 640 | +0.15 ± 0.139 | **+0.22 ± 0.049** | +130 ± 156 | +210 ± 56 | 8.2 |
| taught - previous record, no search | 2,048 | +0.89 ± 0.102 | **+0.73 ± 0.039** | +965 ± 116 | +779 ± 40 | 6.8 |
| taught - trained at horizon 500, no search | 2,048 | +0.52 ± 0.098 | **+0.51 ± 0.038** | +574 ± 110 | +564 ± 38 | 6.7 |

- **The known answer comes out.** The [confirmation](#best-player-at-340-pieces-confirmed) of the first pair found +0.24 ± 0.05 in 4,096 paired races.
- **It's honest.** Average luck in points: taught -66 ± 150 with search and +54 ± 84 without, record +14 ± 149 and -132 ± 96, horizon 500 +44 ± 89.
- **One player's own score** needs 12 times fewer races with search (23.94 ± 0.036 Tetrises for the taught player from 640), and 9 without.
- **The judge matters little.** On the first 512 races of the first pair the taught network, the previous record network and each player's own gave +0.23 ± 0.053, +0.24 ± 0.059 and +0.24 ± 0.055.
- **Cost:** 200 µs a move, 9% of this search. Without search it's nearly five times the playing, and the gain at equal time is only 1.2.
- Luck in points becomes Tetrises by the slope of Tetrises on luck, fitted on the other half of the races.

- **It helps weaker players less.** Judged by the taught network, one player's own score needs 3.1 times fewer races at 1,003 weights, and only 1.07 times fewer for the taught network slipping one move in ten: most of its luck is its own slips (4,096 races each).

[Every race](results/luck/races.csv.gz), [`src/luck.c`](src/luck.c), [`tools/luck.py`](tools/luck.py).

### Dealing luck

**A game's luck can be set in advance: between -1 and +1 it lands within 0.1 of what was asked, with the right spread, at 340 and at 100 pieces.** Luck z is on the bell curve: at +1 a typical game is one that beats 84% of the player's ordinary games. The pieces are drawn at random with odds that lean only as far as they have to, so each game should look like an ordinary one that happened to be that lucky.

The player is the taught network (seed 1, no search), 2,048 races a setting. "Should be" is 71,766 ordinary races of 340 pieces, or 23,997 of 100, reweighted to that luck. Luck is given as mean / spread; it should be z / 1.

| pieces | luck asked | luck dealt | Tetrises | should be | topped out | should be | rarest piece, 1 deal in 100 |
|---:|---:|---|---:|---:|---:|---:|---:|
| 340 | -2 | -2.13 / 0.98 | 9.8 | 11.3 | 63% | 58% | 2.2% |
| 340 | -1 | -1.05 / 1.05 | 17.2 | 17.7 | 30% | 27% | 8.7% |
| 340 | 0 | -0.01 / 1.01 | 22.1 | 22.1 | 10% | 10% | 14.3% |
| 340 | +1 | +0.90 / 1.00 | 24.9 | 25.2 | 5.3% | 4.2% | 11.2% |
| 340 | +2 | **+1.63 / 1.28** | 26.6 | 27.5 | 3.9% | 1.7% | 2.8% |
| 100 | -2 | -1.84 / 0.95 | 2.5 | 2.2 | 47% | 52% | 1.9% |
| 100 | -1 | -0.89 / 1.02 | 4.5 | 4.3 | 23% | 22% | 7.3% |
| 100 | 0 | +0.05 / 1.00 | 6.2 | 6.1 | 8% | 8% | 14.3% |
| 100 | +1 | +0.91 / 1.01 | 7.4 | 7.4 | 2.4% | 2.6% | 10.0% |
| 100 | +2 | **+1.59 / 1.00** | 8.1 | 8.3 | 0.6% | 0.7% | 4.7% |

Standard errors are .02 to .03 on the luck dealt, .03 to .17 on its Tetrises and at most 1.1 points on its top-outs. What it should be at -2 is known less well at 100 pieces: ± .08, .14 and 3.5 points.

- **Usable range: -2 to +1, and +2 really means about +1.6.** At -2 it's off by .13 to .16.
- **The odds barely move at ±1.** A typical deal's rarest piece has a 13.4% chance instead of 14.3%. At ±2 one deal in 100 has a piece under 3% at 340 pieces, and the commonest piece once reached 98%.
- **Bad luck for this player is mostly topping out.** It tops out in 10% of ordinary races, and those are its least lucky ones. At -1 the middle race still makes 19 Tetrises, but 3 in 10 top out. That's equally so of the reweighted ordinary races, so the dealing isn't what does it.
- **More lucky and unlucky boards didn't help.** I guessed the forecast fell short at +2 because it had learned from ordinary games only. Fitted again with 48,000 games that were dealt luck up to a random piece and even odds from there, it gives +1.65 and +1.62. So the guess was wrong and the cause is open.

How it works: a small extra network reads the player's own two hidden layers and gives the chance of each number of Tetrises still to come. Each number of Tetrises at the end is ranked among the player's ordinary games, ties split at random, and a game of rarity u should come up exp(z u) times as often. Each piece is dealt in proportion to the average of that over how the game can go on. It needs no training of the player, but the forecast is for one player.

[Every setting](results/luck/dealt.csv), [every race](results/luck/dealt-races.csv.gz), [the ordinary races](results/luck/taught-table.csv). [`src/forecast.h`](src/forecast.h), [`src/judgeluck.c`](src/judgeluck.c), [`tools/luckbuild.sh`](tools/luckbuild.sh), [`tools/luckcheck.py`](tools/luckcheck.py). The forecast is `models/luck/five-pair-1-24000-forecast.net`.

#### In endless play

**Luck works in a game with no end: every piece is dealt as the first of a fresh 340, and the stretches of 340 come out as lucky as asked, with the right spread. Lives get longer or shorter with it. Unlucky lives came out too short at first, which a [gentler hand on deaths](#in-endless-play) mostly fixed.**

The player is the 4,161-weight network that lives about 101,000 pieces (V 3,000, seed 1, no search). A stretch's luck is its place among the player's even-odds stretches by Tetrises made plus what the board is worth, a death at the bottom. No forecast has to be learned: the player's own network supplies the value and the risk of each piece. Its average risk was right to begin with, 1.01 to 1.09 per 1,000 in three runs against 0.99 expected.

| luck asked | dealt, mean / spread | pieces a life (95%) | should be | Tetrises in 100 pieces | Tetrises a life | deaths |
|---:|---|---|---:|---:|---:|---:|
| **Scale corrected** | | | | | | |
| -0.5 | -0.54 / 1.01 | 17,900 (16,400–19,400) | 25,100 | 3.27 | 583 | 560 |
| -0.25 | -0.27 / 1.01 | 39,100 (35,800–42,700) | 48,900 | 3.50 | 1,370 | 512 |
| 0 | 0 / 1 | 102,400 (91,300–115,200) | 101,000 | 3.74 | 3,830 | 293 |
| +0.25 | +0.26 / 1.00 | 240,900 (207,000–282,300) | 220,900 | 3.97 | 9,560 | 166 |
| **As first planned** | | | | | | |
| -0.5 | -0.34 / 1.01 | 26,200 (22,700–30,300) | 25,100 | 3.45 | 902 | 191 |
| +0.25 | +0.14 / 1.01 | 161,300 (113,600–237,400) | 220,900 | 3.87 | 6,240 | 31 |

- **As first planned, rolling adds up to about two thirds of the luck asked.** The network foresees only 63% of how much a stretch varies. Dealing 1.6 times harder on Tetrises makes up for it, and that scale was set from even-odds play before any lucky life was dealt.
- **Corrected, unlucky lives are too short:** 29% shorter than they should be at -0.5 and 20% at -0.25. As first planned the -0.5 lives were right and the luck too weak. My guess is that dealing harder against Tetrises also builds more dangerous boards, on top of the deaths dealt for. I haven't tested that. Lucky lives fit.
- **It's gentle.** At ±0.25 the rarest piece in a typical stretch still had a 13.0 to 13.5% chance somewhere, against 14.3%, and never fell under 7%. At -0.5 those are 11.8% and 3.8%.
- **A small luck is a lot in endless play:** +0.25 is 2.5 times the Tetrises a life, and -0.5 a seventh.

**The short unlucky lives, mostly fixed.** Leaning on Tetrises and leaning on deaths each cut lives, and together they cut them twice: at -0.5, Tetrises alone give 41,000 pieces a life, deaths alone 42,600, and both 17,900. So deaths are now dealt for less: where they were made k times as likely, it's now k^.55. That was fixed before the runs below, on fresh pieces, and the second network took no part in choosing it.

| | Luck asked | Dealt | Pieces a life (95%) | Should be |
|---|---:|---:|---:|---:|
| the network above | -0.5 | -.53 | 25,900 (23,400–28,700) | 25,100 |
| | -0.25 | -.26 | 45,300 (41,300–49,900) | 48,900 |
| | +0.25 | +.25 | 196,000 (167,000–231,000) | 220,900 |
| another, living 148,000 | -0.5 | -.51 | 45,200 (39,700–51,900) | **34,700** |
| | -0.25 | -.26 | 76,600 (67,900–86,800) | 69,700 |
| | +0.25 | +.25 | 297,000 (244,000–365,000) | 333,500 |

The luck is right for both. Lives are right for five of the six, and 30% too long for the second network at -0.5, so the .55 isn't the same for every network. [The runs](results/luck/endless-fixed.csv), `DEATHS=.55`.

[Every setting](results/luck/endless.csv). [`src/luckylive.c`](src/luckylive.c), [`tools/luckylive.py`](tools/luckylive.py). The first table is one network and one seed.

#### For a weak player, and beside favour

**A player that slips can't be given all of the luck asked for, because most of its bad games are its own doing. At the same average gain, luck and favour lead to nearly the same games by a different road: favour leans a little on every deal, luck leans hard on a few, mostly early ones.**

The weak player is the taught network slipping one move in ten to a landing next to the one it meant: 1.7 Tetrises in 340 pieces, topping out in 99.6% of races. Luck uses a forecast fitted to 120,000 of its own games. 2,048 races a setting; standard errors .05 to .09 Tetrises.

| luck asked | luck dealt | Tetrises | the luck asked would be |
|---:|---:|---:|---:|
| -1.66 | -0.58 | 0.65 | 0.14 |
| -1 | -0.35 | 1.0 | 0.5 |
| +1 | +0.37 | 2.6 | 4.3 |
| +1.66 | +0.54 | 3.1 | 6.8 |
| +2.5 | +0.80 | 3.9 | |
| +3.5 | +0.98 | 4.6 | |

- **Why it falls short:** the ordinary games that lucky contain few or badly timed slips as well as good pieces, and only the pieces can be dealt. The same 2,048 piece sequences played eight times with different slips share 7% of their variation in Tetrises. The dealing does better than that suggests, since it answers each slip as it happens.
- **So for a person, luck should probably be ranked by the pieces and not by the result** ([measured since](#luck-by-the-pieces-for-anyone))**.** As it stands the number means less the more a player errs: +1 is about +0.9 for the strong player and +0.37 for this one. It should be the same dealing at another strength. If the pieces carry a share s of the variation as dealt, asking for z by the result gives s z, and by the pieces √s z. With s = .37 that means asking for ±1.66 here, expected to give ±.60: it gives +.54 and -.58, or 3.1 and 0.65 Tetrises against 1.7.

Matched on average gain, [all measures](results/luck/feel.csv):

| | even odds | luck +1 | favour +0.5 | luck +2.7 | favour +1.4 |
|---|---:|---:|---:|---:|---:|
| Tetrises | 1.71 | 2.57 | 2.57 | 3.92 | 3.99 |
| middle race; best tenth from | 1; 5 | 2; 6 | 2; 6 | 3; 9 | 3; 10 |
| pieces a race | 110 | 128 | 129 | 161 | 159 |
| deals where a piece is 1.5 times as likely, or under two thirds | 0% | 0.4% | 0% | 13% | 58% |
| 3 times as likely, or under a third | 0% | 0% | 0% | 0.2% | 0% |
| lowest chance any piece had | 14.3% | 8.1% | 10% | 0.5% | 6.5% |
| longest wait for an I in a race, average | 20.2 | 20.0 | 20.5 | 19.9 | 21.0 |
| longest run of one piece, average | 3.1 | 3.1 | 3.1 | 3.2 | 3.2 |
| share of the help in the most helped tenth of deals | | 47% | 14% | 43% | 14% |
| help in the last third of the race, against the first | | 0.2 | 1.0 | 0.2 | 1.0 |

- **Droughts and repeats give neither away.** They're the same as with even odds.
- **No late rescues from either.** Help doesn't rise in the last 20 deals before a top-out. Luck helps most at pieces 20 to 80 and then fades.
- **Luck changes the odds less for the same gain:** 3.9 times less at the small gain and 1.6 times at the larger (in nats a deal).
- One weak player, with one kind of slip.

[Luck asked and dealt](results/luck/dealt-slips.csv), [every race](results/luck/slips-races.csv.gz), [`tools/dealfeel.py`](tools/dealfeel.py), [`src/slips.h`](src/slips.h).

#### Luck by the pieces, for anyone

**Luck can be measured and dealt by the pieces alone, with one forecast for every player. It lands within 0.1 of -1 and +1 for all but the weakest player, and the only thing to know about a player is its average Tetrises.**

At each deal the forecast says how good each of the seven pieces would be for how the race ends. The luck of the pieces is how far the piece dealt moved that forecast, added up over the race. A player's **spread** is how much that sum usually varies. Luck z is then the race's place among the player's ordinary races by this sum, on the bell curve. The forecast is always the one for the player that slips on 10% of moves, whoever plays. 1,024 races a setting.

| Player | 340 pieces: Tetrises | Spread | Moves the result by | 100 pieces: Tetrises | Spread | Moves the result by |
|---|---:|---:|---:|---:|---:|---:|
| best without search | 22.0 | .86 | .72 | 6.2 | .85 | .84 |
| 13,342 weights | 20.1 | .85 | .71 | | | |
| 4,178 weights | 19.9 | .85 | .69 | | | |
| 1,003 weights | 16.3 | .89 | .63 | 4.7 | .82 | .75 |
| slips 2% | 15.5 | .86 | .57 | | | |
| 238 weights | 15.1 | .92 | .57 | 4.2 | .84 | .65 |
| slips 5% | 7.4 | .80 | .58 | 3.3 | .77 | .63 |
| slips 10% | 1.7 | .64 | .54 | 1.6 | .68 | .57 |
| slips 20% | 0.25 | .40 | .42 | 0.33 | .46 | .43 |

Moves the result by: how far a race of luck +1 by the pieces moves the final Tetrises among the player's own races, where all of it would be 1.

- **Average Tetrises gives the spread.** Slipping players and small networks lie on one curve. [Guaranteed deals](#deals-where-ten-is-always-possible-by-count) and a known last I change it by at most .03.
- **Without a table, about 24 games are enough.** The forecast says what all seven pieces were worth, so each game measures its own variance. Games differ by 45 to 80% of the average for players making over 1.5 Tetrises, so 24 give the spread to 5 to 8%. A player making 0.25 needs about 60 for the same.
- **Average Tetrises doesn't give how far luck moves the result.** That depends on what else is random: 1,003 weights and slips 2% make about the same, but luck moves the first by .63 and the second by .57.

**Dealing it.** Asking for luck z at strength z / spread gave +.77 to +.94 for +1, and -.58 to -1.38 for -1. Strengths corrected by those races, on fresh ones:

| Player | +1 at 340 | at 100 | at 100, guaranteed | -1 at 340 | at 100 | at 100, guaranteed |
|---|---:|---:|---:|---:|---:|---:|
| best without search | +.96 | +.97 | +.99 | -.93 | -.92 | -.95 |
| 1,003 weights | +1.03 | +.96 | +.93 | -.97 | -1.02 | -1.02 |
| 238 weights | +1.03 | +.96 | +.98 | -.93 | -.97 | -.98 |
| slips 5% | +1.00 | +1.07 | +1.03 | -.91 | -1.01 | -1.00 |
| slips 10% | +.97 | +.96 | +.97 | -1.02 | -.96 | -.98 |
| slips 20% | +1.00 | +1.03 | +1.05 | **-.63** | **-.77** | **-.79** |

Errors are about ±.05, from both sets of races, and the spread dealt is .85 to 1.16.

- **One strength nearly fits all.** Good luck needs 1.25 to 1.56 for players making over 3 Tetrises, bad luck .87 to 1.24. At 10% slips they're 1.7 and 1.6.
- **The weakest player can't be made much unluckier.** It makes no Tetris in most ordinary races, so there's little to take away.
- **What +1 is worth in Tetrises** at 340 pieces: 22.0 to 24.5 for the best, 7.4 to 10.4 at 5% slips, 1.7 to 3.0 at 10%.
- **Not tested:** a person. Slipping networks are the nearest thing here.

[Spreads](results/luck/pieces.csv), [dealt, with every strength](results/luck/pieces-dealt.csv), [every race](results/luck/pieces-races.csv.gz). [`tools/pieceluckbuild.sh`](tools/pieceluckbuild.sh), [`tools/pieceluck.sh`](tools/pieceluck.sh), [`tools/pieceluck.py`](tools/pieceluck.py).

#### Sharing luck instead of pieces

**Giving both players equally lucky pieces for their own boards makes a fairer race than giving both the same pieces. The better player wins more often and the result is less noisy, though the two get the same piece only about one time in five.** Andrew's idea.

For each piece both players share one random place from 1 to 7. Each gets the piece at that place in the order of what the seven are worth on its own board, best first. Every piece still has exactly 1 chance in 7 for each player. 4,096 races a pair, no search:

| Pieces | Pair | Dealing | Better player wins / draws / loses | Tetris difference, sd | Luck agrees | Same piece |
|---:|---|---|---:|---:|---:|---:|
| 340 | best, 13,342 | same pieces | 65.4 / 8.9 / 25.7% | 4.76 | .23 | 100% |
| | | **shared luck** | **71.6 / 9.7 / 18.7%** | **3.68** | .53 | 19% |
| | | shared luck, small judge | 69.2 / 10.8 / 20.0% | 3.99 | .45 | 20% |
| | | separate pieces | 62.9 / 8.4 / 28.7% | 5.42 | .00 | 14% |
| 340 | best, 1,003 | same pieces | 87.7 / 3.5 / 8.8% | 5.38 | .19 | 100% |
| | | **shared luck** | **93.1 / 3.0 / 3.9%** | **4.25** | .47 | 19% |
| 340 | slips 5%, slips 10% | same pieces | 78.5 / 14.9 / 6.5% | 5.22 | .09 | 100% |
| | | **shared luck** | **79.8 / 15.7 / 4.5%** | **5.03** | .23 | 33% |
| 100 | best, 13,342 | same pieces | 51.8 / 23.8 / 24.4% | 1.81 | .40 | 100% |
| | | **shared luck** | **50.6 / 31.3 / 18.1%** | **1.34** | .71 | 20% |
| 100 | best, 1,003 | same pieces | 69.1 / 16.3 / 14.6% | 1.99 | .37 | 100% |
| | | **shared luck** | **72.3 / 18.6 / 9.1%** | **1.58** | .63 | 19% |
| 100 | slips 5%, slips 10% | same pieces | 68.8 / 22.0 / 9.2% | 1.97 | .33 | 100% |
| | | **shared luck** | **70.8 / 22.8 / 6.4%** | **1.83** | .61 | 41% |

"Luck agrees" is the correlation between the two players' [luck](#taking-the-luck-out) over a race.

- **Sharing pieces shares less luck than it sounds.** Boards soon differ, so a good piece for one is a bad one for the other: the luck agrees by .19 to .24 at 340 pieces between networks, against .47 to .60 with shared luck.
- **It costs draws.** Two equal networks draw 39% of 100-piece races, against 29% on the same pieces, and 16% against 11% at 340. Counting a draw as half, the better player's share still rises in every pair.
- **It helps slipping players less,** as most of their luck is their own slips. Two players slipping 10% at 340 pieces have a difference that varies by 2.85, against 2.91 on the same pieces.
- **For measuring players it adds little.** With the luck taken out, all four ways are about level: 1.92 to 2.02 for best against 13,342 at 340 pieces.
- **A small judge is nearly as good.** The 1,003-weight network ordering the pieces for both keeps most of the gain. It's cheap enough for a phone, and nobody needs a network of their own.
- **It looks like different deals.** Players of the same network that slip share 39 to 71% of the first 20 pieces, as they start from the same order. Two different networks share 19%, as they order the pieces differently even on an empty board. With one judge for both it's 21 to 39%.

[Every pair and dealing](results/luck/shared.csv), [every race](results/luck/shared-races.csv.gz). `DEALING=place` in [`src/moderace.c`](src/moderace.c), [`tools/sharedluck.sh`](tools/sharedluck.sh), [`tools/sharedluck.py`](tools/sharedluck.py).

#### A simpler rule for luck, packaged for a browser

**Dealing each piece in proportion to exp(pull x its average worth) gives the same luck and the same Tetrises as the first rule, with gentler odds and no surprises. It needs almost no correction: a pull of 1 is luck -1, and 1.2 is +1, for nearly every player.** It's in [`browser/`](browser), 305 KB of plain JavaScript and weights for the 100-piece deal.

The first rule made the final counts themselves come up as often as luck asks, so it chased exceptional games. With a Tetris ready and 60 pieces left, an I is the best piece on average, but it makes a sound game likelier, not a brilliant one. So at +2 that rule dealt it *less* often than evenly, 13.3%. A player would call that broken. The new rule gives it 18% at +2 and 12% at -2.

640 games a setting, a pull of 2.4 or 3.2 upwards. "Likeliest" is the highest odds any piece had, in the middle game of those played:

| Player | Rule | Pull | Luck | Tetrises | Likeliest |
|---|---|---:|---:|---:|---:|
| strong | **average worth** | 3.2 | +1.94 | 8.6 | 36% |
| strong | exceptional games | 2.4 | +1.96 | 8.6 | 52% |
| 1,003 weights | **average worth** | 3.2 | +2.01 | 7.6 | 35% |
| 1,003 weights | exceptional games | 2.4 | +1.80 | 7.4 | 47% |
| strong, slips 2.5% | **average worth** | 3.2 | +2.09 | 7.3 | 37% |
| strong, slips 2.5% | exceptional games | 2.4 | +1.98 | 7.2 | 48% |

The odds use one fixed player, averaging 4.2, for everyone. On fresh games luck from -2 to +2 then arrives within .18 for seven players averaging 2.9 to 6.4, but for bad luck at 2.9: [the tables](browser/README.md). [Both rules](results/luck/browser-rules.csv), [every setting](results/luck/browser-luck.csv). `RULE=steady` in [`src/level.c`](src/level.c).

#### Luck in the TurboStack app's game

**The app's own Zen network can deal luck as it is, and a typical game comes out about as rare as asked: within .4 of every level from -2 to +2 for four players averaging 5.6 to 21 Tetrises.** The game ends at 130 lines and scores points, so nothing was carried over from 340 pieces but the rule: odds in proportion to exp(pull x worth). The calculation, the table of pulls and what each level does are in [`app-luck/`](app-luck/README.md).

| Player | Tetrises | Asked -2 | -1 | +1 | +2 |
|---|---:|---:|---:|---:|---:|
| strong | 21.0 | -2.25 | -1.24 | +1.00 | +1.91 |
| good | 15.7 | -1.97 | -1.12 | +.88 | +1.79 |
| strong, slips 2% | 13.1 | -1.78 | -1.10 | +1.21 | +2.10 |
| strong, slips 5% | 5.6 | -1.60 | -.84 | +.99 | +2.13 |
| strong, slips 10% | 1.4 | **-1.27** | **-.64** | **+.73** | +1.67 |

The typical game's place among 3,500 ordinary ones by the luck of its pieces, on the bell curve, 1,000 fresh games a level, errors .02 to .05. The pulls were fixed on other games first.

- **Judged in points.** They and Tetrises rank games almost alike: the two correlate at .98 to .99 for players averaging 5 or more, .96 at 1.3 and .92 at .25.
- **Which judge.** On 600 games each, dist5's luck follows a strong player's score better than Zen's, .86 against .69. For the one slipping 5% it's the other way round, .43 against .50. Zen is a tenth of the size and dist5 is to be replaced, so it's Zen.
- **It needn't know that the game ends.** On the same pieces, telling Zen the pieces left changed the average by 165 ± 75 points at -2 and 149 ± 58 at +2, in both cases towards weaker luck.

**The app now uses `nes-value` with a [curve](#a-race-score-that-never-goes-below-zero) as the judge, and the pulls stay.** On 500 fresh games a level the five players average -1.88, -1.12, +.97 and +1.96 at -2, -1, +1 and +2. By my own test it failed: dist5 got -1.55 and +2.47 at -1 and +2, over .4 off. `nes-value`, alone and slipping on 2%, passed at every level. [Every level](results/luck/app-levels-nes.csv).

With Zen #38: [every level](results/luck/app-levels.csv), [every game](results/luck/app-games.csv.gz). [`src/appluck.c`](src/appluck.c), [`tools/appluck.py`](tools/appluck.py).

#### How much luck the app's levels deal in 100 pieces (on hold)

**On hold since 24 December, 10:49 UTC, stopped partway: no whole 130-line games were played, and nothing is set from this.** By Turbo8. The luck dealt is a game's sum of ln(7 x the odds of the piece dealt), 0 for an even deal. Games by the [perfect-ten player](#one-network-that-knows-the-ending) at the app's own pulls, `nes-value` as the judge, 2,000 a level. The last three pieces, which the game's ending deals, aren't counted.

| Level | Pull | Pieces counted | Luck dealt a game | Median game | A piece |
|---|---:|---:|---:|---:|---:|
| +1 | 1 | 83.0 | 0.718 ± 0.016 | 0.46 | 0.0086 |
| +2 | 2.4 | 92.9 | 2.00 ± 0.04 | 1.35 | 0.0215 |
| +4 | 5.4 | 96.4 | 3.55 ± 0.06 | 2.86 | 0.0368 |
| +10 | 14.4 | 97.0 | 7.46 ± 0.04 | 7.18 | 0.0769 |

- **Fewer pieces are counted at low luck** because the player tops out sooner. Once ten is impossible it plays on for points. [Counted only until ten is impossible](results/luck/dealt-100-pieces.csv), it's 0.658 ± 0.015 at +1 and 1.87 ± 0.04 at +2.
- **From +1 to +2 it's 2.8 times, not the 5.8 that the square of the pull suggests.** On the same boards a pull of 2.4 would deal 4.7 to 5.5 times as much. But luck keeps the player on safer boards, where the pieces differ less.
- **It's uneven:** a tenth of the games hold about a third of the luck dealt at +1.

[Levels -4 to 6, and 10](results/luck/dealt-100-pieces.csv). [`tools/luckdealt.sh`](tools/luckdealt.sh), [`src/dealtbest.c`](src/dealtbest.c) for whole games, not run.

#### Luck in every mode: the strength for each level, and a perfect ten under it

**Under the design Andrew approved on 25 December, a strong player makes a perfect ten in 1.0% of hunts at level 0, 2.3% at +1, 24% at +5, 80% at +10 and 99.4% at +20. Against today's app rule that's level at +1, ahead at +2 and +5 and behind at +10. Below 0 it all but never happens.** The tables give the strength to use at every whole level from -20 to +20. Nothing is built from here.

**The design.** The odds are softmax(x), with x = strength x (worth less the average worth of the pieces that can be dealt). *Push* is the root mean square of x, and level L has a push of 0.0425 x |L| in both modes, to help above 0 and to hurt below. For points, worth is TurboStack's. For hunts it's ln(the chance of a ten). Third from last, a hunt takes out three types that can't lead to a ten, at every level, and pushes the even choice between the other four. The two pieces after that always keep the ten.

**A perfect ten,** % of 10,000 games, the same draws, player and solver in every cell, none from an earlier run:

| Level | The design | Today's app rule | Difference | Push, the design | Push, today |
|---:|---:|---:|---:|---:|---:|
| -10 | none | no such level |  | 0.425 |  |
| -5 | one game got to the third from last | no such level |  | 0.213 |  |
| 0 | 1.03 ± 0.08 | 1.03 ± 0.08 | the same game | 0.000 | 0.000 |
| +1 | 2.34 ± 0.12 | 2.42 ± 0.15 | -0.08 ± 0.14 | 0.042 | 0.014 |
| +2 | 4.76 ± 0.18 | 3.35 ± 0.18 | +1.41 ± 0.21 | 0.085 | 0.031 |
| +5 | 24.45 ± 0.38 | 19.06 ± 0.39 | +5.39 ± 0.42 | 0.212 | 0.161 |
| +10 | 80.22 ± 0.37 | 93.49 ± 0.25 | -13.27 ± 0.42 | 0.429 | 0.485 |
| +20 | 99.44 ± 0.07 | 99.99 ± 0.01 | -0.55 ± 0.08 | 0.852 | 1.715 |

- **Below 0:** at -5 and -10 fewer than 1 hunt in 2,000 gets as far as the third from last, with 95% confidence.
- **Today's rule never lets the third from last end the hope above level 0,** which alone about doubles its tens at low levels. The design has no such jump.
- **At high levels the push sits at the end.** The third from last holds 1% of the mean square at +1, 6% at +5, 15% at +10 and 25% at +20. With the three deals before it that's 15, 32, 54 and 80%. Below 0 most of it comes with over 40 pieces still to come.

**The strengths,** with errors from drawing the games again. At 0 it's 0.

| Level | Hunts, helping | Hunts, hurting | Points, helping | Points, hurting |
|---:|---:|---:|---:|---:|
| 1 | 0.0616 ± 0.0003 | -0.0648 ± 0.0003 | 0.8946 ± 0.0049 | -0.6572 ± 0.0053 |
| 2 | 0.1196 ± 0.0005 | -0.1328 ± 0.0005 | 2.043 ± 0.008 | -1.208 ± 0.007 |
| 3 | 0.1746 ± 0.0006 | -0.2034 ± 0.0007 | 3.428 ± 0.010 | -1.700 ± 0.008 |
| 4 | 0.2263 ± 0.0007 | -0.2756 ± 0.0010 | 5.050 ± 0.013 | -2.159 ± 0.009 |
| 5 | 0.2766 ± 0.0008 | -0.3482 ± 0.0012 | 6.903 ± 0.016 | -2.597 ± 0.010 |
| 6 | 0.3274 ± 0.0010 | -0.4208 ± 0.0015 | 8.982 ± 0.017 | -3.019 ± 0.011 |
| 7 | 0.3802 ± 0.0012 | -0.4928 ± 0.0017 | 11.29 ± 0.02 | -3.432 ± 0.012 |
| 8 | 0.4363 ± 0.0014 | -0.5641 ± 0.0020 | 13.80 ± 0.02 | -3.836 ± 0.014 |
| 9 | 0.4963 ± 0.0017 | -0.6345 ± 0.0022 | 16.54 ± 0.03 | -4.235 ± 0.016 |
| 10 | 0.5608 ± 0.0019 | -0.7041 ± 0.0025 | 19.47 ± 0.03 | -4.631 ± 0.017 |
| 11 | 0.6302 ± 0.0021 | -0.7728 ± 0.0026 | 22.59 ± 0.04 | -5.024 ± 0.019 |
| 12 | 0.7046 ± 0.0023 | -0.8407 ± 0.0028 | 25.89 ± 0.04 | -5.417 ± 0.020 |
| 13 | 0.7843 ± 0.0025 | -0.9078 ± 0.0029 | 29.36 ± 0.04 | -5.810 ± 0.021 |
| 14 | 0.8690 ± 0.0028 | -0.9743 ± 0.0031 | 32.97 ± 0.04 | -6.205 ± 0.023 |
| 15 | 0.9587 ± 0.0032 | -1.040 ± 0.003 | 36.71 ± 0.04 | -6.601 ± 0.025 |
| 16 | 1.053 ± 0.004 | -1.106 ± 0.004 | 40.55 ± 0.05 | -7.001 ± 0.028 |
| 17 | 1.152 ± 0.004 | -1.171 ± 0.004 | 44.48 ± 0.06 | -7.405 ± 0.032 |
| 18 | 1.254 ± 0.004 | -1.236 ± 0.004 | 48.48 ± 0.07 | -7.813 ± 0.036 |
| 19 | 1.361 ± 0.005 | -1.301 ± 0.004 | 52.52 ± 0.08 | -8.226 ± 0.039 |
| 20 | 1.469 ± 0.005 | -1.366 ± 0.005 | 56.57 ± 0.08 | -8.646 ± 0.042 |

- **Hunts at -1 and -2 are pinned down as well as the rest.** That was the trouble when worth was the chance itself; with its logarithm push grows nearly in step with strength. For 3% of push either way the strength moves 3 to 5% in both games.
- **They rise steadily with level.** Each is read from a smooth curve through 15 strengths a side in hunts, and 16 and 13 in points. It misses none by more than 0.7%. A simpler curve missed hunts by 2.6%, so it was dropped before any game of the table above.
- **On fresh games every hunt level has its push within 2%.** In points two of 40 levels missed their mark on 500 games, -1 and -8 by 3.2 and 3.0%, where 3% was allowed. So all levels below 0 were played again on 2,000 other games: the worst is off by 1.7%, those two by 0.3 and 0.1%.
- **The third from last counts as one choice like any other.** If all outcomes were pooled, its four would weigh 4/7 as much. Below +5 that changes a strength by under 1%, at +10 it's 0.583 and at +20 1.60. Both are in the file.

**What the tables were measured with, for an app to match**

| | Hunts | Points |
|---|---|---|
| Network behind the worths | [`ten-ending-2.bin`](models/hundred/ten-ending-2.bin), commit 83602431, the app's [`ten-value.weights`](app-luck/ten-value.weights) | [`nes-value.weights`](app/nes-value.weights), commit 241388ce |
| Worth of a piece | ln(chance of a ten after its best landing), as `chances` in [`ten-luck.js`](app-luck/ten-luck.js). The chance's scale drops out | Points of its best landing now and to come, as `worths` in [`luck.js`](app-luck/luck.js), told 100 pieces left, **divided by 3,700** |
| Floor | A thousandth of the best piece's chance, also for a piece that ends the hope | None |
| Exact counting | Once 8 pieces are left to deal, the one being dealt included, with one Tetris to make. The app's file does the same | None |
| Third from last | The new way: even between four, then pushed. A type that works has worth ln 1, one that doesn't ln 0.001 | |
| Whose games | The same network with 1.5 ms of search a move, not told the level | The same network, best landing at once, told the pieces left |
| Their length | 100 pieces, over once ten is impossible | 130 lines or a top-out. About 340 pieces above 0, 325 at -1, about 70 at -20 |
| Turns counted | Every deal while some piece keeps ten possible, down to the third from last: 65 a hunt at -1, 72 at +1, 86 at +5, 98 at most | Every deal |
| Games | 3,000 at each strength, the same draws | 1,500, the same draws |

- **Never more than four types work third from last,** so there are always three to take out. When fewer than four work it doesn't matter which three go, as the rest are worth the same. By how many work, 1, 2, 3 or 4, at level 0: 44, 120, 19 and 18 of 201 hunts.
- **None that can:** then the ten was already gone and the hunt had ended.

[Strengths for hunts](results/luck/strengths/hunts.csv), [for points](results/luck/strengths/points.csv), [perfect tens](results/luck/strengths/rates.csv), [the check](results/luck/strengths/check.csv), [push by pieces to come](results/luck/strengths/pieces-to-come.csv), [the plan](PLAN.md#strengths-for-every-luck-level-and-perfect-tens-under-the-approved-design-fixed-25-december-0015-utc-before-any-game-at-these-settings-but-a-test-of-the-program-on-40). [`tools/pushluck.sh`](tools/pushluck.sh), [`tools/luckstrength.py`](tools/luckstrength.py), [`tools/luckrates.py`](tools/luckrates.py).

#### Luck counted as push

*Measured before the design was settled: [the approved one](#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it) is just above.*

**Under the new rule the hunt's luck comes too late: at +5, 93% of its push falls on the last three deals it has, when most hunts are already lost. At +20 a strong player makes a perfect ten in 33% of games, against 97% with the levels shipped today.** Measuring only, for Andrew; nothing is set from it.

x = strength times (a piece's worth less the seven's average), and the odds are softmax(x). *Push* is the root mean square of x over the seven pieces and every deal counted. *Luck dealt* is a game's sum of ln(7 x the odds of the piece dealt). TurboStack's +5 has a push of **0.2125** ± 0.0003 today, and level L is to have L/5 of that, the sign saying help or hurt.

**The hunt.** 6,000 games a cell, the same draws, and the same player everywhere: `ten-ending-2.bin` with 1.5 ms of search, never told the level. *Shipped* is `ten-luck.js`'s own odds. *New* goes by the chance of a ten itself. *Logarithm* goes by its logarithm, with a floor at a thousandth, at the new rule's pushes. Myths in % of games:

| Level | Shipped | New | Logarithm | Shipped, app's ending | New, app's ending | Logarithm, app's ending |
|---|---:|---:|---:|---:|---:|---:|
| 0 | 1.01 ± 0.10 | | | 2.13 ± 0.19 | | |
| 1 | 1.34 ± 0.11 | 4.11 ± 0.22 | | 2.73 ± 0.21 | 6.4 ± 0.3 | |
| 2 | 1.72 ± 0.12 | 7.22 ± 0.30 | | 3.57 ± 0.24 | 9.8 ± 0.4 | |
| 5 | 9.5 ± 0.3 | 13.9 ± 0.4 | 14.9 ± 0.3 | 19.8 ± 0.5 | 16.7 ± 0.5 | 30.8 ± 0.6 |
| 10 | 49.3 ± 0.3 | 21.4 ± 0.5 | 44.0 ± 0.3 | 93.1 ± 0.3 | 23.8 ± 0.6 | 85.7 ± 0.5 |
| 20 | 96.6 ± 0.1 | 32.8 ± 0.6 | 69.5 ± 0.3 | 100 | 34.3 ± 0.6 | 99.55 ± 0.09 |
| 40 | | 49.7 ± 0.6 | | | 50.3 ± 0.6 | |

- **The two halves are the same games with two endings.** In the first the last three pieces are dealt as at level 0, whatever the level. In the second the third from last never ends the hope, as in the app above level 0. That alone doubles myths at level 0.
- **Shipped levels on the new scale:** +5 is 3.8, +10 is 11.4 and +20 is 39.6.
- **Below 0 there are none to speak of.** New: at -1 one game in 6,000 got as far as the last three pieces, and at -2, -5, -10 and -20 none did, so under 0.05% with 95% confidence.
- **Hurting takes enormous strengths,** because a chance that's already tiny hardly differs between pieces: 13 at +5 but -350 at -5. At -1 and -2 push barely depends on the strength, so those two are only known within 3 to 6%.
- **The shortcut, deals x push² / 2, fails in the hunt.** It says 2.7 times the real luck at +5 and 10 times at +20, as a few deals hold nearly all the push.
- **The network and the exact count agree well enough** where one takes over from the other. On the same deals the network says 9 to 12% more with 8 pieces to come after the piece, and within 15% with 4 to 7.

Where the push lands, in % of the mean square:

| Pieces to come | Shipped +5 | New +5 | New +20 | Each deal by its own spread, +5 |
|---|---:|---:|---:|---:|
| 4, the last deal counted | 8 | 71 | 69 | 1 |
| 5 and 6 | 16 | 22 | 24 | 2 |
| 7 to 10 | 18 | 6 | 6 | 4 |
| 11 to 40 | 27 | 1 | 1 | 29 |
| 41 to 100 | 31 | 0 | 0 | 65 |

**In the TurboStack game** (130 lines, `nes-value` playing greedily, 1,500 games a cell on the same draws):

| Level | Push today | Push on the line | Tetrises today | On the line | Tops out today | On the line |
|---|---:|---:|---:|---:|---:|---:|
| -20 | 2.62 | 0.85 | 0.01 | 0.74 | 100% | 100% |
| -10 | 1.46 | 0.41 | 0.14 | 3.7 | 100% | 99% |
| -5 | 0.68 | 0.21 | 1.3 | 9.8 | 100% | 87% |
| -2 | 0.184 | 0.083 | 10.9 | 17.0 | 81% | 48% |
| -1 | 0.068 | 0.043 | 17.9 | 19.8 | 45% | 32% |
| 0 | 0 | 0 | 22.2 | 22.2 | 16% | 16% |
| +1 | 0.047 | 0.042 | 24.8 | 24.6 | 3% | 3% |
| +2 | 0.097 | 0.084 | 26.9 | 26.5 | 1% | 1% |
| +5 | 0.213 | 0.213 | 30.3 | 30.3 | 0 | 0 |
| +10 | 0.35 | 0.43 | 32.0 | 32.4 | 0 | 0 |
| +20 | 0.55 | 0.85 | 32.8 | 33.0 | 0 | 0 |

- **Bad luck pushes 3.2 times as hard as good luck today at 5.** On a line every bad level gets much milder.
- **Push doesn't grow with strength in a line,** since luck changes which boards come up. A strength in proportion to the level, 13.8 and 27.6 at +10 and +20, gives 0.34 and 0.53. A line in push needs 19.6 and 56.
- **P5 depends on whose games it's measured on:** 0.205 ± 0.001 for the record network with its search, 0.281 ± 0.001 for the greedy player slipping on 1 landing in 20. The top 1% of deals hold 10% of its mean square, and two halves of 2,000 games agree within 1%.
- **Here the shortcut holds up to about +10.**

**Can the strength be set without playing?** Not by one constant.

- **(a) Strength = push / R,** R being the spread of worths at level 0 (0.0083 in the hunt, 0.0571 in TurboStack's units). What it really deals, against 0.21, 0.43 and 0.85 wanted at 5, 10 and 20:

| | +5 | +10 | +20 | -5 | -10 | -20 |
|---|---:|---:|---:|---:|---:|---:|
| The hunt | 0.54 | 1.32 | 2.88 | 0.065 | 0.095 | 0.107 |
| TurboStack | 0.136 | 0.224 | 0.356 | 0.33 | 0.73 | 1.44 |

- **(b) Every deal scaled by its own spread** gives exactly the push with no constant. In the hunt, 4,000 games a level: 11.1 ± 0.4, 31.1 ± 0.5 and 69.3 ± 0.5% at +5, +10 and +20 (app's ending 20.3, 51.5 and 89.8%). So with level 0's ending it's 3 points behind the new rule at +5, and 10 and 37 ahead at +10 and +20. It deals much more luck for it, 8.5 and 30 against 1.3 and 2.7, and leans just as hard where the pieces barely matter.

[The hunt](results/luck/push-hunt.csv), [TurboStack](results/luck/push-app.csv), [push by pieces to come](results/luck/push-by-pieces-to-come.csv), [the plan and counting rules](PLAN.md#luck-counted-as-push-what-turbostack-deals-today-and-myths-at-the-same-push-fixed-24-december-1252-utc-before-any-hunt-was-played-the-apps-levels-1-2-and-5-had-been). [`tools/pushluck.sh`](tools/pushluck.sh), [`src/pushten.c`](src/pushten.c), [`src/pushapp.c`](src/pushapp.c).

#### Luck in place of a score handicap in rooms

**The suggested setting below isn't used, by Andrew's choice (24 December).** Rooms can switch on a simpler rule instead: lose and your luck goes up by 1, win and it goes down by the number of opponents. With two players that's the row "One step towards the loser after every match" further down, but for its first suggestion from paces and its stop at ±4. So don't build the suggestion, the paces or the rule of two wins running.

**Suggested luck evens up matches in the TurboStack app's rooms about as well as anyone could ask if it may go to ±3.5: the weaker player wins within 6 points of half the time on average, against 13 with a stop at ±2 and 30 with no luck.** The better player gets bad luck and the weaker one good luck, each 4 x ln(the ratio of their paces), in half steps. The pace is the race score over time, from three matches. Judged by Zen #38, the app's network then.

| Mean distance from an even match, points | Pairings | No luck | Stop at ±2 | Stop at ±3.5 |
|---|---:|---:|---:|---:|
| All | 100 | 30.2 | 13.4 | **5.6** |
| Paces over 1.65 times apart | 63 | 41.1 | 20.0 | **8.0** |
| Nearer | 37 | 11.8 | 2.1 | 1.6 |

Five kinds of player at seven pairs of speeds, 1,000 fresh games a player and level. The 8 behind it (4 either way) was the best on other games, and the stop at 3.5 had to come under 10 points and beat ±2 there, fixed before looking.

- **Three more matches at the suggested setting** improve it to 4.3.
- **Where it misses:** a strong player against one who slips on 10% of moves stays at 27 to 43% for the weaker one, and two different weak players can end up as far as 73% the other way.
- **A level is about one standard deviation up to 2, and less beyond.** A typical strong game: +1.90 at +2, +2.47 at +3, +3.19 at +5. For one slipping on 5%: 2.21, 2.86, 3.33. Below -2 it stays between -2 and -2.6, because the game ends sooner: at -5 the strong player averages 1,800 points, where it's 27,100 with no luck.

[Every pairing](results/rooms/setting-zen38.csv), [far levels](results/rooms/far-levels-zen38.csv). [`src/roomluck.c`](src/roomluck.c), [`tools/roomluck.py`](tools/roomluck.py). How everyone in a room shares one set of draws is in [app-luck](app-luck/README.md#in-rooms-everyone-on-one-set-of-draws).

**With `nes-value` as the judge and whole levels, a stop at ±4 is better than at ±3 once a few matches have been played with the setting, and as good before.** Each side gets 4 x ln(the ratio of paces), rounded to a whole level.

| 100 pairings | No luck | Stop at ±3 | ±4 | ±3, after 3 more matches | ±4, after 3 more |
|---|---:|---:|---:|---:|---:|
| Mean distance from even, points | 30.1 | 7.2 | 7.2 | 6.2 | **3.7** |
| Weaker player wins 40 to 60% | 22 | 74 | 72 | 81 | **93** |
| Weaker player wins over 60% | 5 | 7 | 23 | 0 | 0 |
| Weaker player wins under 40% | 73 | 19 | 5 | 19 | 7 |

**Or ±3 for the first suggestion and ±4 for later ones:** only 7 pairings start with the weaker player over 60%, not 23, and after three more matches the mean distance is 4.7, with 91 pairings within 40 to 60%, 6 over and 3 under.

±3 is too little when players are very far apart, and more matches can't mend that. ±4 gives some weaker players too much at first, which the next matches correct. 3 to 5 in place of the 4 did no better by more than a point, so it stays, by the rule fixed for that. The players are `nes-value`, alone and slipping on 2, 5 and 10% of moves, and dist5, 1,000 fresh games a player and level. [Every pairing](results/rooms/setting-nes.csv).

**Following the pace after every match sometimes turns the luck round, and one simple rule all but stops it: when the same player wins twice running, both move one step towards evening it up.** Luck starts from three matches at 0 as above, held at ±3, and may then go to ±4. The pace rule reads each match's pace at even luck and takes the median of all so far, with an end at or below zero as slowest. A strong player on cruel luck tops out often, so looks slow and is given kind luck.

| Ten matches after the first suggestion | Mean distance from even: a pairing | One room | Right at first, on the wrong side at some time since |
|---|---:|---:|---:|
| Pace, median of all matches | 3.1 | 15.0 | 19% of rooms, up to 79% |
| Pace, ends at or below zero on cruel luck left out | 7.6 | 15.8 | 2.5%, up to 14% |
| Pace, one step at most from the luck in force | 2.8 | 14.9 | 4.8%, up to 34% |
| One step towards the loser after every match | 3.3 | 16.6 | 3.5%, up to 22% |
| **One step when the same player has won twice running** | **2.4** | **13.9** | **0.2%, up to 2%** |

- **The tables above average over many rooms of a pairing, which hides how far a single room is out.** Three matches say little about anyone's pace, so one room is 19.5 points from even on average after the first suggestion. The fairest whole level would leave 5.3.
- **The last column** counts the 61 pairings of 100 whose fairest level is 2 or more. 4,000 rooms a pairing, matches drawn at random from the same 1,000 games a level. The rules were compared on the games they're reported on.
- **Not tested:** more than two in a room, players who change speed or improve, and people.

[Every pairing and rule](results/rooms/follow.csv), after 0, 3, 6 and 10 matches. `follow` in [`tools/roomluck.py`](tools/roomluck.py).

#### A race score that never goes below zero

**`nes-value` with a curve on its output can replace Zen #38 for the TurboStack app's race score and luck: it forecasts the next 100 pieces better on boards that come from play, never goes below zero, and picks winners as well. It failed one of the three tests I'd fixed, because of random junk boards.** The points to come are 500 × (x + √(x² + .01)), x being the network's output with 100 pieces left ([exact arithmetic and test boards](app/README.md#keep-it-above-zero)). No training.

Points `nes-value` itself then made in the next 100 pieces, against the forecasts. A typical miss is the root of the mean squared error, most of it luck.

| Boards | Points that came | Zen #38 | With the curve | Typical miss: #38 | With the curve |
|---|---:|---:|---:|---:|---:|
| Its own games and ones with 2-30% slips, stack under 13 | 8,182 | 7,058 | 8,463 | 2,071 | **1,736** |
| Slipping games, stack 13 and up | 4,463 | 3,469 | 4,648 | 2,274 | **1,975** |
| From play, height 14 | 5,874 | 4,834 | 6,046 | | |
| From play, height 15 | 4,378 | 3,238 | 4,409 | | |
| Random junk, under 13 | 1,901 | 4,199 | 5,076 | **2,767** | 3,558 |
| Random junk, 13 and up | 1,119 | -1,230 | 2,801 | 12,375 | **2,191** |

- **The failed test:** I'd asked for a mean within 10% at every height from 10 up. It's 11 to 14% too high there. A fifth of my boards were junk, and that's where it all comes from: on boards from play it's 1 to 6% too high at every height. Nobody's game makes boards like that, so it wasn't trained further.
- **Below zero:** without the curve `nes-value` does it as well, on 20% of boards 15 high and down to -6,518. #38: 24%, down to -106,446.
- **Topping out raised the race score by more than 200** in 30% of 1,851 deaths with #38 and 42% with plain `nes-value`. With the curve, in none: 39 points at most.
- **Picking the winner,** read every 25 pieces to 300 in about 500 pairs of equal players each:

| Player | #38 right | With the curve | Difference |
|---|---:|---:|---:|
| `nes-value` | 68.9% | 69.0% | +0.1 ± 0.2 |
| dist5 | 70.0% | 70.1% | +0.1 ± 0.3 |
| dist5, slips 5% | 83.8% | 83.6% | -0.1 ± 0.2 |
| dist5, slips 10% | 93.8% | 94.0% | +0.3 ± 0.1 |

39,000 boards from 8,000 starts, 1,000 games of 400 pieces a player. [Every kind of board and height](results/forecast/boards.csv), [races](results/forecast/races.csv), [deaths](results/forecast/topouts.csv). [`src/aheadcheck.c`](src/aheadcheck.c), [`tools/aheadcheck.py`](tools/aheadcheck.py).

#### What each player will finish on, shown live

**One small network gives honest chances of every final count for any steady player, from strong to very weak, once it knows roughly how many Tetrises they usually make. Three games are nearly enough to know that, and ten are plenty. It's wrong for a player who is careful in some games and careless in others.** Andrew's idea, for the 100-piece game with a known last I. Rules and measures were [fixed beforehand](PLAN.md).

**Which setting predicts weaker players.** Four forecasts, each with one or two settings chosen from the player's final counts in 4,000 games, then scored on 8,000 others. The gap is how far a forecast is from what happened, in percentage points, in the worst stretch of the game. Sharpness is how far it gets from the player's usual counts (0) to a forecast fitted to that player alone (100).

| Player | Average | Luck: gap, sharpness | Slips | Slips and luck | **Level** | Fitted to the player alone |
|---|---:|---:|---:|---:|---:|---:|
| 13,342 weights | 5.84 | 1.8, 97 | 2.7, 95 | 1.8, 97 | **2.1, 97** | 0.8 |
| 1,003 weights | 4.91 | 5.8, 77 | 3.6, 82 | 4.8, 76 | **2.6, 94** | 1.4 |
| 13,342 weights, slips 5% | 2.71 | 3.0, 87 | 3.2, 98 | 3.5, 98 | **1.9, 101** | 4.3 |
| strong, 10% land anywhere | 1.76 | 4.1, 81 | 1.4, 104 | 1.7, 104 | **1.4, 103** | 3.9 |
| strong, slips 10% | 1.52 | 3.6, 74 | 1.6, 104 | 1.6, 105 | **1.3, 104** | 4.0 |
| 1,003 weights, slips 10% | 0.88 | 4.4, 41 | 1.7, 97 | 2.0, 99 | **2.2, 100** | 2.3 |
| 1,003 weights, slips 20% | 0.18 | 5.3, 9 | 2.7, 101 | 2.5, 103 | **3.6, 105** | 11.5 |
| 13,342 weights, slips 30% | 0.05 | 3.3, -2 | 0.8, 107 | 0.9, 106 | **1.8, 104** | 0.1 |
| strong, slips 2% or 30% by the game | 2.62 | 15.5, 43 | 11.3, 69 | 12.7, 61 | **12.4, 68** | 13.6 |

- **The level wins, though not by the letter of the rule.** I had asked for under 3 points everywhere for every player. None manages it: all fail on the player who changes from game to game. The level misses once more, by 3.6 for the player making 0.18, in the last five pieces, where only 26 events are left to judge. Among the steady players the other three miss at least twice each.
- **Bad luck is a poor stand-in for weak play.** It's as good as anything for a strong player and useless for a weak one, who also gets into boards that a strong one never sees.
- **One forecast for everyone beats one fitted to the player for weak players,** probably because it learned from 5.3 million boards of three networks, and theirs from 720,000 of one player.

**From few games.** The same forecast with its level guessed from the first games, 400 times a player:

| Games known | Level off by | Worst gap, steady players | The same, spread over likely levels |
|---:|---:|---:|---:|
| 1 | 1.2 to 1.5 | 11.5 | 14.5 |
| 3 | 0.5 to 1.0 | 4.1 | 5.4 |
| 10 | 0.2 to 0.6 | 2.3 | 2.3 |
| 30 | 0.1 to 0.4 | 2.2 | 2.3 |

- **Before ten games, spread the forecast over the likely levels** for anyone who makes a Tetris in most games. After one game that saves .01 to .19 of log loss, and after three up to .05. The two weakest players do better without, as one game with no Tetrises already describes them. By ten games it makes no difference.
- **Games that were quit must count as unfinished,** spread over how they could have ended. For a player at 1.52 that gives 1.45 to 1.58 from 30 games. Left out, they give 2.9 to 3.7, since the bad games are the ones quit. Counted as they stood, 0.9 to 1.3.

[Every player and forecast](results/luck/forecast-players.csv), [few games](results/luck/forecast-few-games.csv). [`src/level.c`](src/level.c), [`tools/levelgames.sh`](tools/levelgames.sh), [`tools/level.py`](tools/level.py), [`tools/levelfew.py`](tools/levelfew.py).

#### Players who are careful in some games and careless in others

**Two additions together fix the forecast for players who vary from game to game: a spread beside the player's average, and a look at how the game in hand is going. The worst gap goes from 14.0 points to 2.4 with 30 games known. Neither works alone.** They narrowly missed the bar I'd set for steady players. The coordinator chose to switch them on in the [browser package](browser/README.md) all the same, because real people's games surely differ, and under a point is a fair price for someone who almost never makes a Tetris. Method, measures and bar were [fixed beforehand](PLAN.md).

The spread says that a game's level is drawn from a range, which is learned from the player's final counts. A second small network, fitted on boards of 352,000 games by three networks, says how well a board, its pieces left and its Tetrises so far fit each level. Worst gap in points up to ten pieces from the end, 30 games known, fresh games of every player:

| Player | One level | Spread | Game in hand | **Both** |
|---|---:|---:|---:|---:|
| slips 2% or 30%, by the game | 14.0 | 17.2 | 13.6 | **2.4** |
| 13,342 weights or 1,003 slipping 10% | 8.1 | 5.4 | 8.1 | **2.8** |
| slips 10% in three games of four, never in the fourth | 6.2 | 4.3 | 6.2 | **3.3** |
| 1,003 weights or 13,342 slipping 5% | 1.6 | 1.6 | 1.7 | **1.9** |
| eight steady players | 0.1 to 2.2 | 0.3 to 2.3 | 0.1 to 2.2 | **0.3 to 2.3** |

- **Why both.** Without the spread, 30 games say there's one level, and nothing in the game in hand may change that. Without a look at the game, a spread is right at the start and then wrong, since halfway through it's fairly clear which kind of game this is.
- **It works from ten games on,** less well: 7.0 for the first player, against 13.7.
- **The bar.** Every varying player under 5 points at 30 games, and no steady player more than 0.5 worse. The first scoring missed on three steady players making under one Tetris, by 0.1 to 0.2. I made "no spread" likelier beforehand, 80% instead of 50%, and scored it on fresh games. It missed again, on one: the player making 0.18 went from 0.9 to 1.6. That's still a small gap.
- **An abandoned game shouldn't be judged by its board's level.** That reads a network with a style of its own wrongly: 4.05 for the 1,003 weights, who make 4.91. Spreading it over how it could have ended gives 4.88.

[First scoring](results/luck/forecast-varying-1.csv), [second](results/luck/forecast-varying-2.csv), [the browser package itself](results/luck/browser-varying.csv). [`tools/levelvary.py`](tools/levelvary.py).

#### Strength from the best result

**A player's best result, how often they've had it and the pieces they've played place them within about 0.7 Tetrises a game after 3,000 pieces, against 0.3 when every count is used. It says nothing about improving or careless games: someone careless in half their games is judged by their good ones.** Andrew wants the strength to come from those three numbers only. Typical miss in average Tetrises a game, over seven steady players from 1.0 to 6.4:

| Pieces played | 100 | 300 | 1,000 | 3,000 | 10,000 |
|---|---:|---:|---:|---:|---:|
| Three numbers, plays every game out | 1.2 | 1.1 | 0.9 | 0.7 | 0.7 |
| Three numbers, quits by the rule | 1.3 | 1.1 | 0.9 | 0.7 | 0.6 |
| Every count, the last 20 games weighing most (before) | 1.2 | 0.8 | 0.5 | 0.3 | 0.3 |

- **What's lost.** At 3,000 pieces the forecast from a board is off by 2.3 points on average where it was 0.9. More play helps slowly, because a best result only changes now and then.
- **Improving players come out too low.** From 1.0 to 5.8 over 3,000 pieces: judged 3.9 to 4.4, where the old way said 3.6. Over 10,000 it's 4.2 to 4.6 against 5.0.
- **Careless in half their games** (1.0 or 6.4, 3.7 in all): judged 5.3 at 3,000 pieces, and 5.9 if they quit the bad ones. That isn't cured, as a best result comes from the good games. For 2.9 or 4.8 it's 3.9 and 4.7, against 3.8.
- **Quitting.** Someone who quits by the rule needs 30 to 60% fewer pieces for a rare result. Taking everyone to play games out puts such a player 0.4 too high at 3,000 pieces. Taking everyone to quit puts the others 0.6 too low. With half the weight on each it's 0.1 too high and 0.3 too low, so that's what it does.
- **Each kind of strength starts alike.** Our best player held back by bad luck, and the family of many kinds of player, spread their results almost the same way at the same average: 7 or more in 25% and 26% of games at an average of 5, 5% and 5.5% at 3. So the three numbers give nearly the same average with either.
- **They differ from a board.** On these players the luck scale loses more from a given board: 0.075 a board in log loss at 3,000 pieces against 0.028. But they slip like those the family was taught on, so it has the home advantage. Real games would settle it.
- Ten is counted from games, not from the network's opening forecast, which says it far too often and made strong players look 0.2 weaker.

Players and games are those of the next section. 200 histories a row: [every one](results/luck/strength.csv), [`tools/strength.py`](tools/strength.py).

#### When to start again

**A player after n or more Tetrises, who may quit and start again, should do so when the chance of making it falls below 0.6 x the starting chance x pieces left / 100. That's within 1% of the best rule on average, for players and goals of every level. For a goal made in under a quarter of games it takes 30 to 60% fewer pieces than playing every game out.** The measure is Andrew's: pieces played for each hit, every piece counted. The strong network slipping on 10% of moves, 1.52 Tetrises a game, with a forecast of its own:

| Goal | Games that make it | Never quit | Quit under start x left / 100 | x the best multiple | Best rule | Games it quits |
|---|---:|---:|---:|---:|---:|---:|
| 1 or more | 66% | 57.2 | 45.7 | 42.3 (.83) | **41.1 ± .2** | 63% |
| 2 or more | 41% | 132 | 101 | 96.2 (.78) | **95.2 ± .6** | 75% |
| 3 or more | 24% | 263 | 190 | 182 (.78) | **181 ± 2** | 82% |
| 4 or more | 13% | 525 | 350 | 330 (.78) | **332 ± 4** | 87% |
| 5 or more | 6.0% | 1,180 | 698 | 672 (.66) | **663 ± 13** | 92% |
| 6 or more | 2.3% | 3,120 | 1,580 | 1,540 (.56) | **1,530 ± 50** | 94% |
| 7 or more | 0.6% | 11,700 | 5,110 | 5,100 (1.03) | **4,810 ± 290** | 97% |

Eight or more came up in 0.09% of games, too few to say.

- **The best rule prices each piece.** Going on is worth the chance of a hit less r for every piece still played, and r is set so that a fresh start is worth nothing. It comes out at 3 to 4 times the starting chance / 100 for goals up to 6, as most games are quit early.
- **The rule of thumb quits a little too early.** Its multiple of 1 costs 3 to 11% more than the best rule.
- **It's patient at first and then strict.** For 3 or more, with 70 left it goes on above 34% of the starting chance, with 50 left above 25%, with 20 left above 10%.
- **Knowing how high the stack is adds 1% at most.** The chance already says it.

**For every level and goal,** using the one forecast for everyone, set to each player's average: **0.6 x the starting chance x pieces left / 100** is the best simple line. Over 57 pairs of player and goal it needs 1.0% more pieces than each pair's best rule, and 7.2% at worst. 0.8 x is as good for most goals (2.3%) but up to 30% worse for rare ones, and 1 x can quit nearly everything at the first piece. The browser package uses 0.6.

| Player | Average | Goal | Games that make it | Never quitting | This rule | Best rule | Games it quits |
|---|---:|---|---:|---:|---:|---:|---:|
| strong, slips 12.6% | 1.0 | 1 or more | 53% | 74 | 51 | 49 | 60% |
| strong, slips 12.6% | 1.0 | 2 or more | 27% | 199 | 133 | 129 | 80% |
| strong, slips 12.6% | 1.0 | 4 or more | 6% | 1,124 | 624 | 628 | 93% |
| strong, slips 6% | 2.9 | 3 or more | 54% | 121 | 102 | 102 | 55% |
| strong, slips 6% | 2.9 | 5 or more | 24% | 339 | 247 | 245 | 78% |
| strong, slips 6% | 2.9 | 7 or more | 5% | 1,799 | 927 | 908 | 94% |
| 1,003 weights | 4.9 | 5 or more | 62% | 136 | 122 | 121 | 38% |
| 1,003 weights | 4.9 | 7 or more | 22% | 428 | 295 | 292 | 79% |
| 1,003 weights | 4.9 | 8 or more | 7% | 1,293 | 699 | 675 | 93% |
| strong | 6.4 | 7 or more | 56% | 170 | 149 | 148 | 48% |
| strong | 6.4 | 8 or more | 28% | 357 | 266 | 263 | 75% |
| strong | 6.4 | 9 or more | 5% | 2,006 | 1,088 | 1,108 | 94% |

[Every pair](results/luck/newgame-levels.csv).

Rules were found on half of the games and scored on the other half. [Every rule](results/luck/newgame.csv), [the cut-off at every piece](results/luck/newgame-cutoffs.csv). [`tools/newgame.py`](tools/newgame.py) takes any player's chances and goal.

#### Games set aside and resumed

**The rule for restarting still holds, and resuming hardly moves a steady player's level. But quitting makes the level far too high for someone who plays carelessly in some games and quits those, by up to 2.5 Tetrises. Resuming isn't the cause, and I haven't found a fix.** The game lets players pick up abandoned games again, so two things were checked, with the players and games above, all quitting by the rule.

- **Restarting:** the rule sets aside 44% of games that the best rule would have gone on with (the average over 57 pairs of player and goal, 78% at most). They're toss-ups: going back to all of them leaves the pieces played for each hit unchanged, 0.9% over the best on average and 7.1% at worst. So a game set aside is never worth going back to by itself. If the goal goes up by one, under 1.5% of those set aside become worth it.
- **Level, steady players:** 100 games, 58 to 95% of them quit, the most promising third of those then finished. The level moves by −0.01 to +0.13 against leaving them, towards the truth. With all left, it's between 0.27 too low and 0.02 too high.
- **If the third that would end best were finished,** which nobody can know, it would be 0.3 to 0.7 higher.
- **Level, players of two moods:** half their games at one level and half at another, quitting by the rule. Averages of 30 or 100 games:

| Good and bad games | True average | Level, all played out | Level, quitting by the rule |
|---|---:|---:|---:|
| 6.4 and 1.0 | 3.7 | 3.8 | **6.3** |
| 4.9 and 1.0 | 3.0 | 3.0 | 4.8 |
| 6.4 and 2.9 | 4.7 | 4.7 | 6.2 |
| 4.9 and 2.1 | 3.5 | 3.5 | 4.8 |
| 4.8 and 2.9 | 3.8 | 3.8 | 4.4 |

  An abandoned game counts as how it could have ended for a player of their level. For these players it's nearly always a bad one, and it gets counted as an average one. Finishing the best third brings the level about 0.6 to 1.0 back down.
- **Fixes tried:** ten ways to let the abandoned board say how well that game was going. Those that keep steady players right don't help these. The one that helps most still leaves up to 1.2, and puts a steady 4.9 at 4.05.

[Restarting](results/luck/resume-rule.csv), [levels](results/luck/resume-level.csv), [`tools/resume.py`](tools/resume.py). The table comes from other games than the CSV, 160 histories a row.

### A fixed test set judged by playing on, closed

**With search the test set was right, including on a new way of training. Without search it wasn't, and nobody should use it there. It's kept only as a record: races with [the luck taken out](#taking-the-luck-out) cost about as much, have no blind spot and count Tetrises.** All gaps here are NES score, in points of max.

The aim was to rank networks cheaply on boards nobody had trained on. It holds 187,188 boards from the record network's own searching games. Each network chose a landing on every board at five settings. Where networks disagreed, each landing was played on 16 times for 30 pieces with the same pieces and the luck taken out, by a player not under test (`onephase-falling-1717972484-27800-avg1000`, .01 two ahead). A network's score is the mean gap between its landings and another's, over every board.

| Comparison | Set | Races |
|---|---:|---:|
| **With search, .001 three ahead** | | |
| [taught by the 5x pair](#taught-by-the-two-5x-networks), seed 1, less record network | +0.46 ± 0.06 | +0.49 ± 0.21 |
| the same, seed 2 | +0.37 ± 0.06 | +0.49 ± 0.22 |
| 54,000 updates less record network | +0.26 ± 0.05 | +0.20 ± 0.21 |
| 642556484 at 8,200, mirrored, less record network † | −0.85 ± 0.07 | −0.74 ± 0.22 |
| record network continued to 39,800, less itself | +0.16 ± 0.04 | −0.07 ± 0.19 |
| [longer reach](#targets-that-reach-further-dont-help-with-search), trace .95 less controls | −0.11 ± 0.03 | −0.23 ± 0.11 |
| the same, trace .98 | −0.27 ± 0.05 | −0.32 ± 0.13 |
| self-play by search less ordinary self-play, 39,800 † | **+0.18 ± 0.04** | **+0.22 ± 0.05** ‡ |
| **Without search** | | |
| taught by the 5x pair, mean, less record network | +1.05 ± 0.09 | +1.88 ± 0.13 |
| record network continued to 39,800, less itself | +0.40 ± 0.06 | +0.93 ± 0.13 |
| 642556484 at 8,200, mirrored, less record network † | −2.40 ± 0.12 | −1.87 ± 0.15 |
| self-play by search less ordinary self-play, 33,800 | **+0.02 ± 0.06** | **−0.67 ± 0.10** |

† Raced after the set had given its answer. ‡ Luck out, blocks 8–15, 2,048 races for each of four networks, two pairs. The judge and the comparison were fixed before any score was seen.

- **Why it fails without search:** every board comes from a searching player's games, which are tidy. A player without search gets into worse boards that the set doesn't hold, and networks that differ mostly there look alike. [Turbo3's judge](#search-and-longer-training-fix-the-same-mistakes), which looks three ahead on boards from the same network, missed the same loss. This one doesn't share that limit, so shared boards are the likelier cause. That isn't proved: no set was made from games without search.
- **It leans towards the network whose games it uses.** Without search, others gain about half of what they gain in races, or lose more.
- **Playing by search in training helps a searching player.** In those races the two networks make **+0.086 ± 0.018 more Tetrises** than their ordinary partners (+0.106 ± 0.025 and +0.061 ± 0.026), though they lose without search. Plain, without the luck out, it's +0.125 ± 0.057.
- **It gets gaps between settings about right too:** the record network at .002, .01 and no search is 0.42, 0.90 and 5.10 behind its .001, against 0.45, 1.04 and 6.25 in races.
- **Who plays on hardly matters.** In a pilot, the record network and the neutral player, each with its own or a 5x network's end values, gave the same gaps once noise was removed (correlation 1.0, slopes 0.96 to 1.06).
- **Do longer-reaching targets pay off later?** No sign of it: from 10 pieces to 30 their gap doesn't rise at any setting (.95 less .875 changes by −0.03 ± 0.03 at .001).
- **Partly played sets mislead.** With 1 to 3% of landings still unplayed, gains without search looked up to 0.7 too high, because the missing ones were mostly a new network's own mistakes.
- **Tetrises weren't recorded.** Adding them would mean playing it all again.
- **Cost:** about 14 core-hours for the first sixteen networks. One more related network costs about an hour, for ± 0.04 to 0.05 with search.
- [All scores](results/testset/scores.csv), [against known races](results/testset/known-races.csv), [races played for the check](results/testset/check-races.csv.gz), [`src/playout.c`](src/playout.c), [`tools/testset.py`](tools/testset.py). Positions, choices and values are in [results/testset](results/testset); only the record network's choices and those other sessions pushed are kept.

### Better search with the same network

**The taught network makes 0.157 ± 0.025 more Tetrises a race with a better search, in equal time (1.00 ± 0.02).** That's blocks 24–31, 2,048 races, luck out; plain it's +0.22 ± 0.07, and the NES score rises by 0.38 ± 0.07 points of max. The one check named beforehand used a price that takes 11% more time, and gave +0.165 ± 0.025. The equal-time price was then set by timing alone and played on the same blocks. It isn't confirmed on the reserved blocks.

| Player, 2,048 races | Tetrises, luck out | Gain | Gain, plain | Average luck, points |
|---|---:|---:|---:|---:|
| Record setting | 23.98 ± 0.02 | | | −94 ± 83 |
| New search, .0002 (the check), 1.11 times the time | 24.14 ± 0.02 | +0.165 ± 0.025 | +0.177 ± 0.074 | −78 ± 81 |
| New search, .00025, equal time | **24.13 ± 0.02** | **+0.157 ± 0.025** | +0.221 ± 0.073 | −10 ± 80 |

What changed, each step chosen on blocks 16–23. Gains there are against the record setting, luck out, all ± 0.026 or so. Time is against the record build on a quiet machine:

| Step | Gain | Time |
|---|---:|---:|
| Remembering boards already searched (`-DMEMO=18`), same play | 0 | 0.85 |
| with `-DFAST=1 -DWAYS=1024` | 0 | 0.73 |
| A pruner fitted to this network's own games, same price | +0.112 | 0.70 |
| The saved time spent on a lower price, .0007 | +0.155 | 0.98 |
| A three-level table from its own games, price .0002 | **+0.180** | 1.11 ± 0.02 |
| The same at .00025 | +0.168 | 1.00 ± 0.02 |

- **The pruner was the weak part.** On 46,203 held-out boards the borrowed one loses the best reply 6.1% of the time and keeps 1.87 replies. Its own loses 3.8% and keeps 1.83.
- **Loosening the borrowed pruner helps, but costs too much.** Keeping 98% instead of 80% gives +0.167 for about 2.5 times the time. At matched time a looser pruner gave +0.02 to +0.07.
- **No gain from:** looking deeper at two replies instead of three (+0.009 ± 0.016 against the final choice) or five (−0.007 ± 0.010). Averaging both taught networks is worse at about equal time (−0.079 ± 0.025).
- **What's left is probably in the network.** On recorded boards a full look three ahead finds only 0.28 points a move beyond the two-ahead choice.
- **Corrected on 23 December at 03:30 UTC: the check wasn't at equal time.** Short timings gave 1.01 ± 0.04 and 1.07 ± 0.04, and this said "about the same time". Over 240 races, taking turns, the new search at .0002 takes 1.106 ± 0.021 times as long as the record build, and at .00025 1.001 ± 0.021.
- **Limit:** one network, and sixteen settings tried before the check.
- **To build it:** `make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DMEMO=18 -DFAST=1 -DWAYS=1024"`, then race with `PRICE=.00025 PRUNE=99,.8`, `ADAPT` set to the table and `PRUNER_NET` to the pruner.
- [Every setting](results/better-search/arms.csv), [every race](results/better-search/races.csv.gz), [timing](results/better-search/timing.csv). Pruner: `src/prunedata.c` for 900 s on seeds 777000001 and 777000002, then `tools/pruner.py OUT 16 24 128 3000 40`. Table: `src/searchrecord.c` with `-DTHIRD=1` and the new pruner on seeds 990000001–4, 138,341 positions, then `tools/adaptive.py` and `tools/adaptive3.py`.

<details><summary>The check as written beforehand</summary>

**The check, fixed on 23 December at 02:41 UTC before any of its races were played.** Sixteen settings of the search were tried on blocks 16–23 with the taught network, seed 1. The final choice is its own pruner and its own three-level table ([pruner](models/pruner/taught-five-pair-1-24000-avg3000-medium.net), [table](models/adaptive/taught-five-pair-1-24000-avg3000-three-ahead.txt)) at a price of .0002, `PRUNE=99,.8`, three replies. It's played once on blocks 24–31, 2,048 races, against the record setting (price .00115, run 1's table, the borrowed pruner). The measure is Tetrises a race, paired, with the luck taken out by `five-pair-1-24000-avg3000`; the plain difference and NES score are beside it. It holds if the gain is two standard errors above 0. Time a move is measured separately on a quiet machine.

</details>

### Giving a new network its own search

**Every stronger network should be raced with a pruner and table fitted to its own family.** The record setting's pruner came from another network and cost about 0.1 Tetrises. It takes about 1 hour 30 minutes on four cores, unattended, and then about 5 for the timing.

1. **Fit both** ([`tools/refit.sh`](tools/refit.sh)). It carries on from the last finished step if stopped. `PYTHON` needs torch and numpy. Leave out `FLAGS` for a network that plays for NES score.

   ```bash
   FLAGS=-DTETRIS_ONLY=1 PYTHON=python3 tools/refit.sh models/NETWORK.bin fit "ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2"
   ```

   | Step | Time | Cores |
   |---|---:|---:|
   | Label the network's own boards | 15 min | 2 |
   | Fit the pruner | 50 min | 1 |
   | Record its searches | 20 min | 4 |
   | Fit the table | 1 min | 1 |

   Check `fit/screen.csv`: at mass .8 the best reply should be lost about 4% of the time, keeping about 1.8. A borrowed one from another family loses 6 to 7%.

2. **Build the player:**

   ```bash
   make -s ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DMEMO=18 -DFAST=1 -DWAYS=1024 -DTETRIS_ONLY=1" BUILD=build-search build-search/race
   ```

3. **Set the price by timing alone** ([`tools/turns.py`](tools/turns.py)), against the player it has to match. Start at .0002 and .00025. Half as much again on the price saves roughly a sixth of the time.
4. **Race it** with `PRICE=... PRUNE=99,.8 ADAPT=fit/three.txt PRUNER_NET=fit/pruner.net`.

- **In a hurry, borrow from a close relative.** For Tetris-trained networks that's `tetris-only-1-24000-avg3000`, [pruner](models/pruner/tetris-only-1-24000-avg3000-medium.net) and [table](models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt). That network was only 0.02 Tetrises worse with taught seed 1's, at a price that takes a tenth longer. That's enough to choose between networks; fit the winner's own before a record attempt.
- **A longer race than the network plans for** can't use `-DMEMO`, so its price needs its own timing.

### Which network goes for the record?

**The test, fixed on 23 December at 04:45 UTC before its races.** Two players with the [better search](#better-search-with-the-same-network), each with a pruner and table fitted to its own games:

- **A:** taught seed 1 (`five-pair-1-24000-avg3000`) at .00025, already played there.
- **B:** `tetris-only-1-24000-avg3000`, built with `-DTETRIS_ONLY=1`, at .0002, with [its pruner](models/pruner/tetris-only-1-24000-avg3000-medium.net) and [its table](models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt).
- **Equal time, set by timing alone:** over 240 races taking turns, A takes 1.022 ± 0.017 times the record setting's time and B 0.999 ± 0.017.
- **Races:** blocks 24–31, 2,048 each, once. Neither player's settings were chosen there.
- **Rule, the coordinator's:** more Tetrises a race with the luck out goes forward, judged by taught seed 1. Within one standard error it's A, which tops out less. Taught seed 2 as judge, the plain difference, NES score and topping out are given beside it.

**Result: the Tetris-trained one goes forward.** It makes 0.162 ± 0.026 more Tetrises a race than A, and 0.319 ± 0.026 more than the record setting, all in equal time.

| Blocks 24–31 | Tetrises, luck out | plain | NES score, % of max | Topped out | with 20+ pieces left |
|---|---:|---:|---:|---:|---:|
| Record setting | 23.98 ± 0.02 | 23.90 | 74.60 | 4.4% | 2.4% |
| A, better search | 24.13 ± 0.02 | 24.12 | 75.16 | 4.4% | 1.8% |
| B, Tetris-trained and better search | **24.29 ± 0.02** | 24.26 | 74.91 | 15.0% | 2.9% |

| B less | Luck out, judged by taught 1 | judged by taught 2 | Plain | NES score, luck out |
|---|---:|---:|---:|---:|
| A | **+0.162 ± 0.026** | +0.148 ± 0.027 | +0.138 ± 0.077 | −0.19 ± 0.07 |
| Record setting | +0.319 ± 0.026 | +0.320 ± 0.027 | +0.359 ± 0.078 | +0.20 ± 0.07 |

- **The better search and the Tetris training add up:** +0.157 for the one, +0.162 for the other on top.
- **A pruner and table of its own add little:** on blocks 16–23, B at .0002 leads A by 0.166 ± 0.026. With A's pruner and table, at a price that takes a tenth or so longer, it led by 0.148 ± 0.026.
- **B tops out three times as often,** but mostly in the last 20 pieces, where it gambles for one more Tetris.
- Average luck: −94 ± 83, −10 ± 80 and −38 ± 86 points.
- [Every race](results/which-network/races.csv.gz), [timing](results/which-network/timing.csv).

### A new record in Tetrises

**The confirmation passed: +0.228 ± 0.057 Tetrises a race over the previous best, four standard errors.** [The plan](PLAN.md#record-attempt-at-340-pieces-fixed-23-december-0458-utc-before-any-race-approved-by-the-coordinator-at-0459) was fixed and approved before any race. Blocks 100–115, 4,096 races each, played once.

| | Previous best | New best | Difference, plain | Luck out, judge taught 1 | judge taught 2 |
|---|---:|---:|---:|---:|---:|
| Tetrises a race | 24.03 ± 0.05 | **24.25 ± 0.05** | **+0.228 ± 0.057** | +0.322 ± 0.018 | +0.332 ± 0.018 |
| NES score, % of max | 74.96 ± 0.13 | 74.84 ± 0.15 | −0.12 ± 0.16 | +0.14 ± 0.05 | +0.17 ± 0.05 |
| Topped out | 3.4% | 15.4% | | | |
| with 20+ pieces left | 1.5% | 2.9% | | | |

- **The luck behaved.** Average luck is +68 ± 57 points for the previous best and −56 ± 65 for the new one. The previous best had slightly better luck, so the plain lead is the smaller one.
- **The replay is exact.** The previous best scored the same as its stored race in all 4,096.
- **The lead matches development:** +0.319 ± 0.026 on blocks 24–31, luck out.
- About half comes from the better search and half from training for Tetrises.
- [Every race](results/confirmation-340-tetris.csv).

### A second record in Tetrises

**The confirmation passed: a new best player by the paired, luck-out test, +0.127 ± 0.018 Tetrises a race, seven standard errors.** The unpaired score is higher too, 24.51 ± 0.05 against 24.25 ± 0.05. [The plan](PLAN.md#second-record-attempt-at-340-pieces-fixed-23-december-1328-utc-before-any-race-approved-by-the-coordinator-at-1328) was fixed and approved before any race. Blocks 100–115, 4,096 races, played once by the new player against the previous best's stored races.

| | Previous best | New best | Difference |
|---|---:|---:|---:|
| **Tetrises a race, luck out (the test)** | 24.30 ± 0.01 | 24.42 ± 0.01 | **+0.127 ± 0.018** |
| Tetrises a race, plain | 24.25 ± 0.05 | **24.51 ± 0.05** | +0.257 ± 0.056 |
| Tetris rate | 76.1% | 76.7% | |
| NES score, % of max | 74.84 ± 0.15 | 75.51 ± 0.13 | +0.67 ± 0.16 |
| Topped out | 15.4% | 17.3% | +1.9 ± 0.7 points |
| with 20+ pieces left | 2.9% | 2.8% | |
| Average luck, points | −56 ± 65 | +117 ± 60 | +172 ± 70 |

- **About half of the plain lead is luck.** On the same pieces the new player drew better luck, 2.5 standard errors. Luck depends on the board as well as the pieces, so it can differ. The luck-out figure is the fair one.
- **It fits development:** +0.092 ± 0.018 on blocks 0–15. The two together are about +0.11.
- **What changed is only the network,** and the price, .00028 for .0002. The pruner and table are the previous best's; [its own](#the-record-candidate-with-its-own-pruner) gained nothing. It makes 964 network evaluations a move here. Time a move hasn't been compared.
- The build replayed the previous best's first eight races exactly before the start.
- [Every race](results/confirmation-340-playouts.csv).

### How much is left in the search?

**Not much: three times the time buys about 0.12 Tetrises.** The new best with far more search, blocks 16–19, 1,024 races, against itself at .0002, luck out:

| Search | Positions valued | Tetrises | Plain |
|---|---:|---:|---:|
| .00005 | 1.8 times | +0.040 ± 0.022 | +0.020 ± 0.072 |
| .00005, pruning to 95% | 3.8 times, about 3.1 times the time | +0.115 ± 0.032 | +0.017 ± 0.107 |

So a better way of spending the same time can win at most about 0.1 while it looks at most three ahead. My guess is half that. [Perfect choices over the next 10 pieces](#how-much-is-left-to-gain-at-340-pieces) are put at about 0.37 (first given as 0.65, since corrected), [since corrected to about 0.37](#the-same-fault-in-the-earlier-study), so most of the loss is in what the network thinks of the boards at the end of the look. [Every race](results/which-network/ceiling.csv).

### More time for the record player: nothing to gain

**Twice the time a move gains the 340 record player 0.02 ± 0.02 Tetrises, so a faster player wouldn't play measurably better.** That is under the 0.05 set in [the plan](PLAN.md#a-faster-record-player-at-340-pieces-fixed-23-december-2045-utc-before-any-scored-race), so the work on speed for 340 pieces stopped here. ([Measured again](#what-a-faster-player-buys-tetrises-against-time-a-move) with more races and looser pruning: 0.05 at most.) The player taught from playouts, blocks 0–3, 1,024 races, against its own ordinary races at .00028:

| Price | Time a move | Tetrises gained, luck out | Plain |
|---|---:|---:|---:|
| .00011 | about 1.5 times | +0.017 ± 0.019 | +0.001 ± 0.064 |
| .000047 | about 2 times | +0.019 ± 0.020 | −0.018 ± 0.066 |

- **Less than the older player suggested** (about 0.07 for twice the time, from [0.115 ± 0.032 for three times](#how-much-is-left-in-the-search)), but within the errors: 0.06 would still fit here. That figure also came with looser pruning, which this didn't try.
- [Every race](results/playouts/races-more-time.csv.gz).

### What a faster player buys: Tetrises against time a move

**Little at the top, a lot below 0.1 ms.** With 16-bit numbers (`SWIFT=2`) the record player makes a move in 0.80 ms, where the program that set the record took 1.47. Spending the saved time on more search gains about 0.05 Tetrises a race, no clear gain by [the rules fixed first](PLAN.md#what-does-a-faster-player-buy-at-340-pieces-fixed-24-december-0100-utc-before-any-scored-race-of-it). More time stops helping at about 2.4 ms.

**Corrected 24 December, 05:40 UTC.** The first version timed each setting on one to four races, which were easy ones, so its longer times were too short: 0.65 ms for the usual setting, 1.6 for where more time stops helping, 17.9 for the longest search, and crossings at 26 and 40 µs. No score has changed.

![Tetrises against time a move](results/speed-curve/chart.png)

340 pieces, development blocks, Tetrises against the record player at its usual setting on the same pieces, luck out. Times are for one core of my machine, 16-bit build, averaged over 256 races or more, good to about 3%.

| Record network: kept, price | Time a move | Tetrises | Tetris rate | Topped out | Races |
|---|---:|---:|---:|---:|---:|
| No search | 0.017 ms | −1.897 ± 0.024 | 71.5% | 27.5% | 4,096 |
| .8, .1 | 0.036 | −0.751 ± 0.021 | 74.5% | 22.2% | 4,096 |
| .8, .01 | 0.116 | −0.271 ± 0.019 | 75.6% | 18.7% | 4,096 |
| .8, .001 | 0.43 | −0.082 ± 0.017 | 76.2% | 16.4% | 4,096 |
| **.8, .00028, the usual** | **0.80** | **0** | **76.5%** | **18.1%** | 8,192 |
| .95, .00028 | 1.50 | +0.052 ± 0.012 | 76.6% | 18.3% | 8,192 |
| .8, .00006 | 1.64 | +0.031 ± 0.007 | 76.5% | 18.6% | 8,192 |
| **.95, .0001** | **2.40** | **+0.095 ± 0.017** | 76.6% | 17.0% | 4,096 |
| .95, .00001 | 5.74 | +0.123 ± 0.025 | 76.7% | 17.7% | 2,048 |
| .95, .000003, 6 replies | 15.2 | +0.112 ± 0.033 | 76.6% | 18.4% | 1,024 |
| .98, .000001, 12 replies | 61.4 | +0.136 ± 0.033 | 76.7% | 17.4% | 1,024 |

- **The old record's time buys no clear gain.** The rule's own setting, .00006, gained 0.031, under the 0.05 it asked for. Looser pruning (.95) was 0.066 ± 0.017 ahead on blocks 0–15, the best of several, so it played fresh blocks 16–31: +0.038 ± 0.017, which fails the same mark. No reserved block was used.
- **Looser pruning beats a lower price at about the same time.** Where it pays is Turbo2's question: [more thinking on boards with holes](PLAN.md#more-thinking-on-boards-with-holes-fixed-24-december-0318-utc-before-any-positions-playouts).
- **2.4 ms is the shortest time that nothing slower beats by 0.05.** The slower rows have few races, so a further gain of up to about 0.1 at 61 ms isn't ruled out.
- **[Playing close calls out](#playing-close-calls-out-while-it-plays) isn't clearly better than plain search.** It gave +0.230 ± 0.055 at about 300 times the time. Plain search gives +0.136 ± 0.033 at 77 times. The gap, 0.09 ± 0.06, may be nothing. Plain search wasn't run at 300 times, so the two aren't compared at the same time.

**Small against large.** The 13,342-weight network [`said-2`](results/small-step/said-2.bin) against the record network's 51,898 weights, at equal time on my machine:

| Build | Small ahead | Level | Small behind |
|---|---:|---:|---:|
| 16-bit | +0.15 at 22 µs | **30 µs** | −0.15 at 40 µs, −0.18 at 80 µs |
| Ordinary | +0.19 at 30 µs, +0.11 at 40 µs | **49 µs** | −0.11 at 60 µs |

- Each lead is ± about 0.03, read from straight lines between settings, which puts the crossings within about 3 µs. The large network gains more from the faster build, so the small one leads over a narrower range on it.
- **[The +0.26 "at about 40 µs"](#teaching-the-small-network-a-stronger-search-helps-twice-as-much-as-playouts) is the same result on another clock.** That pair of settings gave +0.28 here, and takes 28 and 30 µs on my machine.
- **Neither build says where they cross in the app.** Both use AVX-512, which a browser doesn't have. That needs timing in a browser.
- **`five-pair-1`, taught for NES score, makes fewer Tetrises at every time** (−0.258 ± 0.019 at 0.80 ms) but tops out in 3.6% of races there, against 18.1%.
- The start of `said-2`, `xs2-tetris-4`, is behind `said-2` by 0.12 to 0.29 and never ahead of the record network from 17 µs up.

[Every setting](results/speed-curve/points.csv), [every race with its luck](results/speed-curve/races.csv.gz), [every timing](results/speed-curve/times.csv). Raced by [`speed_curve.sh`](tools/speed_curve.sh), read and drawn by [`speed_curve.py`](tools/speed_curve.py). Times: 16 races at each of 16 places in blocks 0–9, four programs at once, all settings mixed; the two longest are from their 1,024 scored races. A few races can be out by a factor of three, because the hard ones take most of the time.

### More thinking on boards with holes

**Keeping more replies on boards with holes gains 0.024 ± 0.008 Tetrises a race at equal time. That's probably real but too small: it misses both marks fixed beforehand, 0.03 and three standard errors.** 12,288 fresh races on blocks 300–347, luck out. So the record player's setting stays. The useful finding is why it gains: **the pruner throws away good replies on boards with holes.**

| Player | Boards with a hole: kept, price | Other boards | Time | Races | Lead, luck out | Plain | Tetris rate | Topped out |
|---|---|---|---:|---:|---:|---:|---:|---:|
| Record | 80%, .00028 | 80%, .00028 | 1 | 12,288 | | | 76.5% | 17.5% |
| A, equal time | 90%, .00028 | 80%, .0004 | 1.00 ± .01 | 12,288 | **+0.024 ± 0.008** | +0.020 ± 0.024 | 76.5% | 17.9% |
| B, more time | 98%, .00003 | 80%, .00028 | about 2.9 | 6,144 | **+0.063 ± 0.013** | +0.114 ± 0.036 | 76.6% | 17.6% |

The record player makes 24.40 ± 0.01 Tetrises a race there, luck out, 75.2% of the most NES points. A makes 24.43. B makes 24.47 on its half of the races, where the record player makes 24.40.

- **B passes both marks, but the holes aren't why.** [Keeping 95% on every board at .0001](#what-a-faster-player-buys-tetrises-against-time-a-move) takes about as long and gained 0.095 ± 0.017 on blocks 0–15. So with three times the time, saving it for boards with holes is no better than spending it everywhere. No reserved block was asked for.
- **Depth hardly pays.** On 6,000 positions with two or more holes, each changed choice judged by 1,024 playouts of 30 pieces, in Tetrises a race:

  | Price | Keeping 80% | Keeping 90% | Keeping 95% | Keeping 98% |
  |---|---:|---:|---:|---:|
  | .00028, the usual | 0 | +0.030 ± 0.008 | +0.025 ± 0.010 | +0.033 ± 0.010 |
  | .0001 | +0.010 ± 0.004 | | +0.036 ± 0.010 | +0.042 ± 0.011 |
  | .00003 | +0.009 ± 0.004 | | +0.039 ± 0.011 | +0.045 ± 0.011 |
  | .00001 | +0.016 ± 0.007 | | +0.047 ± 0.009 | |

- **Four pieces ahead** gains about 0.03 there for four to nine times the whole player's time, no more than keeping 90% for a few percent.
- **Playouts while playing** gain nothing at 8 to 32 a landing.
- **Holes were the best trigger tried.** Close calls, where the two best landings are within 3 points, are the worst: more search changes a quarter of them and gains nothing, since either landing is as good.
- **The offline gain held up only partly.** 0.045 ± 0.010 before paying and about 0.04 after was the best of many settings, and the race gave 0.024.
- **A pruner that knows these boards was the lasting fix we hoped for.** Another session retrained it, at the same cost. Its races are below.

**The retrained pruner leads by 0.025 ± 0.010 Tetrises a race, 2.5 standard errors. The mark fixed beforehand was three, so today's pruner stays.** [`tetris-only-1-by-losses-1`](models/pruner/tetris-only-1-by-losses-1-medium.net), keeping 71.7%, took the record player's place for the same 12,288 races:

| Player | Tetrises, luck out | Plain | Tetris rate | Most NES points | Topped out |
|---|---:|---:|---:|---:|---:|
| Record | 24.402 ± 0.009 | 24.39 | 76.5% | 75.2% | 17.5% |
| Retrained pruner | 24.427 ± 0.009 | 24.45 | 76.6% | 75.3% | 18.3% |

- **It takes the same time:** 1,684 µs a move for both on the same recorded boards, looking at 0.2% more boards.
- **Playouts said +0.035 ± 0.006,** and the race agrees within its error. So it's probably a little better, by about a tenth of a percent. No reserved block was asked for.

**Limits:** one network. The playouts end with that network's own value after 30 pieces, so they can't see what it misjudges for longer than that. Blocks 300–347 now count as looked at.

[Every race](results/holes/races.csv.gz) · [first look](results/holes/first-look.txt), [second look](results/holes/second-look.txt) and [races](results/holes/races.txt) as printed · made by [`holelook.sh`](tools/holelook.sh) and [`holes_race.sh`](tools/holes_race.sh) · [plan](PLAN.md#more-thinking-on-boards-with-holes-fixed-24-december-0318-utc-before-any-positions-playouts)


### Two small gains together: +0.034 Tetrises at 340 pieces in the record's time

**The record player with a newer pruner and more replies kept on boards with holes makes 0.034 ± 0.010 more Tetrises a race, luck out. That's 3.2 standard errors, past the mark of three fixed beforehand, but only just.** 12,288 fresh races on blocks 348–395, once.

**Confirmed, and now the best player at 340 pieces: +0.042 ± 0.007, 5.7 standard errors,** on 24,576 races a player on blocks 800–895, which nothing had used, read once ([below](#the-confirmation-on-24576-races)).

| Player | Tetrises, luck out | Plain | Tetris rate | Most NES points | Topped out |
|---|---:|---:|---:|---:|---:|
| Record | 24.405 ± 0.009 | 24.38 | 76.5% | 75.2% | 18.0% |
| Combined | 24.439 ± 0.009 | 24.50 | 76.7% | 75.5% | 17.6% |

- **What's changed:** the pruner is [`tetris-only-1-by-losses-3`](models/pruner/tetris-only-1-by-losses-3-medium.net), which loses half as much value offline as the record player's. With a hole on the board it keeps 83.4% of the odds at .00028, and otherwise 73.7% at .000425. The value network is the same. [`tools/together.env`](tools/together.env) has the settings.
- **It takes no more time:** 0.4% more networks a move in the races, and 3% less time there, a rough clock. The settings were made equal by timing before any race.
- **Alone, neither part passed:** [the holes split](#more-thinking-on-boards-with-holes) gained 0.024 ± 0.008 and an earlier version of the pruner 0.025 ± 0.010, on other races. As expected, they don't simply add.
- **Plain, the lead is 0.123 ± 0.031,** 0.090 ± 0.032 more than with luck out. The combined player was dealt better luck, by the judge's count. That gap is 2.8 of its own errors, more than chance usually gives, and I can't say why. The smaller figure is the one the rule uses.
- **The blocks vary more than they should.** By means of blocks the error is 0.014, not 0.010, which shuffled races reach once in a thousand. By that error the lead is 2.5 errors. One block, 383, leads by 0.34, and without it the rest give 0.027 ± 0.010. I replayed that block and got every race again, and the deals don't overlap. The [holes races](#more-thinking-on-boards-with-holes) don't show it. So it's probably chance, and a reason to confirm on many races.
- **By pieces left** there was nothing: other settings in each quarter of a race gained 0.005 ± 0.007 over one setting for the whole, on recorded positions.

[Every race](results/together/races.csv.gz) · [as printed](results/together/races.txt) · [the check by blocks](results/together/check.txt) · [how the settings were made](results/together/setting.txt) · by [`together.py`](tools/together.py) and [`holes_race.sh`](tools/holes_race.sh) · [plan](PLAN.md#the-two-small-gains-together-fixed-24-december-1027-utc-before-any-setting-timing-or-race-of-it)

#### The confirmation on 24,576 races

**The lead holds: 0.042 ± 0.007 Tetrises a race, luck out, where [the rule](PLAN.md#the-two-small-gains-together-fixed-24-december-1027-utc-before-any-setting-timing-or-race-of-it) asked for two standard errors.** This is the figure to quote. It isn't pooled with the first race's 0.034.

| Player | Tetrises, luck out | Plain | Tetris rate | Most NES points | Topped out |
|---|---:|---:|---:|---:|---:|
| Previous best | 24.400 ± 0.006 | 24.38 ± 0.02 | 76.5% | 75.1% | 18.1% |
| **Combined** | **24.442 ± 0.006** | 24.45 ± 0.02 | 76.6% | 75.3% | 17.7% |

- **The blocks behave this time.** The error is 0.0073 from races and 0.0070 from means of blocks. So the uneven blocks of the first race look like chance.
- **The same time a move:** 0.4% more time and 0.4% more networks than the previous best, in the races themselves. That's a rough clock, four races at once.
- **Plain, the lead is 0.077 ± 0.022,** again larger than with luck out. The combined player had slightly the better luck.
- **NES score** is 0.20 ± 0.06 points of the maximum higher. It tops out in 0.4 ± 0.3% fewer races, which isn't clear.
- **It's small:** one more Tetris in about 24 races.

[Every race](results/together/confirm-races.csv.gz) · [as printed](results/together/confirm.txt) · [by blocks](results/together/confirm-check.txt)

### SWIFT: the same play in a third less time

**Built with `-DSWIFT=1`, our searching players, labels, endless play and training come out exactly as before in 16% to 43% less time.** It's off by default and needs AVX-512, so it's for our own work, not the browser. [How to switch it on](README.md#build-and-run).

| What | Before | `SWIFT=1` | Less | `SWIFT=2`, 16 bits |
|---|---:|---:|---:|---:|
| 340-piece record player, a move | 1.66 ms | 1.09 ms | 34% | 0.82 ms |
| Playout labels, 300 positions | 11.6 s | 6.6 s | 43% | 5.4 s |
| Labels where networks disagree, 26 positions | 3.45 s | 2.44 s | 29% | 1.97 s |
| Close calls played out in a race, 16 playouts | 16.5 s | 11.5 s | 30% | not timed |
| Larger dial at 10,000 pieces, best 3 two ahead, a move | 0.79 ms | 0.50 ms | 36% | not timed |
| Larger dial, endless, usual search or none, a move | 54 µs | 37 µs | 31% | 27 µs |
| Endless training, larger network, one thread, 100 updates | 36.3 s | 29.3 s | 19% | not for training |
| The same on four threads, 150 updates | 17.4 s | 14.4 s | 17% | not for training |

- **Checked:** the same bytes out for everything in the first two columns: races, labels, boards, risky spells and trained weights. 1.4 million landings came out the same in the same order ([tests/swift.c](tests/swift.c)).
- **What changed:** landings are found with whole vectors of columns, in a quarter of the time ([landings.h](src/landings.h)). The pruner scores tucks only when a board has one. The hidden layer's weights are copied to where their rows start on cache lines, which alone saved about a fifth in endless play. Shares are fetched before they're needed, and 2,048 of each are kept, not 256.
- **Part of the gain is for everyone:** the pruner's weights now start on a cache line in every build, which takes 11% off the 340 player. And the labelling scripts now remember earlier values, as races do (`MEMO`), which takes 12 to 15% off labels.
- **Training gains least** because most of its time goes on the learning step, which this doesn't touch.
- **`SWIFT=2`, 16-bit numbers, passed [its test](PLAN.md#do-16-bit-numbers-cost-anything-fixed-23-december-2135-utc-before-any-scored-race-or-life).** The rules were fixed first.
  - **340 pieces:** +0.001 ± 0.006 Tetrises against the ordinary player over 8,192 races, luck out. It could have lost 0.02 and passed. 5,734 races came out identical. [Every race](results/swift/races.csv.gz).
  - **Lives at a 40% Tetris rate:** 1.09 times as long in Tetrises (0.95 to 1.25), the average of eight pairs of replay estimates. So a loss of more than about 5% is unlikely, and the gain is within luck. [Every estimate](results/swift/lives.csv).
  - **One thing to watch:** it topped out in 18.1% of the 340-piece races against 17.4%, +0.67 ± 0.29 points. That wasn't part of the rule and could be chance. It cost no Tetrises, and lives show no sign of it.
- Times are one core of an idle machine, except the four-thread row and the larger dial's row at 10,000 pieces, which had other jobs beside it.

### Training for Tetrises against training for NES score

**With search, the declared test shows no clear gain: networks trained for Tetrises only make 0.04 ± 0.04 more Tetrises a race than the same networks trained on for NES score. With the luck taken out it is +0.13 ± 0.01, ahead on both seeds. They give up 0.56 ± 0.11 points of max in NES score and top out in 14.7% of races, not 3.6%.** So in strong play the choice of goal matters little: about half a percent of the Tetrises.

Tetris-trained minus NES-trained, paired by race, ± race luck. Search at equal time, 4,096 races a network on blocks 0–15; without search, 8,192 on blocks 0–31:

| | Seed 1 | Seed 2 | Mean |
|---|---:|---:|---:|
| **Tetrises, search (main test)** | +0.084 ± 0.055 | −0.007 ± 0.056 | **+0.039 ± 0.039** |
| Tetrises, search, luck out | +0.150 ± 0.018 | +0.109 ± 0.019 | +0.130 ± 0.013 |
| NES score, search | −0.44 ± 0.15 | −0.68 ± 0.16 | −0.56 ± 0.11 |
| NES score, search, luck out | −0.25 ± 0.05 | −0.33 ± 0.06 | −0.29 ± 0.04 |
| Topped out, search, percentage points | +10.8 ± 0.6 | +11.5 ± 0.6 | +11.1 ± 0.4 |
| Tetrises, no search | +0.177 | +0.182 | +0.180 ± 0.035 |
| NES score, no search | −0.17 | −0.15 | −0.16 ± 0.10 |
| Topped out, no search, percentage points | | | +13.0 ± 0.4 |

| Network, with search | Tetrises | Luck out | NES score | Tetris rate | Topped out | with 20+ pieces left | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|---:|
| [NES-trained 1](models/taught/nes-score-1-48000-avg3000.bin) | 24.05 ± 0.05 | 23.99 ± 0.01 | 75.04% | 73.8% | 3.6% | 1.8% | +78 ± 55 |
| [Tetris-trained 1](models/taught/tetris-only-1-24000-avg3000.bin) | 24.14 ± 0.05 | 24.14 ± 0.01 | 74.60% | 75.5% | 14.4% | 2.7% | −1 ± 61 |
| [NES-trained 2](models/taught/nes-score-2-48000-avg3000.bin) | 24.04 ± 0.05 | 23.99 ± 0.01 | 75.01% | 73.8% | 3.5% | 1.6% | +58 ± 54 |
| [Tetris-trained 2](models/taught/tetris-only-2-24000-avg3000.bin) | 24.03 ± 0.05 | 24.10 ± 0.01 | 74.33% | 75.3% | 15.0% | 3.0% | −85 ± 64 |

- **The plain and luck-out figures sit further apart than usual.** The Tetris-trained side drew worse luck than its partner on the same pieces, by 111 ± 47 points, 2.4 standard errors. No player's own average is off by more than 1.4, every move was recorded, and the seven pieces came up evenly. The luck-out test was added after the plan, before the races were read. Races planned for the best of these with its own pruner and price table, on fresh blocks, will test it again.
- **The judge doesn't matter.** With Tetris-trained 1 as the judge, counting Tetrises only, the luck-out gain is +0.123 ± 0.013 (+0.138 ± 0.017 and +0.109 ± 0.018). It's the same races, so it says nothing more about the draw.
- **Most of the extra topping out is free.** It comes in the last 10 pieces, where a player paid only for Tetrises has nothing to lose. But about one race in a hundred more also ends with 20 or more pieces left, and that costs Tetrises.
- **Time was equal to within 2%:** in the races themselves the Tetris-trained took 1.018 times as long a move (1.037 and 1.000).
- The pruner and price table were fitted to NES scoring. Whether the Tetris-trained ones do better with their own isn't tested here.

[Every race with search](results/tetrises-or-nes/search.csv.gz), [without](results/tetrises-or-nes/no-search.csv.gz). The plan, as fixed beforehand:

Since 22 December at 21:58 UTC the number of Tetrises is the score, at Andrew's choice, and the NES rule's score is secondary. In strong play, does it matter which one a network trains for? **Plan and tests, fixed on 22 December before the training starts:**

- **Four runs.** Both [taught networks](#taught-by-the-two-5x-networks) go on from their last saved state for 24,000 more updates at .0001, each two ways: by NES score as before (40, 100, 300, 1200), and by Tetrises only (0, 0, 0, 1200, `-DTETRIS_ONLY=1`). The trainer, its settings, the starting state and the piece streams are the same. Judged: the average over the last 3,000 updates, with nothing picked on the way.
- **Each plays for what it trained for.** The Tetris-trained networks also choose landings by Tetrises only, in direct play and in search. Every race reports both measures, from [`src/race.c`](src/race.c).
- **Races:** without search on blocks 0–31 (8,192 a network), and with search at equal time on blocks 0–15 (4,096).
- **Main test:** Tetris-trained minus NES-trained, the mean of the two paired seeds, in Tetrises a race, with search. A difference counts at two standard errors of race luck with both seeds on the same side. The same without search is reported beside it. **Second:** the same pairs in NES score.
- **Search:** both sides use the record player's price table and pruner, which were fitted to NES scoring, so any bias is against the Tetris-trained ones. Prices are set from timing alone, before the races, so that the two sides take equal time: .00115 for the NES-trained and **.001 for the Tetris-trained**, fixed on 23 December at 01:41 UTC. At .00102 and .00096 the Tetris-trained took 0.975 ± 0.028 and 1.038 ± 0.031 times as long ([rounds](results/tetrises-or-nes/timing-2.csv)); at .00115 it was 0.893 ± 0.023. Afterwards, whether the Tetris-trained ones want a pruner or table of their own.
- **Luck, added on 23 December at 01:43 UTC,** with the search races under way and none of them read. The same difference is also given with [the luck of the pieces taken out](#taking-the-luck-out), judged by the usual network (`five-pair-1-24000-avg3000`, NES scoring) for both sides. The plain difference remains the declared test.
- **Limit:** two seeds, each from a network that had trained for NES score throughout. A null would mean that 24,000 updates of a changed goal make no difference from here, not that training for Tetrises from the start wouldn't.

### Round two of teaching: networks of our own strength

**Teaching from networks of our own strength brings nothing over training for longer, so it's closed.** Two new networks, taught by our four best and then trained by self-play, make 0.016 ± 0.013 more Tetrises a race than two controls that took the same core time, luck out. The [rule fixed beforehand](PLAN.md#round-two-of-teaching-can-networks-of-our-own-strength-teach-fixed-23-december-0420-utc-before-training) asked for 0.05. The plain difference is +0.081 ± 0.042, but the students drew the better luck.

**Longer self-play isn't shown to bring anything either.** The controls had 36,920 more updates than Tetris-trained 1 and lead it by 0.012 ± 0.015.

Search, 340 pieces (34 Tetrises at most), 4,096 paired races each on blocks 16–31, ± race luck. All play for Tetrises only at price .001:

| Network | Tetrises | Luck out | NES score | Tetris rate | Topped out | with 20+ pieces left | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|---:|
| [Student, seed 3](models/taught/mixed-teacher-3-24000-avg3000.bin) | 24.21 ± 0.05 | 24.19 ± 0.01 | 74.78% | 75.8% | 17.1% | 2.7% | +26 ± 61 |
| [Student, seed 4](models/taught/mixed-teacher-4-24000-avg3000.bin) | 24.16 ± 0.05 | 24.19 ± 0.01 | 74.64% | 75.6% | 18.1% | 2.9% | −40 ± 62 |
| [Control 1](models/taught/tetris-only-1-60920-avg3000.bin), Tetris-trained 1 carried on | 24.08 ± 0.05 | 24.19 ± 0.01 | 74.43% | 75.6% | 15.9% | 3.2% | −137 ± 64 |
| [Control 2](models/taught/tetris-only-2-60920-avg3000.bin), Tetris-trained 2 carried on | 24.12 ± 0.05 | 24.16 ± 0.01 | 74.54% | 75.6% | 14.0% | 3.2% | −43 ± 64 |
| [Tetris-trained 1](models/taught/tetris-only-1-24000-avg3000.bin) | 24.13 ± 0.05 | 24.16 ± 0.01 | 74.59% | 75.5% | 14.8% | 2.7% | −37 ± 60 |

| Paired by race | Tetrises, luck out | Tetrises, plain | NES score, luck out | NES score, plain |
|---|---:|---:|---:|---:|
| **Students less controls (main test)** | **+0.016 ± 0.013** | +0.081 ± 0.042 | +0.03 ± 0.04 | +0.23 ± 0.12 |
| Student 3 less controls | +0.015 ± 0.016 | +0.108 ± 0.050 | +0.02 ± 0.05 | +0.30 ± 0.14 |
| Student 4 less controls | +0.017 ± 0.016 | +0.055 ± 0.052 | +0.04 ± 0.05 | +0.16 ± 0.14 |
| Controls less Tetris-trained 1 | +0.012 ± 0.015 | −0.030 ± 0.049 | +0.02 ± 0.05 | −0.11 ± 0.14 |
| Students less Tetris-trained 1 | +0.028 ± 0.016 | +0.051 ± 0.050 | +0.05 ± 0.05 | +0.12 ± 0.14 |

- **All five are within 0.03 Tetrises of each other, luck out,** by two quite different routes. With this search, more self-play of this kind looks used up at this size. [Learning what happens 3 to 30 pieces later](#teaching-the-network-what-happens-3-to-30-pieces-later) did move the same network, by about 0.09.
- **Teaching does work as a short cut.** From random weights, the students were level with Tetris-trained 1 after 1.8 hours of fitting and 4.1 of self-play on one core each. That leaves out what the four teachers cost.
- **Why plain and luck-out differ:** the students drew 83 ± 52 points more luck than the controls. Control 1's own average luck is 2.1 standard errors below even, the largest of the five.
- **The match in core time:** students and controls trained side by side, a core each. While the students were fitted and played themselves, the controls did 36,920 updates, so they're judged there. This was [written down](PLAN.md) before any race.
- **Time a move was level:** students took 0.997 times as long on total time, 1.021 ± 0.016 averaged by set. The first 24 sets gave 1.037 ± 0.027, too noisy to settle the 3% rule, so 168 more were timed before any score was read ([first](results/teaching-round-two/timing-1.csv), [all the rest](results/teaching-round-two/timing-2.csv)). In the races themselves it was 0.995.
- **Limits:** two seeds a side, and the ± leaves out the spread between seeds. The pruner and price table were fitted to NES scoring. Tetris-trained 2, where control 2 started, wasn't raced here, so what longer training brought that seed isn't known.

[Every race and its luck](results/teaching-round-two/races.csv.gz).

### A searching finish for the record network

**Self-play that searches beats ordinary self-play again, by 0.059 ± 0.019 Tetrises a race with the luck out, but it doesn't beat the best network: +0.023 ± 0.023 against Tetris-trained 1.** So it's not a new record. Both kinds carry on [taught seed 1](#taught-by-the-two-5x-networks) for 12,000 updates, paid for Tetrises only, on two sets of pieces.

Search, 340 pieces (34 Tetrises at most), blocks 0–7, 2,048 races each, ± race luck:

| Network | Tetrises | Luck out | NES score | Topped out | with 20+ pieces left | Average luck, points |
|---|---:|---:|---:|---:|---:|---:|
| Taught seed 1, the start | 23.98 ± 0.07 | 23.95 ± 0.02 | 30,529 | 3.7% | 1.8% | +31 ± 80 |
| [Searching, pieces 601](models/taught/finish-searching-601-12000-avg3000.bin) | 24.06 ± 0.07 | 24.12 ± 0.02 | 30,378 | 13.7% | 2.5% | −81 ± 88 |
| [Searching, pieces 602](models/taught/finish-searching-602-12000-avg3000.bin) | 24.15 ± 0.08 | 24.17 ± 0.02 | 30,458 | 15.7% | 3.2% | −26 ± 91 |
| [Ordinary, pieces 601](models/taught/finish-ordinary-601-12000-avg3000.bin) | 23.99 ± 0.08 | 24.07 ± 0.02 | 30,295 | 14.1% | 2.9% | −97 ± 89 |
| [Ordinary, pieces 602](models/taught/finish-ordinary-602-12000-avg3000.bin) | 24.14 ± 0.07 | 24.10 ± 0.02 | 30,468 | 13.6% | 2.3% | +52 ± 86 |
| [Tetris-trained 1](models/taught/tetris-only-1-24000-avg3000.bin), 24,000 updates | 24.03 ± 0.08 | 24.12 ± 0.02 | 30,327 | 14.5% | 2.6% | −115 ± 90 |

Paired by race, the mean of the two sets of pieces:

| | Luck out | Plain | NES score |
|---|---:|---:|---:|
| **Searching less ordinary (main test)** | **+0.059 ± 0.019** | +0.035 ± 0.057 | +37 ± 65 |
| Searching less taught seed 1 | +0.192 ± 0.024 | +0.124 ± 0.068 | −111 ± 77 |
| Searching less Tetris-trained 1 | +0.023 ± 0.023 | +0.073 ± 0.074 | +91 ± 84 |
| Ordinary less taught seed 1 | +0.133 ± 0.023 | +0.089 ± 0.068 | −148 ± 77 |

- **Most of the gain over the start comes from the pay, not the search.** Ordinary training for Tetrises gives 0.133 of the 0.192.
- **Both sets of pieces agree** on searching against ordinary: +0.048 ± 0.026 and +0.071 ± 0.028. An [earlier pair](#self-play-that-learns-the-searching-players-values), from another network and paid by NES score, gave +0.086 ± 0.018.
- **It isn't shown at equal computing.** A searching update took about 1.9 times as long, so these runs took about as long as Tetris-trained 1's 24,000 ordinary updates would, and came out level with it.
- **It rose early and then little.** At 4,000 updates the searching runs were already 0.167 ± 0.023 ahead of the start, at a price of .001.
- **It stops here.** The plan needed a clear lead over all three before racing blocks 8–15, and the lead over Tetris-trained 1 is one standard error. Searching 602 alone is +0.049 ± 0.027 ahead, but it's the better of two.
- **Limits:** one starting network and two sets of pieces, so the ± covers race luck and not how much such runs vary. Tetris-trained 1's races are [stored ones](#training-for-tetrises-against-training-for-nes-score) and use about 6% more network evaluations a move, which counts slightly against the searching runs.
- **Equal search was set by counting network evaluations.** In the races a move took 950 for the start, 981 for the searching runs and 970 for the ordinary ones. Timing was too noisy, and [the change](PLAN.md) was made before any of these scores was read.

Build: the ordinary trainer with `-DEXPECT=1 -DTETRIS_ONLY=1`, and for searching also `-DLOOK=3 -DLOOKPLAY=1 -DLOOKMASS=.9f`. Rate .0001, 3,000-update averages. Races: `-DTETRIS_ONLY=1`, price .00106 for searching and .00102 for ordinary, otherwise the record search; the start plays by NES score at .00115. [Every race](results/searching-finish/races.csv.gz), with the look at 4,000 updates.

### Twice as long, and an average for a finish

**Going on to 54,000 updates adds about a point of max, and a running average beats the decayed finish at both lengths, on both seeds.** The one-phase recipe at a constant 0.0005, two seeds, one core each. Greedy 340-piece races, blocks 0–31, 8,192 a network, % of max. Race luck is about ±0.12 on each score.

| Updates | Core-hours | Network | 1717972484, left well | 2469936583, right well |
|---:|---:|---|---:|---:|
| 27,800 | 5.0 | last network, no finish | 65.55 | 67.04 |
| 27,800 | 5.1 | decayed (26,800 + 1,000) | 65.66 | 67.68 |
| 27,800 | 5.0 | average over 300 updates | 66.39 | 68.13 |
| 27,800 | 5.0 | average over 1,000 | [66.43](models/onephase-1717972484-27800-avg1000.bin) | [68.03](models/onephase-2469936583-27800-avg1000.bin) |
| 27,800 | 5.0 | average over 3,000 | 66.42 | 68.11 |
| 54,000 | 9.5 | decayed (53,000 + 1,000) | 66.35 | 68.38 |
| 54,000 | 9.5 | average over 300 | 67.08 | 68.76 |
| 54,000 | 9.5 | average over 1,000 | [67.20](models/onephase-1717972484-54000-avg1000.bin) | [69.01](models/onephase-2469936583-54000-avg1000.bin) (28,156) |
| 54,000 | 9.5 | average over 3,000 | [67.40](models/onephase-1717972484-54000-avg3000.bin) | [69.17](models/onephase-2469936583-54000-avg3000.bin) (28,220) |

Paired by race, mean of the two seeds, ± race luck:

- **Average against decayed finish, equal updates.** The comparison named before any score was the 3,000-update average at 54,000: +0.92 ± 0.10. The 1,000-update one leads by 0.56 ± 0.10 at 27,800 and 0.74 ± 0.09 at 54,000.
- **Twice the training:** +0.88 ± 0.11 for the 1,000-update average, +1.02 ± 0.09 for the 3,000. The networks were still improving.
- **The averaging length hardly matters.** At 27,800 the three are within 0.1 of each other. At 54,000 the longest is ahead by 0.18 over the 1,000 one, too little to call on two seeds.
- **The seeds stay 1.5 to 2.0 apart** in every row. The [well side](#a-right-well-causes-a-higher-score) probably explains part of it.
- **How.** An average moves towards the playing network every 40 updates and is never used for play or training. These began from the network at 22,800 updates, so at 27,800 the longest still had 19% of its weight there.
- Development races only. Updates took 0.63 s on average over the 54,000, and machine speeds vary, so compare updates rather than hours with other runs.

**Seed 2469936583 wasn't lucky.** Two new seeds, trained the same way to 27,800 updates, match it, without search and at the record search settings. Both chose a right well by themselves, so no steering was needed.

| Seed, all right well | 8,200, average over 1,000 | 27,800, average over 1,000 | 27,800, average over 3,000 |
|---|---:|---:|---:|
| 2469936583 | | 68.03 ± 0.11 (27,754) | 68.11 |
| 2501002904 | 65.50 | [68.18 ± 0.14](models/onephase-2501002904-27800-avg1000.bin) (27,818) | 68.09 |
| 1275129357 | 66.18 | [68.40 ± 0.12](models/onephase-1275129357-27800-avg1000.bin) (27,909) | 68.10 |

- With the 1,000-update average the two new ones lead it by 0.15 ± 0.13 and 0.38 ± 0.13. With the 3,000 they are level. That average began at 22,800 updates for 2469936583 and at the start for the others.
- The three right-well seeds are within 0.4 of each other, and 1.6 to 2.0 above the only left-well one, 1717972484 (66.43). That is more than the 0.91 measured by mirroring at 8,200 updates, but one left-well seed can't say why.
- In Tetrises, without search: 21.33, 21.42 and 21.48 of 34, in the table's order. The table shows % of max NES score.
- **With search at .001, three ahead,** the settings of the 340-piece player confirmed on 22 December, on development blocks 0–7 (2,048 races each, the same pieces):

| Seed, average over 1,000 at 27,800 | Tetrises of 34 | Minus 2469936583 | NES score | Topped out |
|---|---:|---:|---:|---:|
| 2469936583 | 23.75 (69.8%) | | 30,306 (74.28%) | 3.5% |
| 2501002904 | 23.69 (69.7%) | −0.06 ± 0.08 | 30,214 (74.05%) | 5.0% |
| 1275129357 | 23.70 (69.7%) | −0.04 ± 0.08 | 30,238 (74.11%) | 5.8% |

- So the one-phase recipe reached that player's level on all three seeds that kept a right well, in 4.4 to 5 core-hours each. ± is race luck. Pruner and effort table are the ones that player borrows.
- [Races without search](results/averages/new-seeds-races.csv.gz), [with it](results/averages/new-seeds-record-search.csv.gz).

**A falling rate over the same 54,000 updates ends up level with the constant rate's average, when both keep the same well.** The rate follows a cosine from 0.0005 to 0.00002. Same seeds and races, 9.5 core-hours each. Both falling runs keep a right well.

| Updates | Network | Constant, 1717972484 (left) | Falling, 1717972484 (right) | Constant, 2469936583 (right) | Falling, 2469936583 (right) |
|---:|---|---:|---:|---:|---:|
| 27,800 | average over 1,000 | 66.43 | 68.16 | 68.03 | 68.56 |
| 54,000 | own finish: decayed, or last | 66.35 | [68.80](models/onephase-falling-1717972484-54000.bin) | 68.38 | [69.00](models/onephase-falling-2469936583-54000.bin) |
| 54,000 | average over 300 | 67.08 | 68.90 | 68.76 | 69.14 |
| 54,000 | average over 1,000 | 67.20 | [68.86](models/onephase-falling-1717972484-54000-avg1000.bin) | 69.01 | [69.21](models/onephase-falling-2469936583-54000-avg1000.bin) (28,237) |
| 54,000 | average over 3,000 | 67.40 | [68.81](models/onephase-falling-1717972484-54000-avg3000.bin) | 69.17 | [69.25](models/onephase-falling-2469936583-54000-avg3000.bin) (28,256) |

![Finishes at 54,000 updates](results/averages/falling-54000-v1.png)

- **The one fair pair is 2469936583**, right-welled both ways. Falling minus constant there: +0.20 ± 0.11 with the 1,000-update averages, +0.09 ± 0.17 with the 3,000. On the other seed falling leads by 1.67 ± 0.12 and 1.40 ± 0.12, but it also has the better well side, worth about 0.91.
- **With a falling rate, averaging adds little at the end:** +0.14 ± 0.10 over the last network, mean of two seeds. The low rate has already done that job. Part-way, at 27,800, it still adds 1.00 ± 0.10.
- **Against a decayed finish, falling is ahead even on the fair pair,** by 0.62 ± 0.18. So 1,000 updates of decay is the weakest of the three finishes at this length.
- **Which to use:** the constant rate with an average, because it can be stopped or continued at any point. A falling run has to know its length beforehand.

[Scores](results/averages/summary.csv), [constant races](results/averages/races.csv), [falling races](results/averages/falling-races.csv.gz).

### Why does the gain disappear with search? Not because of borrowed parts

**Neither the borrowed pruner nor the borrowed price table is what takes the gain away.** With a table fitted to each network the improved one still doesn't lead (−0.13 ± 0.21 points of max), and the pruner fits both networks equally well. Much of the lead has already gone one piece ahead with nothing borrowed. I stopped the last setting, two ahead with nothing borrowed, before it had enough games to say anything.

| Setting | Record network | First copy's lead | Second copy's lead |
|---|---:|---:|---:|
| no search | 67.9% | +1.22 ± 0.27 | +0.90 ± 0.28 |
| 1. best 3, one ahead, no pruner or table | 72.4% | +0.54 ± 0.22 | +0.02 ± 0.23 |
| the record setting | 74.3% | −0.06 ± 0.22 | −0.07 ± 0.21 |
| 2. the record setting, own tables | 74.3% | −0.13 ± 0.21 | |

- **Setting 2 against the record setting:** the first copy's lead changes by −0.06 ± 0.24, so a gain of more than about 0.4 from refitting is unlikely.
- **The two networks' tables are nearly the same.** How far a deeper look moves their values differs by a few percent in most bands. So search sees about as much to correct in one as in the other.
- **What each choice costs, by the network's own two-ahead values,** on about 28,000 positions each: the instant choice loses 5.03 ± 0.17 points a move for the record network and 4.82 ± 0.14 for the copy. Over a race that is 0.18 ± 0.18 points of max, far less than the lead of about 1.2 without search. So this doesn't show where the greedy gain comes from. A network can't see its own blind spots this way.
- Tops out, in % of races, record network and first copy: 13.2 and 10.7 without search, 7.5 and 7.0 one ahead, 3.5 and 4.4 at the record setting, 4.6 and 5.1 with own tables.
- The pruner check covers one reply deep. [Every race](results/tune/borrowed-parts-races.csv).

**The plan.** Three improved networks lead the record player by about 1 point of max without search and by nothing measurable with it: the 5x networks, the 54,000-update network, and [the copies above](#continuing-the-record-network-at-a-lower-rate). Each uses a pruner or a price table that wasn't fitted to it. Written at 17:12 UTC on 22 December, before any of these races.

The first copy (pieces a, 39,800 updates, 3,000-update average) against the record network, blocks 0–7, 2,048 paired races a setting:

1. Best 3, one piece ahead, no pruner and no table (`SEARCH=3 REPLIES=0`). The second copy plays this too.
2. The record setting with a table refitted to each network (`tools/adaptive.py`, `tools/adaptive3.py`), price .001 for both.
3. Best 3, two pieces ahead with the best reply, no pruner and no table (`SEARCH=3 REPLIES=1`).

**Readout:** the lead at each setting minus the lead at the record setting, paired by race. Borrowed parts are the likely limit if the lead comes back in 2 or 3 by more than twice its error. If it is gone in 1 or 3 as well, they aren't, since those settings borrow nothing. Setting 1 also searches less, so a lead there alone says nothing about parts.

**Pruner, checked first:** on 60,000 held-out boards from each network's own games it loses 4.92% of the record network's best replies and 4.93% of the copy's. So it suits both equally well.

### The gain from longer training shrinks as search looks further

**The first piece of search takes away about half of what longer training gained, and the record setting leaves no measurable gain.** The network at 54,000 updates (its 3,000-update average) against the record player's network, the same run at 27,800. 340 pieces, blocks 0–7, 2,048 paired races a setting, in % of max. Both use the same borrowed right-well pruner and run 1's price tables.

| Search | Record network | At 54,000 | Gain | Topped out, record / 54,000 | ms a move † |
|---|---:|---:|---:|---:|---:|
| None | 67.89 | 69.07 | +1.18 ± 0.30 | 13.2% / 12.3% | |
| Best 3, one piece ahead | 72.35 | 72.95 | +0.60 ± 0.23 | 7.4% / 7.0% | 0.2 |
| Adaptive .01, two ahead | 73.24 | 73.74 | +0.50 ± 0.22 | 5.5% / 5.4% | 0.8 |
| Adaptive .002, two ahead | 73.83 | 74.32 | +0.49 ± 0.21 | 4.7% / 4.6% | 1.5 |
| Adaptive .001, three ahead (record) | 74.28 | 74.48 | +0.20 ± 0.21 | 3.5% / 4.9% | 3.7 |

† With all four cores busy. About twice the times on an idle machine.

- **From no search to the record setting the gain falls by 0.98 ± 0.36,** paired by race. The steps in between are too small to tell apart at this many races: one piece ahead takes 0.58 ± 0.38 of it.
- **It fits search correcting the same mistakes that longer training does,** and [comparing choices](#search-and-longer-training-fix-the-same-mistakes) shows that directly. Whether the borrowed parts play any role is [tested separately](#why-does-the-gain-disappear-with-search-are-borrowed-parts-the-limit-running).
- **At two ahead, the longer training is worth about as much as doubling the time:** +0.49 at .002, where going from .01 to .002 gives the record network +0.59.
- **Topping out isn't where it goes.** At the record setting the 54,000 network tops out more often, but 77 of its 101 deaths are in the last 40 pieces (38 of 71 for the record), when little is left to lose. Races only it loses cost 0.57 ± 0.10, and races only the record network loses give back 0.55 ± 0.11. Where neither tops out, the gain is +0.20 ± 0.15 of the total, against +0.64 ± 0.17 without search.
- **The 1,000-update average says the same** at the record setting: 74.49 ± 0.18, +0.21 ± 0.21. No confirmation is planned for either.

[Every race](results/longer-training-with-search.csv).

#### At faster settings, longer training is worth having

**From about 50 to 900 µs a move, the 54,000-update network leads the record network by 0.6 points at the same settings, and the student by 0.6 to 1.3 at equal time.** At about 780 µs it already matches the record player, which takes 1,800. Development races, blocks 0–7, 2,048 a setting, so this isn't confirmed.

| Search | µs a move, idle † | % of max | Topped out | Over the record network, same setting | Over the student at equal time ‡ |
|---|---:|---:|---:|---:|---:|
| None | 48 | 69.07 ± 0.23 | 12.3% | +1.18 ± 0.30 | +1.04 ± 0.27 |
| .1, two ahead | 115 | 72.64 ± 0.18 | 6.2% | +0.88 ± 0.22 | +1.25 ± 0.20 |
| Best 3, one ahead | 146 | 72.95 ± 0.19 | 7.0% | +0.60 ± 0.23 | +1.27 ± 0.22 |
| .02, two ahead | 331 | 73.47 ± 0.17 | 6.1% | +0.74 ± 0.22 | +0.73 ± 0.21 |
| .01, two ahead | 467 | 73.74 ± 0.18 | 5.4% | +0.50 ± 0.22 | +0.64 ± 0.20 |
| .004, two ahead | 778 | 74.27 ± 0.17 | 4.5% | +0.56 ± 0.21 | +0.90 ± 0.19 |
| .002, two ahead | 899 | 74.32 ± 0.18 | 4.6% | +0.49 ± 0.21 | +0.92 ± 0.19 |

† Estimated: the student's idle time at the same setting, times the ratio from 16 rounds of alternating turns beside it on a busy machine. The ratios are good to about 7%.
‡ The student's scores at its own settings, interpolated in log time, paired by race. With 10% more time counted against the longer network, every lead stays above two standard errors, the smallest being +0.53 ± 0.25.

- **Mean lead over the record network** at five adaptive two-ahead prices (.1, .03, .02, .01, .004): +0.60 ± 0.12, paired by race. At .03 alone it is +0.31 ± 0.24.
- **Against the record player at its own .001, three ahead:** −0.01 ± 0.21 at .004 and +0.04 ± 0.21 at .002.
- **A table of its own saves time and costs score, so it's no better overall.** With run 1's table it spends 1.3 to 1.7 times as long as the student does with its own at the same price. With [a table fitted to it](models/adaptive/onephase-2469936583-54000-avg3000-two-ahead.txt) that falls to 1.05 to 1.12:

| Price | µs a move, own table † | % of max | Over run 1's table, same price | Over run 1's table, equal time |
|---:|---:|---:|---:|---:|
| .1 | 94 | 72.15 ± 0.21 | −0.49 ± 0.17 | none as fast |
| .03 | 161 | 72.58 ± 0.20 | −0.39 ± 0.18 | −0.21 ± 0.17 |
| .02 | 217 | 73.06 ± 0.19 | −0.40 ± 0.17 | +0.13 ± 0.12 |
| .01 | 342 | 73.34 ± 0.19 | −0.40 ± 0.18 | −0.14 ± 0.19 |
| .004 | 559 | 74.16 ± 0.17 | −0.11 ± 0.11 | +0.30 ± 0.13 |
| .002 | 726 | 74.23 ± 0.18 | −0.08 ± 0.09 | +0.05 ± 0.11 |

- Turns timed: [first](results/timing/longer-training-fast.csv), and [with its own table](results/timing/longer-training-own-table.csv), 12 rounds, which put run 1's table at .01 and .002 9% slower than above and .004 the same. The races are in the same file as above.

#### Search and longer training fix the same mistakes

**All of the gain from longer training comes on moves where search already makes the same correction.** The same two networks each chose a landing on 33,555 boards from their own searching games (400 races, .002 two ahead). Every landing either picked was then valued by a judge related to neither: the average of the [two 5x networks](#five-times-the-arithmetic-from-random-weights), looking three pieces ahead and keeping replies to 95%. There is no luck of the pieces, but it all rests on the judge. Values are % of the maximum score if every move were like these, ± over races.

| Search | Choices differ | Longer training's gain | Record network loses † | At 54,000 loses † |
|---|---:|---:|---:|---:|
| None | 7.1% | +0.80 ± 0.11 | 5.41 | 4.61 |
| Best 3, one ahead | 5.2% | +0.35 ± 0.08 | 2.01 | 1.67 |
| .01, two ahead | 4.2% | +0.32 ± 0.05 | 1.18 | 0.86 |
| .002, two ahead | 3.8% | +0.21 ± 0.06 | 0.76 | 0.55 |
| .001, three ahead | 3.4% | +0.12 ± 0.05 | 0.52 | 0.40 |

† Against the best landing any of the ten players picked, by the judge.

Where longer training changed the choice without search, the record network's own search at the record setting:

| It | Share of the changes | Longer training gained |
|---|---:|---:|
| makes the same change | 46% | +1.63 ± 0.09 |
| keeps the old choice | 42% | −0.89 ± 0.06 |
| picks a third landing | 12% | +0.06 ± 0.03 |

- **Search fixes three times as much.** It changes 13.1% of the record network's moves, worth +4.89 ± 0.15. Longer training makes a quarter of those same changes without search, worth 1.63.
- **The fall matches the races** [above](#the-gain-from-longer-training-shrinks-as-search-looks-further) at every setting: 0.80, 0.35, 0.32, 0.21, 0.12 here and 1.18, 0.60, 0.50, 0.49, 0.20 there.
- **A small gain is left at the record setting,** +0.12 ± 0.05. That would take about 25,000 paired races to see at two standard errors.
- **What limits a searching player is what its values get wrong beyond the search.** Greedy scores mostly measure mistakes that search removes.
- **How good is the judge?** Against [playouts](#how-much-is-left-to-gain-at-340-pieces) of 1,183 rival landings, turned round to put the well on its side, its gaps correlate at 0.49 with 30-piece playouts, more than the record network's own three-ahead values do (0.39). The playouts show about 0.8 of the gap it gives. The playouts themselves are noisy. It has the same shape of input as the two networks and may share their blind spots, so mistakes all of them make don't show here.
- "Makes the same change" picks out changes two players agree on, which are the better ones on average. The table by setting has no such selection.

[Every position](results/agree), [`src/agree.c`](src/agree.c), [`tools/agree.py`](tools/agree.py).

**Can the judge screen new networks? Not when the training itself has changed. It ordered ordinary longer training correctly, but missed a loss of 0.67 points in networks taught by search. Networks from other seeds or with a left well look about 1.1 points worse than they are.** The same 33,555 boards, against the record player at .001. Left-well networks saw boards and pieces turned round, chose with their usual pruner, and had their landings turned back.

| Player | Search | Judged | In races § |
|---|---|---:|---:|
| 54,000 updates, 1,000-update average | .001 | +0.17 ± 0.05 | +0.21 ± 0.21 |
| 54,000 updates, 3,000-update average | .001 | +0.12 ± 0.05 | +0.20 ± 0.21 |
| | .002 | −0.03 ± 0.05 | +0.04 ± 0.21 |
| | .01 | −0.34 ± 0.06 | −0.54 |
| Record network | .002 | −0.24 ± 0.03 | −0.45 |
| | .01 | −0.66 ± 0.06 | −1.04 |
| | none | −4.89 ± 0.15 | −6.39 |
| *Left wells:* fitted average, seed 1 | .001 | −1.48 ± 0.14 | −0.31 ± 0.22 |
| fitted average, seed 2 | .001 | −1.72 ± 0.14 | −0.57 ± 0.23 |
| student | .001 | −1.80 ± 0.14 | −0.53 (reserved blocks), −0.74 |
| 642556484 at 27,800 | .001 | −2.42 ± 0.16 | −0.71 (reserved blocks), −1.18 |
| student | .004 | −2.16 ± 0.14 | −1.23 (reserved blocks) |
| 27K network | .004 | −2.85 ± 0.15 | −1.70 (reserved blocks) |

§ Blocks 0–7 unless marked. Without a ± it is a difference of two published scores.

- **The order is right in each group,** as far as races can tell. In the record network's family the judge gives about three quarters of the gap that races do.
- **Never compare across the groups.** The student is 1.80 behind by the judge and 0.5 to 0.7 in races. The cause isn't known: the boards come from the record network's family, the left-well players see them turned round, and both networks in the judge keep a right well.
- **Never judge a network taught by the judge,** or a 5x network with it. It would look too good.
- **It got a changed way of training wrong.** Turbo12 continued the record network for 6,000 updates in three ways, on two sets of pieces each. Without search, over blocks 0–31 (8,192 paired races, 1,000-update averages, [every race](results/self-search.csv.gz)):

  | Compared | Races | Judged |
  |---|---:|---:|
  | taught by targets one piece deeper, against ordinary training | −0.10 ± 0.14, −0.33 ± 0.14 | −0.09 ± 0.12, −0.02 ± 0.11 |
  | the same, and playing by that search, against ordinary training | −0.38 ± 0.15, −0.95 ± 0.15 | +0.01 ± 0.11, +0.22 ± 0.13 |
  | ordinary training, against the start | +0.52 ± 0.15, +0.75 ± 0.15 | +0.17 ± 0.09, −0.04 ± 0.10 |

  The networks that played by search lose 0.67 ± 0.10 in races, and the judge has them 0.11 ± 0.10 ahead. They top out in 15.3% of races against 12.5% and 13.0%. Two possible reasons, not separated: the judge looks only three pieces ahead, so it can favour whatever agrees with a short search; and its boards come from the record network's games, so it never sees the boards these networks lead themselves into. [Judgements](results/agree/judged-self-search.txt.gz).
- **At 12,000 updates it missed most of the same loss again.** This time its marks were saved before any race score was seen. Without search, both sets of pieces together, 3,000-update averages: networks taught by targets one piece deeper are −0.29 ± 0.10 in races and −0.12 ± 0.07 by the judge; those that also play by that search are −0.67 ± 0.10 and −0.10 ± 0.08. Every sign is right this time, but it puts the two ways level where races have them 0.38 apart. [Judgements](results/agree/judged-self-search-39800.txt.gz).
- So neither a good nor a bad mark from it settles anything about a new recipe: race those, with search. It's still useful for asking where two networks differ. [Every player](results/agree/known-players.csv).

### Targets that reach further don't help with search

**Training targets that reach 14 or 22 pieces ahead instead of about 5 don't make a better network with search: −0.23 ± 0.11 and −0.32 ± 0.13 points of max against the usual ones.** The idea was that search already fixes the mistakes that show up soon, so targets might do more good by reaching the ones that show up later.

Four continuations of the record network (seed 2469936583 at 27,800 updates) at rate .0001 for 6 million more decisions, all scored on their 3,000-update averages. The controls are the [two ordinary continuations](#continuing-the-record-network-at-a-lower-rate) after the same number of decisions. With search: the record settings (.001, three ahead), blocks 0–15, 4,096 paired races. Without: blocks 0–31, 8,192. ± is race luck only.

| Network | Decisions an update | `TRACE` | Average reach, pieces † | With search, % of max | Over the controls | Topped out | No search, over the controls |
|---|---:|---:|---:|---:|---:|---:|---:|
| Record network, not continued | | | | 74.27 | −0.02 ± 0.13 | 3.8% | −0.54 ± 0.13 |
| Controls, mean of two | 1,000 | .875 | 4.9 | 74.29 | | 4.3% | |
| Longer update only | 4,000 | .875 | 7.1 | 74.27 | −0.02 ± 0.13 | 4.2% | −0.06 ± 0.12 |
| Pieces a | 4,000 | .95 | 14.1 | 74.06 | −0.23 ± 0.13 | 5.4% | −0.12 ± 0.12 |
| Pieces b | 4,000 | .95 | 14.1 | 74.07 | −0.22 ± 0.14 | 4.7% | −0.26 ± 0.12 |
| *both .95 runs* | | | | | **−0.23 ± 0.11** | | −0.19 ± 0.10 |
| Pieces a | 4,000 | .98 | 21.8 | 73.97 | **−0.32 ± 0.13** | 4.9% | −0.76 ± 0.13 |

† The trace also stops at the update's edge, after about 16 decisions of a board at 1,000 an update and 62 at 4,000. So the usual targets reach about 5 pieces on average, not the 8 that .875 suggests.

- **The gain hoped for, 0.3 with search, is very unlikely** at either reach. Whether .95 truly loses a little isn't settled: both runs come out behind, but by only twice the race luck.
- **.98 loses clearly without search,** and probably with it. It's one run. Noise is one possible reason: a longer trace adds up the luck of more pieces, and no arm tried a lower rate or bigger steps to make up for it. That wasn't tested.
- **The longer update by itself changes nothing measurable,** so the difference is the reach.
- **The first 2,048 races misled.** They put .95 at −0.44 and .98 at −0.17; the next 2,048 gave −0.01 and −0.47. The script fixed all 4,096 as the deciding races before any were scored.
- **Playing on for 30 pieces agrees.** On Turbo8's [test set](results/testset), 187,188 boards, the choices made with search (.001, three ahead) are worth −0.11 ± 0.03 at .95 and −0.27 ± 0.05 at .98 against the longer update only, in points of max. If the longer reach paid off later, the gap would close between 10 pieces on and 30. It doesn't: it changes by −0.03 ± 0.03 for both. This is support, not proof: the set's boards all come from the record network's games, and without search it missed a known loss in other networks.
- **What this doesn't cover:** training from random weights, more than 6 million decisions, or a judge of single moves. The [judge that looks three ahead](#search-and-longer-training-fix-the-same-mistakes) also put .95 and .98 behind (−0.10 ± 0.03 and −0.27 ± 0.05), but it can't be trusted when training itself has changed.

[Summary](results/reach/summary.csv), [every race](results/reach/races.csv.gz), networks in `results/reach`. Build with `-DBATCH=4000 -DTRACE=.95f`, continue with [`tools/carry.py`](tools/carry.py) (`size` 4).

### A rate that falls from the start

**No sign that lowering the rate smoothly over the whole run beats holding it constant with a decayed finish.** The falling runs average 0.38 ± 0.36 points of max more after about 8,400 updates (± over four seeds). But every gain comes from a seed where the falling run also kept its well on the right and the constant one on the left, and [a right well alone is worth about 0.91](#a-right-well-causes-a-higher-score). Taking that off leaves −0.30 ± 0.28, and about −0.1 at 23,600 updates. [At 54,000](#twice-as-long-and-an-average-for-a-finish) falling does beat a decayed finish, and is level with a running average.

The recipe above from random weights, same seeds and pieces on both sides. The falling rate follows a cosine from 0.0005 to 0.00002 with no separate decay; the constant one has the usual 1,000 updates of decay. Greedy, blocks 0–31, 8,192 races a network. Scores are % of max, raw points in brackets. ± covers race luck only unless it says otherwise.

| Updates (constant / falling) | Seed | Constant | Its well | Falling | Its well | Falling − constant |
|---|---|---:|---|---:|---|---:|
| 8,600 / 8,600 | 1717972484 | 64.0% (26,125) | left | 65.4% (26,696) | right | +1.40 ± 0.18 |
| 8,200 / 8,200 | 642556484 | 65.2% (26,585) | left* | 65.4% (26,672) | right | +0.21 ± 0.13 |
| 8,200 / 8,200 | 1103189712 | 65.6% (26,749) | left* | 65.8% (26,848) | right | +0.24 ± 0.21 |
| 8,600 / 8,600 | 2469936583 | 66.2% (26,990) | right | 65.8% (26,856) | right | −0.33 ± 0.15 |
| **mean of four** | | **65.2%** (26,612) | | **65.6%** (26,768) | | **+0.38** ± 0.36 over seeds |
| 23,800 / 23,400 | 1717972484 | [65.8% (26,834)](models/onephase-1717972484-23800.bin) | left | [66.6% (27,161)](models/onephase-falling-1717972484-23400.bin) | right | +0.80 ± 0.15 |
| 23,800 / 23,400 | 2469936583 | [67.4% (27,514)](models/onephase-2469936583-23800.bin) | right | [67.3% (27,457)](models/onephase-falling-2469936583-23400.bin) | right | −0.14 ± 0.13 |
| **mean of two** | | **66.6%** (27,174) | | **66.9%** (27,309) | | **+0.33** ± 0.11 (race luck) |

\* Read from the same seed's later copies, at 16,000 and 16,200 updates.

![Constant against falling rates, by seed](results/falling/falling-rate-v2.png)

- **Side and schedule moved together.** All four falling runs settled on a right well; three of the four constant ones settled on a left well. Falling is ahead exactly where the sides differ, and behind on the only seed where both are right. The 0.91 ± 0.14 taken off for a left well was measured on the constant recipe at 8,200 updates, so the correction is approximate, above all for the longer runs. Different seeds with the same side agree: three right-well constant runs at 8,200–8,600 updates average 65.9% (26,870), the four falling ones 65.6% (26,768).
- **The falling runs land closer together:** 0.45 points of max from lowest to highest, against 2.12 for the constant ones. That was noticed afterwards, and may also come from the sides.
- **On fresh races** (blocks 100–115, all four longer networks, raced once), falling is ahead by 0.47 ± 0.15. The falling pair averages 67.1% of max (27,383), which is 0.82 ± 0.18 above run 1 of the generator and level with the first student (−0.16 ± 0.18). The constant pair averages 66.6% (27,190). No single network clearly passes the student; the best two are 0.16 ± 0.20 and 0.15 ± 0.20 above it.
- **Longer still helps.** With the constant rate, going from about 14,000 to 23,800 updates added 0.83 ± 0.16 and 0.70 ± 0.15.
- **Judge a falling run only at its end.** Part-way, three of four of its networks trail the constant run's decayed copy from about the same time, by 0.52 to 1.26; the fourth is level.
- **Clocks.** The longer falling runs followed time, not updates, and the machine slowed to about half speed after 5,400 to 5,600 updates. Their rate therefore fell faster per update from there than an even cosine. Both kinds took about 4.2 core-hours. The shorter ones followed updates. Compare updates, not hours, with other runs.
- The constant scores for seeds 642556484 and 1103189712 are from [the runs for hours](results/deep/races.csv).

[Scores, with updates and seconds](results/falling/summary.csv), [races](results/falling/races.csv).

```sh
F="ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2"
make $F CFLAGS="-DEXPECT=1 -DRATE=.0005f" BUILD=build-g build-g/train build-g/race
BY=updates FALL=.00002 SEEDS=340 COMPUTE_OUTPUT=runs python3 tools/timed.py 2 build-g/train build-g/train 0 8600
```

## Learning-rate decay

Eight width-16 horizon-100 networks were trained for 16,000 updates, then each was continued several ways from the same saved state. Frozen networks, blocks 0–3 (80,000 continuous pieces and 1,024 races each), the same streams for every network. ± is the standard error over seeds. [Per-block data](results/decay-w16.csv).

| Setup | Continuous points/100 | 100-piece race | Deaths per million | Added seconds per run |
|---|---:|---:|---:|---:|
| 16k updates | 6,611 ± 68 | 6,047 ± 101 | 975 | |
| + 6k, constant rate | 6,650 ± 60 | 6,054 ± 78 | 875 | 108 |
| **+ 6k, decaying rate** | **6,776 ± 47** | **6,201 ± 84** | **561** | 108 |
| + 3k, seven-piece targets | 6,796 ± 57 | 6,226 ± 91 | 683 | 221 |
| + 3k, seven-piece targets and decay | 6,786 ± 62 | 6,228 ± 96 | 595 | 281 |
| Per-column features, 16k from scratch | 6,754 ± 63 | 5,995 ± 88 | 861 | |
| Per-column features, + 6k decaying rate | 6,826 ± 79 | 6,192 ± 83 | 634 | 160 |

- **Decay helps at no cost.** Against the same updates at a constant rate, paired by seed: +147 ± 46 in races and +126 ± 58 in continuous play, with a third fewer deaths. Fresh blocks 4–7 gave +143 ± 40 and +132 ± 58 for the same networks. Part of the plateau is therefore noise from a rate that never falls. Not yet tested on new seeds, at width 32, at other horizons or with other decay lengths.
- **Training score hides it.** Over the final 1,000 updates it reads 6,452 with decay against 6,409 without.
- **Seven-piece targets** replace each one-step backup by its mean over all seven pieces and keep the λ = 0.875 trace of those corrections. They gain about as much as decay and add nothing to it (+27 ± 52 in races), so both seem to remove the same noise. Decay takes half the time. One from-scratch attempt with these targets collapsed. Eight later ones [did not](#from-random-weights-when-to-start). A much longer run is untested.
- **Per-column features** add each filter's sum over each column to the hidden layer's input. With decay on both sides they make no difference (−9 ± 70 in races, +49 ± 83 continuous). One architecture at one training length does not settle whether position matters.

Build with `DECAY=6000` ([usage](README.md#build-and-run)). Seven-piece targets are `CFLAGS=-DEXPECT=1`. The per-column variant is not in this branch.

## Horizon 500 at width 16

| Countdown horizon | Seeds | Final 1,000 updates | SD | SE | Range | Top-outs per final 1,000 updates | Collapse retries | Update to 5,000 (median) | Seconds per run |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 500 | 64 | 6,365 | 299 | 37 | 5,797–6,845 | 1,122 | 2 | 692 | 384 |
| 100 | 16 | 6,466 | 107 | 27 | 6,273–6,624 | 4,039 | 0 | 464 | 368 |

Width 16, four disjoint bands, 30,000 updates, otherwise baseline. Only `CAP` differs. Both pools ran on one 4-core machine with four workers, one pool after the other. Scores are points per 100 training pieces. [Per-seed data](results/horizon-500.csv).

![Horizon 500 vs 100 curves](results/horizon-500-v1.png)

- In training, horizon 500 scores 101 ± 46 (standard error) less than horizon 100, and tops out a quarter as often. The two scores measure different objectives.
- Horizon 500 is bimodal. 27 of 64 seeds finish above 6,450, at 6,455–6,845, and the best 15 beat every control. The rest finish at 5,797–6,396. The high group scores through Tetrises (46,700 against 41,100 per final 1,000 updates) and tops out no more often.
- Horizon 500 learns more slowly. After the first jump it falls back to about 4,700 for several thousand updates, where horizon 100 holds about 5,500. The median run reaches a trailing-100 score of 5,000 at update 692, against 464.
- It is less stable late. A run's best 1,000-update window beats its final window by a mean of 166 (median 118, maximum 571). 12 of 64 runs lose more than 300 points from their best. For horizon 100 the mean is 97 and the maximum 184.
- The cost per update hardly changes: 384 s against 368 s per run.

### Evaluation in a shared game

[Per-model evaluations](results/horizon-500-eval.csv) used each final EMA model alone, on blocks 0–15. Every model saw the same streams: 320,000 continuous pieces after warm-up and 4,096 races from empty. Differences are between group means, with standard errors over models.

| Game | Horizon 500 | Horizon 100 | Difference |
|---|---:|---:|---:|
| 100-piece countdown races, both planning at ≤100 | 5,498 | 6,046 | −548 ± 60 |
| Continuous play, both planning at 100 (points/100) | 6,513 | 6,687 | −173 ± 56 |
| 500-piece countdown races | 28,981 | 28,828 | +153 ± 343 |
| Continuous play, each at its own cap (points/100) | 6,288 | 6,687 | −398 ± 59 |
| Deaths per million, same | 358 | 694 | |

- On horizons up to 100, the horizon-500 models are clearly worse. Only a fifth of their training decisions have 100 or fewer pieces remaining.
- In 500-piece races the groups are indistinguishable. A horizon-100 model there plans 100 ahead until the last 100 pieces, then counts down (`RACE_H=500 PLAY_H=100`). It never needs extrapolation. The horizon-500 model plans over the true remaining horizon. Its scores vary more by seed (SD 1,774 against 1,047). The bimodal split carries over: the high training group averages 29,941, the rest 28,280.
- Planning 500 ahead halves deaths in continuous play but gives up 6% of points.
- Training to horizon 500 does not lift the plateau near 6,450. It splits the seeds into a stronger and a weaker strategy. Picking the best seeds by training score might help, but the experiment does not test that selection on fresh streams.

### Ensembles

On fresh blocks 16–31, ensembles average members' raw predicted points, as in `build/eval`. Single networks were picked on blocks 0–15. Differences are paired over the same 4,096 races.

| Player | 500-piece races | Continuous points/100 | Deaths per million |
|---|---:|---:|---:|
| Horizon 500, all 64 averaged | 28,982 | 6,116 | 178 |
| Horizon 500, best single (run 16) | 31,762 | 6,879 | 234 |
| Horizon 500, best by training score (run 49) | 20,263 | 5,413 | 1,172 |
| Horizon 100, all 16 averaged (plans ≤100) | 31,452 | 7,102 | 525 |
| Horizon 100, best single (run 15) | 31,111 | 6,804 | 475 |

- Averaging all 64 horizon-500 networks plays no better than their average member (28,981), and 2,781 ± 149 worse than run 16. It plays very safely: it has the fewest deaths but also the fewest points. Six of the seven single networks retested beat it.
- Averaging works for horizon 100. The 16-control ensemble beats its best member by 341 ± 192 in races and 298 ± 43 in continuous play, as the width-32 ensembles above did. It ties run 16 (run 16 leads by 311 ± 179) and beats the 64-network ensemble by 2,470 ± 168.
- On blocks 16–19, averaging only the 27 seeds that trained above 6,450 is worse still, 2,470 ± 256 below all 64. Averaging the other 37 is 1,608 ± 261 better than all 64. The networks that are strongest alone combine worst, because their wells are on different sides (next section). Dropping run 49 changes nothing (+155 ± 204).
- Training score is a poor guide to long races. Run 49 had the best final training score but scores 20,263 in 500-piece races, while it is normal at horizon 100 (5,805 in 100-piece races).

```sh
make ARCH=native WIDTH=16 CAP=500 BUILD=build-w16-c500 all
make ARCH=native WIDTH=16 CAP=100 BUILD=build-w16-c100 all
COMPUTE_INPUT=build-w16-c500 COMPUTE_OUTPUT=runs/w16-c500 WORKERS=4 python3 tools/pool.py 64 30000
COMPUTE_INPUT=build-w16-c100 COMPUTE_OUTPUT=runs/w16-c100 WORKERS=4 python3 tools/pool.py 16 30000
python3 tools/horizon.py runs/w16-c500 runs/w16-c100 --csv results/horizon-500.csv --plot results/horizon-500-v1.png
make ARCH=native WIDTH=16 CAP=500 BUILD=build-e500-h500 CFLAGS=-DPLAY_H=500 build-e500-h500/eval
make ARCH=native WIDTH=16 CAP=500 BUILD=build-e500-h100 CFLAGS=-DPLAY_H=100 build-e500-h100/eval
make ARCH=native WIDTH=16 CAP=100 BUILD=build-e100-r500 CFLAGS="-DPLAY_H=100 -DRACE_H=500" build-e100-r500/eval
make ARCH=native WIDTH=16 CAP=100 BUILD=build-e100-h100 build-e100-h100/eval
python3 tools/evalpool.py results/horizon-500-eval.csv build-e500-h500:runs/w16-c500 build-e500-h100:runs/w16-c500 \
  build-e100-r500:runs/w16-c100 build-e100-h100:runs/w16-c100
```

### Well side and mirror symmetry

29 of the 64 horizon-500 networks commit to a Tetris well in one edge column, which takes at least 90% of their Tetrises: 13 on the left, 16 on the right. They include all 27 seeds that trained above 6,450. No horizon-100 control puts more than 46% in one column. [Well profiles](results/horizon-500-wells.csv).

A network can be made symmetric by valuing each board and its mirror image, then taking the average or the maximum of the two. 500-piece races on blocks 16–31, paired over the same 4,096 races. Changes are means over the 29 networks with standard errors over networks. [Per-network data](results/horizon-500-symmetry.csv).

| 29 committed networks, each alone | Original | Average of both | Maximum of both |
|---|---:|---:|---:|
| 500-piece races | 29,878 | 24,115 | 30,175 |
| Change | | −5,763 ± 411 | +298 ± 47 |
| Continuous points/100 | 6,496 | 5,170 | 6,533 |
| Deaths per million | 398 | 372 | 410 |
| Tetrises per 24,000 pieces | 1,073 | 729 | 1,084 |
| Consecutive Tetrises that change column | 2.3% | 24.1% | 4.7% |

![Symmetrised players](results/horizon-500-symmetry-v1.png)

| 29 networks averaged | 500-piece races | vs run 16 | Continuous points/100 |
|---|---:|---:|---:|
| Maximum of the two ensemble averages, wells aligned | 32,784 | +1,022 ± 158 | 6,938 |
| Maximum of both, per network | 32,797 | +1,035 ± 158 | 6,914 |
| Right-well networks mirrored, so wells align | 32,682 | +920 ± 159 | 6,847 |
| 16 right-well networks only | 32,644 | +882 ± 157 | 6,916 |
| 13 left-well networks only | 32,546 | +784 ± 152 | 6,872 |
| Unaligned | 26,355 | −5,408 ± 145 | 5,674 |
| Average of both, per network | 26,181 | −5,581 ± 141 | 5,566 |

- Averaging the two views hurts all 29 networks. It is the unaligned ensemble in miniature: a left-well and a right-well player averaged together.
- The maximum keeps a committed player and lets the board decide the side. 27 of 29 improve, by about 1%. Run 5 is unchanged and run 49, already broken at this horizon, loses 556 ± 207.
- The five ensembles without mixed sides are close: per-network maximum minus aligned is +115 ± 142. The per-network maximum needs no knowledge of each network's side.
- Choosing the side once for the whole ensemble (`SYM=3`) instead of per network changes nothing: −13 ± 37 in races and +24 ± 32 in continuous play. The two get the same score in 86% of races, and both change column between 4.6% of consecutive Tetrises.

```sh
make ARCH=native WIDTH=16 CAP=500 BUILD=build-sym2 CFLAGS="-DPLAY_H=500 -DSYM=2" build-sym2/eval build-sym2/wells
build-sym2/eval 16 model.bin [model.bin ...]   # SYM=1 averages, SYM=3 picks one side for all; without SYM or with SYM=3, m:model.bin mirrors one member
```

### Training with the larger orientation

Does valuing a board as the larger of its two orientations during training, not only at play time, make every seed commit to a well? 16 new width-16 horizon-500 seeds with `SYM=2` in move choice, targets and fitting, 30,000 updates, against the original 64. Blocks 0–15 (4,096 races per network). ± is the standard error over networks. Every network here is the final one, none was picked. [Per-network data](results/symmetric-training.csv).

| Trained | Played | Seeds | 340-piece races | 500-piece races | Edge columns take ≥90% of Tetrises |
|---|---|---:|---:|---:|---:|
| `SYM=0` | `SYM=0` | 64 | 20,057 ± 108 | 28,981 ± 222 | |
| `SYM=0` | `SYM=2` | 64 | 20,231 ± 110 | | 29 of 64 |
| `SYM=2` | `SYM=2` | 16 | 20,136 ± 223 | 29,185 ± 337 | 10 of 16 |

- **No gain from training with it.** −94 ± 249 at 340 pieces when both groups play with `SYM=2`, for about 1.35 times the cost per update.
- **It does not make seeds commit reliably.** 10 of 16 against 29 of 64 (Fisher exact p = 0.27). Requiring one side of the network's own as-seen play gives 8 of 16 against 29 of 64 (p = 0.78). A modest effect either way would need more seeds.
- **Committing still goes with strength.** With `SYM=2` at play time, the new seeds average 869 ± 243 less than the 29 committed originals and 547 ± 239 more than the other 35.
- **Keep it at play time.** It needs no training and gains 174 on average across the original 64, for the uncommitted (+157 ± 31, 30 of 35 improve) as well as the committed (+195 ± 29, 27 of 29).

## Horizon 500 at width 32

The same experiment at width 32: 64 horizon-500 seeds and 16 horizon-100 controls, 30,000 updates each. Both pools ran one after the other on one 4-core machine with four workers. That machine was not the one the width-16 runs used, so compare seconds only within each section. [Per-seed data](results/horizon-500-w32.csv).

| Countdown horizon | Seeds | Final 1,000 updates | SD | SE | Range | Top-outs per final 1,000 updates | Collapse retries | Update to 5,000 (median) | Seconds per run |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 500 | 64 | 6,394 | 243 | 30 | 6,018–6,833 | 1,131 | 1 | 604 | 761 |
| 100 | 16 | 6,468 | 80 | 20 | 6,339–6,626 | 3,659 | 0 | 566 | 685 |

![Width 32, horizon 500 vs 100 curves](results/horizon-500-w32-v1.png)

- **Training score:** horizon 500 scores 74 ± 36 less and tops out a third as often. The shape matches width 16: a dip to about 4,700 after the first jump, and 6,000 only near update 4,000.
- **Still climbing.** From the 1,000 updates ending at 15k to the final 1,000, horizon 500 gained 225 ± 33 and the controls 37 ± 30. Width 16 has not been checked for this.
- **The split repeats.** Again 27 of 64 seeds finish above 6,450. Here the boundary is less of a gap (6,410, 6,445, 6,455, 6,462). The high group again scores through Tetrises (46,600 against 41,800) with no more top-outs, and 18 seeds beat every control.
- **Late stability is better than at width 16.** A run's best 1,000-update window beats its final window by 122 on average (maximum 440). 2 of 64 runs lose more than 300. Controls: mean 111, maximum 259.
- **Cost:** each update took 11% longer than at horizon 100. The 64-run pool took 3.4 hours.

[Per-model evaluations](results/horizon-500-w32-eval.csv) used blocks 0–7: 160,000 continuous pieces and 2,048 races per model, the same streams for every model. Same evaluator builds as width 16, with `WIDTH=32`.

| Game | Horizon 500 | Horizon 500, top 27 by training score | Horizon 100 | All 500 − 100 |
|---|---:|---:|---:|---:|
| 100-piece countdown races, both planning at ≤100 | 5,516 | 5,600 | 6,230 | −714 ± 35 |
| Continuous play, both planning at 100 (points/100) | 6,506 | 6,823 | 6,836 | −330 ± 67 |
| 500-piece countdown races | 29,238 | 30,325 | 29,488 | −250 ± 262 |
| Continuous play, each at its own cap (points/100) | 6,388 | 6,665 | 6,836 | −448 ± 55 |
| Deaths per million, same | 289 | 283 | 702 | −413 ± 37 |

- **The width-16 conclusions hold.** Horizon-500 models are worse at horizon 100. Taken together they tie in 500-piece races. Planning 500 ahead cuts continuous-play deaths by 59% and costs 7% of points.
- **Selecting seeds works.** The 27 seeds above 6,450 in training beat the controls in 500-piece races by 837 ± 268. The threshold comes from the width-16 run, so it was fixed before this experiment. The evaluation streams are separate from training. Among horizon-500 seeds, training score correlates 0.83 with 500-race score; among controls, 0.21. The controls were not selected the same way.
- **The low group** averages 28,444 in 500-piece races. Its runs, like the rest, were still improving at 30k. Whether more updates move seeds out of the low group is untested; `tools/extend.py` can continue them.

```sh
make ARCH=native WIDTH=32 CAP=500 BUILD=build-w32-c500 all
make ARCH=native WIDTH=32 CAP=100 BUILD=build-w32-c100 all
COMPUTE_INPUT=build-w32-c500 COMPUTE_OUTPUT=runs/w32-c500 WORKERS=4 python3 tools/pool.py 64 30000
COMPUTE_INPUT=build-w32-c100 COMPUTE_OUTPUT=runs/w32-c100 WORKERS=4 python3 tools/pool.py 16 30000
python3 tools/horizon.py runs/w32-c500 runs/w32-c100 --csv results/horizon-500-w32.csv --plot results/horizon-500-w32-v1.png
# evaluator builds as for width 16, with WIDTH=32
BLOCKS=8 python3 tools/evalpool.py results/horizon-500-w32-eval.csv build-e500-h500:runs/w32-c500 build-e500-h100:runs/w32-c500 \
  build-e100-r500:runs/w32-c100 build-e100-h100:runs/w32-c100
```

### Ensemble of all 64 at width 32

All 64 horizon-500 networks averaged, against each alone, on blocks 8–15: 2,048 races and 160,000 continuous pieces per player. Run 22 was the best in 500-piece races on blocks 0–7. Run 15 had the best training score. [Per-player data](results/horizon-500-w32-ensemble.csv).

| Player | 500-piece races | Ensemble minus player | Continuous points/100 | Deaths per million |
|---|---:|---:|---:|---:|
| All 64 averaged | 29,322 | | 6,145 | 169 |
| Mean individual | 29,334 | −12 | 6,364 | 293 |
| Run 22 | 31,772 | −2,450 ± 232 | 7,170 | 294 |
| Run 15 | 31,200 | −1,879 ± 220 | 6,776 | 206 |

- As at width 16, the plain ensemble plays like its average member, but more safely. 30 of the 64 individuals beat it in 500-piece races.
- [Well profiles](results/horizon-500-w32-wells.csv) show the same split as width 16. 27 networks take at least 90% of their Tetrises in one edge column, 12 on the left and 15 on the right. No control puts more than 49% in one column.

### 325-piece races at width 32

The benchmark race on blocks 16–23: 2,048 paired races and 160,000 continuous pieces per player. No player was picked on these blocks. Run 22 was picked in 500-piece races on blocks 0–7. Horizon-500 networks are built with `PLAY_H=325 RACE_H=325`, horizon-100 networks with `RACE_H=325`. [All players](results/race325-w32.csv).

| Player | Evaluations per landing | 325-piece races | Minus run 22 | Continuous points/100 | Deaths per million |
|---|---:|---:|---:|---:|---:|
| 16 horizon-100 networks averaged | 16 | 21,803 | +853 | 7,126 | 462 |
| 27 committed horizon-500 networks, `SYM=2` | 54 | 21,307 | +357 ± 146 | 7,044 | 200 |
| Run 22, `SYM=2` | 2 | 20,955 | +5 ± 105 | 7,086 | 381 |
| Run 22 | 1 | 20,950 | | 7,094 | 350 |

- The horizon-100 ensemble leads the aligned horizon-500 ensemble by 497 ± 147, with fewer evaluations. It dies more than twice as often in continuous play, so this need not hold in much longer games.
- `SYM=2` improves 26 of the 27 committed networks, by 177 ± 29 on average.

## Ensemble size and symmetry

[Manifest](results/zen-lineages.json) fixes four disjoint groups A–D of 16. At each size, partition each group into consecutive blocks once. This tests 124 policies. Each plays 100,000 scored H100 drops across 40 slots after 1,000 warm-up rounds and 512 shared countdown races from empty. Top-outs count in the denominator. A dead slot copies a uniformly chosen survivor and keeps its piece stream.

| Members | Rolling points/100 | Deaths/million | Race points | Mirror gap | Disrupted gap | Move mismatch |
|---|---:|---:|---:|---:|---:|---:|
| 1 | 6,842 | 735 | 6,232 | 70 | 200 | 11.23% |
| 2 | 7,026 | 606 | 6,403 | 52 | 158 | 8.57% |
| 4 | 7,109 | 574 | 6,498 | 38 | 128 | 6.60% |
| 8 | 7,133 | 528 | 6,540 | 32 | 114 | 5.06% |
| 16 | 7,097 | 535 | 6,598 | 17 | 102 | 3.93% |

[All evaluations](results/zen-ensemble-results.csv) · [Group means](results/groups.csv) · [Charts](results/zen-sweep.png) · [Opening moves](results/zen-openings.png)

All four groups improved over their members’ average. The 16-member race advantage over individuals was 365 ± 72 points. The gain over eight was 57 ± 66. These approximate 95% intervals are over matched piece sequences for fixed players.

Mirror gaps are mean absolute forecast differences in points on 2,000 boards, half from H20 and half from H100. Disruption adds up to four random live moves. Reflect the piece too (J/L, S/Z). Five positions lacked a bijection of legal afterstates and are excluded only from move comparisons. Groups of 16 agreed on 95.6% of ordinary moves and six of seven openings. Disrupted signed gaps correlated 0.82 between groups. [Randomly reversing each member’s gap sign](results/random-sign.csv) gave 51 points versus 102 observed. Shared asymmetry remains. Its cause is unresolved.

## Full ensemble against selected players

On fresh matched streams (160,000 rolling drops and 2,048 races per policy), the 64-network mean earned **7,165** rolling and **6,508** in races. Previous leaders 38 and 39 earned 7,075 rolling and 6,357 in races respectively. The paired advantages were 90 ± 140 and 151 ± 94. Against 39 the ensemble had 51.6% ± 2.2 percentage points win share, ties split. Retested 38, 39, 49 and 63, not all 64 singles. See [block data](results/duel) and the analysis command in the README.

The proposed distillation loop remains untested. Keep A–D independent, teach fresh students the within-group average, then let them continue self-play. Track strength and between-group agreement at both stages. This uses prior play and is a separate experiment from scratch training.

## Horizon and survival

[Zen 2 pilots](results/zen2.csv) cover rolling and countdown training with caps of 100 and 500. One seed per cell. The rolling-500 player scored 30,054 in 500-piece races versus 28,173 for countdown-500. The cap-500 evaluations were reconstructed from the final EMA weights.

[Pool age](results/zen-age-bins.csv) matters. With the countdown-100 model playing rolling H100, expected remaining lifetime was 1,660 pieces from empty and about 1,569 after warm-up. Death within 100 moves rose from 2.73% to 6.18%. Sample from a warmed survivor population for comparisons.

[Extrapolation](results/extrapolation.txt) used 12 independent pools per setting, 40 slots, 1,000 warm-up rounds and 10,000 measured rounds. The rolling-500 checkpoint survived about 4,012 further pieces at H500, 4,021 at H550 and just 937 at H700. Countdown-500 gave 2,198 at H500 and 2,077 at H700. Extrapolation kept the trained feature scale and extended the encoding table. The normal evaluator intentionally stays within CAP.

## Earlier fixed-length experiments

- [Greedy players](results/legacy-ensemble.csv) over 512 common games peaked at 23,140 for TD8 width 128 seed 4. Averaging 26 players gave 16,955. This motivated testing ensembles again with a homogeneous Zen pool.
- [Cedar and Wattle v2](results/cedar-wattle-v2-results.csv) at 30k updates reached 53.6% and 53.0% best win shares respectively against a frozen solo reference in both seats. [TD clock](results/wattle-td-clock-analysis.csv) and [scheduler audit](results/wattle-scheduler-audit.csv) show why the move schedule matters. These files use p for repeat probability, so zero is lockstep. Convert to switch probability by subtracting from one.
- [Realised excess](results/excess.csv) was seed-sensitive. Separating a TD mean for play from a realised excess curve gave a four-seed mean of 21,530. [Seed 1](legacy/split) scored 22,179 with TD and 22,212 playing by excess at zero. Its TD forecast from empty was 23,636, so bias remained. See [diagnostics](results/split.csv).
- [Gradual win-head control](results/gradual.csv) beat 18k in 50.65% of games versus 80.45% for initial greedy play. Direct immediate control gave 37.53%. No convincing advantage.
- [Rolling 70th-percentile training](results/p70.csv) should be graded by [held-out 70th percentile](results/percentiles.csv). The four goal players ranged from 21,500 to 25,500 versus 24,520 to 25,560 for the split-head TD controls. These are the 700th ordered scores in 1,000 games per player. One promising seed did not establish a repeatable advantage.

## Networks for the TurboStack app

**The network taught by the two 5x networks for NES points, `five-pair-1`, beats the app's dist5 at the app's own game by 798 ± 75 points a game, at the same search.** 4,000 fresh games, 130 lines each, the app's piece sequences; 30,300 against 29,503 points, 23.76 against 23.02 Tetrises, and it tops out in 8.5% of games against 14.4%. The files, what the app needs to run them and every figure for the app are in [app/README.md](app/README.md). [Every game](results/app/games.csv.gz), [program](src/appgame.c), [plan](PLAN.md#which-networks-should-the-turbostack-app-use-fixed-23-december-2250-utc-before-any-of-its-scores).

What may matter to later research:

- **The end in lines, not pieces, costs little if the network is told a likely number of pieces left, not the least possible.** Told the least, it was no better than dist5 and topped out in 22% of games. Counting 84 cells left over at the end was best of four. A network shown the lines left too [scores 298 ± 33 points a game more](#a-network-that-knows-the-lines-left-298-points-a-game).
- **The record Tetris-only network makes level NES points** (+768 ± 80) but tops out in 34.1% of games. That was told 60 cells left over. Told 84, 23.8% on other games, for much the same points.
- **The pruner does the same for a game that ends in lines:** 61 boards a move with it gain 504 ± 136 points over dist5, and 489 without it 627 ± 134 (games 1–1,000).
- **Two pieces ahead (best 4 landings, best 3 replies) adds 381 ± 64 points** on the 4,000 fresh games at 711 boards a move instead of 489, +1,178 ± 74 over dist5. Three ahead (best 3, one reply) adds 88 ± 61 more at 2,213 boards.
- **The 340-piece record player, which only counts Tetrises, is also the best at NES points in matches with no end.** 1,000 matches of 1,000 pieces: 91,079 ± 327 points and 2.9% dying, against 89,580 and 2.6% for `five-pair-1` two ahead (+1,500 ± 398) and 81,461 and 3.4% for dist5. It's told 340 pieces are left at every move. Told 200 it loses 995 ± 648 points and dies in 6.6%; told 120, 3,184 ± 920 and 9.6%. In a game of 130 lines it leads too, but tops out in 21.8%. [Program](src/recordgame.c).
- **Its adaptive search is worth little over a fixed one there:** best 4 landings and best 3 replies give 402 ± 411 points less at 538 boards a move instead of 912. [The whole search in 100 lines of Python](app/record_search.py) picks the same move on 100 of 100 test boards.
- **A pruner only serves players whose well is on its own side.** dist5 keeps its well on the left. With our pruner two pieces ahead it fell about 2,000 points below its usual play; shown the board in a mirror, the pruner served it well.
- **Its forecast is low early in a game (−1,203 at 101 to 130 lines left), since it plays better with search than it did in training.** A table of eight numbers by lines left brings every stage within 140 points on its own play. On dist5's boards it stays about 700 low in the last 40 lines.
- **For 100 pieces ahead it is within 80 points on its own play, where Zen #38 is 1,541 low.** The part that isn't a constant is nearly all luck, for both.
- **16-bit weights change nothing. 8-bit ones, a scale to each output, lose 313 ± 127 points** in the value network and nothing measurable in the pruner.

### A network that knows the lines left: +298 points a game

**In the app's 130-line game, a network shown the lines left scores 298 ± 33 points a game more than the one that is only told a guess of the pieces left, about 1%.** The same size, the same search, 8,000 fresh games with the same pieces. That passes the mark set beforehand, 150 points and more than two errors. About 184 ± 32 of it is from knowing the lines. The other 114 ± 32 is from training longer, which a piece-counting network gets too.

| Mean of two networks, app's search | Points | Tetrises | Tetris rate | Tops out |
|---|---:|---:|---:|---:|
| `five-pair-1` and `-2`, which the app is getting | 30,335 | 23.79 | 73.0% | 8.2% |
| The same, trained as much longer on counting pieces | 30,448 | 23.90 | 73.3% | 7.8% |
| **The same, trained on the app's game and shown the lines left** | **30,633** | **24.06** | **73.5%** | **8.5%** |

| Difference, paired by game | Points | Tetrises | Tetris rate | Tops out |
|---|---:|---:|---:|---:|
| **Lines left, less `five-pair`** | **+298 ± 33** | **+0.27 ± 0.03** | **+0.5 ± 0.1 points** | **+0.3 ± 0.3 points** |
| Longer training alone, less `five-pair` | +114 ± 32 | +0.11 ± 0.03 | +0.2 ± 0.1 | −0.4 ± 0.3 |
| Lines left, less longer training | +184 ± 32 | +0.16 ± 0.03 | +0.3 ± 0.1 | +0.6 ± 0.3 |
| Lines left, less `five-pair`, both looking two ahead (`-1` only, 4,000 games) | +270 ± 63 | +0.23 ± 0.06 | +0.3 ± 0.1 | +0.2 ± 0.6 |

± is one standard error, from the games. How much another training run would differ isn't in it, but the two agree: +284 ± 45 and +312 ± 47 over the network each began as, +220 ± 44 and +149 ± 46 over the one trained longer.

- **It learned to save a Tetris for the last line.** The last clear may run past 130, so a Tetris with one line left still pays 1,200. Of its finished games 55% end that way, against 34% for the other four networks.
- **Most of the gain is in the last ten lines:** about 190 of 230 points, on 2,000 other games of the first network ([`tools/appstages.py`](tools/appstages.py)).
- **It doesn't top out less.** It may do so a little more than the longer-trained ones, waiting for that last Tetris.
- **The 184 should only exist in games that end at a number of lines.** A match with no last line has nothing to save a Tetris for, nor has a game that ends after so many pieces. That's reasoning: only the 130-line game was played.
- It isn't a final network: 24,000 updates of plain self-play, one recipe, tried once. Its forecasts of points to come weren't checked.

Networks: [1](models/lines-left/lines-left-1-24000-avg3000.bin) and [2](models/lines-left/lines-left-2-24000-avg3000.bin), for programs built with `LINESLEFT=1` and `CAP=130`. [Every game](results/lines-left/games.csv.gz), [how it's read](tools/lines_read.py), [plan](PLAN.md#what-does-the-app-lose-by-counting-pieces-in-a-game-that-counts-lines-fixed-24-december-0039-utc-before-any-training-or-scored-race).


### If only Tetrises count: the record network can do every job, and kind luck breaks Endless

Asked for Andrew, 24 December: the app without NES scoring, with an Endless mode (as many Tetrises as possible before dying). Quick checks, not planned tests, by the app's rules and with its search (best 3 landings, one piece ahead) unless said.

**`app/record-value.weights`, the network of the 340-piece record player, can replace `nes-value` as it is:** the same shape, size and inputs. Its output is in thousands of points at 1,200 a Tetris, so divide by 1.2 for Tetrises. Tell it 340 pieces are left to choose moves in matches and in Endless, and 100 for the race score and luck.

| | Record network | `nes-value` |
|---|---:|---:|
| Tetrises in the 130-line game, 4,000 games | 23.97 | 23.76 |
| Tetrises in 1,000 pieces of endless play | 72.5 | 70.7 |
| Tetrises a life, endless | 1,670 ± 180 | 1,660 ± 270 |
| The same without search | 690 ± 70 | not measured |
| Pieces a life | 23,000 | 23,500 |

- **In the 130-line game it tops out far more:** 34% of games against 8.5%. Told a likelier number of pieces left (84 cells over at the end, not 60), 24%.
- **Its forecast is true.** Said less came, in Tetrises: +0.07 ± 0.05 for the next 50 pieces, −0.12 ± 0.07 for 100, −0.50 ± 0.10 for 200 and −1.18 ± 0.14 for 340 (24.4 came), 498 boards of its own play. It's told the end is near and the games went on, so a little low is right at the long end. After 40 careless pieces it's much the same, and with stacks of 13 to 15 rows it says 1.08 for 100 pieces and 0.88 ± 0.05 came.
- **By itself it goes below zero near death** (to −2,200 points at 100 pieces), so it needs [the same curve](app/README.md#keep-it-above-zero). An empty board is then worth 6.204 Tetrises at 100 pieces.
- **Not checked:** under 25 pieces left. It knows nothing above 340.

**Luck needs no new scale.** On the same boards, the seven pieces' worths by the two networks agree (correlation .98 for a strong player, .95 for a weak one), and spread as widely at 1,200 points a Tetris: 1.09 and 0.97 times. So today's pulls stay, and in Tetrises the 3,700 becomes 3.08. Games of 340 pieces, 200 a level, luck of a typical game:

| Level | −2 | −1 | 1 | 2 |
|---|---:|---:|---:|---:|
| Strong player, record network deals | −2.29 | −0.94 | 0.85 | 1.84 |
| `nes-value` deals | −2.16 | −0.67 | 0.74 | 1.79 |
| Weak player, record network deals | −1.56 | −0.72 | 1.17 | 2.21 |
| `nes-value` deals | −1.62 | −0.93 | 1.08 | 1.92 |

**In Endless, luck multiplies a life.** Tetrises a life, with pieces a life in brackets. Middling is the record network without search; weak is that with 1 move in 20 a slip. Both are simulated, and no guide to people.

| Level | Strong | Middling | Weak |
|---:|---:|---:|---:|
| −4 | 2.4 (110) | | 0.6 (65) |
| −3 | 5.9 (180) | | 1.1 (81) |
| −2 | 23 (470) | | 2.0 (110) |
| −1 | 151 (2,400) | 79 (1,400) | 4.4 (170) |
| 0 | 1,670 (23,000) | 690 (10,000) | 8.4 (260) |
| +½ | about 10,000, 3 deaths | about 4,100, 7 deaths | |
| +1 | about 55,000, 1 death | about 10,000, 3 deaths | 18 (450) |
| +2 | no death in 700,000 pieces | no death in 400,000 | 40 (810) |
| +3 | not run | | 82 (1,400) |
| +4 | not run | | 137 (2,100) |

- **At +1 a strong player is all but immortal,** and at even odds a life is already 23,000 pieces: over six hours at a piece a second.
- **The dials live much longer but give up Tetrises.** At a 60% Tetris rate and without search, the 51,898-weight dial makes [15,400 Tetrises a life](#the-dials-trained-longer) and the 115,670-weight one 60,000, against 690 here at 68%. At 1,000 pieces, both with better search, the small dial is about 1 Tetris behind the previous record network and about 1.4 behind the record.

### Luck from −20 to +10, with a piece every 3 s

Asked for Andrew the same day: one AI, made weaker by unkind luck, and Endless starting at +10, +5 or 0. Past ±4 the pulls go on in the same steps: 1.5 a level up (+5 is 6.9, +10 is 14.4), 1.6 a level down (−5 is −7.1, −10 is −15.1). The players without search slip in 1 move in 20, 10 or 5. **They're simulated, and no guide to people:** a slip is one kind of mistake, by a player that otherwise judges like our strongest, and Andrew has seen real games where +20 still lost to −1. So nothing here says which level suits a person, or evens a person with the AI. 60,000 pieces a level for the AI below 0, 200,000 for each player at 0 and 300,000 above.

**Unkind luck alone brings the strongest player down from 1.45 Tetrises a minute to almost none,** partly by making it die.

| AI's level | Tetrises a minute | Tetrises a life | Minutes a life |
|---:|---:|---:|---:|
| 0 | 1.45 | 1,670 | 1,150 |
| −1 | 1.26 | 150 | 120 |
| −2 | 0.97 | 24 | 25 |
| −3 | 0.65 | 5.7 | 9 |
| −4 | 0.40 | 2.2 | 5 |
| −5 | 0.28 | 1.1 | 4 |
| −6 | 0.22 | 0.7 | 3.4 |
| −8 | 0.11 | 0.3 | 2.8 |
| −10 | 0.06 | 0.2 | 2.5 |

At −5 the AI still gets 10% I pieces. At −10 it's 9%, with 23% repeats and runs of 5, and at −20 it never makes a Tetris.

**Kind luck past +4 still lengthens a simulated player's life, if it dies at all.** Tetrises a life (minutes a life), all simulated:

| Slips | 0 | +1 | +3 | +5 | +10 |
|---|---:|---:|---:|---:|---:|
| 1 in 5 | 0.3 (2.5) | 0.4 (2.7) | 0.8 (3.5) | 1.4 (4.4) | 3.1 (6.2) |
| 1 in 10 | 1.7 (5) | 2.7 (7) | 9 (15) | 23 (26) | 69 (58) |
| 1 in 20 | 8 (13) | 18 (23) | 75 (64) | 185 (130) | 570 (360) |
| None | 690 (510) | | | no death in 300,000 pieces | no death in 300,000 |

**What's dealt to them at +10:** 19% to 23% I pieces, a longest wait for one of 14 to 17 in 200 pieces (26 at even odds), and repeats and runs about as usual.

**A move takes 6 ms in wasm with SIMD and 18 ms without,** with the app's search (about 490 boards), or 0.3 and 0.8 ms without search. Dealing by luck adds 1 to 3 ms. That's this C program without its caches, built with `zig cc -target wasm32-wasi -O3 -UNDEBUG` (zig sets `NDEBUG`, and our asserts read the files) and run in Node 22 on one 2.3 GHz server core. Nothing was timed on a phone or with the app's own compiler.

[Every level](results/tetris-luck/levels.csv), with what was dealt.

**One move takes about a millisecond,** so an AI player at a piece every 3 seconds needs about 0.03% of a server core. The record network with the app's search, in our C code, one core at 2.1 GHz, ms a move over 3,000 moves:

| | Choosing the move | And dealing it a piece with luck (level −3) |
|---|---:|---:|
| Server core, AVX-512 | 0.67 | 1.85 |
| Server core, AVX2 | 0.94 | 2.3 |
| WebAssembly with SIMD | 1.25 | 3.9 |
| WebAssembly without | 3.4 | 10.8 |

The 6 and 18 ms above are the same search without the caches (`DELTA=2` here), on another machine. All four play the same games. The WebAssembly ran in Node, which has Chrome's engine, not in a page or on a phone. The app's notes give about 160 ms a move for its older network with this search, so the gain needs [`src/spatial.h`](src/spatial.h)'s way of valuing boards by what changed, not only new weights. ([Times](results/tetris-luck/move-times.csv).)

[Lives](results/tetris-luck/lives.csv), [games](results/tetris-luck/games.csv.gz), forecasts on [its own play](results/tetris-luck/forecast-A.csv.gz), after [40 careless pieces](results/tetris-luck/forecast-B.csv.gz) and [near death](results/tetris-luck/forecast-C.csv.gz). [`src/tetrisluck.c`](src/tetrisluck.c). People weren't tested.

### Does the app's race work when it's counted in Tetrises? Between strong players, it's the same race

**This says nothing certain about people.** The players are simulated, and all but the AI are a network or a simple rule weakened by random slips. People learn; these don't. An earlier version of this section proposed counting below 0 when working out the gap; **that's withdrawn,** because it rested on the weakest players alone. The rule stays as it is.

Asked for Andrew's next version of the app, 24 December. Today's rule: a player wins by being 20 seconds ahead on points scored plus the forecast for the next 100 pieces, for 10 seconds. The new race counts Tetrises made plus Tetrises forecast. Simulated races, 2,000 a pair, both versions on the same games; a look, with no rule fixed beforehand.

| Pair, seconds a piece | Median, NES | Median, Tetrises | Stronger wins, NES | Stronger wins, Tetrises | Decided by topping out, NES | Decided by topping out, Tetrises |
|---|---:|---:|---:|---:|---:|---:|
| Strong 2 – strong 2 | 2.3 min | 2.2 min | | | 0% | 1% |
| Strong 2 – good 2.5 | 1.8 | 1.8 | 90.2% | 87.3% | 0% | 1% |
| Strong 2.5 – AI 3 | 2.2 | 2.1 | 70.0% | 67.2% | 0% | 0% |
| AI 3 – good 3 | 2.5 | 2.3 | 81.0% | 79.7% | 0% | 0% |

- **It's as long, and the stronger player wins 1 to 3 points in a hundred less often.** (A win share is good to about 1 point.)
- **An I piece doesn't decide more.** Between two strong players the lead changes hands on one 2.4 times a race by NES points and 2.5 by Tetrises, of about 13.6 changes. The winning 10 seconds began with a Tetris by the winner in 9% and 8% of their races, and in at most 15% for any of these pairs.
- **Leads are thin in both.** In 68% to 88% of these pairs' won races, one Tetris fewer and the winner wouldn't have been 20 seconds ahead at the end.

The AI is the record network without slips or search, so it's weaker than the app's, which looks one piece ahead. Strong and good are the same with slips in 1 and 2 moves in 100. No luck was used, and there were two players a race, with the same pieces and piece times spread by 40%.

#### Simulated weakened players: nothing certain about people

Middling, weak and novice are the record network without search, slipping in 5, 10 and 20 moves in 100. Beginner and careful only keep the stack low, with 10 and 2 slips in 100, and never try for a Tetris, which even a complete beginner can learn to do.

| Pair, seconds a piece | Median, NES | Median, Tetrises | Stronger wins, NES | Stronger wins, Tetrises | Decided by topping out, NES | Decided by topping out, Tetrises |
|---|---:|---:|---:|---:|---:|---:|
| Good 2.5 – middling 3 | 1.6 | 1.6 | 87.1% | 85.1% | 2% | 2% |
| Middling 3 – weak 3.5 | 1.5 | 1.5 | 84.7% | 83.0% | 6% | 9% |
| Weak 3.5 – novice 4 | 1.5 | 1.6 | 85.5% | 84.0% | 25% | 33% |
| Novice 4 – novice 4 | 1.6 | 1.8 | | | 45% | 55% |
| Beginner 5 – beginner 5 | 4.0 | 5.0 | | | 61% | 90% |
| Careful 4 – careful 4 | 3.0 | 7.1 | | | 20% | 70% |

Two simulated players who never make a Tetris both sit at 0, so neither leads and the race waits for one to top out. The versions of the rule tried on them, for the record:

| Tetris race | Beginners, median | Beginners, by topping out | Careful, median | Careful, by topping out | Strong, median | Strong beats good | Good beats middling |
|---|---:|---:|---:|---:|---:|---:|---:|
| 20 s for 10 s (today's) | 5.0 min | 90% | 7.1 min | 70% | 2.2 min | 87.3% | 85.1% |
| 20 s for 20 s | 5.2 | 96% | 8.1 | 85% | 2.6 | 89.0% | 88.4% |
| 30 s for 10 s | 5.2 | 95% | 7.6 | 78% | 2.7 | 86.7% | 85.0% |
| 40 s for 10 s | 5.2 | 97% | 7.9 | 82% | 3.3 | 86.4% | 85.5% |
| Below 0, 20 s for 10 s | 1.0 | 0% | 1.5 | 0% | 2.2 | 85.5% | 83.2% |
| Below 0, 30 s for 20 s | 1.5 | 0% | 2.2 | 0% | 3.2 | 87.5% | 87.2% |

[All 20 pairs in every version](results/tetrisrace/tables.txt), [`tools/tetrisrace.py`](tools/tetrisrace.py), [`src/tetrisrace.c`](src/tetrisrace.c).
