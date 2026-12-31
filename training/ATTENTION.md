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

## The choice

1. The two shapes are compared on level and rate together, as in the shared rule. The better one gets the second seed, 133.
2. One seed can't settle a close call. If the level at the cutoff is within 10% and neither is clearly gaining faster, both get the second seed. The close-call pairs can help decide too, but not the test pairs.
3. Against the ordinary networks: still far behind but gaining faster is a reason to look for a cheaper way of training it. Behind and levelling off, it's shelved.
4. A run that never gets going counts as it is. It isn't swapped for a better seed.

Every network is kept.
