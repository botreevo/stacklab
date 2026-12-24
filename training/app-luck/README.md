# Luck for the TurboStack app

Changes the odds of the next piece so that a whole game comes out as lucky as asked, from -2 to +2, by the app's own rules: 130 lines, 40/100/300/1200 points, over when a stack passes 15 rows. 0 is the ordinary even deal.

It uses the app's Zen network exactly as it is (`Zen.forecast` in `src/zen.wac`). There's nothing new to download.

| File | What it is |
|---|---|
| `luck.js` | a reference to port from, one plain script |
| `examples.json` | 56 boards with every number on the way to the odds |
| `room-examples.json` | 160 turns of matches in rooms: every player's board, odds and piece |
| `check.js` | `node check.js` compares them all with `luck.js` |

## The calculation

**In:** the board, the lines left, a level from -2 to +2. **Out:** seven odds in the app's piece order, I O J L S Z T.

1. At level 0, stop: every piece is 1/7, and the piece is drawn as it is today.
2. For each piece, look at every landing in `board.placements(piece)`, slides and tucks included. A landing is worth the points it scores plus `Zen.forecast` of the board after it, lines cleared.
   - **It tops out:** only the points it scores, nothing to come.
   - **It finishes the 130 lines:** points plus the usual forecast, as if play went on.
3. A piece is worth its best landing. A piece with no landing at all is worth 0, on the scale where the points already scored count as 0. It never came up in 44,800 games.
4. Look up the pull for the level, on a straight line between these if it isn't one of them:

   | Level | -2 | -1.5 | -1 | -0.5 | 0 | 0.5 | 1 | 1.5 | 2 |
   |---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
   | Pull | -2.3 | -1.5 | -1 | -0.5 | 0 | 0.5 | 1 | 1.65 | 2.4 |

5. Each piece's odds are in proportion to exp(pull x (its worth - the best piece's worth) / 3700), then scaled to add up to 1.
6. Draw with the same single random number u the app draws now. Go through I O J L S Z T taking each piece's odds off u, and deal the first one that takes it below 0, or T if none does.

- **Lines left aren't used.** Zen always looks 100 pieces ahead and doesn't know the game ends. Telling it made no useful difference: a strong player's average moved by about 1% at -2 and +2. Keep it as an input all the same, in case the judge changes.
- **No floor.** Every odds is above 0 by itself. The smallest in 40,000 games at the levels other than 0 was 0.04%.
- **Precision:** Zen's sums are 32-bit as in the app, and the rest is 64-bit. Match the odds to within 0.000001.
- **If Zen is ever replaced,** the 3700 and the table have to be measured again, and every seed deals differently.

## In rooms: everyone on one set of draws

Each player has their own level, and so their own odds on their own board. One set of random draws a turn serves everybody, so players mostly get the same piece. Everyone at 0 gets exactly the pieces a room deals today.

For turn t (the first is 0) and a player with odds p, on the referee:

1. **Today's piece** for the turn, drawn as now: `pieceAt(t)`.
2. **Seven waits**, the same for everyone. All whole numbers are 32 bits and wrap round:
   - `h = mix(seed ^ mix(t + 0x3c6ef372))`
   - `wait[i] = -ln((mix(h + i x 0x9e3779b9) + 0.5) / 2^32)`, for i from 0 to 6 in the order I O J L S Z T, reading `mix` as unsigned
   - `mix(x)`: x ^= x >>> 16, x *= 0x7feb352d, x ^= x >>> 15, x *= 0x846ca68b, x ^= x >>> 16
3. **Each piece's time:** today's piece has `wait[today] / 7`, and every other piece i has `wait[today] / 7 + wait[i]`.
4. **The player's piece** is the one with the smallest time / p. Start from today's piece and change only for a strictly smaller one, going through I O J L S Z T, so a tie keeps today's piece.

`luck.shared(today, odds, seed, turn)` in `luck.js` does steps 2 to 4.

- **Why it's exact:** seven exponential waits raced by the odds deal each piece with exactly its odds. With even odds the shortest wait wins, and each piece is equally likely to have it. So today's piece can be given the shortest, a seventh of a wait on average, and the others fall above it as they would anyway. `check.js` counts 800,000 draws at two lopsided sets of odds: each piece came as often as it should, and didn't depend on the piece before.
- **At even odds nothing changes.** Today's piece always wins, and today's random numbers are used up as before. Level 0 needs no draw, no judge and no special case.
- **It can be asked for in any order.** A turn's draws come from the seed and the turn number, not from what was dealt before, so players can go at any speed.
- **How often two players get the same piece** on one turn, with odds p and q: the sum over i of 1 / (the sum over j of the larger of p[j] / p[i] and q[j] / q[i]).
- **The seed has to stay with the referee.** Anyone who has it can work out what's coming.
- **Lines left** is 130 all through a match, as the app has it. The odds don't use it.

**The piece after this one can't be sent early any more.** Today a player is told two pieces, so that play never waits for the network. With luck the odds of the next piece come from the board this one leaves. So it can go out only once the move arrives.

`room-examples.json` has one JSON object a line: `seed`, `turn`, `today` (today's piece as a number, I is 0), and `players`, each with `level`, `rows`, `odds` and the `piece` they get. The first 120 turns are three matches of four players from the first piece on, with seeds that are small, negative and the largest there is. In 40 more the odds are made up and lopsided, with no boards, so that people part ways often.

## The examples

One JSON object a line: `rows` (20 numbers from the top, column j at bit 9 - j, as `Board.rows`), `score`, `linesCleared`, `linesLeft`, `level`, `landings` (how many each piece has), `worths` (points from here, without `score`), `odds`, and a `note` on special cases. 14 have under 10 lines left, in 9 some piece tops out wherever it goes, and in 10 some landing finishes the game. The last six are where luck pulls hardest.

`score` doesn't change the odds: added to every worth, it drops out.

## What each level does

**A typical game comes out about as rare as asked.** At +1 it's luckier than about 8 in 10 ordinary games, and at -1 unluckier than about 8 in 10. Checked on fresh games after the table was fixed, 1,000 a level and 3,500 at 0. How lucky a game was goes by its pieces, as Zen judges them, not by its score.

| Level | -2 | -1.5 | -1 | -0.5 | 0 | 0.5 | 1 | 1.5 | 2 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **Strong player** (21 Tetrises a game) | | | | | | | | | |
| Luck of a typical game | -2.25 | -1.77 | -1.24 | -0.58 | 0 | 0.59 | 1.00 | 1.54 | 1.91 |
| Average score | 12,000 | 17,700 | 21,300 | 24,800 | 27,400 | 29,400 | 30,700 | 32,200 | 33,300 |
| Tetrises | 8.5 | 13.0 | 15.9 | 18.8 | 21.0 | 22.8 | 24.1 | 25.6 | 26.7 |
| Finishes the 130 lines | 9% | 26% | 45% | 63% | 79% | 89% | 94% | 98% | 99% |
| **Weaker player** (5.6 Tetrises, slips on 1 move in 20) | | | | | | | | | |
| Luck of a typical game | -1.60 | -1.13 | -0.84 | -0.53 | 0 | 0.53 | 0.99 | 1.62 | 2.13 |
| Average score | 3,300 | 4,400 | 5,600 | 7,200 | 8,700 | 10,500 | 12,200 | 14,600 | 16,800 |
| Tetrises | 1.9 | 2.6 | 3.5 | 4.5 | 5.6 | 6.8 | 8.2 | 10.0 | 11.7 |
| Finishes the 130 lines | 0% | 1% | 2% | 4% | 8% | 15% | 21% | 31% | 42% |

- **Good words for the slider:** +1, "as lucky as 1 game in 6". +2, "as lucky as 1 game in 40". The same for unlucky below 0.
- **Luck matters a lot in this game.** At +2 the weaker player doubles its average, at -2 it makes little over a third of it. The strong player drops by more than half at -2, mostly from topping out, but gains only a fifth at +2 because it's near the most a game allows.
- **Very weak players get less than they ask for.** One averaging 1.4 Tetrises gets about two thirds up to +1, 1.3 at +1.5, 1.7 at +2 and -1.3 at -2. Most of its bad games are its own doing, not the pieces'.
- **The odds usually move little.** In a typical game, no piece ever goes under 9 to 10% or over 20 to 23% at +1, against 14.3% for an even deal. At +2 and -2 the least is 3 to 8% and the most 26 to 37%.
- **Now and then they move a great deal.** At +2 a single deal had one piece at 98%, and at -2 one was down to 0.04%. That's when one piece saves the game and the others end it.
- **Not tested:** people. The players are networks, some made to slip.

[Five players, every level](../results/luck/app-levels.csv), [every game](../results/luck/app-games.csv.gz). [`src/appluck.c`](../src/appluck.c), [`tools/appluck.py`](../tools/appluck.py).
