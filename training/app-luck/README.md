# Luck for the TurboStack app

Changes the odds of the next piece so that a whole game comes out as lucky as asked, from -2 to +2, by the app's own rules: 130 lines, 40/100/300/1200 points, over when a stack passes 15 rows. 0 is the ordinary even deal.

It uses the app's Zen network exactly as it is (`Zen.forecast` in `src/zen.wac`). There's nothing new to download.

| File | What it is |
|---|---|
| `luck.js` | a reference to port from, one plain script |
| `examples.json` | 56 boards with every number on the way to the odds |
| `check.js` | `node check.js` compares the two |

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

- **Lines left aren't used.** Zen always looks 100 pieces ahead and doesn't know the game ends. Telling it made no useful difference: a strong player's average moved by 1% or less at -2 and +2. Keep it as an input all the same, in case the judge changes.
- **No floor.** Every odds is above 0 by itself. The smallest seen in tuning was 0.4% at +2.
- **Precision:** Zen's sums are 32-bit as in the app, and the rest is 64-bit. Match the odds to within 0.000001.
- **If Zen is ever replaced,** the 3700 and the table have to be measured again, and every seed deals differently.

## The examples

One JSON object a line: `rows` (20 numbers from the top, column j at bit 9 - j, as `Board.rows`), `score`, `linesCleared`, `linesLeft`, `level`, `landings` (how many each piece has), `worths` (points from here, without `score`), `odds`, and a `note` on special cases. 14 have under 10 lines left, in 9 some piece tops out wherever it goes, and in 10 some landing finishes the game. The last six are where luck pulls hardest.

`score` doesn't change the odds: added to every worth, it drops out.

## What each level does

**Not final:** a check on fresh games is running, and its figures will go here.
