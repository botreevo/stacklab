# Kind and unkind pieces on a budget: results so far

The game and the plan are in [plan.md](plan.md).

## Is one piece usually to be avoided, or wanted?

Mostly neither. **On 67 to 79% of boards no single piece stands out. One piece is wanted on 15 to 29% of them, nearly always the I, and one is to be avoided on 4 to 9%, mostly S or Z.** The weakest networks have the most pieces to avoid: 9% at 1,003 and 238 weights against 4% at 51,898.

Every 7th board of 256 races of 340 even pieces a player, by what the player's own network expects from each piece to the end of the race, in points on the normal scores. "Avoid" means the worst piece is at least as far below the second worst as that is below the best; "wanted" is the mirror of it. The slipping players are the 51,898-weight network, and its values take no account of its slips. [All numbers](worths.csv), [`tools/worths.py`](../../tools/worths.py).

| player | avoid | wanted | neither | +3 for one piece | -3 | +30 | -30 |
|---|---|---|---|---|---|---|---|
| 51,898 | 3.8% | 29.4% | 66.8% | +39 | -44 | +135 | -113 |
| 13,342 | 5.3% | 21.1% | 73.7% | +45 | -49 | +149 | -132 |
| 4,178 | 4.9% | 20.6% | 74.4% | +46 | -50 | +153 | -135 |
| 1,003 | 8.9% | 22.1% | 69.0% | +48 | -51 | +156 | -142 |
| 238 | 9.4% | 19.1% | 71.5% | +51 | -53 | +160 | -151 |
| 51,898, slips 5% | 4.6% | 20.3% | 75.0% | +64 | -70 | +211 | -187 |
| 51,898, slips 10% | 5.2% | 15.5% | 79.3% | +96 | -103 | +309 | -279 |
| 51,898, slips 20% | 4.1% | 16.5% | 79.4% | +112 | -122 | +373 | -326 |

The last four columns are the points one piece dealt on that budget is worth, with even odds after it. So for a single piece the two signs are nearly equal: unkind is a little stronger up to about 3, kind above 10.
