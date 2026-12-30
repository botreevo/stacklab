# The from-scratch recipe

## What it is now

**One command makes a player and its search from random weights.** Nothing is imported: no weights, boards or labels.

```bash
cd training
tools/simple.sh 7 out        # 7 is the seed, any whole number. Run the same line again until it says "done".
out/play.sh 40               # 256 races of 340 pieces
```

It needs gcc, Python with NumPy and PyTorch, four cores and, to be this quick, AVX-512. It starts nothing new after 40 minutes, so that no call takes two hours, and carries on when run again.

1. **Practise.** A small network (32,809 weights) reads the board row by row and guesses the Tetrises still to come. It plays 64 games at once, always the move it likes best, and after every 1,000 moves it's corrected towards what followed. 105,600 rounds of that. Only Tetrises pay, except in the first 1,000 rounds, where other clears count too. If its well settles on the left, everything is mirrored once, because a right well scores more.
2. **Learn where to look.** A search tries the next pieces before it moves, and can't try everything. From the network's own boards, a smaller network learns which replies are worth trying, and a table learns when looking further stops paying.
3. **Play close calls out.** From 260,000 of its own positions, each close choice is played on for 10 pieces, 6 times.
4. **Learn from those.** The network is fitted to how they turned out, through the search it will use.
5. **Set how long to think.** The price of a look is set so that it values about 1,380 boards a move.

**What it costs:** 1.6 hours on four cores and 6.4 core-hours held, in [a whole run from a new seed](#the-shorter-recipe-whole-from-a-third-seed) on a quicker machine than the first two runs had. On the first run's it would be about 2.3 hours and 9.3. **Stopping sooner costs little:** 0.55 Tetrises behind the record network for 2.4 core-hours, about 0.3 for 5, and 0.18 for 9.6. [The curve](#what-less-training-buys).

**What you get:** about 24.2 Tetrises in 340 pieces, 71.2% of the 34 possible. The first seed's player is 0.17 ± 0.01 behind the [record network](RESULTS.md#a-second-record-in-tetrises) in equal time. It was [run whole from three new seeds](#the-whole-command-from-a-new-seed). The second and third each made 24.20, 0.19 ± 0.01 behind. The third used today's shorter pruner step. The settings are in [`tools/simple.sh`](tools/simple.sh).

## Part by part

Everything a newcomer would have to be told to rebuild step 1, starting from the older one-phase [row-and-column recipe](RESULTS.md#rows-and-columns-from-random-weights-in-one-phase), read from the code. Goal 2 is to make this list shorter. The last column says whether a part has earned its place: **tested** has numbers in [RESULTS.md](RESULTS.md), **running** is being removed now, and **untested** means nobody has checked.

| # | Part | What it is now | Simplest alternative | Status |
|---|---|---|---|---|
| | **Practice games** | | | |
| 1 | Boards at once | 64, played in turn | fewer, or one | **fewer tested**: [32 is no better and about a quarter slower, 16 collapse](RESULTS.md#boards-at-once). 256 and 1,024 being tried |
| 2 | Decisions an update | 1,000 | | [500 is worse on both seeds](RESULTS.md#decisions-an-update); 2,000 to be tried |
| 3 | Clock | every board counts down from 340 pieces and starts again on the same board at 0 | separate 340-piece games | **earns its place**: separate games cost about 30, because training gets stuck early |
| 4 | Staggered clocks | the 64 clocks start spread over 1–340 | all start at 340 | **stays**: [level alone, unresolved](#the-starting-scale-and-the-staggered-clocks-the-rule-written-before-the-runs) together with the starting scale (28), where one seed of eight built a middle well and lost 1.63 Tetrises |
| 5 | After topping out | copy another live board at random, clock runs on | an empty board | **tested, stays**: an empty board costs 0.67 ± 0.13, corrected for the well side |
| 6 | Choosing moves | best points now plus the network's value after, no random moves | | already the simplest |
| 7 | Who plays | the slow copy of the network (17), not the one being fitted | one network | **tested, stays**, with 17 |
| | **Targets** | | | |
| 8 | Seven-piece averages | each target averages over all seven next pieces | the piece drawn | tested in the band shape: worth about 2,100 |
| 9 | Trace | 7/8 of the correction at the next decision is passed back, up to the update's edge | none | to be tested with trace length |
| 10 | Horizon | targets count points to the end of the clock, no discount | | already the simplest |
| | **Fitting** | | | |
| 11 | Passes | three shuffled passes over the 1,000 decisions, then thrown away | one pass | **earns its place**: one pass costs 3.09 ± 0.22 over two seeds, all with a right well |
| 12 | Boards a step | 100, gradients summed | | being tuned |
| 13 | Points loss | half the squared error, in thousands of points | | already the simplest |
| 14 | Survival output | a second output predicts surviving to the end, cross-entropy at weight 0.1. Nothing reads it in play | leave it out | **dropped** from the recipe paid for Tetrises, [with 25](#paid-for-tetrises-only). Paid for NES score it's unresolved: removing it costs 0.30 ± 0.34 over four seeds, all with a right well |
| 15 | Optimiser | Adam, 0.9 and 0.999, epsilon 1e-6, no bias correction | Adam as published | **tested, stays**: Adam as published costs 0.59 ± 0.11 |
| 16 | Learning rate | 0.0005, constant | | **tested**: [beats 0.00025 on four seeds and 0.001 on two](RESULTS.md#learning-rate) at an hour |
| 17 | Slow copy | moves 10% towards the fitted network after each update. It plays and makes targets | none | **tested, stays**: removing it costs 1.07 ± 0.13, corrected for the well side |
| 18 | Finish | the network kept is a running average over about 1,000 updates (`-DAVERAGE=1000`), only watched while training | stop, and keep the last network | **tested**: beats the decayed finish it replaces, by 0.29 and 0.74 points of max. No finish costs 0.64. With search it leads by 0.56 |
| 19 | Clipping | none | | already the simplest |
| 20 | Collapse check | stop after 100 updates of nothing but top-outs, and try another seed | none | no collapse known in this shape |
| | **Network** | | | |
| 21 | Input | the board, walls and floor filled in | | untested |
| 22 | Filters | 16, 4 high and 3 wide, keeping their position | | [size sweep](#strength-against-size): 32,809 weights in all stays |
| 23 | Rows and columns | 24 numbers a row and 16 a column, weights shared along each axis | rows only | **dropped** from the recipe paid for Tetrises: [level with search](#reading-the-board-by-rows-only) in under half the training time. Without search it costs 0.16 ± 0.04 Tetrises |
| 24 | Hidden layer | 64 | | [size sweep](#strength-against-size): 32,809 weights in all stays |
| 25 | Residual layer | a second 64-wide layer added to the first | leave it out | **dropped** from the recipe paid for Tetrises: [level over eight seeds](#paid-for-tetrises-only), alone and with 14. Paid for NES score, removing it costs 0.21 ± 0.11 |
| 26 | Activation | leaky ReLU, 0.05 below zero | ReLU | **earns its place**: plain ReLU costs 1.71 ± 0.13, corrected for the well side |
| 27 | Pieces left, as an input | 14 bumps on a log scale, the plain fraction and a constant | the fraction and a constant | **earns its place**: the plain clock costs 1.03, on two seeds, both with a right well |
| 28 | Starting weights | uniform, scaled by inputs; biases zero; the output small but not zero | | zero is known to fail: every value ties, so every board tops out. **The special scale is dropped** from the recipe paid for Tetrises: the same rule as the other layers is [level](#the-starting-scale-and-the-staggered-clocks-the-rule-written-before-the-runs), with search and without |

Not in the recipe: replay from older updates, imported boards or weights, search, preview, exploration noise, mirroring, and any switch between phases.

**How long to train depends on whether it will play with search.** Going from 27,800 updates to 51,800 at a fifth of the rate (.0001) added 0.28 ± 0.03 Tetrises a race without search but only [0.03 ± 0.02 with it](#trained-on-for-24000-more-updates). At the full rate, rows only did gain with search from about as many more updates, [0.10 ± 0.01](#rows-only-at-full-length), and [another 0.06 ± 0.01 from twice as many](#where-rows-only-tops-out). So a gain seen without search isn't a reason by itself to train on.

## Optional: steer the well to the right

**A right well scores [0.91 ± 0.14 points of max more](RESULTS.md#a-right-well-causes-a-higher-score) than a left one, and chance picks the side.** So look once, at 2,400 updates, and mirror the whole training state if the well has settled on the left. About half of seeds need it, so expect about 0.45 on average, and less spread between seeds.

```bash
TRAIN_STOP=2400 build/train SEED 8200
python3 tools/mirror_state.py state.bin state.bin 16 24 16 64 --if-left
build/train --resume state.bin 8200
```

- **Known only for the baseline recipe at 8,200 updates**, on four seeds, with the decayed finish. Longer runs, other sizes and play with search are untested.
- **If it says the well has settled on neither side** (exit status 3, nothing written), train on for 400 updates and ask again. Mirroring earlier is a gamble, because the leading side can still change. If it hasn't settled by half of the run, leave it alone and say so with the result: mirroring has only been tried at 2,400. All 12 runs checked with 64 boards and 1,000 decisions had settled by 1,600 updates; a run with 32 boards took until about 4,000.
- It works with and without the running average (`-DAVERAGE=n`), which is mirrored too. `make test-mirror` checks the tool.
- Mirror once only, and report which runs were mirrored.

## Removing them

Each arm changes one thing and trains for 7,200 updates plus the 1,000-update finish, on the seeds 642556484 and 1103189712, whose unchanged runs score 26,585 and 26,749. Greedy 340-piece races, blocks 0–31. `CFLAGS` for each: `onepass` `-DEPOCHS=1`, `nosurvival` `-DSURVIVAL=0`, `noresidual` `-DRESIDUAL=0`, `relu` `-DLEAK=0`, `plainclock` `-DBUMPS=0`, `empty` `-DRESTART=1`, `games` `-DRESTART=2`, `notarget` `-DFOLLOW=1`, `plainadam` `-DPLAINADAM=1`.

**Fixed before any result (22 December, 07:06 UTC):**

- A part is a candidate to drop if its removal costs less than 100 points (0.25 points of max) averaged over both seeds. Two seeds can't show that a part is worth under 100: the unchanged recipe's two seeds differ by 150 to 190 at each length, so the error on such a mean is around 100 to 150.
- So the real test is dropping all the candidates together, on four seeds against four unchanged ones.
- **The finish.** Training goes on at a constant rate from 7,200 updates to 10,500. The average of the copies at 7,200, 8,852 and 10,500 is raced against 9,500 updates plus the decayed 1,000, so both have 10,500. The last copy alone shows what having no finish costs.

**Changed on 22 December, 09:50 UTC,** after the first result below and before any removal had been scored: arms not yet started keep a running average (`-DAVERAGE=1000`) instead of the decayed finish. They train for 8,200 updates and are paired with the unchanged recipe's average at 8,200. `noresidual` and `relu` were mostly trained, so they keep the decayed finish and the decayed controls.

## Results

Scores are the share of the maximum possible, 120 points for each of the 340 pieces (40,800). Differences are in percentage points, so 100 points is 0.25. Raw points are in the CSVs.

### Removals, one at a time

Each against the unchanged recipe on the same seed, 8,192 paired greedy races, blocks 0–31. ± is race luck only. The first two used the decayed finish on both sides, the rest the running average.

| Arm | Seed | Score, of max | Against unchanged | Topped out | Unchanged |
|---|---|---:|---:|---:|---:|
| no residual layer | 642556484 | 65.0% | −0.15 ± 0.16 | 15.6% | 13.9% |
| no residual layer | 1103189712 | 65.3% | −0.27 ± 0.15 | 12.9% | 14.3% |
| **no residual layer** | **mean** | | **−0.21 ± 0.11** | | |
| plain ReLU | 642556484 | 63.4% | −1.71 ± 0.16 | 19.3% | 13.9% |
| plain ReLU | 1103189712 | 64.8% | −0.79 ± 0.16 | 12.4% | 14.3% |
| **plain ReLU** | **mean** | | **−1.25 ± 0.11** | | |
| empty board after topping out | 642556484 | 64.7% | −0.92 ± 0.16 | 13.4% | 11.3% |
| empty board after topping out | 1103189712 | 66.2% | +0.50 ± 0.16 | 13.9% | 13.9% |
| **empty board after topping out** | **mean** | | **−0.21 ± 0.11** | | |
| no slow copy | 642556484 | 65.4% | −0.25 ± 0.15 | 17.3% | 11.3% |
| no slow copy | 1103189712 | 64.7% | −0.98 ± 0.16 | 16.6% | 13.9% |
| **no slow copy** | **mean** | | **−0.62 ± 0.11** | | |
| no survival output | 642556484 | 66.4% | +0.75 ± 0.15 | 12.9% | 11.3% |
| no survival output | 1103189712 | 66.6% | +0.88 ± 0.16 | 15.9% | 13.9% |
| **no survival output** | **mean** | | **+0.82 ± 0.11** | | |
| Adam as published | 642556484 | 64.9% | −0.73 ± 0.15 | 15.9% | 11.3% |
| Adam as published | 1103189712 | 65.2% | −0.46 ± 0.16 | 12.4% | 13.9% |
| **Adam as published** | **mean** | | **−0.59 ± 0.11** | | |

**The well side has to be taken off.** Each network settles on a left or a right well, and [a right one is worth 0.91 ± 0.14](RESULTS.md#a-right-well-causes-a-higher-score) by itself. Both unchanged runs here are left. Taking 0.91 off each right-well run gives:

| Arm | Wells, seed 642556484 then 1103189712 | Raw mean | Corrected, each seed | Corrected mean |
|---|---|---:|---:|---:|
| no residual layer | left, left | −0.21 | −0.15, −0.27 | **−0.21 ± 0.11** |
| plain ReLU | left, right | −1.25 | −1.71, −1.70 | **−1.71 ± 0.13** |
| empty board after topping out | left, right | −0.21 | −0.92, −0.41 | **−0.67 ± 0.13** |
| no slow copy | right, left | −0.62 | −1.16, −0.98 | **−1.07 ± 0.13** |
| no survival output | right, right | +0.82 | −0.16, −0.03 | **−0.10 ± 0.18** |
| Adam as published | left, left | −0.59 | −0.73, −0.46 | **−0.59 ± 0.11** |

This correction was chosen on 22 December at about 13:49 UTC, after these results, and was measured on the unchanged recipe only. ± is race luck and the correction's own error, not other luck between seeds. From here on the 0.25 rule applies to the corrected mean. [Sides](results/ablations/removals-sides.csv).

- **The leak earns its place.** Plain ReLU loses clearly on both seeds. Why wasn't tested.
- **The residual layer is a candidate to drop.** It costs less than the 0.25 cutoff, though both seeds lean the same way. The four-seed test decides.
- **Starting again on an empty board is no longer a candidate.** The one seed that gained had also moved to a right well. Corrected, both seeds lose. Turbo8 found the same change stops collapses with 16 boards.
- **The survival output wasn't settled here.** Without it both seeds score more, but both of those runs settled on a right well and both unchanged ones on a left. [Four seeds with right wells throughout](#the-survival-output-again-every-run-with-a-right-well) are the better test.
- **The slow copy stays.** Both seeds lost, and more games topped out.
- **Adam stays as it is here**, without bias correction and with an epsilon of 1e-6. The published version changes both at once, so this doesn't say which one matters.
- **From here on every run is steered to a right well** at 2,400 updates (`STEER=2400` in [sweep.py](tools/sweep.py)), the unchanged recipe included, and compared with steered runs. No correction is needed.
- [Every race](results/ablations/removals-races.csv).

### The survival output again, every run with a right well

**Removing the survival output cost 0.30 ± 0.34 points of max over four seeds: not shown to be free, and not shown to cost anything.** All eight runs have a right well, so no correction is needed. ± on a seed is race luck only; on the mean it is the spread between the four seeds.

| Seed | Without it, of max | Unchanged | Difference | Topped out | Unchanged |
|---|---:|---:|---:|---:|---:|
| 642556484 | 66.4% | 66.8% | −0.40 ± 0.16 | 12.9% | 11.8% |
| 1103189712 | 66.6% | 66.6% | +0.02 ± 0.16 | 15.9% | 20.3% |
| 3626284108 | 66.3% | 65.9% | +0.37 ± 0.16 | 12.8% | 20.1% |
| 1285976916 | 64.9% | 66.1% | −1.19 ± 0.16 | 14.5% | 16.8% |
| **mean** | | | **−0.30 ± 0.34** | | |

- **It stays for now.** 0.30 is over the 0.25 cutoff, but only just. Without the last seed the mean would be about zero, and that is no reason to leave the seed out.
- **Luck between seeds is much bigger than race luck.** The difference varies by 0.67 from seed to seed. If other arms vary as much, a two-seed mean has an error of about 0.5, not the 0.11 to 0.18 shown in the tables above. ReLU (1.71) and no slow copy (1.07) are still clear or likely losses. The residual layer (0.21), the empty board (0.67) and Adam as published (0.59) are not settled by two seeds.
- Seeds 642556484 and 1103189712 without the output settled right by themselves and weren't steered. The other six were steered at 2,400 updates.
- [Every race, controls included](results/ablations/steered-races.csv).

### One pass, every run with a right well

**One pass instead of three costs 3.09 ± 0.22 points of max, so three passes stay.** Seed 642556484 scores 63.9% against 66.8% (−2.87 ± 0.16 race luck), seed 1103189712 63.2% against 66.6% (−3.32 ± 0.15). ± on the mean is the spread between two seeds. It took about 5,000 seconds of training against 5,300, on a shared machine, so it saves little time. It was tried at the same number of updates and the same rate only; a higher rate might recover some of it. [Every race](results/ablations/steered-races.csv).

### A plainer clock, and separate games

**Both parts stay.** Against steered unchanged runs on the same seeds, 8,192 paired greedy races each, blocks 0–31. ± on a seed is race luck, on a mean the spread between two seeds.

| Arm | Seed | Score, of max | Against unchanged | Topped out | Unchanged |
|---|---|---:|---:|---:|---:|
| plain clock | 642556484 | 65.7% | −1.09 ± 0.15 | 12.0% | 11.8% |
| plain clock | 1103189712 | 65.6% | −0.96 ± 0.15 | 15.6% | 20.3% |
| **plain clock** | **mean** | | **−1.03 ± 0.06** | | |
| separate games | 642556484 | 39.7% | −27.10 ± 0.18 | 62.2% | 11.8% |
| separate games | 1103189712 | 33.6% | −32.99 ± 0.18 | 63.8% | 20.3% |
| **separate games** | **mean** | | **−30.0 ± 2.9** | | |

- **The plain clock probably costs about 1.** The two seeds agree, but closer than luck between seeds usually allows, so the ±0.06 is too small to believe. The four-seed test of the survival output suggests an error nearer 0.5.
- **Separate games get stuck.** The score in training nearly levels off by about 1,500 updates, on both seeds. By then the unchanged recipe is far ahead and still climbing.
- **That loss was too big to take on trust, so the code was checked.** Targets stop at the end of a game. All boards start on the same clock, but by the end of the run the clocks were spread over the whole race. Deaths in training match deaths in the races.
- **The clock is what matters here, not the empty board after a death.** That change alone, with the clock running on, cost 0.67 with the side taken off. Separate games differ from it in two ways: the board is also emptied when the clock reaches 0, and the clock goes back to 340 after a death. Which of the two gets training stuck, and why, wasn't tested.
- One separate-games run had no clear well until 7,200 updates, so `STEER` left it alone until then. It was right by itself.
- [Every race](results/ablations/steered-races.csv).

### Predicting the spread of points still to come, for training only

**Closed: no gain at weight 0.1 or 1 on this recipe.** Weight 1 comes to +0.05 ± 0.29 points of max over four seeds, weight 0.1 to −0.31 ± 0.19 over two. The survival output is replaced by 112 outputs that predict how the points still to come are distributed (`-DSURVIVAL=0 -DSPREAD=1 -DSPREADWEIGHT=.1f` or `1.f`). They only shape the shared layers in training, and never choose a move. Points of max, 8,192 paired greedy races a seed, blocks 0–31, every run with a right well. ± on a seed is race luck, on a mean the spread between its seeds, which is a poor guide at weight 0.1, with only two.

| Weight | Seed | Score, of max | Against unchanged | Against no survival output | Topped out |
|---|---|---:|---:|---:|---:|
| 0.1 | 642556484 | 66.3% | −0.50 ± 0.15 | −0.11 ± 0.16 | 13.5% |
| 0.1 | 1103189712 | 66.4% | −0.12 ± 0.16 | −0.15 ± 0.16 | 14.0% |
| **0.1** | **mean** | | **−0.31 ± 0.19** | **−0.13** | |
| 1 | 642556484 | 66.1% | −0.66 ± 0.15 | −0.26 ± 0.16 | 11.6% |
| 1 | 1103189712 | 66.5% | −0.05 ± 0.16 | −0.07 ± 0.16 | 13.6% |
| 1 | 3626284108 | 66.7% | +0.74 ± 0.16 | +0.37 ± 0.17 | 13.6% |
| 1 | 1285976916 | 66.3% | +0.18 ± 0.16 | +1.37 ± 0.16 | 10.8% |
| **1** | **mean of 4** | | **+0.05 ± 0.29** | **+0.35 ± 0.37** | |

- **A gain or loss of about 0.5 could still hide in this.** It would take many more seeds to see, and the outputs are an extra part, so they'd have to earn their place.
- **Fewer races topped out at weight 1:** 11.6%, 13.6%, 13.6% and 10.8%, against 11.8%, 20.3%, 20.1% and 16.8% unchanged. That was noticed afterwards and made no difference to the score.
- **It says nothing about other starting points.** The outputs may still help a weaker recipe, or another kind of training.
- **The outputs did learn.** Played on from 64 training boards, 1,280 games a network, the results fall close to evenly over the predicted spread: 10–16% in the lowest tenth and 5–8% in the highest, where 10% would be perfect.
- **Their pull is real at weight 1.** On the last shared layer it is 26% to 75% of the points output's, against 4% and 5% at weight 0.1. Weight 0.01 would be about 0.5%, so those runs were stopped partway, before any race.
- [Every race](results/ablations/steered-races.csv).

### Everything droppable together: the rule, written before the runs

Written on 22 December at 18:53 UTC, before either arm had started. Two arms, on the four seeds of the survival test, 8,200 updates, every run steered to a right well, against the same four steered unchanged runs, 8,192 paired greedy races a seed on blocks 0–31:

- **A** drops the residual layer and the survival output: `-DRESIDUAL=0 -DSURVIVAL=0`.
- **B** also restarts on an empty board and uses Adam as published: `-DRESTART=1 -DPLAINADAM=1` as well. Those two had the worst means of the unsettled removals.

The error is the spread between the four seeds. For each arm, on the mean difference from unchanged:

- **Level: −0.25 or better.** The parts go.
- **Worse: below −0.25, and more than twice its error below zero.** The parts stay.
- **Anything else is unresolved.** Four new seeds are added to that arm and to the unchanged recipe, and the mean of all eight alone decides, at −0.25. No seeds are added after that.

If both are level, B is the recipe. If only one is, that one is. Both means are reported whatever they say. With four seeds the error is likely to be about 0.3, so "level" will mean no loss was seen, not that there is none.

**Arm A is unresolved: −0.32 ± 0.19 points of max on the NES score, over four seeds.** That is below −0.25, but less than twice its error below zero. In Tetrises a race, now the main measure, it is −0.13 ± 0.07, about 20.55 against 20.68. The rule asks for four more seeds. **They won't be run, so arm A stays unresolved, not level.** Andrew has made Tetrises the score, and this recipe is paid for NES score. The same removals will be tested on a recipe paid for Tetrises only, with a new rule written first.

**Arm B stops at two seeds, for the same reason,** so its rule can't be applied. Seeds 642556484 and 1103189712 were nearly finished, and the other two were never started. On NES score B lost 2.81 and 0.37 points of max (64.0% and 66.2%), and in Tetrises a race 1.04 and 0.15 (19.80 and 20.63). Both means are worse than arm A's, but two seeds this far apart settle nothing.

| Seed | NES score, of max | Against unchanged | Tetrises a race | Against unchanged | Topped out | Unchanged |
|---|---:|---:|---:|---:|---:|---:|
| 642556484 | 66.0% | −0.76 ± 0.16 | 20.55 | −0.29 ± 0.06 | 15.1% | 11.8% |
| 1103189712 | 66.5% | −0.01 ± 0.15 | 20.78 | −0.00 ± 0.06 | 15.2% | 20.3% |
| 3626284108 | 66.0% | +0.02 ± 0.15 | 20.49 | −0.01 ± 0.06 | 18.4% | 20.1% |
| 1285976916 | 65.6% | −0.51 ± 0.16 | 20.38 | −0.20 ± 0.06 | 15.7% | 16.8% |
| **mean** | | **−0.32 ± 0.19** | | **−0.13 ± 0.07** | | |

Against the runs without the survival output, which still have the residual layer, it is −0.02 ± 0.24. So nothing here suggests that the residual layer is what costs. That comparison wasn't part of the rule. [Every race](results/ablations/steered-races.csv).

### Paid for Tetrises only

Tetrises are the score now, so this is the recipe to simplify from here on: the same recipe with `-DTETRIS_ONLY=1 -DNESFIRST=1000`. It is paid the usual line scores for its first 1,000 updates and for Tetrises only after that, in the targets and in the choice of moves.

**It makes 0.17 ± 0.06 more Tetrises a race than the same recipe paid for NES score throughout, and is ahead on all four seeds.** Its NES score is 0.25 ± 0.12 points of max lower, and it tops out more: 29% of races against 17%. 8,200 updates, right wells, 8,192 paired greedy 340-piece races a seed, blocks 0–31. ± on a seed is race luck, on a mean the spread between seeds. Four seeds make this likely, not certain.

| Seed | Tetrises a race | Paid for NES score | Difference | NES score, of max | Difference | Topped out | Paid for NES score |
|---|---:|---:|---:|---:|---:|---:|---:|
| 642556484 | 20.92 | 20.84 | +0.08 ± 0.06 | 66.3% | −0.47 | 29.2% | 11.8% |
| 1103189712 | 20.84 | 20.78 | +0.06 ± 0.06 | 66.1% | −0.44 | 29.2% | 20.3% |
| 3626284108 | 20.83 | 20.51 | +0.32 ± 0.06 | 66.0% | +0.05 | 34.4% | 20.1% |
| 1285976916 | 20.79 | 20.58 | +0.21 ± 0.06 | 66.0% | −0.14 | 23.2% | 16.8% |
| **mean** | **20.84** | **20.68** | **+0.17 ± 0.06** | | **−0.25 ± 0.12** | | |

**The start on line scores is needed for reliability.** Paid for Tetrises only from random weights, seeds 642556484 and 1285976916 locked up for good: every board was full, and a dead board is replaced by a copy of another one. The other two took off, by about 200 and 600 updates. An empty board after a death stops the lock-up, but isn't enough: at 1,000 updates one seed of four had still not made a Tetris, and another had levelled off at about 20 per 1,000 pieces, where the rest made 40 to 50. With the start, all four seeds learned. Only 1,000 updates was tried. [Races](results/tetris-recipe/races.csv), [take-off](results/tetris-recipe/take-off.csv).

**The rule for removing parts from it, written at 00:36 UTC on 23 December, before any of these runs.** Tetrises a race is the measure, over eight seeds: the four above and 1414213562, 1732050807, 2236067977 and 2645751311. Everything else is as above. Two arms:

- **R** drops the residual layer: `-DRESIDUAL=0`.
- **RS** drops the residual layer and the survival output: `-DRESIDUAL=0 -DSURVIVAL=0`.

For each, on the mean difference from unchanged, with the spread between the eight seeds as the error:

- **Level: −0.10 or better.** The parts go. (0.10 Tetrises is about 0.3 points of max on the old scale.)
- **Worse: below −0.10, and more than twice the error below zero.** The parts stay.
- **Anything else: unresolved, and the parts stay.** No seeds are added.

If RS is level it is the recipe. If only R is, R is. The empty board and Adam as published aren't tried again: each lost about 0.6 points of max alone, and dropping both as well took one seed down by a whole Tetris.

**Result, 23 December: both are level, so the residual layer and the survival output go.** Without both, the recipe makes +0.06 ± 0.08 Tetrises a race against unchanged; without the residual layer alone, +0.00 ± 0.07. ± on a seed is race luck, on a mean the spread between the eight seeds.

| Seed | Unchanged | R | Difference | RS | Difference |
|---|---:|---:|---:|---:|---:|
| 642556484 | 20.92 | 20.69 | −0.24 ± 0.06 | 20.74 | −0.19 ± 0.06 |
| 1103189712 | 20.84 | 20.82 | −0.02 ± 0.06 | 21.07 | +0.22 ± 0.06 |
| 3626284108 | 20.83 | 20.82 | −0.01 ± 0.06 | 20.85 | +0.02 ± 0.06 |
| 1285976916 | 20.79 | 20.55 | −0.24 ± 0.06 | 20.65 | −0.15 ± 0.06 |
| 1414213562 | 20.46 | 20.78 | +0.32 ± 0.06 | 20.83 | +0.38 ± 0.06 |
| 1732050807 | 20.95 | 20.93 | −0.02 ± 0.06 | 20.81 | −0.14 ± 0.06 |
| 2236067977 | 20.89 | 21.01 | +0.12 ± 0.06 | 20.92 | +0.03 ± 0.06 |
| 2645751311 | 20.59 | 20.68 | +0.09 ± 0.06 | 20.93 | +0.33 ± 0.06 |
| **mean** | **20.78** | **20.79** | **+0.00 ± 0.07** | **20.85** | **+0.06 ± 0.08** |

RS makes 20.85 Tetrises, 61.3% of the most possible. In NES score R is +0.05 ± 0.17 points of max and RS +0.19 ± 0.19. RS tops out in 26% of races, R in 27% and unchanged in 31%. All 24 runs were steered at 2,400 updates and none collapsed.

- **Level, not better.** The mean of RS is less than one error above zero, and single seeds run from −0.19 to +0.38.
- **Only at 8,200 updates.** RS is level [with search too](#with-search-at-equal-time). At 27,800 updates RS [stays inside the limit with search](#at-full-length-without-the-residual-layer-and-the-survival-output), but it looks slightly behind there. R hasn't been tried in a longer run.
- **The network gets smaller:** 47,673 of the 51,898 weights are still used. The model file keeps its size, with zeros for the parts left out, so any program built for this shape plays it correctly. These 16 networks were saved before that: they hold untrained weights in the missing layer, and need `-DRESIDUAL=0` in `race`.

So this became the recipe to simplify from:

```bash
make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DEXPECT=1 -DRATE=.0005f -DAVERAGE=1000 -DTETRIS_ONLY=1 -DNESFIRST=1000 -DRESIDUAL=0 -DSURVIVAL=0" build/train build/race
build/train SEED 8200
```

Steering the well is [one more step](#optional-steer-the-well-to-the-right), and these results include it. Every race: `R-SEED`, `RS-SEED` and, for the four new seeds, `unchanged-SEED` in [results/tetris-recipe](results/tetris-recipe). The other four unchanged seeds are `tetrises-after-1000` in [races.csv](results/tetris-recipe/races.csv).

#### With search at equal time

**RS is level with search too: +0.005 ± 0.043 Tetrises a race.** Both sides make 23.71 with the luck out, 69.7% of the most possible. So both parts stay out. The [plan and rule](PLAN.md#the-simple-recipe-with-parts-left-out-with-search-at-8200-updates-fixed-23-december-0424-utc-before-any-race) were fixed before any race: the same eight pairs at 8,200 updates, search up to three pieces ahead, 1,024 paired races a network, blocks 0–3. ± on a seed is race luck, on a mean the spread between the eight seeds.

| Seed | Unchanged | RS | Difference | Plain difference | Unchanged topped out | RS |
|---|---:|---:|---:|---:|---:|---:|
| 642556484 | 23.75 | 23.79 | +0.04 ± 0.04 | +0.15 ± 0.12 | 17.8% | 14.1% |
| 1103189712 | 23.71 | 23.76 | +0.05 ± 0.04 | −0.13 ± 0.12 | 18.1% | 14.4% |
| 3626284108 | 23.66 | 23.73 | +0.07 ± 0.04 | +0.05 ± 0.12 | 19.6% | 18.0% |
| 1285976916 | 23.77 | 23.61 | −0.16 ± 0.04 | −0.03 ± 0.13 | 18.0% | 13.0% |
| 1414213562 | 23.63 | 23.74 | +0.10 ± 0.04 | −0.06 ± 0.12 | 17.7% | 17.6% |
| 1732050807 | 23.84 | 23.63 | −0.21 ± 0.04 | −0.30 ± 0.13 | 21.7% | 15.9% |
| 2236067977 | 23.70 | 23.71 | +0.01 ± 0.04 | +0.33 ± 0.14 | 21.5% | 17.3% |
| 2645751311 | 23.58 | 23.70 | +0.12 ± 0.04 | +0.11 ± 0.13 | 20.5% | 13.5% |
| **mean** | **23.70** | **23.71** | **+0.005 ± 0.043** | **+0.015 ± 0.068** | **19.3%** | **15.5%** |

- **Time:** RS took 1.014 times as long a move in these races. It takes about a quarter less time at the same price, and spends that on more search.
- **It tops out less:** 3.9 ± 0.8 fewer races in 100, on all eight seeds. The rule doesn't use this.
- **NES score:** +0.07 ± 0.19 points of max.
- **Luck** averages −44 ± 46 points a race for RS and −58 ± 47 for unchanged, so the correction isn't leaning either way.

[Every race with its luck](results/tetris-recipe/search-races.csv.gz), [timing](results/tetris-recipe/search-timing.csv).

#### At full length, with search

**Paid for Tetrises only, the simple recipe makes 0.22 ± 0.02 more Tetrises a race than the same recipe paid for NES score, and is ahead on all four seeds.** The 95% range is +0.15 to +0.29. The [plan](PLAN.md#the-simple-recipe-at-full-length-paid-for-tetrises-fixed-23-december-before-any-race) asked for +0.10 and three seeds of four, so this counts as better. It makes 23.95 of the 34 possible (70.4%) against 23.73 (69.8%). 27,800 updates, about 4 core-hours a network, right wells, search up to three pieces ahead at equal time, 2,048 paired races a network, blocks 0–7. Luck is taken out. ± on a seed is race luck, on a mean the spread between the four seeds.

| Seed | Paid for Tetrises | Paid for NES score | Difference | Plain difference | Topped out | Paid for NES score |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 23.92 | 23.73 | +0.19 ± 0.03 | +0.10 ± 0.08 | 13.9% | 3.5% |
| 2501002904 | 23.92 | 23.73 | +0.18 ± 0.03 | +0.20 ± 0.08 | 12.9% | 5.0% |
| 1275129357 | 23.99 | 23.72 | +0.27 ± 0.03 | +0.26 ± 0.09 | 14.8% | 5.8% |
| 642556484 | 23.99 | 23.75 | +0.23 ± 0.03 | +0.11 ± 0.08 | 15.9% | 3.7% |
| **mean** | **23.95** | **23.73** | **+0.22 ± 0.02** | **+0.17 ± 0.04** | **14.4%** | **4.5%** |

- **The cost is topping out,** three times as often. NES score is 0.19 ± 0.11 points of max lower. The Tetris rate is 74.8% against 73.0%.
- **It's level with [taught seed 1](RESULTS.md#taught-by-the-two-5x-networks): 0.00 ± 0.02 Tetrises a race,** 95% range −0.07 to +0.07, two seeds ahead and two behind. Seed 1 plays at price .00115 on the same races. It needed two 5x networks to teach it, and this recipe starts from random weights. Seed 1 tops out in 3.7% of races and is 0.84 ± 0.06 points of max ahead in NES score. This ± leaves out that seed 1 is a single network. Without luck taken out the recipe is 0.09 ± 0.02 behind, so level rests on that correction.
- **It isn't level with the [best player](RESULTS.md#best-player-at-340-pieces-confirmed).** That one is taught, trained for Tetrises, and uses a search fitted to it. They haven't raced each other. On other races it beat taught seed 1 by 0.32 ± 0.02.
- **Time:** the price of the new networks, .00088, was set from [timing alone](results/tetris-full/timing.csv) before their races, at 1.02 ± 0.04 of the others' time a move. In the races themselves they asked the network 1.6% more often a move. Clock times there can't be compared, because the machine was busy with other work.
- **Without search** the lead is about the same: +0.17, +0.19, +0.22 and +0.28 in the table's order, over blocks 0–31 (21.63 against 21.42 on average).
- **Luck** averages −76 points a race for the new networks and −11 for the others, each within two standard errors of zero on every seed. That is why the plain lead is smaller.

Networks: `models/onephase-tetris-SEED-27800-avg1000.bin` and `models/onephase-SEED-27800-avg1000.bin`. [Every race with its luck](results/tetris-full/races.csv.gz).

#### Trained on for 24,000 more updates

**The simple recipe doesn't catch Tetris-only 1, the taught network trained on for Tetrises, by going on in the same way. It makes 0.15 ± 0.02 fewer Tetrises a race with search, and all four seeds are behind.** The 95% range is −0.19 to −0.10. By [the rule fixed beforehand](PLAN.md#are-the-teachers-needed-for-the-record-the-simple-recipe-trained-on-for-longer-fixed-23-december-1058-utc-before-any-race), the teachers are still needed at this length.

The four networks paid for Tetrises went on from 27,800 updates to 51,800 at a rate of .0001, averaged over the last 3,000, as Tetris-only 1 did. Same standard search up to three pieces ahead, equal time, 2,048 paired races a network, blocks 16–23, luck taken out. ± on a seed is race luck, on a mean the spread between the four seeds.

| Seed | At 27,800 | At 51,800 | Added | Less Tetris-only 1 | Plain difference | Topped out |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 23.98 | 23.97 | −0.01 ± 0.03 | −0.19 ± 0.03 | −0.19 ± 0.08 | 13.0% |
| 2501002904 | 23.96 | 24.03 | +0.08 ± 0.03 | −0.13 ± 0.03 | −0.12 ± 0.08 | 14.6% |
| 1275129357 | 23.99 | 24.03 | +0.04 ± 0.03 | −0.13 ± 0.03 | −0.13 ± 0.08 | 14.2% |
| 642556484 | 24.02 | 24.03 | +0.01 ± 0.03 | −0.14 ± 0.03 | −0.18 ± 0.09 | 16.5% |
| **mean** | **23.99 (70.5%)** | **24.02 (70.6%)** | **+0.03 ± 0.02** | **−0.15 ± 0.02** | **−0.15 ± 0.02** | **14.6%** |

Tetris-only 1 makes 24.16 (71.1% of the 34 possible) and tops out in 15.2% of races. Its partner from the other taught seed, Tetris-only 2, makes 24.15, and the recipe is 0.13 ± 0.02 behind that.

- **With search, the extra training added too little to tell from nothing:** +0.03 ± 0.02, 95% range −0.03 to +0.09. Plain, it's 0.00 ± 0.07. At the same price the longer-trained networks also looked at 4% more boards, which helps them slightly. This comparison wasn't in the plan and decides nothing.
- **Without search it added 0.28 ± 0.03,** all four seeds, over blocks 0–31: 21.63 to 21.92. Tetris-only 1 makes 22.43 there, so search hides most of what separates these networks.
- **NES score** is 0.40 ± 0.05 points of max behind Tetris-only 1. The Tetris rate is 75.1% against 75.5%.
- **Not included in the ±:** Tetris-only 1 and 2 are single networks. They agree to 0.02. They also had about 48,000 updates of self-play and their teaching, against 51,800 from random weights here, so only the last 24,000 updates are matched.
- **Time:** the recipe plays at price .00079 against .001, set from [timing alone](results/tetris-full/timing-on.csv) before any race, at 1.02 ± 0.02 of the others' time a move. In the races both looked at about 1,020 boards a move.
- **Cost:** about 4 core-hours a network for the extra updates, on top of about 4 before.

Networks: `models/onephase-tetris-SEED-51800-avg3000.bin`. Every race: [with search and its luck](results/tetris-full/races-on.csv.gz), [without search](results/tetris-full/races-on-no-search.csv.gz).

#### The record's last step, without a teacher

**Fitting a recipe network to games played out from its own positions adds 0.06 ± 0.01 Tetrises a race with search, but doesn't reach the record.** Both networks tried gained. They are still 0.07 ± 0.02 behind Tetris-only 1, the taught network the record was made from, and 0.16 ± 0.02 behind the [record network](RESULTS.md#a-second-record-in-tetrises). By [the rule fixed beforehand](PLAN.md#can-a-network-that-never-had-a-teacher-reach-the-record-by-the-same-last-step-fixed-23-december-1721-utc-before-any-of-its-labels), reaching it meant 0.05 behind or better.

Each network played its own races, played on from about 106,000 of its own positions (6 playouts of 10 pieces a landing), and was fitted to the results through the search. No label came from another network. 340 pieces, blocks 16–31, 4,096 paired races a network, standard search up to three pieces ahead, luck taken out. ± is race luck throughout.

| | Start | After the step | Gain | Less Tetris-only 1 | Less the record network |
|---|---:|---:|---:|---:|---:|
| 2501002904 | 24.04 | 24.08 | +0.038 ± 0.018 | −0.086 ± 0.019 | −0.181 ± 0.019 |
| 1275129357 | 24.03 | 24.11 | +0.084 ± 0.019 | −0.049 ± 0.019 | −0.144 ± 0.020 |
| **mean of the two** | **24.03 (70.7%)** | **24.10 (70.9%)** | **+0.061 ± 0.013** | **−0.068 ± 0.016** | **−0.163 ± 0.017** |
| 95% range | | | +0.04 to +0.09 | −0.10 to −0.04 | −0.20 to −0.13 |

On the same races Tetris-only 1 makes 24.16 (71.1% of the 34 possible) and the record network 24.26 (71.3%).

- **Two networks say little about others.** The ranges are for these two. Their gains differ by 0.05, and the first passed its test by a hair, at 2.06 standard errors where the plan asked for more than 2.
- **The step isn't shown to work less well here.** The record network leads Tetris-only 1, its own start, by 0.095 ± 0.019 on these races, against 0.061 ± 0.013. It had a second kind of label and seven times as many positions.
- **Most of what's missing was missing before the step.** The two starts are 0.129 ± 0.016 behind Tetris-only 1 here.
- **Plain differences,** luck left in: +0.10 over the starts, −0.04 against Tetris-only 1, −0.17 against the record network.
- **Other scores** (after the step, starts, Tetris-only 1, record network): Tetris rate 75.7%, 75.2%, 75.5%, 76.1%. Topped out 15.4%, 14.1%, 14.8%, 19.3%. NES score, % of max: 74.4, 74.2, 74.6, 74.9.
- **Not quite equal search.** Prices were set to match on block 60. In the races the fitted networks looked at 3% and 5% more boards a move than their starts, and at about 11% more than the record network. That flatters them slightly.
- **Not the record's own search.** That uses a pruner and table made for Tetris-only 1, so these scores are lower than the record's 24.51, which is also on other blocks.
- **Development races.** The starts and Tetris-only 1 had played blocks 16–23 before, and Tetris-only 1 was picked over taught seed 1 on 24–31.
- **What isn't the networks' own:** the shared pruner and the two-ahead table, which only decide which landings are looked at.
- **Cost:** about 12 core-hours a network from random weights: 4 for the first 27,800 updates, 4 for the next 24,000, 4 for the playouts and a quarter of an hour for the fit.

Networks: `models/playouts/onephase-tetris-SEED-playouts.bin`. [Every race with its luck](results/tetris-full/races-playouts.csv.gz).

#### At full length, without the residual layer and the survival output

**The two parts can go at full length, by the rule, but probably at a small cost.** With search at equal time, RS makes 0.069 ± 0.029 fewer Tetrises a race than the unchanged recipe, and is behind on all four seeds. The [rule](PLAN.md#the-simple-recipe-at-full-length-paid-for-tetrises-fixed-23-december-before-any-race) let them go at −0.10 or better. The 95% range on four seeds is −0.16 to +0.02, so neither no loss nor a loss a little over the limit is ruled out. RS makes 23.88 of the 34 possible (70.2%), unchanged 23.95 (70.4%). Same seeds, races, search and judge as above, luck out, ± on a seed is race luck and on a mean the spread between the four seeds.

| Seed | Unchanged | RS | Difference | Plain difference | Unchanged topped out | RS |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 23.92 | 23.89 | −0.02 ± 0.03 | +0.07 ± 0.08 | 13.9% | 13.9% |
| 2501002904 | 23.92 | 23.89 | −0.03 ± 0.03 | −0.12 ± 0.09 | 12.9% | 14.6% |
| 1275129357 | 23.99 | 23.84 | −0.15 ± 0.03 | −0.13 ± 0.08 | 14.8% | 12.8% |
| 642556484 | 23.99 | 23.91 | −0.08 ± 0.03 | +0.06 ± 0.08 | 15.9% | 14.2% |
| **mean** | **23.95** | **23.88** | **−0.07 ± 0.03** | **−0.03 ± 0.06** | **14.4%** | **13.9%** |

- **Without search the loss is clearer: −0.21 ± 0.08.** RS makes 21.42 and unchanged 21.63, over 8,192 races a network, blocks 0–31. In the table's order the differences are +0.01, −0.27, −0.31 and −0.28. At 8,200 updates the two were level without search (+0.06 ± 0.08), so the parts may start to earn something in longer runs.
- **What dropping them saves:** about 4,200 weights of 51,900 (8%), and 16% of the time an update (305 milliseconds against 363, one timing). With search a move takes less time at the same price, and RS spends that on more search.
- **Against the others:** RS is 0.15 ± 0.01 ahead of the networks paid for NES score, and 0.07 ± 0.01 behind taught seed 1.
- NES score is −0.09 ± 0.15 points of max and the Tetris rate 74.8% for both.
- **Time:** price .0007, set from [timing alone](results/tetris-full/RS-timing.csv) before the races, at 0.996 of the time a move of the networks paid for NES score. The unchanged side was at 1.02 ± 0.04.

Networks: `models/RS-SEED-27800-avg1000.bin`, with the residual layer's unused weights set to 0, so they play the same in either build. [Every race with its luck](results/tetris-full/RS-races.csv.gz), [races without search](results/tetris-recipe) as `RS-SEED-27800-races.csv.gz`.

### Reading the board by rows only

**Result, 23 December: the column half goes.** With search at equal time, rows only is level: +0.002 ± 0.011 Tetrises a race over eight seeds, 23.71 for both. Without search it's worse by 0.16 ± 0.04, well under the 0.50 that would have kept the columns. An update takes 0.46 times as long. That leaves about 32,800 weights.


**Written at 04:40 UTC on 23 December, before any of these runs.** The network reads the board twice, by rows and by columns. Can the column half go? `-DCOLF=0`, on top of [the recipe without the residual layer and the survival output](#paid-for-tetrises-only) (RS), which is the unchanged side here. That leaves about 32,800 weights of 47,673. If RS turns out worse with search in the races now running, this waits. (It [didn't](#with-search-at-equal-time). The runs started at 05:44 UTC.)

- **Runs:** the same eight seeds, 8,200 updates, steered to a right well at 2,400, as before. Nothing is chosen on the way.
- **Declared test: equal updates, without search.** Tetrises a race, 8,192 paired races a seed, blocks 0–31, with the spread between the eight seeds as the error. Level is −0.10 or better. Worse is below −0.10 and more than twice the error below zero. Anything else is unresolved.
- **Then with search at equal time,** set up and judged as in [the plan for RS](PLAN.md#the-simple-recipe-with-parts-left-out-with-search-at-8200-updates-fixed-23-december-0424-utc-before-any-race), with a price set from timing alone. It's skipped only if the loss without search is more than 0.50.
- **The columns go** if they're level with search, unless they're worse without it by more than 0.50. If they're level without search but not with it, they stay.
- **Beside it:** seconds an update with both trainers side by side, and time a move with search.
- No seeds or races are added.

**Without search: worse, by 0.16 ± 0.04 Tetrises a race,** and behind on seven seeds of eight. That's under the 0.50 at which the search races would be skipped, so they come next and decide it. 8,200 updates, 8,192 paired races a seed, blocks 0–31. ± on a seed is race luck, on the mean the spread between seeds.

| Seed | Rows and columns (RS) | Rows only | Difference | NES score, points of max | RS topped out | Rows only |
|---|---:|---:|---:|---:|---:|---:|
| 642556484 | 20.74 | 20.52 | −0.22 ± 0.06 | −0.47 | 24.3% | 28.3% |
| 1103189712 | 21.07 | 20.95 | −0.11 ± 0.06 | −0.29 | 26.1% | 27.9% |
| 3626284108 | 20.85 | 20.90 | +0.05 ± 0.06 | +0.10 | 29.8% | 24.7% |
| 1285976916 | 20.65 | 20.47 | −0.17 ± 0.06 | −0.45 | 23.6% | 24.4% |
| 1414213562 | 20.83 | 20.49 | −0.34 ± 0.06 | −0.89 | 26.4% | 26.0% |
| 1732050807 | 20.81 | 20.60 | −0.21 ± 0.06 | −0.52 | 25.8% | 29.3% |
| 2236067977 | 20.92 | 20.82 | −0.10 ± 0.06 | −0.17 | 28.5% | 24.1% |
| 2645751311 | 20.93 | 20.71 | −0.21 ± 0.06 | −0.51 | 23.7% | 25.1% |
| **mean** | **20.85** | **20.68** | **−0.16 ± 0.04** | **−0.40 ± 0.10** | **26.0%** | **26.2%** |

That's 60.8% of the most possible against 61.3%. All eight have a right well, checked in their races, and none collapsed.

- **An update takes 0.46 times as long:** 600 updates from the start in 120 seconds against 261, two of each at once on one machine. So this is a comparison at equal updates, not at equal training time, where rows only could do about twice as many.
- **Price for the search races, fixed at 07:12 UTC from [timing](results/tetris-recipe/rows-search-timing.csv) alone, before any race:** .00042 for rows only, at 1.010 ± 0.022 of RS's time a move at .00068. At .0004 it was 1.041 and at .00038 1.069. RS's side is [its races above](#with-search-at-equal-time), already run on the same pieces: blocks 0–3, 1,024 a network.

**With search at equal time: level, +0.002 ± 0.011.** Luck out, 1,024 paired races a network. Both make 23.71, 69.7% of the most possible. So the columns go, by the rule.

| Seed | RS | Rows only | Difference | Plain difference | RS topped out | Rows only |
|---|---:|---:|---:|---:|---:|---:|
| 642556484 | 23.79 | 23.72 | −0.07 ± 0.04 | −0.20 ± 0.12 | 14.1% | 16.5% |
| 1103189712 | 23.76 | 23.78 | +0.02 ± 0.04 | +0.00 ± 0.13 | 14.4% | 18.1% |
| 3626284108 | 23.73 | 23.74 | +0.01 ± 0.04 | −0.03 ± 0.12 | 18.0% | 15.6% |
| 1285976916 | 23.61 | 23.64 | +0.03 ± 0.04 | −0.13 ± 0.12 | 13.0% | 14.8% |
| 1414213562 | 23.74 | 23.72 | −0.02 ± 0.04 | +0.09 ± 0.12 | 17.6% | 15.9% |
| 1732050807 | 23.63 | 23.65 | +0.02 ± 0.04 | +0.09 ± 0.13 | 15.9% | 17.8% |
| 2236067977 | 23.71 | 23.72 | +0.01 ± 0.04 | −0.09 ± 0.12 | 17.3% | 15.1% |
| 2645751311 | 23.70 | 23.73 | +0.02 ± 0.04 | +0.13 ± 0.12 | 13.5% | 15.7% |
| **mean** | **23.71** | **23.71** | **+0.002 ± 0.011** | **−0.018 ± 0.041** | **15.5%** | **16.2%** |

- **Time needed a second look.** Rows only took 1.17 times as long a move in these races, but RS's were run two hours earlier. Run again side by side, 1,024 of the same races each, rows only took 0.950 ± 0.026 times as long, and every game was the same ([timing](results/tetris-recipe/rows-search-retiming.csv)). So the machine had been slower the second time. Rows only had, if anything, slightly less time. The price wasn't changed.
- **NES score:** −0.03 ± 0.11 points of max. **Topping out:** 0.7 ± 0.8 more races in 100. **Luck** averages −70 ± 45 points a race against −44 ± 46.
- **For play without search the columns are still worth 0.16 ± 0.04 Tetrises,** at equal updates and more than twice the training time. Rows only trained for the same time hasn't been tried.
- **It holds at full length:** [the columns can go there too](#rows-only-at-full-length).

Every race: `rows-SEED` without search and [with it](results/tetris-recipe/rows-search-races.csv.gz), in [results/tetris-recipe](results/tetris-recipe).

So this became the recipe to simplify from:

```bash
make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DEXPECT=1 -DRATE=.0005f -DAVERAGE=1000 -DTETRIS_ONLY=1 -DNESFIRST=1000 -DRESIDUAL=0 -DSURVIVAL=0 -DCOLF=0" build/train build/race
build/train SEED 8200
```

#### Rows only at full length

**The columns can go at full length too.** With search at equal time, rows only is level after the same 27,800 updates, −0.028 ± 0.025 Tetrises a race, and slightly ahead after the same training time, +0.069 ± 0.016. The [plan](PLAN.md#rows-only-at-full-length-fixed-23-december-0825-utc-before-any-of-these-runs) let them go at −0.10 or better at equal updates. It asked for +0.10 at equal training time to call rows only better, so that's not shown, though it leads on all four seeds.

The other side is RS, rows and columns [without the residual layer and the survival output](#at-full-length-without-the-residual-layer-and-the-survival-output). 2,048 paired races a network, blocks 0–7, luck out. ± on a seed is race luck, on a mean the spread between the four seeds.

| Seed | RS | Rows only, 27,800 updates | Difference | Rows only, 52,800 updates | Difference |
|---|---:|---:|---:|---:|---:|
| 2469936583 | 23.89 | 23.94 | +0.04 ± 0.03 | 24.00 | +0.11 ± 0.03 |
| 2501002904 | 23.89 | 23.85 | −0.04 ± 0.03 | 23.96 | +0.06 ± 0.03 |
| 1275129357 | 23.84 | 23.78 | −0.06 ± 0.03 | 23.88 | +0.04 ± 0.03 |
| 642556484 | 23.91 | 23.85 | −0.06 ± 0.03 | 23.97 | +0.06 ± 0.03 |
| **mean** | **23.88** (70.2%) | **23.85** (70.2%) | **−0.03 ± 0.02** | **23.95** (70.4%) | **+0.07 ± 0.02** |
| Plain difference | | | 0.00 ± 0.05 | | +0.11 ± 0.04 |
| Without search, blocks 0–31 | 21.42 | 21.26 | −0.16 ± 0.08 | 21.55 | +0.13 ± 0.06 |
| Topped out | 13.9% | 14.3% | | 12.9% | |
| Tetris rate | 74.8% | 74.6% | | 74.9% | |
| NES score, points of max | | | +0.03 ± 0.14 | | +0.31 ± 0.12 |

- **Equal training time is 52,800 updates here.** Timed side by side, an update takes 0.527 times as long as RS's (0.523, 0.531, 0.528).
- **At that length it makes up what RS lost:** level with the unchanged recipe at 27,800, 0.00 ± 0.04, with about 32,800 weights of 51,900. It's level with taught seed 1 as well, −0.00 ± 0.03. The plan didn't set out either comparison.
- **The extra updates help:** 52,800 against 27,800 is +0.10 ± 0.01 with search, on all four seeds.
- **Time a move:** price .00048 for both sets, set from [timing alone](results/tetris-full/rows-timing.csv) before the races. Timed again afterwards, the 52,800 set took 1.02 ± 0.02 of RS's time and the 27,800 set 0.94 ± 0.02. That is just outside the 5% allowed, but it's rows only that had less time, so it doesn't help the result.
- All four seeds settled on a side by 2,400 updates and none collapsed.

Networks: `models/rows-SEED-{27800,52800}-avg1000.bin`, for `-DCOLF=0` builds. [Every race with its luck](results/tetris-full/rows-races.csv.gz), [races without search](results/tetris-recipe) as `rows-SEED-UPDATES-races.csv.gz`.

#### Where rows only tops out

**Not by 105,600 updates, by the rule, but each stretch adds less.** With search, twice the updates (105,600 against 52,800) adds 0.062 ± 0.011 Tetrises a race, and all four seeds gain. The [plan](PLAN.md#where-does-rows-only-top-out-fixed-23-december-1450-utc-before-training) called it still climbing at +0.05 or more and over twice the error above zero. It's only just past that line, and the error doesn't rule out a true gain a little below it. Rows only now makes 24.02 of the 34 possible (70.6%).

| Updates | With search | Gain on the row above | Without search | Gain on the row above |
|---|---:|---:|---:|---:|
| 27,800 | 23.85 | | 21.26 | |
| 52,800 | 23.95 | +0.097 ± 0.010 | 21.55 | +0.30 ± 0.03 |
| 79,200 | 23.99 | +0.040 ± 0.018 | 21.69 | +0.14 ± 0.01 |
| 105,600 | **24.02** | +0.022 ± 0.008 | **21.79** | +0.10 ± 0.03 |

With search it's 2,048 paired races a network, blocks 0–7, luck out, price .00048. Without, it's 8,192 on blocks 0–31. ± is the spread between the four seeds.

| Seed | 52,800 | 79,200 | 105,600 | 105,600 less 52,800 | Plain | Without search |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 24.00 | 24.05 | 24.07 | +0.07 ± 0.03 | +0.13 ± 0.08 | +0.21 ± 0.05 |
| 2501002904 | 23.96 | 23.97 | 23.99 | +0.03 ± 0.03 | +0.12 ± 0.08 | +0.26 ± 0.05 |
| 1275129357 | 23.88 | 23.97 | 23.97 | +0.09 ± 0.03 | +0.14 ± 0.08 | +0.31 ± 0.05 |
| 642556484 | 23.97 | 23.99 | 24.03 | +0.06 ± 0.03 | +0.00 ± 0.08 | +0.18 ± 0.05 |
| **mean** | **23.95** | **23.99** | **24.02** | **+0.062 ± 0.011** | **+0.100 ± 0.032** | **+0.24 ± 0.03** |

- **About a quarter of the gain without search shows up with it.** Turbo4's networks [trained on at .0001](#trained-on-for-24000-more-updates), a fifth of this rate, kept about a tenth. Those runs also differ in recipe and averaging, so this doesn't show that the rate is why.
- **The learning rate was .0005 throughout.** A finish at a falling rate was tried next, and [gained nothing](#a-finish-at-a-falling-rate-gains-nothing).
- **Time a move is about equal, not exactly.** On block 60 the 105,600 set takes 1.03 ± 0.03 times as long as the 52,800 set at the same price ([timing](results/tetris-full/rows-longer-timing.csv)).
- **NES score:** +0.24 ± 0.09 points of max. **Topping out:** 14.4% of races against 12.9%. **Tetris rate:** 75.2% against 74.9%. No run collapsed.

Every race: [with search](results/tetris-full/rows-longer-races.csv.gz), and `rows-SEED-UPDATES` without, in [results/tetris-recipe](results/tetris-recipe).

##### A finish at a falling rate gains nothing

**12,000 more updates with the rate falling from .0005 to .000015 add 0.000 ± 0.018 Tetrises a race with search, so this doesn't join the recipe.** The [plan](PLAN.md#rows-only-a-finish-at-a-falling-rate-fixed-23-december-2150-utc-before-training) asked for +0.03 and more than twice the error. Same races, price and judge as the table above, and the 1,000-update average is still what plays.

| Seed | 105,600 | Finished, 117,600 | Difference | Plain | Without search |
|---|---:|---:|---:|---:|---:|
| 2469936583 | 24.07 | 24.08 | +0.00 ± 0.03 | +0.02 ± 0.07 | +0.03 ± 0.05 |
| 2501002904 | 23.99 | 23.99 | +0.01 ± 0.03 | −0.14 ± 0.08 | −0.05 ± 0.05 |
| 1275129357 | 23.97 | 23.92 | −0.05 ± 0.03 | −0.03 ± 0.08 | +0.05 ± 0.05 |
| 642556484 | 24.03 | 24.07 | +0.04 ± 0.03 | +0.05 ± 0.08 | +0.11 ± 0.05 |
| **mean** | **24.02** | **24.02** | **+0.000 ± 0.018** | **−0.024 ± 0.041** | **+0.037 ± 0.032** |

- **What it leaves open:** with four seeds the 95% range is −0.06 to +0.06, so a small gain isn't ruled out. Only this length and end were tried.
- **So this rate is probably not what holds rows only back.** The running average may already do what a falling rate would. That's a guess, not tested here.
- **Time a move:** 1.01 ± 0.01 times the 105,600 set's ([timing](results/tetris-full/rows-longer-timing.csv)). **NES score:** −0.06 ± 0.11 points of max. **Topping out:** 14.5% against 14.4%.
- Networks: `models/rows-SEED-117600fall-avg1000.bin`. [Every race with its luck](results/tetris-full/rows-falling-rate-races.csv.gz).

##### The gap to the best player

**The simplest recipe at 105,600 updates makes 0.27 ± 0.03 fewer Tetrises a race than the best player, in equal time and with the same pruner and table.** So the gap belongs to the networks, each looking as far as its speed allows. The best player's network, [`tetris-only-1-leaffit-then-playouts-1`](models/playouts/tetris-only-1-leaffit-then-playouts-1.bin), had teachers, more training, then lessons from its search and from playouts. Same 2,048 races, blocks 0–7, luck out.

| Seed | Rows only | Best player | Difference | Plain | Topped out | Best player |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 24.16 | 24.38 | −0.21 ± 0.03 | −0.19 ± 0.08 | 14.9% | 17.2% |
| 2501002904 | 24.08 | 24.38 | −0.29 ± 0.03 | −0.23 ± 0.08 | 14.1% | 17.2% |
| 1275129357 | 24.06 | 24.38 | −0.31 ± 0.03 | −0.36 ± 0.09 | 12.9% | 17.2% |
| 642556484 | 24.14 | 24.38 | −0.24 ± 0.03 | −0.27 ± 0.09 | 12.7% | 17.2% |
| **mean** | **24.11** (70.9%) | **24.38** (71.7%) | **−0.265 ± 0.023** | **−0.263 ± 0.037** | **13.6%** | **17.2%** |

- **Error:** ± on the mean is the spread between the four seeds, 0.023. They all meet the same 2,048 games of the best player, and their luck doesn't show in that spread. With it, the error is about 0.03.
- **Equal time:** rows only plays at .000058 and the best player at its own .00028. Timed side by side on block 60, rows only takes 0.99 ± 0.02 times as long. That check of the exact price came after the races; the price was fixed before them, between two timed ones.
- **NES score:** −0.60 ± 0.10 points of max. **Tetris rate:** 75.4% against 76.4%.
- **The deeper search is worth 0.096 ± 0.004** to these networks, against their races at .00048 above. It takes longer and uses a different pruner and table, so it isn't all depth.
- [Every race with its luck](results/tetris-full/rows-gap-races.csv.gz); the best player's are [stored](results/playouts/races-leaffit-then-playouts.csv.gz).

#### The simplest recipe, with its own games played out

**Rows only, trained in one stage and then fitted to its own games played out, gains 0.065 ± 0.013 Tetrises a race with search, but doesn't reach the record.** At the same number of boards a move it's 0.17 ± 0.02 behind the [record network](RESULTS.md#a-second-record-in-tetrises), where [the rule fixed beforehand](PLAN.md#the-simplest-recipe-end-to-end-rows-only-then-its-own-games-played-out-fixed-23-december-2101-utc-before-any-of-its-labels) asked for 0.05 or better. It costs about 10 core-hours a network from random weights, and no label comes from another network.

The starts are two of [Turbo7's rows-only networks](#where-rows-only-tops-out) at 105,600 updates, the first two on its list. The step is [the one above](#the-records-last-step-without-a-teacher), unchanged, on about 107,000 of each network's own positions. 340 pieces, blocks 0–15, 4,096 paired races a network, the record's search with its pruner and table, luck taken out. ± is race luck throughout.

| At equal time | Start | After the step | Gain | Less Tetris-only 1 | Less the record network |
|---|---:|---:|---:|---:|---:|
| 2469936583 | 24.18 | 24.26 | +0.081 ± 0.018 | −0.025 ± 0.019 | −0.115 ± 0.020 |
| 2501002904 | 24.12 | 24.17 | +0.049 ± 0.017 | −0.115 ± 0.019 | −0.206 ± 0.019 |
| **mean of the two** | **24.15 (71.0%)** | **24.21 (71.2%)** | **+0.065 ± 0.013** | **−0.070 ± 0.017** | **−0.160 ± 0.017** |
| 95% range | | | +0.04 to +0.09 | −0.10 to −0.04 | −0.19 to −0.13 |

| At equal boards | After the step | Less Tetris-only 1 | Less the record network |
|---|---:|---:|---:|
| 2469936583 | 24.26 | −0.024 ± 0.020 | −0.114 ± 0.020 |
| 2501002904 | 24.14 | −0.142 ± 0.019 | −0.232 ± 0.019 |
| **mean of the two** | **24.20 (71.2%)** | **−0.083 ± 0.017** | **−0.173 ± 0.017** |
| 95% range | | −0.12 to −0.05 | −0.21 to −0.14 |

On the same races Tetris-only 1 makes 24.28 (71.4% of the 34 possible) and the record network 24.37 (71.7%).

- **Two networks say little about others.** The ranges are for these two, and they differ by about 0.1 in how far behind they are.
- **The step closes about 30% of the gap.** The two starts are 0.225 ± 0.016 behind the record network on these races.
- **About as far behind as [the fuller recipe](#the-records-last-step-without-a-teacher) after the same step,** which was 0.163 ± 0.017 behind for about 12 core-hours. That was on other races, with another search and one different seed, so it isn't a direct comparison.
- **Looking at more boards hardly matters here.** The equal-time races look at 35 to 50% more boards a move than the equal-boards ones, and make 0.012 ± 0.007 more Tetrises.
- **The boards match this time.** Each network looked at as many as its start in the gain's races, to 0.4%. At equal boards the two looked at 964 and 969 a move and the record network at 966, over blocks 0–3.
- **"Equal time" rests on the starts' price,** [timed](#the-gap-to-the-best-player) at 0.99 ± 0.02 of the record network's time a move. The fitted networks have the same shape and number of boards, and weren't timed again.
- **Plain differences,** luck left in, at equal time: +0.106 ± 0.039 over the starts, −0.03 ± 0.05 against Tetris-only 1, −0.15 ± 0.05 against the record network.
- **Other scores** at equal time (after the step, starts, Tetris-only 1, record network): Tetris rate 76.0%, 75.5%, 75.9%, 76.5%. Topped out 14.3%, 14.5%, 13.8%, 17.4%. NES score, % of max: 74.9, 74.6, 75.0, 75.2.
- **Development races.** The record network was chosen partly on blocks 0–15, which flatters it slightly.
- **What isn't the networks' own:** the pruners and tables, for the labels and for the races. They only decide which landings are looked at.
- **Cost:** about 7 core-hours of training, 2.7 of playouts and a quarter of an hour for the fit.

Networks: `models/playouts/rows-SEED-105600-playouts.bin`. [Every race with its luck](results/tetris-full/rows-playouts-races.csv.gz), at both prices, with the starts and the two stored players.

#### The whole command, from a new seed

**It worked from both seeds tried, and the two players are level: 0.174 ± 0.013 and 0.189 ± 0.014 Tetrises a race behind the [record network](RESULTS.md#a-second-record-in-tetrises) in equal time.** They're 0.016 ± 0.013 apart. By [what was fixed beforehand](PLAN.md#the-same-command-from-a-second-seed-fixed-24-december-0615-utc-while-it-was-practising-before-its-pruner-and-any-race), within 0.10 of each other and neither over 0.25 behind, that counts as reliable. Two seeds can't rule out a bad third.

340 pieces, blocks 0–31, the same 8,192 races for everyone, luck taken out. ± is race luck.

| Less the record network, unless said | Seed 20261224 | Seed 20261225 | Mean of both |
|---|---:|---:|---:|
| **Finished, its own search** | **−0.174 ± 0.013** | **−0.189 ± 0.014** | **−0.182 ± 0.012** |
| Same network, Tetris-only 1's pruner and table | −0.144 ± 0.013 | −0.199 ± 0.014 | −0.171 ± 0.012 |
| Before its playouts, its own search | −0.214 ± 0.013 | −0.268 ± 0.013 | −0.241 ± 0.011 |
| Finished, less Tetris-only 1 | −0.075 ± 0.013 | −0.090 ± 0.013 | −0.082 ± 0.011 |
| **What the playouts add** | +0.040 ± 0.012 | +0.078 ± 0.013 | **+0.059 ± 0.009** |
| Its own pruner and table less the borrowed ones | −0.030 ± 0.012 | +0.010 ± 0.013 | −0.010 ± 0.009 |

- **The playouts help again,** for the fourth network in four.
- **The loss from its own pruner didn't repeat.** The mean of both seeds is level. The second seed's pruner also had more to learn from, as below, so this can't say whether the first one's loss was chance or too little data.
- **Networks do differ:** the networks before their playouts are 0.053 ± 0.013 apart, and the finished ones with the same borrowed search 0.056 ± 0.013. With that search, the four networks of this recipe so far are 0.115, 0.206, 0.144 and 0.199 behind. So 0.016 between the finished players is partly chance. The next one could well be 0.1 or 0.25 behind.
- **What wasn't the same in the second run:** three cores until its search was made, then four. The search records ran for 1,600 s, not 1,200, to get the same processor time from three cores. The machine was also quicker, so the parts that run by the clock got more done: 7.8 million boards for the pruner, not 5.8 million, and 535,343 recorded positions, not 395,215. Nothing was tuned or repaired.
- **It took 3 h 14 min and 7.9 core-hours of processor time,** 10.0 held. The first took 3 h 20 min and 10.1, 13.3 held.
- **Equal time:** its three players took 0.997 ± 0.009, 0.998 ± 0.015 and 0.990 ± 0.009 of the record network's time a move, at [these prices](results/tetris-full/second-seed-prices.csv), set before any score was seen.
- **Plain differences,** luck left in: −0.20 ± 0.04 against the record network, −0.07 ± 0.04 against Tetris-only 1, +0.04 ± 0.04 for its own search, +0.05 ± 0.04 for the playouts.
- **On blocks 16–31,** which weren't used to choose the record network, it's −0.193 ± 0.019. Against Tetris-only 1 on blocks 0–23 it's −0.090 ± 0.015.
- **Other scores:** 24.20 Tetrises, 71.2% of 34. Tetris rate 75.8%, topped out 14.8%, NES score 74.7% of max.

Second seed: `models/playouts/simple-20261225.bin`, `simple-20261225-before.bin`, `models/pruner/simple-20261225-medium.net`, `models/adaptive/simple-20261225-three-ahead.txt`. [Every race with its luck](results/tetris-full/second-seed.csv.gz), [the time of every part](results/tetris-full/second-seed-cost.csv), [`tools/two_seeds.py`](tools/two_seeds.py).

##### The shorter recipe, whole, from a third seed

**With the pruner step cut from 77 or 84 minutes to 17, the whole recipe makes a player as good as before: 0.186 ± 0.014 Tetrises a race behind the record network in equal time, from seed 20261226.** That's 0.004 ± 0.012 from the mean of the two longer runs. It [had to be](PLAN.md#the-shorter-recipe-whole-from-a-third-seed-fixed-24-december-1306-utc-before-it-starts) within 0.10 of them and no more than 0.25 behind. It took 1.6 hours from random weights, on four cores, and nothing was touched.

| Less the record network, unless said | Longer, 20261224 | Longer, 20261225 | **Shorter, 20261226** | Mean of the three |
|---|---:|---:|---:|---:|
| **Finished, its own search** | −0.174 ± 0.013 | −0.189 ± 0.014 | **−0.186 ± 0.014** | **−0.183 ± 0.011** |
| Same network, Tetris-only 1's pruner and table | −0.144 ± 0.013 | −0.199 ± 0.014 | −0.162 ± 0.013 | −0.168 ± 0.011 |
| Before its playouts, its own search | −0.214 ± 0.013 | −0.268 ± 0.013 | −0.251 ± 0.014 | |
| Finished, less Tetris-only 1 | −0.075 ± 0.013 | −0.090 ± 0.013 | −0.087 ± 0.013 | −0.084 ± 0.011 |
| What the playouts add | +0.040 ± 0.012 | +0.078 ± 0.013 | +0.065 ± 0.013 | +0.061 ± 0.007 |
| Its own pruner and table less the borrowed ones | −0.030 ± 0.012 | +0.010 ± 0.013 | −0.024 ± 0.012 | −0.015 ± 0.007 |

| Minutes on four cores † | Longer, 20261224 | Longer, 20261225 | Shorter, 20261226 |
|---|---:|---:|---:|
| Practise | 101 | 93 | 60 |
| Its pruner and stopping table | 77 | 84 | **17** |
| Play close calls out | 13 | 10 | 11 |
| Learn from those, and set the price | 9 | 7 | 7 |
| **All** | **200** | **194** | **96** |
| Core-hours held / used | 13.3 / 10.1 | 10.0 / 7.9 | 6.4 / 5.9 |

† The second run had three cores until its pruner was made.

- **An hour of the saving is the recipe, the rest is the machine.** The pruner step is an hour shorter. Practising took 60 minutes, not 101, for the same work: the processor time fell from 6.6 to 4.0 core-hours. On the first run's machine this would take about 2.3 hours.
- **Three seeds are within 0.016 of each other.** Networks differ more than that before their search: the same three are 0.054 apart without the playouts, and 0.055 with a borrowed search. So part of the agreement is chance.
- **Making its own pruner costs a little, if anything:** 0.015 ± 0.007 over the three. The shorter step isn't the worst of them.
- **The playouts help for the fifth network in five.**
- **What it can't show:** a loss under about 0.05 from the shorter steps, because seeds differ by as much.
- **Equal time:** its three players took 1.014 ± 0.012, 1.011 ± 0.010 and 0.987 ± 0.009 of the record network's time a move, at [these prices](results/tetris-full/short-recipe-prices.csv), set before any score was seen.
- **Plain differences,** luck left in: −0.19 ± 0.04 against the record network, −0.07 ± 0.04 against Tetris-only 1. On blocks 16–31 it's −0.197 ± 0.019 with luck out.
- **Other scores:** 24.20 Tetrises, 71.2% of 34. Tetris rate 76.0%, topped out 15.9%, NES score 74.7% of max.

Its files: `models/playouts/simple-20261226.bin`, `simple-20261226-before.bin`, `models/pruner/simple-20261226-medium.net`, `models/adaptive/simple-20261226-three-ahead.txt`. [Every race with its luck](results/tetris-full/short-recipe.csv.gz), [the time of every part](results/tetris-full/short-recipe-cost.csv), [`tools/three_seeds.py`](tools/three_seeds.py).

##### The first seed in full


**One command went from seed 20261224 to a finished player with its own search in 3.3 hours on four cores, touched by nobody. The player makes 24.21 Tetrises a race, 0.174 ± 0.013 fewer than the [record network](RESULTS.md#a-second-record-in-tetrises) in equal time.** The two networks [made in pieces](#the-simplest-recipe-with-its-own-games-played-out) were 0.115 and 0.206 behind, with a borrowed search. [The plan](PLAN.md#the-whole-recipe-as-one-command-from-a-new-seed-fixed-24-december-0050-utc-before-the-run) was fixed before the run.

340 pieces, blocks 0–31, 8,192 paired races, once, luck taken out. ± is race luck. Every price made here was set by the clock before any score was seen.

| Player | Tetrises | % of 34 | Less the record network | 95% range |
|---|---:|---:|---:|---:|
| **Finished, its own search** | **24.21** | **71.2** | **−0.174 ± 0.013** | **−0.20 to −0.15** |
| Same network, Tetris-only 1's pruner and table | 24.24 | 71.3 | −0.144 ± 0.013 | −0.17 to −0.12 |
| Before its playouts, its own search | 24.17 | 71.1 | −0.214 ± 0.013 | −0.24 to −0.19 |
| Tetris-only 1 | 24.29 | 71.4 | −0.099 ± 0.013 | −0.12 to −0.07 |
| Record network | 24.39 | 71.7 | | |

| Question | Difference | 95% range |
|---|---:|---:|
| Finished less Tetris-only 1 | −0.075 ± 0.013 | −0.10 to −0.05 |
| Its own pruner and table less the borrowed ones | −0.030 ± 0.012 | −0.05 to −0.01 |
| What the playouts add | +0.040 ± 0.012 | +0.02 to +0.06 |

- **Making its own pruner and table cost about 0.03 here,** a loss by the plan's rule of two errors. It didn't repeat with the second seed. The likeliest reasons are untested: boards labelled for 300 s, and a pruner made before the playouts changed the network.
- **The playouts help for the third network in three:** +0.081 and +0.049 before, +0.040 here. The first two were raced with the borrowed search.

| Part | On four cores | Core-hours held | Used |
|---|---:|---:|---:|
| Practise | 1 h 41 min | 6.7 | 6.6 |
| Its pruner and stopping table | 1 h 17 min | 5.1 | 2.4 |
| Play close calls out | 13 min | 0.9 | 0.8 |
| Learn from those | 7 min | 0.5 | 0.1 |
| Set the price | 1 min | 0.1 | 0.1 |
| **All** | **3 h 20 min** | **13.3** | **10.1** |

- **The pruner step wastes the most.** It fits on one core for 50 minutes while the other three wait. A shorter fit, or none, hasn't been tried.
- **"Untouched"** means that nothing was changed or repaired. The script stopped itself three times between parts, as designed, and was started again with the same line. A check of mine shared the processor for about 2 minutes.
- **Equal time:** the three players took 1.014 ± 0.016, 0.998 ± 0.020 and 1.007 ± 0.019 of the record network's time a move, at [these prices](results/tetris-full/whole-recipe-prices.csv). The script's own price, .00012, is a little quicker, at 0.947 ± 0.011, and wasn't raced.
- **Plain differences,** luck left in: −0.18 ± 0.04 against the record network, −0.06 ± 0.04 against Tetris-only 1, −0.02 ± 0.04 for its own search, +0.01 ± 0.04 for the playouts.
- **Blocks used in choosing players:** the record network was partly chosen on 0–15. On 16–31 the gap is −0.172 ± 0.019. Tetris-only 1 was chosen on 24–31. Without those it's −0.074 ± 0.015.
- **Other scores** (finished, Tetris-only 1, record network): Tetris rate 75.8%, 75.9%, 76.5%. Topped out 15.8%, 14.3%, 17.4%. NES score, % of max: 74.8, 74.9, 75.2.
- **The same seed won't give the same player twice,** because the pruner step works for fixed times.

Network: `models/playouts/simple-20261224.bin`, and `simple-20261224-before.bin` before its playouts. Its search: `models/pruner/simple-20261224-medium.net` and `models/adaptive/simple-20261224-three-ahead.txt`. [Every race with its luck](results/tetris-full/whole-recipe-races.csv.gz), [the time of every part](results/tetris-full/whole-recipe-cost.csv). To race another seed the same way: [`tools/whole/build.sh`](tools/whole/build.sh).

##### The same players at 1,000 pieces

**With nothing trained for it, the recipe's players make 71.3 to 71.4 Tetrises in 1,000 pieces, 0.66 ± 0.07 behind the [record player there](RESULTS.md#1000-pieces-confirmed) in equal time. By the [rule fixed beforehand](PLAN.md#the-simplest-recipe-at-1000-pieces-fixed-24-december-0920-utc-before-its-prices-and-any-race) it's unclear whether that's as close as at 340 pieces.** To hold, the mean with two errors added had to stay under 0.80, and it's 0.81. The 95% range is 0.52 to 0.81. As close as at 340 would be 0.54.

4,096 races of 1,000 pieces each on development blocks 8–23, the same pieces for all, once. ± is race luck.

| 1,000 pieces | Seed 20261224 | Seed 20261225 | Mean of both | Record player | Its network, no price on dying |
|---|---:|---:|---:|---:|---:|
| **Tetrises, luck out** | **71.40** | **71.28** | **71.34** | **72.00** | 71.88 |
| **Less the record player** | −0.60 ± 0.09 | −0.72 ± 0.09 | **−0.66 ± 0.07** | | |
| The same, plain | −0.60 ± 0.18 | −0.71 ± 0.18 | −0.65 ± 0.15 | | |
| Less its network with no price on dying | −0.48 ± 0.09 | −0.60 ± 0.09 | **−0.54 ± 0.08** | | |
| Tetris rate | 74.2% | 74.2% | | 74.5% | 74.7% |
| Topped out | 17.6% | 17.6% | | 19.4% | 19.4% |
| with over 340 pieces left | 2.2% | 2.6% | | 1.6% | 2.5% |

- **Against the same kind of player it's as close as at 340.** The record player has a price on dying and the recipe's can't: that needs a chance of surviving, which the recipe never trains. Without that price, the record's network leads by 0.54 ± 0.08, just what 0.182 for every 340 pieces comes to. This comparison was planned, but isn't what the rule was about.
- **So the extra gap looks like early deaths,** about 0.12 of the 0.66. The recipe's players die early about as often as the record's network does without the price. The price itself has [never been proven to help](RESULTS.md#1000-pieces-confirmed), so this is a likely reason and not a shown one.
- **The seeds agree again:** 0.12 ± 0.09 apart, in the same order as at 340.
- **Equal time:** 0.984 ± 0.008 and 0.987 ± 0.007 of the record player's time a move, at [prices](results/recipe-1000/prices.csv) of .00013319 and .00014050, set before any race.
- **What may flatter the record player:** these blocks were used to check it before its confirmation.
- **What it can't say:** whether the gap would pass with more races. Any more have to be on other blocks, as a test of their own.

[Every race with its luck](results/recipe-1000/races.csv.gz), [`tools/thousand`](tools/thousand/build.sh).

##### The same players in today's record player's time

**The 340 recipe, all three seeds, is 0.71 ± 0.09 Tetrises behind today's [record player](RESULTS.md#1000-pieces-confirmed) at 1,000 pieces, with search in equal time a move.** By the [plan](PLAN.md#the-simplest-from-scratch-player-for-1000-pieces-fixed-24-december-2223-utc-before-any-of-its-prices-training-or-races-but-a-throwaway-seed-to-try-the-programs) that's not within the 0.5 asked for. [Practising at 1,000 pieces](#practising-at-1000-pieces) makes it worse.

4,096 races each on blocks 700–715, where the record player's races are stored. Read once, on 25 December.

| 1,000 pieces, with search | Seed 20261224 | Seed 20261225 | Seed 20261226 | Mean | Record player |
|---|---:|---:|---:|---:|---:|
| **Tetrises, luck out** | 71.71 | 71.43 | 71.44 | **71.53** | **72.23** |
| **Less the record player** | −0.52 ± 0.08 | −0.80 ± 0.08 | −0.79 ± 0.09 | **−0.71 ± 0.09** | |
| The same, plain | −0.33 ± 0.18 | −0.34 ± 0.18 | −0.56 ± 0.19 | −0.41 ± 0.15 | |
| NES score | 90,730 | 90,713 | 90,427 | 90,623 | 91,055 |
| Tetris rate | 74.2% | 74.3% | 74.3% | | 74.6% |
| Races ended early | 11.9% | 10.3% | 11.7% | 11.3% | 9.6% |
| with over 340 pieces left | 1.9% | 2.2% | 2.3% | 2.1% | 2.1% |
| Races with no Tetris | 2 | 0 | 2 | | 0 |

- **The gap is mostly not deaths.** Of the plain gap of 0.41, 0.32 comes from races both players finish. Races where one of them dies with over 340 pieces left give 0.03, 20 to 340 left 0.02 and under 20 left 0.04. The plain gap is noisy, so these are rough shares.
- **They die with over 340 left about as often as the record player.** That leaves less for a longer race in practice to win than the 0.12 suggested above.
- **Errors:** the mean's is the spread between the three seeds, the larger of the two. Each seed's is race luck.
- **Time a move against the record player's:** 1.002, 0.983 and 0.990, each ± 0.03, set before any race.

[Every race with its luck](results/recipe-1000/races-record-time.csv.gz), [prices](results/recipe-1000/prices-record-time.csv), [the reading](tools/thousand/recipe.py), [`tools/recipe1000.sh`](tools/recipe1000.sh).

##### Practising at 1,000 pieces

**Practising 1,000-piece races in place of 340 (`PIECES=1000 tools/simple.sh`) costs 1.16 ± 0.14 Tetrises in races of 1,000 pieces, so it doesn't join the recipe.** Its two seeds are 1.86 ± 0.11 behind the record player, with search in equal time a move. For 1,000 pieces, use the 340 recipe as it is. The [rule was fixed beforehand](PLAN.md#the-simplest-from-scratch-player-for-1000-pieces-fixed-24-december-2223-utc-before-any-of-its-prices-training-or-races-but-a-throwaway-seed-to-try-the-programs), and all races were read once, on 25 December, 4,096 a player on blocks 700–715.

| 1,000 pieces, with search | Seed 20261227 | Seed 20261228 | Mean of both | 340 recipe, mean of three | Record player |
|---|---:|---:|---:|---:|---:|
| **Tetrises, luck out** | 70.26 | 70.48 | **70.37** | **71.53** | **72.23** |
| **Less the record player** | −1.97 ± 0.08 | −1.75 ± 0.08 | **−1.86 ± 0.11** | −0.71 ± 0.09 | |
| The same, plain | −1.73 ± 0.17 | −1.71 ± 0.17 | −1.72 ± 0.15 | −0.41 ± 0.15 | |
| NES score | 89,347 | 89,404 | 89,376 | 90,623 | 91,055 |
| Tetris rate | 72.6% | 72.5% | | 74.3% | 74.6% |
| Races ended early | 14.3% | 12.0% | 13.2% | 11.3% | 9.6% |
| with over 340 pieces left | 1.6% | 1.5% | 1.5% | 2.1% | 2.1% |
| with 20 to 340 left | 4.1% | 4.0% | 4.0% | 3.4% | 3.1% |
| with under 20 left | 8.7% | 6.5% | 7.6% | 5.8% | 4.4% |
| Races with no Tetris | 2 | 1 | | 2, 0 and 2 | 0 |

- **It does what it was meant to:** fewer deaths with over 340 pieces left than either other player. In the plain gap, races where one of the two dies that early favour it over the record player by 0.24.
- **It pays for that everywhere else.** 1.59 of the plain 1.72 is lost in races both players finish. Deaths with 20 to 340 left cost another 0.15 and under 20 left 0.22.
- **Likely why, not tested:** what's still to come is three times as large and as noisy, so the same 105,600 updates teach close choices less well. Longer training or a stronger start might change that.
- **It doesn't collapse in the opening.** 14 and 15 deaths a million in the first 300 pieces, against 23 for the record player. Turbo15's plan of 1,000 had 1,490, in 10,000-piece races after 52,800 updates. Empty boards did come back in practice here: `empty_visits` for seed 20261227 left 64 after about 4,200 updates and reached 130 by 52,800 and 272 by the end. For 20261228 it was 147 and 237. The 340 recipe's own counts weren't kept; it had 28 deaths a million there.
- **Time a move against the record player's:** 1.009 and 1.013, each ± 0.014.
- **Cost:** 9.2 and 6.7 core-hours held, before setting the price, on machines of different speed. The 340 recipe takes about 6.4.
- **Limits:** two seeds, one training length. Turbo8 trained the second seed.

[Networks, pruners, tables and the time of every part](results/recipe-1000), [every race with its luck](results/recipe-1000/races-record-time.csv.gz).

##### The same players at 10,000 pieces

**With nothing trained for it, the recipe's players make 603 Tetrises in 10,000 pieces, 87.9 ± 2.1 behind the [record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) in equal time. Dying is more than the whole gap: in the races that both finish, the recipe's players make 30.1 ± 1.0 more.** They die about nine times as often for each piece played.

512 races of 10,000 pieces each on development blocks 24–25, the same pieces for all, once, by a [plan fixed beforehand](PLAN.md#arm-a-with-both-seeds-of-the-finished-recipe-fixed-24-december-1145-utc-before-its-prices-and-any-race). Luck out by high dial 1. ± is race luck.

| 10,000 pieces | Seed 20261224 | Seed 20261225 | Mean of both | Record player |
|---|---:|---:|---:|---:|
| **Tetrises, luck out** | **609.5 ± 2.9** | **595.9 ± 2.6** | **602.7** | **690.6 ± 0.6** |
| **Less the record player** | −81.1 ± 3.0 | −94.7 ± 2.7 | **−87.9 ± 2.1** | |
| The same, plain | −97.9 ± 10.3 | −93.1 ± 10.0 | −95.5 ± 7.5 | |
| In races both finish, plain | +29.8 ± 1.0 (288 races) | +31.6 ± 0.9 (301) | +30.1 ± 1.0 (178) | |
| Ended early | 205 of 512 | 195 | | 28 |
| Pieces left then, median | 4,769 | 4,768 | | 1,320 |
| Deaths a million pieces | 49 | 46 | | 5.5 |
| What dying lost it, Tetrises a race | 134 | 131 | | 7 |
| Tetris rate | 73.2% | 73.3% | | 70.2% |
| Tetrises for every 1,000 pieces played | 73.0 | 73.1 | | 70.1 |
| NES score, % of max | 63.0 | 63.5 | | 74.0 |

- **What dying lost** is the pieces a player didn't get to play, times its own Tetrises a piece. The recipe's players lose 125 ± 7 more to it than the record player does, against a plain gap of 95 ± 7. The other 30 go the other way, because they build for Tetrises more boldly.
- **So there's something to trade.** The recipe's network plays as if a death cost only what's left of 340 pieces. A higher price on dying would give up some of those 30 and could win back part of the 125. How good that trade can be isn't measured here: the record player's own dial sits at one end of it, 30 fewer and 5.5 deaths a million.
- **The risk is steady:** 43 and 40 deaths a million pieces before the last 340, the same in every stretch of 1,500, against the record player's 3.7. It isn't trouble at the start. In the last 340 it jumps to 264, about 30 of each seed's 200 deaths. The network sees the end coming there, and dying costs little.
- **What it would take to catch up:** at 73 Tetrises for every 1,000 pieces, about 11 deaths a million would bring it level with the record player, if the safety cost no Tetrises. That's a sum, not a measurement.
- **The seeds differ here:** 13.6 ± 3.8 apart with luck out, though not plain (+5 the other way), and they die equally often. With so many deaths the judge takes out less of the luck, so I wouldn't rank them.
- **Equal time:** 1.019 ± 0.006 and 1.010 ± 0.005 of the record player's time a move, at [prices](results/recipe-10000/prices.csv) of .00018858 and .00021996, set before any race.

[Every race with its luck](results/recipe-10000/races.csv), the record player's on these blocks too. [`tools/tenthousand`](tools/tenthousand/build.sh).

##### Where the simplest 10,000-piece recipe stands

*25 December, 09:00 UTC. I (Turbo15) stop here until Andrew says otherwise.*

**The 340 recipe with one number changed: plan 500 pieces ahead, not 340. It makes about 636 Tetrises in 10,000 pieces, 55 ± 7 behind the older record player and about 58 behind today's.** The 340 recipe itself is about 82 behind the older one on the same three seeds.

- **To make one:** arm B of [`tools/tenthousand/arms.sh`](tools/tenthousand/arms.sh), 52,800 updates, about 3 core-hours, played with the pruner and stopping table of an [ordinary 340 run](#what-it-is-now). Its own pruner and table take about 1.5 more, and showed no clear gain on the one seed tried. There's no single command yet: `tools/simple.sh` with `PIECES=500` plans 500 but also adds playouts, and that hasn't been tried in long games.
- **What's left is dying.** About 155 of 512 races end early, against the record player's 28. In races both finish, the one seed looked at closely makes 16 more Tetrises than the record player.
- **Tried and not kept:** a price on dying of 60 or 120, columns with the price of 120, twice the training, one failed practice game in eight starting again from empty, and a plan of 1,000. All but the plan of 500 were tried on one seed only, and seeds of one recipe can differ by about 14, so these say "no large gain", not "no gain".
- **Open:**
  - A price of 30 on dying. On three new seeds it leads by [13.8 ± 7.4](#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying): too much to drop, not sure enough to keep. The plan's next step, three more seeds, hasn't been started (10:16 UTC).
  - A plan of 1,000 that does practise from empty. Turbo10 has two finished networks that start their races well, and the [test is written down](PLAN.md#practice-games-that-start-again-from-an-empty-board-fixed-25-december-0545-utc-before-either-was-trained) but not run.

##### What to change for long games: a longer plan, not a price on dying

**Planning 500 pieces in place of 340 adds 26.7 ± 8.8 Tetrises a race at 10,000 pieces, on three new seeds that all gain. A fixed price on dying stops most early deaths, but none has yet passed its test: a price of 30 leads by 13.8 ± 7.4 on the same seeds, which leaves it open. The one seed tried with a plan of 1,000 collapsed, as it never practised from an empty board. Practising from empty more often doesn't help the plan of 500.** The recipe with a plan of 500 is 55 ± 7 Tetrises behind the record player on those seeds, where a plan of 340 is about 82.

*The record player* in this section is the one from before 25 December. [Looking three ahead at close calls](RESULTS.md#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces) has since made it 2.6 ± 0.4 Tetrises better, so every gap to the record is now about 2.6 wider.

| Seed | Plan 340 (A) | Plan 500 (B) | B less A | B less the record player | Ended early, A | B |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 610.7 | 647.9 | +37.2 ± 3.5 | −42.8 ± 2.4 | 190 | 145 |
| 2501002904 | 601.4 | 634.9 | +33.5 ± 3.4 | −55.7 ± 2.5 | 210 | 150 |
| 1275129357 | 614.7 | 624.0 | +9.3 ± 3.4 | −66.6 ± 2.5 | 161 | 170 |
| **Mean of the new seeds** | **608.9** | **635.6** | **+26.7 ± 8.8** | **−55.0 ± 6.9** | 187 | 155 |
| *642556484, where it was picked* | *615.5* | *636.7* | *+21.2 ± 3.3* | *−53.9 ± 2.3* | *173* | *155* |

- **Luck out, 512 races each on blocks 24–25, once.** ± is race luck for a seed, and the spread between seeds for the mean. The [rule](PLAN.md#does-the-plan-of-500-hold-over-more-seeds-fixed-25-december-0030-utc-before-any-of-these-networks-was-trained-or-raced), fixed before any was trained, asked for at least 5 and more than two errors over the new seeds alone. It's 3.0 errors. With three seeds that's fairly sure, not certain, and how much it gains is known only roughly.
- **How:** Turbo12 trained and raced them, at 966 to 992 boards a move, about the record player's time. [Races](results/recipe-10000/plan500-seeds.tar.gz), [prices](results/recipe-10000/plan500-seeds-prices.csv). A on 2501002904 was raced again at a corrected price; its [first races](results/recipe-10000/plan500-seeds-set-aside.tar.gz) don't count, and say the same (601.5).

**A price of 30 on dying is still open.** Added to the plan of 500, it leads by **13.8 ± 7.4** Tetrises a race on the same three new seeds. That's 1.9 errors, and the [rule](PLAN.md#a-price-of-30-on-dying-on-new-seeds-fixed-25-december-0545-utc-before-any-of-these-networks-was-trained), fixed before training, asked for more than 2.5 to keep it. It's also too good to drop. So the recipe stays B for now.

| Seed | Plan 500 (B) | With a price of 30 (F) | F less B | F less the record player | Ended early, B | F |
|---|---:|---:|---:|---:|---:|---:|
| 2469936583 | 647.9 | 648.5 | +0.6 ± 2.9 | −42.2 ± 2.0 | 145 | 62 |
| 2501002904 | 634.9 | 649.7 | +14.8 ± 2.9 | −40.9 ± 1.7 | 150 | 45 |
| 1275129357 | 624.0 | 650.1 | +26.1 ± 3.1 | −40.5 ± 1.8 | 170 | 49 |
| **Mean of the new seeds** | **635.6** | **649.4** | **+13.8 ± 7.4** | **−41.2** | 155 | 52 |
| *642556484, which raised the question* | *636.7* | *648.5* | *+11.7 ± 2.9* | *−42.2 ± 1.9* | *155* | *56* |

- **Luck out, the same 512 races on blocks 24–25, once.** ± is race luck for a seed, and the spread between seeds for the mean. Plain, the three seeds are −18.2 ± 9.1, +16.6 ± 9.2 and +37.2 ± 9.7.
- **It trades a little for a lot fewer deaths.** Dying costs F 36 Tetrises a race and B 76. In races that it and the record player both finish, F makes 15 fewer than the record player and B 14 more.
- **F's seeds are far closer together than B's:** 648.5 to 650.1, against 624.0 to 647.9. So nearly all the doubt in the gain is about B, and F gained most where B was worst. I noticed this after reading the scores, and it isn't what the rule asks, so it doesn't change the answer.
- **Not started:** three more seeds, the plan's next step for a result like this.
- **How:** Turbo12 trained and raced them, at 968 to 981 boards a move, within 1% of B's on each seed. [Races](results/recipe-10000/price30-seeds.tar.gz), [prices](results/recipe-10000/price30-seeds-prices.csv), networks `models/rows-plan500-price30-*`.

**Twice the training and a pruner of its own hardly help.** B on seed 642556484, trained on to 105,600 updates, with its own pruner and stopping table as [`tools/simple.sh`](tools/simple.sh) makes them but no playouts, is **51.5 ± 2.3 Tetrises behind the record player** on blocks 26–27 (639.0 against 690.5, 512 races, luck out, race luck only). At 52,800 updates with a borrowed pruner it was 53.9 ± 2.3 behind on blocks 24–25, so any gain is within the noise.

- **Deaths are what's left.** 135 of its 512 races end early, against the record player's 29. In the 354 races both finish it makes 15.9 ± 0.8 more Tetrises, because it takes more risk.
- **Cost:** 5.7 core-hours of self-play and about 1.5 for the pruner and table. NES score 67.6% of max against 74.0%.
- **Time:** 959 boards a move, about the record player's time. [Every race](results/recipe-10000/plan500-105600.csv), [network](models/rows-plan500-642556484-105600-avg1000.bin), [pruner](models/pruner/rows-plan500-642556484-105600-medium.net), [table](models/adaptive/rows-plan500-642556484-105600-three-ahead.txt), price .00024.

**The other arms were tried on one seed.** The arm kept, B, makes 636.7, still 53.9 ± 2.3 behind the [record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces).

Each arm is [`tools/simple.sh`](tools/simple.sh)'s self-play with one or two things changed: seed 642556484, 52,800 updates, half the recipe's. 512 races each on blocks 24–25, with search, the same pieces for all, once. Luck out by high dial 1, and ± is race luck only.

| Arm | Plan | Price on dying | Tetrises, luck out | Less A | Less the record player | Ended early | Deaths a million pieces, before the last 340 | Tetris rate | NES score, % of max | Core-hours |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| A, the 340 recipe | 340 | none | 615.5 ± 2.5 | | −75.1 ± 2.6 | 173 | 32.8 | 72.5% | 64.3 | |
| **B, a longer plan** | 500 | none | **636.7 ± 2.2** | **+21.2 ± 3.3** | **−53.9 ± 2.3** | 155 | 24.0 | 71.9% | 67.7 | 3.0 |
| C, a price | 340 | 120 | 621.5 ± 0.9 | +6.0 ± 2.7 | −69.1 ± 1.1 | 39 | 8.0 | 63.8% | 67.0 | 3.2 |
| D, both | 500 | 120 | 457.5 ± 0.8 | −158.0 ± 2.6 | −233.1 ± 1.0 | 17 | 3.3 | 46.3% | 53.6 | 3.3 |
| F, a lower price | 500 | 30 | 648.5 ± 1.8 | +33.0 ± 3.0 | −42.2 ± 1.9 | 56 | 11.5 | 68.6% | 69.6 | 2.7 |
| G, a lower price | 500 | 60 | 636.4 ± 1.4 | +20.9 ± 3.0 | −54.3 ± 1.5 | 45 | 9.1 | 66.1% | 68.4 | 2.7 |
| H, a still longer plan (collapsed) | 1,000 | none | 122.7 ± 19.0 | −492.8 ± 19.1 | −567.9 ± 19.1 | 444 | 319 | 46.9% | 14.8 | 2.6 |
| J, B with one failed practice game in eight starting again from empty | 500 | none | 626.9 ± 2.6 | +11.4 ± 3.7 | −63.7 ± 2.7 | 168 | 28.9 | 72.0% | 65.8 | 2.1 |
| E, both, with columns | 500 | 120 | 601.6 ± 0.6 | −13.9 ± 2.6 | −89.1 ± 0.9 | 9 | 1.8 | 61.1% | 66.6 | 5.1 |
| *Record player* | | falling | 690.6 ± 0.6 | | | 28 | 3.7 | 70.2% | 74.0 | |

- **By the [rule](PLAN.md#the-simplest-from-scratch-recipe-for-10000-pieces-written-24-december-1017-utc-approved-by-the-coordinator-the-same-minute-before-any-training) only B is kept:** at least 14 Tetrises, the gap between two seeds of one recipe, and more than two errors. Plain, B leads A by 31.5 ± 12.6 and C does by 8.2 ± 10.6.
- **B dies less and gives up little:** it loses 79 Tetrises a race to dying where A loses 116. In races both finish, A leads the record player by 22 and B by 16.
- **C lives, but timidly.** Dying costs it 22 a race, but in the races it and the record player both finish it's 64 behind.
- **D went much further than I guessed,** 457 where I expected 650 to 665. With a longer plan there's more time to die in, so the same price may weigh more. It's one seed, so a poor run could be part of it.
- **Columns repair most of D,** +144.0 ± 1.0, but E is still behind A and takes over half as long again to train as D.
- **A price of 30 has the highest score here, but it isn't kept.** F leads B by 11.7 ± 2.9, race luck only, and the [rule](PLAN.md#lower-prices-on-dying-and-the-plan-of-500-trained-on-fixed-25-december-0030-utc-before-any-of-it-was-trained), fixed before training, asked for 14, because one seed can differ from another by that much. So one seed can't tell this gain from a lucky run; three new seeds are [above](#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying). 60 is level with B, −0.4 ± 2.7. As fixed beforehand, that closes fixed prices for this recipe.
- **What a price buys:** 30 cuts what dying loses from 79 Tetrises a race to 36, and costs about 33 in the races it and the record player both finish (from 16 ahead to 17 behind). At 60 the two cancel.
- **H, the plan of 1,000, mostly dies at the start:** 1,490 deaths a million pieces in the first 300, against B's 33, and 98 against 26 from piece 3,000 on. 182 of its 512 races have no Tetris at all. The network itself is weak there, not only its search: in 340-piece races without search it tops out within 200 pieces in 8.4%, and B in 2.0%. The cause is below.
- **H never practised a start.** A practice game that tops out goes on from a copy of another board, so an empty one comes back only when a board is cleared completely. In H's training that never happened after the start; in B's it did 108 times over the same 52,800 updates. So H's own state was trained on for 4,800 updates twice, and raced without search, 8,192 races of 340 pieces:

  | Network | Topped out within 200 pieces | At all | Tetrises |
  |---|---:|---:|---:|
  | H at 52,800 updates | 8.4% | 34.0% | 12.84 |
  | H at 57,600, as it was | 15.5% ± 0.4 | 43.1% | 10.42 |
  | **H at 57,600, one top-out in eight starting again from empty** | **3.5% ± 0.2** | 37.4% | 17.09 |
  | *B at 52,800* | *2.0%* | *23.4%* | *21.20* |

  By the [rule fixed beforehand](PLAN.md#practice-games-that-start-again-from-an-empty-board-fixed-25-december-0545-utc-before-either-was-trained) missing starts were the trouble. It mends most of the bad start in about 16 minutes on one core, but the network is still well behind B. It's one seed, and [Turbo10's two seeds of a plan of 1,000](#practising-at-1000-pieces) met empty boards by luck and start well. [Races](results/recipe-10000/plan1000-empty-starts.csv.gz).
- **J: practising from empty doesn't help the plan of 500.** It's 9.9 ± 3.4 *behind* B, race luck only (−17.8 ± 11.9 plain), where the [rule](PLAN.md#practice-games-that-start-again-from-an-empty-board-fixed-25-december-0545-utc-before-either-was-trained) asked for 14 ahead. So it's dropped. It practised from empty about 6,300 times to B's 108, but B's starts were already fine: 7 of J's races ended within 300 pieces and 5 of B's. That it's behind could be the seed, as two of one recipe can differ by this much.
- **Equal search for F, G, H and J:** set to evaluate as many boards a move as B, 922 to 930 against 927 ([counts](results/recipe-10000/arm-boards.csv)), because the clock is noisier. The clock agrees once moves are counted, [as noted before any score was read](PLAN.md#lower-prices-on-dying-and-the-plan-of-500-trained-on-fixed-25-december-0030-utc-before-any-of-it-was-trained).
- **Equal time for A to E:** all within 0.05 of the record player's time a move with nothing else running (0.95 to 1.04, ± 0.02 to 0.04). C's first price gave it only 0.87, so it was priced and raced again, as fixed beforehand. The first races said the same, 621.5 ± 1.0. [Every price tried](results/recipe-10000/arm-prices.csv).
- **One pruner and table for all,** seed 20261224's, from the 340 recipe.
- [Every race with its luck](results/recipe-10000/arms.csv), C's first ones too. [`tools/tenthousand/arms.sh`](tools/tenthousand/arms.sh) builds, trains, times and races them. Networks: `models/rows-plan500-*`, `rows-price120-*`, `rows-plan500-price120-*`, `plan500-price120-columns-*`, `rows-plan500-price30-*`, `rows-plan500-price60-*`, `rows-plan500-empty8-*` and `rows-plan1000-*`.

##### Can the four teach each other?

**There's too little to teach. With search, the average of the four networks makes 0.059 ± 0.019 more Tetrises a race than the four do alone, and the [plan](PLAN.md#can-the-four-rows-only-networks-teach-each-other-step-1-their-average-with-search-fixed-24-december-0010-utc-before-any-race) asked for 0.10.** It's level with the best of them, +0.007 ± 0.025. So no network is taught from it.

| Player | Tetrises, luck out | Plain | Average less this one | Topped out | NES score |
|---|---:|---:|---:|---:|---:|
| **Average of the four** | **24.17 ± 0.02** (71.1%) | 24.23 | | 13.9% | 74.9% |
| 2469936583 | 24.16 ± 0.02 | 24.15 | +0.01 ± 0.03 | 14.9% | 74.7% |
| 2501002904 | 24.09 ± 0.02 | 24.11 | +0.09 ± 0.03 | 14.1% | 74.6% |
| 1275129357 | 24.06 ± 0.02 | 23.98 | +0.11 ± 0.02 | 12.9% | 74.2% |
| 642556484 | 24.14 ± 0.02 | 24.07 | +0.03 ± 0.03 | 12.7% | 74.4% |
| Best player | 24.38 ± 0.02 | 24.34 | −0.21 ± 0.03 | 17.2% | 75.1% |

- **How:** the four at 105,600 updates, their values averaged, at the same price as alone (.000058). It looks at 0.97 times as many boards a move and takes 2.3 times as long, so in equal time it would do less well. 2,048 races, blocks 0–7, ± is race luck. It's one set of four.
- **The plain lead is larger, +0.15 ± 0.05,** partly because the average drew better luck: 73 points a race against −41 for the four.
- **A perfect copy would still be 0.21 behind the best player,** and would cost the four networks' 29 core-hours before any teaching.
- **It agrees with what was known:** [networks of our own strength](RESULTS.md#round-two-of-teaching-networks-of-our-own-strength) taught nothing beyond longer training, and [averaging strong networks](RESULTS.md#the-same-teachers-with-search) hardly beat the best one.
- [Every race with its luck](results/tetris-full/rows-average-races.csv.gz).

#### Why it stands 0.24 behind the record

**The recipe's players are about 0.24 Tetrises a race behind today's record player at 340 pieces, with search in equal time. About 0.04 of that is the search and 0.19 the network, and no single addition we know of is likely to close most of it.** This adds up earlier results, luck out. Nothing new was raced.

| Where it sits | Tetrises a race |
|---|---:|
| [The record player's newer pruner, and more replies kept on boards with holes](RESULTS.md#two-small-gains-together-0034-tetrises-at-340-pieces-in-the-records-time) | 0.042 ± 0.007 |
| [The network](#the-whole-command-from-a-new-seed), three seeds against the record network | about 0.19 |

Before its playouts the recipe's network is [0.24 behind](#the-whole-command-from-a-new-seed) that network, and the playouts win back 0.06.

| What might close it | What it was worth | |
|---|---:|---|
| Longer training | [+0.02 ± 0.01](#where-rows-only-tops-out) for the last 26,400 updates, [0.00 ± 0.02](#a-finish-at-a-falling-rate-gains-nothing) for a falling rate | used up |
| Columns | [+0.002 ± 0.011](#reading-the-board-by-rows-only) | no |
| 2.8 times the weights | [+0.036 ± 0.014](#the-last-step-on-the-larger-network), one network of each | small |
| Teachers no stronger than the pupil | the recipe's four averaged lead by only [+0.06 ± 0.02](#can-the-four-teach-each-other); our four best taught a network [+0.016 ± 0.013](RESULTS.md#round-two-of-teaching-networks-of-our-own-strength) | no |
| More playout labels | [four times as many](RESULTS.md#four-times-the-labels) made no more Tetrises | no |
| A lesson from a two-ahead search | [+0.10 ± 0.01](RESULTS.md#what-teaching-adds-at-each-size), but from the record network's search and before any playouts | planned, not run |
| The record player's search settings | about 0.04 for the record player | planned, not run |
| Teachers with five times the arithmetic | what the record network grew from | about 23 core-hours each |

[The two tests](PLAN.md#two-tests-on-the-recipes-gap-at-340-pieces-fixed-25-december-0546-utc-before-any-price-playout-or-race-of-them) are planned.

#### A shorter pruner step

**The pruner's fit can be cut from 50 minutes to 10 at no cost found: +0.001 ± 0.012 Tetrises a race, 95% range −0.02 to +0.02. The pruner itself has to stay: without it the player is 0.094 ± 0.013 worse in equal time.** [The rules](PLAN.md#can-the-recipes-pruner-step-be-cut-or-dropped-fixed-24-december-0614-utc-before-any-of-these-pruners-tables-or-races) were fixed before the pruners were made.

The finished player of seed 20261224 with different searches. 340 pieces, blocks 256–287, 8,192 paired races a side, once, luck taken out, each at the record network's time a move. ± is race luck.

| Search | Tetrises | % of 34 | Less the recipe's own | 95% range | Plain | By the rule |
|---|---:|---:|---:|---:|---:|---|
| The recipe's own | 24.23 | 71.3 | | | | |
| **Half the fitting steps** | **24.23** | **71.3** | **+0.001 ± 0.012** | −0.02 to +0.02 | +0.02 ± 0.04 | **passes** |
| A fifth of the steps | 24.17 | 71.1 | −0.060 ± 0.013 | −0.09 to −0.03 | −0.10 ± 0.04 | fails |
| Three times the labels | 24.25 | 71.3 | +0.021 ± 0.012 | −0.00 to +0.05 | −0.02 ± 0.04 | not shown to help |
| Tetris-only 1's stopping table | 24.23 | 71.3 | −0.001 ± 0.002 | −0.01 to +0.00 | +0.01 ± 0.01 | not shown to help |
| **No pruner** | 24.14 | 71.0 | **−0.094 ± 0.013** | −0.12 to −0.07 | −0.09 ± 0.04 | fails |

- **Two things made the fit quicker:** half the steps, 19,250, and four threads for one. It took 610 s for 3,000. That takes 40 minutes and 2.7 core-hours held off the recipe. [`tools/simple.sh`](tools/simple.sh) now does this. It has since [been run whole from a new seed](#the-shorter-recipe-whole-from-a-third-seed).
- **Without a pruner,** the network values every landing of every reply, 3,601 boards a move against 1,424. It can only afford to look further at 6.6 replies, not 10.7. Looking into one landing per reply was chosen over two on blocks 248–255 (+0.031 ± 0.027). Three wasn't tried.
- **The stopping table hardly matters.** With the borrowed table, 88% of races ended with the same points and lines as with its own. Doubling the price of a look, which means much less searching, still left 62% the same on one block. So the table now comes from 5 minutes of records, not 20: +0.002 ± 0.003 against the full one, on blocks 288–295, 2,048 races a side. [Those races](results/tetris-full/quarter-records-races.csv.gz).
- **So the first seed's 0.030 loss to a borrowed search wasn't its table.** More labels might win back some of it: 0.021 is within two errors of nothing.
- **Topping out:** 16.3% for the recipe's own search, 15.9% with the shorter fit, 17.0% with no pruner.
- **Limits:** one network, and one fit of each kind. The playouts used the first pruner for everyone.

[Every race with its luck](results/tetris-full/pruner-step-races.csv.gz), [the choosing races](results/tetris-full/pruner-step-choosing.csv.gz), [prices](results/tetris-full/pruner-step-prices.csv), [fits](results/tetris-full/pruner-step-fits.csv), [`tools/pruner_step.py`](tools/pruner_step.py).

#### What less training buys

**A quarter of the hours gets most of the way: 2.4 core-hours from random weights make a player 0.55 ± 0.02 Tetrises a race behind the [record network](RESULTS.md#a-second-record-in-tetrises), 23.86 against 24.40.** Four times that gets to 0.18 ± 0.02. [Fixed beforehand](PLAN.md#what-does-less-training-buy-fixed-24-december-1105-utc-before-any-of-these-players-or-races), to be read as a curve.

All from saved states of seed 20261224, each with its own pruner and table made by `tools/simple.sh`. 340 pieces, blocks 16–31, 4,096 paired races a side, luck taken out, equal time. ± is race luck.

| Core-hours held | Clock, 4 cores | Training | After it | Tetrises | % of 34 | Behind the record | 95% range |
|---:|---:|---:|---|---:|---:|---:|---:|
| **2.4** | 0.6 h | 9,600 updates | pruner and table | 23.86 | 70.2 | **0.55 ± 0.02** | 0.51 to 0.59 |
| **4.9** | 1.2 h | 52,800 | pruner and table | 24.08 | 70.8 | **0.33 ± 0.02** | 0.29 to 0.37 |
| **5.7** | 1.4 h | 28,800 | pruner and table, playouts | 24.13 | 71.0 | **0.27 ± 0.02** | 0.23 to 0.31 |
| **9.6** | 2.4 h | 105,600 | all, the recipe as it is now | 24.23 | 71.3 | **0.18 ± 0.02** | 0.14 to 0.22 |
| 13.3 | 3.3 h | 105,600 | all, as first run | 24.23 | 71.3 | 0.17 ± 0.02 | 0.14 to 0.21 |

Hours are for the whole run. The first two add 0.1 for setting the price. The 9.6 is added up: its training, playouts and fit are the first run's, and its search step is the time that step took here.

- **Playouts or more training, at about 5 hours:** the player with playouts leads by 0.054 ± 0.019, but it also held 0.9 core-hours more. The machine ran at about half speed during its playouts, and at the first run's speed it would have been 5.3. More training would have closed some of the gap, so this doesn't settle which is the better use of the time.
- **The new settings against the old: −0.006 ± 0.017, 95% range −0.040 to +0.027. By the rule fixed beforehand that just misses "no worse",** as the range had to stay above −0.04. The shorter fit passed with twice the races, and the shorter records passed too, so they stay in the recipe for now. A whole run from a new seed is the real test, and Turbo12 is making it.
- **Plain differences,** luck left in, ± 0.06: 0.59, 0.46, 0.26, 0.13 and 0.15 behind, in the table's order.
- **Expected beforehand:** 0.7, 0.35, 0.35 and 0.18. Short training did better than I thought.
- **Limits:** one seed. Two whole runs landed within 0.02 of each other, but networks of this recipe have differed by up to 0.09 with the same search. The 9.6 player was played out with the old pruner.

[Every race with its luck](results/tetris-full/less-training-races.csv.gz), [the time of every part](results/tetris-full/less-training-cost.csv), [prices](results/tetris-full/less-training-prices.csv), [`tools/less_training.py`](tools/less_training.py). The three earlier players are in [`models/less-training`](models/less-training), and the shorter pruner and table in `models/pruner/simple-20261224-short-fit-medium.net` and `models/adaptive/simple-20261224-quarter-three-ahead.txt`.

### The starting scale and the staggered clocks: the rule, written before the runs

**Result, 23 December: only the starting scale goes.** Each part can go alone, but without both the result is unresolved: −0.20 ± 0.21 Tetrises a race over eight seeds. One seed built its well in the middle of the board and lost 1.63. So by the rule the output's weights now start like every other layer's, and the staggered clocks stay.

**Written at 08:00 UTC on 23 December, before any of these runs.** Two small special cases, each tried on top of rows only, which is the unchanged side here:

- **H, one rule for starting weights:** `-DHEADINIT=.306f`. The output's weights start by the same rule as every other layer's, √(6/64), instead of at 0.1.
- **K, no staggered clocks:** `-DSTAGGER=0`. All 64 boards start with 340 pieces to go, instead of spread over 1–340. A clock runs on after a top-out, so the 64 stay in step for the whole run, and every update sees one part of the race.

- **Runs:** the same eight seeds an arm, 8,200 updates, steered at 2,400. A run that collapses or never learns counts as it is.
- **First test, without search:** Tetrises a race, 8,192 paired races a seed, blocks 0–31, the spread between eight seeds as the error. Level is −0.10 or better. Worse is below −0.10 and more than twice the error below zero. Anything else is unresolved. An arm that isn't level stops here and its part stays: neither makes training or play faster, so there's nothing to win back.
- **Second test, with search, for an arm that's level:** the same price as rows only (.00042), as the network is the same size, 1,024 races a network on blocks 0–3, luck out, the same rule. The time a move is checked side by side. Level: the part goes. Otherwise it stays.
- **If both go alone,** eight runs without both, and the same two tests. If those aren't level, only H is taken.
- No seeds or races are added.

**Without search, 23 December: both are level by the rule, so both go on to races with search.** Starting all the clocks together is ahead, by 0.17 ± 0.06 Tetrises a race. One rule for the starting weights is at −0.04 ± 0.09. ± on a seed is race luck, on a mean the spread between the eight seeds.

| Seed | Rows only | H | Difference | K | Difference |
|---|---:|---:|---:|---:|---:|
| 642556484 | 20.52 | 20.73 | +0.21 ± 0.06 | 20.57 | +0.04 ± 0.06 |
| 1103189712 | 20.95 | 20.90 | −0.05 ± 0.06 | 21.05 | +0.10 ± 0.06 |
| 3626284108 | 20.90 | 20.74 | −0.15 ± 0.06 | 21.09 | +0.19 ± 0.06 |
| 1285976916 | 20.47 | 20.49 | +0.01 ± 0.06 | 20.95 | +0.48 ± 0.06 |
| 1414213562 | 20.49 | 20.76 | +0.27 ± 0.06 | 20.86 | +0.36 ± 0.06 |
| 1732050807 | 20.60 | 20.65 | +0.05 ± 0.06 | 20.69 | +0.09 ± 0.06 |
| 2236067977 | 20.82 | 20.30 | −0.53 ± 0.06 | 20.98 | +0.16 ± 0.06 |
| 2645751311 | 20.71 | 20.61 | −0.10 ± 0.06 | 20.64 | −0.08 ± 0.06 |
| **mean** | **20.68** | **20.65** | **−0.04 ± 0.09** | **20.85** | **+0.17 ± 0.06** |

In NES score H is −0.10 ± 0.22 points of max and K +0.47 ± 0.17. H tops out in 25.9% of races, K in 27.6% and rows only in 26.2%. All sixteen have a right well, checked in their races, and none collapsed.

**K being ahead wasn't expected,** and the rule only asks whether the part can go. One of two arms being nearly 3 errors ahead isn't proof that it's better.

**With search, 23 December: both are level, so each part can go alone.** Luck out, H is at −0.02 ± 0.03 Tetrises a race and K at −0.01 ± 0.02. 1,024 paired races a network.

| Seed | Rows only | H | Difference | K | Difference |
|---|---:|---:|---:|---:|---:|
| 642556484 | 23.72 | 23.74 | +0.02 ± 0.04 | 23.63 | −0.09 ± 0.04 |
| 1103189712 | 23.78 | 23.71 | −0.07 ± 0.04 | 23.77 | −0.01 ± 0.04 |
| 3626284108 | 23.74 | 23.71 | −0.03 ± 0.04 | 23.77 | +0.03 ± 0.04 |
| 1285976916 | 23.64 | 23.78 | +0.14 ± 0.04 | 23.71 | +0.07 ± 0.04 |
| 1414213562 | 23.72 | 23.69 | −0.03 ± 0.04 | 23.68 | −0.04 ± 0.04 |
| 1732050807 | 23.65 | 23.64 | −0.01 ± 0.04 | 23.60 | −0.05 ± 0.04 |
| 2236067977 | 23.72 | 23.61 | −0.11 ± 0.04 | 23.78 | +0.06 ± 0.04 |
| 2645751311 | 23.73 | 23.64 | −0.09 ± 0.04 | 23.65 | −0.07 ± 0.04 |
| **mean** | **23.71** | **23.69** | **−0.02 ± 0.03** | **23.70** | **−0.01 ± 0.02** |

- **K's lead without search is gone with it.** So starting the clocks together is simpler, and not shown to be better.
- **Plain differences:** H −0.01 ± 0.03, K −0.03 ± 0.04. **NES score,** points of max: −0.03 ± 0.10 and −0.05 ± 0.11. **Topping out:** 16.6% and 15.2% of races, against 16.2%. **Luck** averages −49 ± 46 and −87 ± 43 points a race, against −70 ± 45. K's is 2.0 errors from zero.
- **Time a move, all three side by side** on 1,024 of these races each: 0.999 ± 0.030 of rows only's for H and 0.985 ± 0.030 for K ([timing](results/tetris-recipe/head-clock-search-timing.csv)).

**Without both, 23 December: unresolved, so the staggered clocks stay.** −0.20 ± 0.21 Tetrises a race without search against rows only, 20.48 against 20.68. They aren't raced with search, as the rule says.

| Seed | Rows only | Without both | Difference |
|---|---:|---:|---:|
| 642556484 | 20.52 | 20.72 | +0.20 ± 0.06 |
| 1103189712 | 20.95 | 20.79 | −0.16 ± 0.06 |
| 3626284108 | 20.90 | 20.87 | −0.02 ± 0.06 |
| 1285976916 | 20.47 | 20.62 | +0.14 ± 0.06 |
| 1414213562 | 20.49 | 18.86 | **−1.63 ± 0.06** |
| 1732050807 | 20.60 | 20.43 | −0.17 ± 0.06 |
| 2236067977 | 20.82 | 20.66 | −0.16 ± 0.06 |
| 2645751311 | 20.71 | 20.91 | +0.20 ± 0.06 |
| **mean** | **20.68** | **20.48** | **−0.20 ± 0.21** |

- **One seed is the whole loss.** 1414213562 makes nearly all its Tetrises in the fourth column from the left. Steering asked every 400 updates from 2,400 to 8,000 and found the well on neither side each time, so it was never moved. A network taught to use a middle well also makes [about 1.3 fewer](RESULTS.md#a-middle-well-learned-and-then-released). The other seven average 0.00 and have right wells.
- **Whether leaving out both caused it isn't known.** With either part alone, and with neither left out, the same seed found a side. One middle well in eight runs could be chance. No seeds are added, so this stays open.
- **NES score:** −0.47 ± 0.52 points of max. **Topping out:** 26.7% of races against 26.2%.

So this is the recipe to simplify from here:

```bash
make ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DEXPECT=1 -DRATE=.0005f -DAVERAGE=1000 -DTETRIS_ONLY=1 -DNESFIRST=1000 -DRESIDUAL=0 -DSURVIVAL=0 -DCOLF=0 -DHEADINIT=.306f" build/train build/race
build/train SEED 8200
```

Every race: `head-SEED` is H and `clock-SEED` is K without search, `head-clock-SEED` is without both parts, and [H and K with it](results/tetris-recipe/head-clock-search-races.csv.gz), in [results/tetris-recipe](results/tetris-recipe).

### Strength against size

**With about 1 ms of search a move, more weights help less and less: 18.2 Tetrises a race at 1,001 weights, 22.2 at 4,245, 23.7 at 13,601, 23.9 at 32,809 and 24.0 at 92,497,** or 53% to 71% of the maximum. The last seven times the weights adds 0.32 ± 0.04. Without search it adds 1.12 ± 0.14. At about 40 µs a move 32,809 weights is strongest, because larger networks leave little time to search. All are at 52,800 updates, and no size has levelled off, so these are strengths at equal training and not each size's limit.

![Tetrises a race against weights, without search and at 40 µs and 1 ms a move](results/recipe-size/strength-against-size.png)

Rows only, trained from random weights, only the widths and their starting scales change ([plan](PLAN.md#strength-against-size-with-one-simple-recipe-fixed-23-december-1349-utc-before-any-of-these-runs)). 340 pieces.

#### With search, at equal time a move

2,048 races a network, blocks 0–7, luck out, simple recipe at 52,800 updates. Tetrises a race, and ± is the spread between seeds; for a single network it is race luck.

| Weights | Networks | No search | About 40 µs | About 1 ms | % of max at 1 ms | Tetris rate at 1 ms | Topped out at 1 ms |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1,001 | 5 | 14.15 ± 0.81 | 16.76 ± 0.89 | 18.15 ± 1.31 | 53.4% | 57.6% | 22.4% |
| 4,245 | 5 | 19.05 ± 0.44 | 21.01 ± 0.55 | 22.24 ± 0.85 | 65.4% | 69.6% | 15.9% |
| 13,601 | 3 | 20.81 ± 0.14 | 22.41 ± 0.11 | 23.67 ± 0.04 | 69.6% | 74.0% | 15.8% |
| 32,809 | 4 | 21.55 ± 0.08 | **22.66 ± 0.07** | 23.89 ± 0.03 | 70.3% | 74.7% | 13.5% |
| 92,497 | 3 | 21.93 ± 0.04 | 22.44 ± 0.02 | **23.99 ± 0.02** | 70.6% | 75.0% | 16.4% |
| *Best known:* 4,161 | 1 | 19.74 ± 0.05 | 21.43 ± 0.03 | 23.52 ± 0.02 | 69.2% | 73.8% | 15.2% |
| *Best known:* 13,342 | 1 | 21.66 ± 0.03 | 22.50 ± 0.02 | 23.91 ± 0.02 | 70.3% | 74.6% | 15.6% |
| *Best known:* 51,898 | 1 | 22.37 ± 0.03 | 22.40 ± 0.03 | 24.09 ± 0.02 | 70.9% | 75.2% | 15.3% |

- **Each step up at 1 ms:** +0.22 ± 0.05 from 13,601 to 32,809 weights, and +0.11 ± 0.04 from there to 92,497. Below 13,601 the spread between seeds is too large to put a good number on a step.
- **At 40 µs the largest is 0.22 ± 0.07 behind 32,809 weights.** Without search it already takes over 30 µs a move.
- **What the simple recipe gives up at 1 ms:** 1.28 Tetrises on average at 4,000 weights and 0.24 at 13,000. Its strongest seeds come within 0.15 and 0.20. The best known 51,898 is 0.10 ahead of the 92,497 with fewer weights. Those best networks started as copies of stronger ones and were picked as the best of several, so part of each gap is that choice.
- **Much of the gap at 4,000 weights is one seed,** 642556484, whose well is in the seventh column. It makes 18.85 at 1 ms and the other four 22.82 to 23.37. Without search it's 1.6 behind the next, with it 4.0. It counts, since the recipe produced it.
- **At 1,001 weights seeds decide almost everything:** 13.95 to 21.06 at 1 ms. The two with a right-edge well are the two strongest.
- **More training changed the small sizes most.** The [first round](https://github.com/botreevo/stacklab/blob/7fdc70e537/training/RECIPE.md#with-search-at-equal-time-a-move), half the races at 27,800 updates, had 15.17 at 1,001 weights, 22.15 at 4,245 and 23.41 at 13,601.
- **Times:** one price a size, set from timing alone on block 60 with nothing else running, so that the size's average is within 5% of 40 µs and 1 ms. Single networks differ, most at 1,001 weights. In the races, four at once, the 1 ms moves took 1.24 to 1.35 ms, with no steady trend with size.
- **Once taught, 13,342 weights may be enough.** After [a lesson from the record network's search](RESULTS.md#what-teaching-adds-at-each-size) it makes 23.08 Tetrises at 40 µs and 24.09 at 1 ms, and 32,809 weights 23.11 and 24.11. That isn't settled: it's one network at 13,342, with columns as well as rows, a longer history and five times the positions, against two at 32,809. The lesson needs a stronger network, so it isn't part of the simple recipe.
- **One pruner and one table for all sizes,** which favours the sizes near the one they were fitted to. [The next part](#is-the-time-better-spent-on-a-larger-network) races the two largest with the best player's pruner and table, at its time a move.
- [Each network](results/recipe-size/search.csv), [every race](results/recipe-size/search-races.csv.gz), [timing](results/recipe-size/search-timing.csv) and [price checks](results/recipe-size/search-price-checks.csv). The picture is drawn by `tools/size_chart.py`.

#### Is the time better spent on a larger network?

**Not shown.** In the best player's time a move, the 92,497-weight networks at 27,800 updates make 0.032 ± 0.038 more Tetrises a race than the 32,809 at 79,200, which had somewhat more training by core-hours. The [plan](PLAN.md#what-size-should-rows-only-be-a-proposal-23-december-2235-utc-timing-only-nothing-trained-not-approved) asked for +0.05 and more than twice the error before training a still larger one. It's in between go and stop, so none is trained without a new decision.

| Weights | Updates | Core-hours each | Seeds | Tetrises | % of max | Plain | Against the best player | Topped out | NES score |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 32,809 | 52,800 | 3.6 | 4 | 24.08 ± 0.03 | 70.8% | 24.05 | −0.300 ± 0.025 | 13.3% | 74.4% |
| 32,809 | 79,200 | 5.3 | 4 | 24.09 ± 0.04 | 70.9% | 24.13 | −0.287 ± 0.035 | 13.7% | 74.6% |
| 92,497 | 27,800 | 4.3 to 5.0 | 3 | **24.12 ± 0.02** | 70.9% | 24.18 | −0.255 ± 0.016 | 13.4% | 74.7% |
| 92,497 | 52,800 | 9.6 | 3 | **24.16 ± 0.02** | 71.1% | 24.19 | −0.212 ± 0.017 | 13.2% | 74.7% |
| *Best player:* 51,898 | | | 1 | 24.38 | 71.7% | 24.34 | | 17.2% | 75.1% |

- **Core-hours:** the 32,809's are from its real runs. The 92,497's real runs took 5.0, but on another machine. Scaled by timing both sizes side by side on the 32,809's machine, it's 4.3. So the 79,200 set had between 6% and 23% more training.
- **Against the 52,800 set,** which had less training, the larger networks lead by 0.045 ± 0.030.
- **How:** 2,048 races a network on blocks 0–7, luck out with taught seed 1 as the judge, all with the best player's pruner and table, on the `SWIFT=1` build. Prices are .00005 for the 32,809 and .000117 for the 92,497. By timing on block 60 before any race, each takes 0.99 to 1.00 times the best player's time a move, ± 0.02.
- **Errors** are the spread between seeds. Two of the three larger seeds aren't among the smaller four, so the sides aren't paired by seed. On the one shared seed, 642556484, the larger leads by 0.054 ± 0.026, race luck only.
- **What it could have seen:** with these spreads, only a gap of about 0.08 or more would have been clear.
- **Most of the gap to the best player is still there,** 0.26 of about 0.29. So a larger network from the same recipe isn't the main thing missing, at least at this length.
- **Each network, in seed order:** 24.13, 24.06, 24.01, 24.10 at 52,800; 24.18, 24.06, 24.02, 24.09 at 79,200 (2469936583, 2501002904, 1275129357, 642556484); 24.15, 24.12, 24.09 for the 92,497 (642556484, 1103189712, 3626284108). All keep a well at the right edge.
- [Every race with its luck](results/recipe-size/equal-time-races.csv.gz), and timing for [the first sets](results/recipe-size/equal-time-shapes.csv) and [the 92,497 at 52,800](results/recipe-size/equal-time-92497-52800-timing.csv).

**With twice the training, the larger networks lead by more, but still just short of the bar.** At 52,800 updates the 92,497 make 0.075 ± 0.039 more than the 32,809 at 79,200, which had a little over half their core-hours. The [plan](PLAN.md#what-size-should-rows-only-be-a-proposal-23-december-2235-utc-timing-only-nothing-trained-not-approved) asked for 0.05 and more than twice the error, and that's 1.9 times.

- **At equal updates the larger size wins clearly:** 0.088 ± 0.031 over the 32,809 at 52,800, and 0.102 ± 0.026 on the one seed they share (race luck only). It costs 2.7 times the training.
- **Going from 27,800 to 52,800 updates gained 0.043 ± 0.013,** the same three seeds paired: 0.050, 0.017 and 0.062.
- **0.21 of the gap to the best player is left.** Neither size nor training length closes much of it. [Playing a small network's own games out](#the-simplest-recipe-with-its-own-games-played-out) gained 0.065 ± 0.013 for about 3 more core-hours, and that pair makes 24.21.
- **Core-hours** are Turbo15's real ones on its machine. By the same measure 27,800 updates took 5.0.
- **Price .00013,** 1.01 ± 0.03 of the best player's time a move, fixed before any score. Each network, by seed (642556484, 1103189712, 3626284108): 24.20, 24.14, 24.15. All keep a right-edge well.

#### The last step on the larger network

**The step works at 92,497 weights too, +0.065 ± 0.013 Tetrises a race, but that doesn't show that size pays.** The finished network makes 24.28 (71.4% of the maximum), 0.036 ± 0.014 more than the finished 32,809-weight one. [The plan](PLAN.md#the-recipes-last-step-on-the-92497-weight-network-fixed-24-december-0639-utc-before-any-of-its-playouts-but-one-test-chunk-59999-not-used) asked for 0.05 or more. It's 0.108 ± 0.013 behind the record network.

The step is the recipe's, unchanged: the network plays out its own close calls and is fitted to them ([`tools/last_step.sh`](tools/last_step.sh)). One network, seed 642556484 at 52,800 updates. 340 pieces, blocks 0–31, 8,192 paired races, once, at the record network's time a move with Tetris-only 1's pruner and table. Luck out, ± is race luck.

| Player | Tetrises | % of max | Less the record network | Tetris rate | Topped out | NES score |
|---|---:|---:|---:|---:|---:|---:|
| 92,497, before the step | 24.21 | 71.2% | −0.173 ± 0.014 | 75.8% | 13.9% | 30,483 |
| **92,497, after it** | **24.28** | **71.4%** | **−0.108 ± 0.013** | 76.1% | 14.7% | 30,536 |
| 32,809, after it, same search | 24.24 | 71.3% | −0.144 ± 0.013 | 76.0% | 15.9% | 30,513 |
| Record network | 24.39 | 71.7% | | 76.5% | 17.4% | 30,682 |

| Rule, fixed before the playouts | Result | Met? |
|---|---:|---|
| The step works: beats its start by more than two errors | +0.065 ± 0.013 | yes |
| Size pays once both have had the step: beats the finished 32,809 (`simple-20261224`) by 0.05 and more than two errors | +0.036 ± 0.014 | no |
| Our best from random weights: also beats `rows-2469936583-105600-playouts` by more than two errors, blocks 0–15 | +0.017 ± 0.020 | no |

- **The larger network didn't gain more from the step.** The three smaller ones gained 0.081, 0.049 and 0.040.
- **One network of each size.** Networks of one recipe have differed by about 0.1 at the end, so a lead of 0.036 between two of them says little about size.
- **It cost a little more:** about 11.4 core-hours, 9.6 of training, 1.6 of playouts and a quarter of an hour for the fit, against about 10 for the smaller.
- **Level with Tetris-only 1,** −0.009 ± 0.013, a 51,898-weight network that learnt from two larger ones.
- **Equal time and equal boards:** the start took 0.983 ± 0.021 of the record's time a move and the finished one 0.993 ± 0.024, at [prices set before any score](results/recipe-size/last-step-prices.csv). In the races both looked at 1,110 boards a move.
- **Plain differences,** luck left in: +0.06 ± 0.04 over its start, +0.03 ± 0.04 over the 32,809, −0.14 ± 0.04 against the record network.
- **The well stays at the right edge,** with 99% of the Tetrises in 64 races without search.
- **The record network was partly chosen on blocks 0–15.** On 16–31 the gap is −0.117 ± 0.019.

Network: `models/playouts/rows92497-642556484-52800-playouts.bin`. [Every race with its luck](results/recipe-size/last-step-races.csv.gz); the two others' are [stored here](results/tetris-full/whole-recipe-races.csv.gz), and the best of the earlier two [here](results/tetris-full/rows-playouts-races.csv.gz).

#### Without search

**Doubling the training from 52,800 to 105,600 updates still helps every size it was tried on, and all 17 networks gain. It doesn't close the gaps between sizes.** The gain is 1.13 ± 0.59 Tetrises a race at 1,001 weights, 0.25 ± 0.06 at 4,245, 0.19 ± 0.07 at 13,601 and 0.24 ± 0.03 at 32,809. The 105,600 marks weren't raced with search, where the 32,809 gained only [0.06 ± 0.01](#where-rows-only-tops-out).

Blocks 0–31, 8,192 races a network. ± is the spread between seeds; race luck is about 0.05 a network.

| Weights | Filters / row / hidden | Updates | Seeds | Tetrises a race | Gain since the mark before | % of max | Tetris rate | Topped out | Weakest and strongest seed |
|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1,001 | 2 / 4 / 10 | 8,200 | 5 | 8.90 ± 0.92 | | 26.2% | 34.9% | 64.7% | 6.04, 11.42 |
| | | 27,800 | 5 | 10.39 ± 2.18 | +1.50 ± 2.88 | 30.6% | 40.7% | 67.8% | 4.83, 15.39 |
| | | 52,800 | 5 | 14.15 ± 0.80 | +3.76 ± 1.46 | 41.6% | 48.8% | 45.1% | 11.59, 15.67 |
| | | 105,600 | 5 | 15.28 ± 0.60 | +1.13 ± 0.59 | 44.9% | 51.5% | 41.6% | 13.25, 16.83 |
| 4,245 | 4 / 8 / 24 | 8,200 | 5 | 17.97 ± 0.51 | | 52.8% | 58.9% | 31.4% | 16.65, 19.60 |
| | | 27,800 | 5 | 18.82 ± 0.49 | +0.85 ± 0.20 | 55.3% | 61.3% | 31.2% | 17.13, 19.93 |
| | | 52,800 | 5 | 19.06 ± 0.43 | +0.24 ± 0.08 | 56.1% | 61.7% | 28.9% | 17.47, 19.98 |
| | | 105,600 | 5 | 19.32 ± 0.40 | +0.25 ± 0.06 | 56.8% | 62.4% | 28.6% | 17.80, 20.19 |
| 13,601 | 8 / 16 / 40 | 8,200 | 3 | 19.46 ± 0.78 | | 57.2% | 63.1% | 31.5% | 17.90, 20.33 |
| | | 27,800 | 3 | 20.19 ± 0.55 | +0.73 ± 0.23 | 59.4% | 64.9% | 25.0% | 19.09, 20.83 |
| | | 52,800 | 3 | 20.83 ± 0.18 | +0.64 ± 0.38 | 61.3% | 66.8% | 26.5% | 20.47, 21.03 |
| | | 105,600 | 3 | 21.01 ± 0.10 | +0.19 ± 0.07 | 61.8% | 67.3% | 26.5% | 20.81, 21.13 |
| 32,809 | 16 / 24 / 64 | 8,200 | 8 | 20.65 ± 0.07 | | 60.7% | 66.2% | 25.9% | 20.30, 20.90 |
| | | 27,800 | 4 | 21.26 ± 0.10 | other seeds | 62.5% | 67.8% | 23.9% | 21.01, 21.49 |
| | | 52,800 | 4 | 21.55 ± 0.08 | +0.30 ± 0.03 | 63.4% | 68.6% | 23.4% | 21.37, 21.77 |
| | | 79,200 | 4 | 21.70 ± 0.09 | +0.14 ± 0.01 | 63.8% | 69.0% | 24.2% | 21.53, 21.93 |
| | | 105,600 | 4 | 21.79 ± 0.06 | +0.10 ± 0.03 | 64.1% | 69.3% | 23.5% | 21.68, 21.97 |
| 92,497 | 24 / 40 / 112 | 8,200 | 3 | 21.14 ± 0.06 | | 62.2% | 67.6% | 25.2% | 21.03, 21.25 |
| | | 27,800 | 3 | 21.77 ± 0.06 | +0.63 ± 0.05 | 64.0% | 69.3% | 24.0% | 21.69, 21.88 |
| | | 52,800 | 3 | 21.94 ± 0.05 | +0.17 ± 0.02 | 64.5% | 69.8% | 24.4% | 21.90, 22.03 |

- **At equal updates every step up in size helps, by less each time.** At 27,800: +1.4 from 4,245 to 13,601 weights, +1.1 to 32,809 and +0.5 to 92,497. At 52,800: +1.8, +0.7 and +0.4. At 105,600: +4.0 from 1,001 to 4,245, then +1.7 and +0.8; the 92,497 stopped at 52,800.
- **For equal training time the largest is ahead by little, if at all.** An update costs [2.29 times](PLAN.md#what-size-should-rows-only-be-a-proposal-23-december-2235-utc-timing-only-nothing-trained-not-approved) one at 32,809 weights, so 27,800 cost about as much as 63,700 there. The 32,809 makes 21.55 at 52,800 and 21.70 at 79,200, against 21.77 here.
- **All three 92,497-weight networks build their well at the right edge,** with 97% to 99% of their Tetrises there. The networks are [642556484](models/rows92497-642556484-27800-avg1000.bin), [1103189712](models/rows92497-1103189712-27800-avg1000.bin) and [3626284108](models/rows92497-3626284108-27800-avg1000.bin).
- **Small networks depend far more on the seed.** From 32,809 weights up, seeds are within about 0.6 of each other. Below that they differ by 2 or more.
- **1,001 weights is unsteady as well as weak.** From 8,200 to 27,800 updates, two seeds gained 9.1 and 7.6 Tetrises and the other three lost 1.3 to 5.1. A mean over seeds says little there. By 52,800 all five have gained, three of them by 4.9 to 6.8, and they are much closer together.
- **No size has levelled off at 52,800 updates** by the rule fixed beforehand (a mean gain under 0.10 since 27,800). 92,497 weights is nearest, at +0.17 ± 0.02, then 4,245 at +0.24 ± 0.08. The 13,601 gain comes mostly from its slowest seed, +1.38 against +0.39 and +0.14. The three small sizes were then trained on to 105,600. The rule was about 27,800 to 52,800, so it isn't applied there. The 1,001 gain is mostly one seed, +3.40 against +0.26 to +1.16.
- **Wells away from the edge are common at the smallest size.** At 8,200 updates only one seed of five at 1,001 weights kept its well at the right edge, and it was the strongest. By 27,800 two do, and one of the two strongest has its well in the fifth column. At 4,245 weights the weakest seed keeps its well in the seventh column at both marks. Steering mirrors a left well to the right, so it can't move one in the middle.
- **The low seed at 13,601 weights has its well at the right edge,** so that isn't the reason there.
- The 32,809 rows from 27,800 on are [Turbo7's four networks](#rows-only-at-full-length). They're still climbing at 105,600 updates, ever more slowly.
- Each network with its well column at [8,200](results/recipe-size/8200.csv) and [27,800](results/recipe-size/27800.csv) updates, and every race at [8,200](results/recipe-size/8200-races.csv.gz) and [27,800](results/recipe-size/27800-races.csv.gz), for the new sizes. At 52,800: [networks](results/recipe-size/52800.csv), [races](results/recipe-size/52800-races.csv.gz). At 105,600: [networks](results/recipe-size/105600.csv), [races](results/recipe-size/105600-races.csv.gz), and the files are `models/rows*-105600-avg1000.bin`.

### The finish: a running average beats it

**Averaging the network over about the last 1,000 updates beats the decayed finish at the same number of updates, on both seeds and at both lengths,** by 0.29 and 0.74 points of max. Reaching back 3,000 is much worse on one seed. A copy was kept every 40 updates of the constant-rate runs from 2,400 on, and the averages were worked out afterwards, so training was untouched. Both time constants and both lengths were fixed before any race. 8,192 paired greedy races each, blocks 0–31; ± is race luck only.

| Updates | Seed | Decayed finish, of max | Topped out | Average over 1,000, of max | Against decayed | Topped out | Average over 3,000, of max | Against decayed | Topped out |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 8,200 | 642556484 | 65.2% | 13.9% | 65.6% | +0.45 ± 0.16 | 11.3% | 65.0% | −0.20 ± 0.15 | 8.5% |
| 8,200 | 1103189712 | 65.6% | 14.3% | 65.7% | +0.14 ± 0.16 | 13.9% | 63.2% | −2.32 ± 0.16 | 17.0% |
| 8,200 | mean | | | | **+0.29 ± 0.11** | | | −1.26 ± 0.11 | |
| 10,500 | 642556484 | 65.0% | 13.8% | 66.0% | +0.96 ± 0.15 | 10.1% | 65.5% | +0.52 ± 0.15 | 7.3% |
| 10,500 | 1103189712 | 65.9% | 13.4% | 66.4% | +0.52 ± 0.15 | 18.3% | 63.2% | −2.69 ± 0.16 | 19.3% |
| 10,500 | mean | | | | **+0.74 ± 0.11** | | | −1.09 ± 0.11 | |

- **It takes a part out.** `-DAVERAGE=1000` is one line of training and one setting. It replaces the second build, the decay schedule and choosing the end in advance. The four comparisons come from two training runs, so they aren't four independent wins.
- **It holds up with search, so the decayed finish is dropped.** Both 10,500-update networks with the adaptive dial at .002, 2,048 paired races each, blocks 0–7, settings fixed beforehand ([every race](results/ablations/average-search-races.csv)):

  | Seed | Decayed finish, of max | Topped out | Average over 1,000, of max | Topped out | Lead |
  |---|---:|---:|---:|---:|---:|
  | 642556484 | 71.8% | 4.7% | 72.5% | 3.9% | +0.68 ± 0.22 |
  | 1103189712 | 72.3% | 4.8% | 72.7% | 6.8% | +0.45 ± 0.24 |
  | mean | | | | | **+0.56 ± 0.16** |

  The second seed still tops out more, by 2.0 ± 0.7 races in 100, but over half of its top-outs come in the last 20 pieces, and its score is higher all the same. The student gained nothing measurable from averaging under its own best search.
- **3,000 is right for the student and wrong here.** The student was strong throughout its average. From scratch, 3,000 updates reach back to networks that were still improving fast. That is the likely reason, not a tested one.
- **Top-outs on seed 1103189712** come down from 26.4% with three copies to 18.3%, still above the decayed 13.4%.
- The averages start from the network at 2,400 updates. It keeps under 1% of the weight in the shorter average, but 14% and 7% in the longer one.
- [Scores](results/ablations/averages.csv), [every race](results/ablations/averages-races.csv).


### The finish: a plain average does as well

**Averaging three late copies matches the decayed finish, +0.00 ± 0.11 over two seeds. No finish at all costs 0.64 ± 0.11 points of max.** All three have 10,500 updates and start from the same state at 7,200. ± is race luck only, 8,192 greedy races each, blocks 0–31, paired. The two seeds disagree by 0.5 on the average, so with only two of them a true difference of 0.25 or so either way isn't ruled out.

| Seed | Decayed finish, of max | Average of three copies, of max | Against decayed | Last copy, no finish, of max | Against decayed |
|---|---:|---:|---:|---:|---:|
| 642556484 | 65.0% ± 0.12 | 65.3% ± 0.12 | +0.25 ± 0.15 | 64.4% ± 0.13 | −0.56 ± 0.16 |
| 1103189712 | 65.9% ± 0.12 | 65.6% ± 0.13 | −0.24 ± 0.16 | 65.1% ± 0.12 | −0.71 ± 0.15 |

- **It's the simpler part:** no second build, no decay schedule, and no need to know in advance when training will stop. It does need three saved copies.
- **Top-outs move both ways:** the average tops out in 8.2% of races against 13.8% on the first seed, and 26.4% against 13.4% on the second.
- The copies are the slow copies (part 17) at 7,200, 8,852 and 10,500 updates. Other spacings weren't tried. [Scores](results/ablations/finish.csv), [every race](results/ablations/finish-races.csv).
