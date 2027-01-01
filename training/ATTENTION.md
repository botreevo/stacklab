# The attention network: how its size gets chosen

What the network is: [src/attention.h](src/attention.h). Why it's being tried, and how it's judged against the others: [PLAN.md](PLAN.md).

**The rule changed on 31 December, 02:10 UTC, before any of these runs had started.** The first version, from 30 December, 22:00, gave three shapes 3 core-hours each and took the longest life. The short starts showed that this would only pick the cheapest shape. Early on, an ordinary network's life nearly doubles every 1,000 updates, and at 3 core-hours the large shape is still in that stretch. So the shape with the most updates would win, whatever it could learn in the end.

## What the short starts showed

Four seeds, 4,000 updates each, from the trainer's own log: Tetrises a life in training play.

| Seed | Attention, large | Rows and columns |
|---|---|---|
| 131 | 271 | 121 |
| 132 | 188 | 130 |
| 133 | 166 | 122 |
| 134 | 205 | 137 |

- It learns in the Endless trainer, and gets a little more from each update. The lead is worth about 800 updates at that point, or 20%.
- Each update costs 4 to 5 times as much. At equal computing time it's far behind so far.
- This is training play, not strong play, and no reason to choose or drop anything.

## The shapes

| Shape | Looks | Numbers a part | Ways of looking | Working units | Weights | µs a board |
|---|---|---|---|---|---|---|
| Large | 2 | 32 | 4 | 64 | 65,018 | 6.4 |
| Small | 2 | 16 | 4 | 32 | 34,362 | 2.8 |
| *Rows and columns, for comparison* | | | | | *51,898* | *0.94, or 0.70 in 16 bits* |

A third shape, one look with 32 numbers a part (3.9 µs), is left out to pay for longer runs.

## The runs

Large and small, seed 132, to round one's full cutoff: the computing time that 100,000 ordinary updates take on the same machine. The first 4,000 updates count.

**What's read,** at a quarter, half and all of it: Tetrises a life at 40.4% with the app's search, from the average over 1,000 updates, on the same replay seeds as the ordinary networks. Strong play at equal computing time decides, not the trainer's log.

## The runs are finished (seed 132)

Large reached the cutoff at 17,000 updates and small at 29,000. That took 7.7 core-hours on this machine with nothing beside it, the time that 100,000 ordinary updates cost there.

Tetrises a life in strong play, with the app's search, in brackets what one reading leaves open. Only two of the cutoff's eight replay seeds are in, so nothing is decided by this:

| Shape | Updates | Replay seed 181 | Replay seed 182 |
|---|---|---|---|
| Small | 29,000 | 11.0M (9.1 to 13.3) | 8.5M (7.1 to 10.2) |
| Large | 17,000 | 8.8M (7.3 to 10.5) | 8.8M (7.4 to 10.6) |

**How they're read:** [`tools/attread.sh`](tools/attread.sh). It first counts where the network's own forecasts of dying lie, as the levels that a life is split at only fit a network that reads risk as the ordinary ones do. Where they don't fit, the levels move, by a rule at the top of that file. This replaced plain counting for the early readings. At both cutoffs the usual levels fit.

**Read next,** 4 replay seeds each, and 8 at the cutoff: small at 9,000, 16,000 and 29,000, large at 4,000, 9,000 and 17,000. Then the choice below.

## The choice

1. The two shapes are compared on level and rate together, as in the shared rule. The better one gets the second seed, 133.
2. One seed can't settle a close call. If the level at the cutoff is within 10% and neither is clearly gaining faster, both get the second seed. The close-call pairs can help decide too, but not the test pairs.
3. Against the ordinary networks: still far behind but gaining faster is a reason to look for a cheaper way of training it. Behind and levelling off, it's shelved.
4. A run that never gets going counts as it is. It isn't swapped for a better seed.

Every network is kept.
