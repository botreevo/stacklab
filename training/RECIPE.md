# The from-scratch recipe, part by part

Everything a newcomer has to be told to rebuild the one-phase [row-and-column recipe](RESULTS.md#rows-and-columns-from-random-weights-in-one-phase), read from the code. Goal 2 is to make this list shorter. The last column says whether a part has earned its place: **tested** has numbers in [RESULTS.md](RESULTS.md), **running** is being removed now, and **untested** means nobody has checked.

| # | Part | What it is now | Simplest alternative | Status |
|---|---|---|---|---|
| | **Practice games** | | | |
| 1 | Boards at once | 64, played in turn | fewer, or one | 256 and 1,024 being tried |
| 2 | Decisions an update | 1,000 | | being tuned |
| 3 | Clock | every board counts down from 340 pieces and starts again on the same board at 0 | separate 340-piece games | running (`games`) |
| 4 | Staggered clocks | the 64 clocks start spread over 1–340 | all start at 340 | running, with 3 |
| 5 | After topping out | copy another live board at random, clock runs on | an empty board | running (`empty`) |
| 6 | Choosing moves | best points now plus the network's value after, no random moves | | already the simplest |
| 7 | Who plays | the slow copy of the network (17), not the one being fitted | one network | running, with 17 |
| | **Targets** | | | |
| 8 | Seven-piece averages | each target averages over all seven next pieces | the piece drawn | tested in the band shape: worth about 2,100 |
| 9 | Trace | 7/8 of the correction at the next decision is passed back, up to the update's edge | none | to be tested with trace length |
| 10 | Horizon | targets count points to the end of the clock, no discount | | already the simplest |
| | **Fitting** | | | |
| 11 | Passes | three shuffled passes over the 1,000 decisions, then thrown away | one pass | running (`onepass`) |
| 12 | Boards a step | 100, gradients summed | | being tuned |
| 13 | Points loss | half the squared error, in thousands of points | | already the simplest |
| 14 | Survival output | a second output predicts surviving to the end, cross-entropy at weight 0.1. Nothing reads it in play | leave it out | running (`nosurvival`) |
| 15 | Optimiser | Adam, 0.9 and 0.999, epsilon 1e-6, no bias correction | Adam as published | running (`plainadam`) |
| 16 | Learning rate | 0.0005, constant | | **tested**: [beats 0.00025 on four seeds and 0.001 on two](RESULTS.md#learning-rate) at an hour |
| 17 | Slow copy | moves 10% towards the fitted network after each update. It plays, makes targets and is the network kept | none | running (`notarget`) |
| 18 | Finish | 1,000 more updates, rate falling in a line to 3% | average late copies, or stop | **tested**: averaging three copies does as well; stopping costs about 260 |
| 19 | Clipping | none | | already the simplest |
| 20 | Collapse check | stop after 100 updates of nothing but top-outs, and try another seed | none | no collapse known in this shape |
| | **Network** | | | |
| 21 | Input | the board, walls and floor filled in | | untested |
| 22 | Filters | 16, 4 high and 3 wide, keeping their position | | size sweep under way |
| 23 | Rows and columns | 24 numbers a row and 16 a column, weights shared along each axis | rows only | being tested |
| 24 | Hidden layer | 64 | | size sweep under way |
| 25 | Residual layer | a second 64-wide layer added to the first | leave it out | running (`noresidual`) |
| 26 | Activation | leaky ReLU, 0.05 below zero | ReLU | running (`relu`) |
| 27 | Pieces left, as an input | 14 bumps on a log scale, the plain fraction and a constant | the fraction and a constant | running (`plainclock`) |
| 28 | Starting weights | uniform, scaled by inputs; biases zero; the output small but not zero | | zero is known to fail: every value ties, so every board tops out |

Not in the recipe: replay from older updates, imported boards or weights, search, preview, exploration noise, mirroring, and any switch between phases.

## Removing them

Each arm changes one thing and trains for 7,200 updates plus the 1,000-update finish, on the seeds 642556484 and 1103189712, whose unchanged runs score 26,585 and 26,749. Greedy 340-piece races, blocks 0–31. `CFLAGS` for each: `onepass` `-DEPOCHS=1`, `nosurvival` `-DSURVIVAL=0`, `noresidual` `-DRESIDUAL=0`, `relu` `-DLEAK=0`, `plainclock` `-DBUMPS=0`, `empty` `-DRESTART=1`, `games` `-DRESTART=2`, `notarget` `-DFOLLOW=1`, `plainadam` `-DPLAINADAM=1`.

**Fixed before any result (22 December, 07:06 UTC):**

- A part is a candidate to drop if its removal costs less than 100 points averaged over both seeds. Two seeds can't show that a part is worth under 100: the unchanged recipe's two seeds differ by 150 to 190 at each length, so the error on such a mean is around 100 to 150.
- So the real test is dropping all the candidates together, on four seeds against four unchanged ones.
- **The finish.** Training goes on at a constant rate from 7,200 updates to 10,500. The average of the copies at 7,200, 8,852 and 10,500 is raced against 9,500 updates plus the decayed 1,000, so both have 10,500. The last copy alone shows what having no finish costs.

## Results

### The finish: a plain average does as well

**Averaging three late copies matches the decayed finish, +2 ± 45 over two seeds. No finish at all costs 261 ± 45.** All three have 10,500 updates and start from the same state at 7,200. ± is race luck only, 8,192 greedy races each, blocks 0–31, paired. The two seeds disagree by 200 on the average, so with only two of them a true difference of 100 or so either way isn't ruled out.

| Seed | Decayed finish | Average of three copies | Against decayed | Last copy, no finish | Against decayed |
|---|---:|---:|---:|---:|---:|
| 642556484 | 26,524 ± 48 | 26,627 ± 50 | +103 ± 62 | 26,294 ± 54 | −230 ± 64 |
| 1103189712 | 26,872 ± 48 | 26,773 ± 52 | −99 ± 64 | 26,581 ± 49 | −291 ± 62 |

- **It's the simpler part:** no second build, no decay schedule, and no need to know in advance when training will stop. It does need three saved copies.
- **Top-outs move both ways:** the average tops out in 8.2% of races against 13.8% on the first seed, and 26.4% against 13.4% on the second.
- The copies are the slow copies (part 17) at 7,200, 8,852 and 10,500 updates. Other spacings weren't tried. [Scores](results/ablations/finish.csv), [every race](results/ablations/finish-races.csv).
