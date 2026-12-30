# The attention network: how its size gets chosen

Written 30 December, 22:00 UTC, before any of these runs has a result. What the network is: [src/attention.h](src/attention.h). Why it's being tried, and how it's judged against the others: [PLAN.md](PLAN.md).

An ordinary network gets about four times as many updates in the same computing time as the largest shape here. So a cheaper shape may win at a fixed cutoff, even if it learns less from each update.

| Shape | Looks | Numbers a part | Ways of looking | Working units | Weights | µs a board |
|---|---|---|---|---|---|---|
| Large | 2 | 32 | 4 | 64 | 65,018 | 6.4 |
| One look | 1 | 32 | 4 | 64 | 55,738 | 3.9 |
| Small | 2 | 16 | 4 | 32 | 34,362 | 2.8 |
| *Rows and columns, for comparison* | | | | | *51,898* | *0.94, or 0.70 in 16 bits* |

**The runs.** Each shape gets the two seeds the ordinary networks use, in the Endless trainer, and 3 core-hours a network. That's a quarter of round one's cutoff, so the chosen shape just carries on from there. The first 4,000 updates count.

**What's read.** Tetrises a life at 40.4% with the app's search, on the same replay seeds for every shape, from the average over 1,000 updates.

**The choice.**

1. The shape with the longest life, taking the mean of its two seeds.
2. If others are within 10% of it, the close-call pairs decide between those: the one that calls more unseen pairs right. The test pairs aren't used for this.
3. If the pairs aren't there yet, or can't tell them apart, the cheapest of those.
4. A seed that never gets going counts as it is. It isn't swapped for a better one.

Two seeds show the spread badly, so this picks a shape to go on with. It doesn't show that the others are worse. All of them are kept.
