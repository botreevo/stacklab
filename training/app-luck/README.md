# Luck for the TurboStack app

Changes the odds of the next piece so that a whole game comes out as lucky as asked, by the app's own rules: 130 lines, 40/100/300/1200 points, over when a stack passes 15 rows. 0 is the ordinary even deal.

It judges boards with `nes-value`, the network the app plays with, told 100 pieces left and [kept above zero](../app/README.md#keep-it-above-zero). That's the forecast the race score uses. Zen #38 did this until 24 December. **The scale, the pulls and the rules are the same as with it; only the network, and so the odds and all the examples, changed.** The old ones are in this folder's history at `ff1c446`.

| File | What it is |
|---|---|
| `luck.js` | a reference to port from, one plain script |
| `examples.json` | 56 boards with every number on the way to the odds |
| `room-examples.json` | 160 turns of matches in rooms: every player's board, odds and piece |
| `far-examples.json` | 100 boards from 2.5 to 1,000 either way, and 50 races from numbers that can be sent, 20 of them near-ties |
| `check.js` | `node check.js` compares them all with `luck.js` |

## The calculation

**In:** the board, the lines left, a level: any number, 0 for an even deal. **Out:** seven odds in the app's piece order, I O J L S Z T.

1. At level 0, stop: every piece is 1/7, and the piece is drawn as it is today.
2. For each piece, look at every landing in `board.placements(piece)`, slides and tucks included. A landing is worth the points it scores plus the forecast for the board after it, lines cleared: 500 × (x + √(x² + 0.01)), with x the network's output for n = 100.
   - **It tops out:** only the points it scores, nothing to come. Don't ask the network.
   - **It finishes the 130 lines:** points plus the usual forecast, as if play went on.
3. A piece is worth its best landing. A piece with no landing at all is worth 0, on the scale where the points already scored count as 0. It never came up in 44,800 games.
4. Look up the pull for the level, on a straight line between these if it isn't one of them. Past +2 it's 2.4 and another 0.75 for each half step, past -2 it's -2.3 and another -0.8. There's no limit. The app's slider goes from -4 to 4 in whole steps, so its pulls are -5.5, -3.9, -2.3, -1, 0, 1, 2.4, 3.9 and 5.4:

   | Level | -2 | -1.5 | -1 | -0.5 | 0 | 0.5 | 1 | 1.5 | 2 |
   |---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
   | Pull | -2.3 | -1.5 | -1 | -0.5 | 0 | 0.5 | 1 | 1.65 | 2.4 |

5. Each piece's odds are in proportion to exp(pull x (its worth - W) / 3700), then scaled to add up to 1. W is the best piece's worth when the pull is above 0, and the worst piece's when it's below. So the likeliest piece always gets exp(0) = 1, nothing overflows at any level, and there's always a piece to deal.
6. Draw with the same single random number u the app draws now. Go through I O J L S Z T taking each piece's odds off u, and deal the first one that takes it below 0, or T if none does.

- **Lines left aren't used.** The forecast always looks 100 pieces ahead and doesn't know the game ends. With Zen, telling it made no useful difference: a strong player's average moved by about 1% at -2 and +2.
- **No floor.** From -2 to +2 every odds is above 0 by itself. Far past that, odds can be 0 in 64-bit numbers.
- **Precision:** the network's sums are 32-bit in the app, and everything after its output is 64-bit. The examples were worked out in 64 bits throughout, so match worths to within 0.1 points and odds to within 0.00001.
- **If the network is ever replaced,** the 3700 and the table have to be measured again, and every seed deals differently.

## In rooms: everyone on one set of draws

**Never send the waits below, or anything worked out from them, to a player's page.** `mix` runs backwards, so one wait gives away the match's seed, and with it every piece to come. They're for a referee that sends only the piece. To let a page work out its own next piece, use [numbers that are safe to send](#letting-the-page-work-out-its-piece). (The app team found this.)

**How levels are set, by Andrew's choice (24 December):** by hand, or, if the room switches it on, lose and your luck goes up by 1, win and it goes down by the number of opponents. The setting suggested from paces that [RESULTS.md](../RESULTS.md#luck-in-place-of-a-score-handicap-in-rooms) measures isn't used, so don't build it.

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
- **Lines left** is 130 all through a match, as the app has it. The odds don't use it.

**The piece after this one can't be sent early any more.** Today a player is told two pieces, so that play never waits for the network. With luck the odds of the next piece come from the board this one leaves. So it can go out only once the move arrives, or the page has to work it out.

### Letting the page work out its piece

So that nobody waits for the network, the referee can send the next turn's random numbers early, and the page works out the piece as soon as it lands the one before. `luck.race(words, odds)` does that from eight whole numbers, each from 0 to 2^32 - 1:

- `words[0]` is today's piece: the whole part of 7 x words[0] / 2^32
- `words[1]` to `words[7]` are the waits of I O J L S Z T: `wait[i] = -ln((words[i + 1] + 0.5) / 2^32)`. Then steps 3 and 4 above.

**The eight are the 32 bytes of HMAC-SHA-256 of the turn number, with a secret for the match as its key.** With those, the smallest wait can still go to today's piece: that only needs today's piece to be even and to have nothing to do with the seven waits, and they come from different words. Everyone at 0 gets the same pieces, though not the ones the old seed would have dealt.

- **A new secret for every match,** at least 16 bytes from the system's secure random source. A room plays match after match, and with one secret for the room, turn 5 would be the same every time.
- **Send one turn ahead and no more,** to a player who has reached the turn before it. Someone at level 0 only needs the piece.
- **What a page learns from one turn:** that turn's numbers and nothing else. It can work out which piece each of its landings would bring, and a cheat could pick the landing that brings a good one. At level 0 there's nothing to pick. The further from 0, the more it's worth.
- **When page and referee differ in a last bit,** the race can come out differently on a near-tie. Have the page name the piece in its move. The referee takes it if `luck.fair(words, odds, piece)` says so: its time is within 1 part in 1,000,000 of the best. That's safe as long as both run the same network code on 32-bit sums. A judge on a graphics chip, or sums added in another order, could be off by far more.
- **The referee's own answer decides** in every other case.

`room-examples.json` has one JSON object a line: `seed`, `turn`, `today` (today's piece as a number, I is 0), and `players`, each with `level`, `rows`, `odds` and the `piece` they get. The first 120 turns are three matches of four players from the first piece on, with seeds that are small, negative and the largest there is. In 40 more the odds are made up and lopsided, with no boards, so that people part ways often.

`far-examples.json` has `boards` (`rows`, `level`, `pull`, `odds`) and `races` (`turn`, `words`, `odds`, the `piece`, and every piece that counts as `fair`). Its words come from HMAC-SHA-256 with the key `an example, never use it for a real match` and the turn as four bytes, highest first, cut into eight numbers, also highest byte first.

## Luck for a perfect ten

A dealer that leans on the chance of a perfect ten: ten Tetrises in 100 pieces, the last one a perfect clear. The luck above leans on points and helps less with that.

| File | What it is |
|---|---|
| `ten-luck.js` | the dealer, one plain script. `odds({ board, left, tetrises }, level)` gives seven odds, I O J L S Z T |
| `ten-value.weights` | its network, the [perfect-ten player](../RESULTS.md#playing-for-a-perfect-ten). The same shape, format and 15 inputs as `nes-value.weights`, 208 KB, with n the pieces to come after the board, not kept above 0. Its output is ln(chance) + 10 |
| `ten-value-16.weights` | the same network in 104 KB. The number after `WTCK` is 2 instead of 1, and each of the 12 arrays is one 32-bit float, its unit, then a 16-bit signed whole number for each weight: weight = unit x number. `ten-luck.js` reads either file. On 2,075 boards from play the odds moved by 0.0005 at most, and 32 of 14,236 chances changed in the last figure shown |
| `ten-late.weights` | a small network for the last Tetris, 4 to 9 pieces to come, 23 KB. Pass its bytes second: `makeTenLuck(value, late)`. **Use it:** `best` then makes about a third more perfect tens and the slow moment near the end is gone. Without it everything works as before |
| `ten-examples.json` | 15 boards: the state, the level, each piece's chance, the odds and the chance to show, and the last three again under `late` with the small network. `node ten-check.js` compares them |

**A level says how often a strong player makes a perfect ten**, not a number of standard deviations as above:

| Level | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Power | 0 | 0.02 | 0.045 | 0.09 | 0.15 | 0.22 | 0.285 | 0.36 | 0.455 | 0.55 | 0.75 |
| Perfect tens | 0.6% | 1.4% | 2.2% | 4.1% | 7.7% | 15% | 25% | 38% | 59% | 74% | 90% |
| Pieces for each | 10,890 | 4,440 | 2,990 | 1,680 | 960 | 540 | 330 | 230 | 160 | 130 | 110 |
| I pieces, % of the deal | 14 | 14 | 15 | 15 | 15 | 16 | 16 | 17 | 17 | 17 | 18 |

2,000 games a level, 8,000 at 0, fresh ones after the powers were chosen, by [`src/tenluck.c`](../src/tenluck.c) ([table](../results/tens/drop-in-levels.csv)). The player is a network that thinks no piece ahead and knows the last ten pieces exactly, which `best` doesn't: at 0 `best` makes 0.40%, not 0.6%, and 0.53% with the small network. With player and dealer both on the small network, levels 1 to 10 made 1.3, 2.5, 3.0, 5.3, 14, 22, 39, 59, 71 and 88% over 1,000 fresh games each ([table](../results/tens/levels-late.csv)). That's a point or two lower at most levels, with errors of up to 1.6, so the table above still describes it. Without the small network they weren't measured, and should be lower. At 0 the third from last is dealt as the game does it: n types that work come up n times in 4, not in 7. Games stop as soon as ten is impossible, but at 0 they go on to the first bad clear, which adds about 5 pieces a game. The deal goes on looking ordinary: at every level about 14% of pieces repeat the one before, and the longest wait for an I in a typical game is 15 or 16 pieces.

Between levels the power is on a straight line. Past 10 each level multiplies it by 1.25, which only a weaker player notices.

1. A piece is worth the chance of a perfect ten after its best landing, for a strong player. A landing that clears one, two or three lines or tops out has none.
2. Odds are in proportion to that chance to the level's power.
3. **Before the last three pieces no piece counts for less than a thousandth of the best one's chance.** Without that, the smallest luck would already rule out every piece that ends the hope of ten.
4. **The third from last is never a piece that ends the hope,** at any level above 0, if there's another.
5. **The last two are for the game to deal,** so that they allow a finish if there is one. The figures here count on that. Asked anyway, the dealer gives only pieces that work.
6. Near the end, with one Tetris to make, chances are counted out exactly: from three pieces to come after the landing with the small network, which takes at most about 0.15 seconds once a game, or from four without it, which takes up to 1.6. (One server core; a phone is slower.) Other draws take about 15 ms.
7. Once ten is impossible, and at level 0, all seven are even. `possible` is sure when it says no. It can say yes on a board that's already lost, down to three pieces to come, or four without the small network.

### Showing the chance to a player

`chance({ board, left, tetrises })` is the number to show, 0 to 1: how often `best` goes on to a perfect ten from here at luck 0, with the last three pieces dealt by the game's own ending. Don't deal by it, and don't show `chances`, which leave the ending out.

It's the network's chance times 12.25 for the ending (7 with two to come), put right by a curve in pieces to come and in the chance itself. With four to come or fewer, or where the small network answers, the curve isn't needed. There are two curves, with and without the small network, as `best` plays better with it. Each was fitted on 400,000 games played by that `best` and tested on 400,000 others. Every length of game still alive, lost causes included:

**With `ten-late.weights`**

| Pieces to come | `chance` shows | It happens | Happens / shown |
|---:|---:|---:|---:|
| 86 to 100 | 0.531% | 0.518% | 0.98 ± 0.01 |
| 66 to 85 | 0.543% | 0.531% | 0.98 ± 0.01 |
| 46 to 65 | 0.730% | 0.715% | 0.98 ± 0.01 |
| 31 to 45 | 1.10% | 1.08% | 0.98 ± 0.01 |
| 21 to 30 | 1.54% | 1.50% | 0.98 ± 0.01 |
| 14 to 20 | 1.93% | 1.90% | 0.98 ± 0.01 |
| 10 to 13 | 2.17% | 2.17% | 1.00 ± 0.02 |
| 7 to 9 | 2.64% | 2.57% | 0.97 ± 0.02 |
| 5 and 6 | 3.39% | 3.38% | 1.00 ± 0.02 |
| 4 | 4.65% | 4.80% | 1.03 ± 0.03 |

The 0.98 is about what luck in the two sets of games allows, 1.3% each way. [Every band](../results/tens/claims-late.csv). Three small ones are off: under .03% with 66 to 85 to come and .3 to 1% with 46 to 65 it shows too much, and with 4 to come and two Tetrises to make a few live boards look hopeless to it.

**Without it**

| Pieces to come | Network x 12.25 | `chance` shows | It happens | Happens / shown |
|---:|---:|---:|---:|---:|
| 86 to 100 | 0.402% | 0.390% | 0.392% | 1.00 ± 0.01 |
| 66 to 85 | 0.415% | 0.400% | 0.402% | 1.01 ± 0.01 |
| 46 to 65 | 0.564% | 0.538% | 0.541% | 1.01 ± 0.01 |
| 31 to 45 | 0.866% | 0.814% | 0.819% | 1.01 ± 0.01 |
| 21 to 30 | 1.23% | 1.13% | 1.14% | 1.01 ± 0.01 |
| 14 to 20 | 1.57% | 1.43% | 1.43% | 1.01 ± 0.01 |
| 10 to 13 | 1.81% | 1.60% | 1.66% | 1.03 ± 0.02 |
| 7 to 9 | 2.01% | 1.92% | 1.91% | 0.99 ± 0.02 |
| 5 and 6 | 1.89% | 2.49% | 2.62% | 1.05 ± 0.02 |

By how big the shown chance is, one of the 49 bands is off by more than three standard errors: 31 to 45 to come and shown as .03 to .1%, where it shows 0.065% and 0.039% happens. [Every band](../results/tens/claims.csv).

- **The 12.25 holds in play.** The same games really played out to the end made 0.405 ± 0.010% and 0.402 ± 0.010%, against 0.390% and 0.392% by exact chance times 12.25.
- **From 9 to 5 pieces to come the big network is half blind.** It was taught with a table for the last ten pieces, so it never learned those boards, and often says 1 in 100,000 where the chance is 1 in 10. Without the small network `chance` is right there on average, but not board by board, so it can jump when counting starts at four to come. `best` alone loses a quarter of its tens there. With the small network it makes 0.536 ± 0.012% and 0.531 ± 0.011%, and with the whole table, 240 MB, 0.544 ± 0.012%. [Both players](../results/tens/ending-played.csv).
- **At luck above 0 the real chance is higher**, and a weaker player's is lower.

How: [`tools/tenclaims.py`](../tools/tenclaims.py) on games from [`src/tenplay.c`](../src/tenplay.c) with `KIND=1 DEPTH=4`, or `DEPTH=3` and the small network. That one is from [`tools/tenlate.py`](../tools/tenlate.py) and [`tools/tenpack.py`](../tools/tenpack.py).

## The examples

One JSON object a line: `rows` (20 numbers from the top, column j at bit 9 - j, as `Board.rows`), `score`, `linesCleared`, `linesLeft`, `level`, `landings` (how many each piece has), `worths` (points from here, without `score`), `odds`, and a `note` on special cases. 14 have under 10 lines left, in 10 some piece tops out wherever it goes, and in 10 some landing finishes the game. The last six are where luck pulls hardest.

`score` doesn't change the odds: added to every worth, it drops out.

## What each level does

**Up to 2 either way, a typical game comes out about as rare as asked.** At +1 it's luckier than about 8 in 10 ordinary games, and at -1 unluckier than about 8 in 10. Averaged over five players, each level from -2 to +2 lands within 0.12. Checked on fresh games after the table was fixed, 500 a level and 3,500 at 0. How lucky a game was goes by its pieces, as `nes-value` judges them, not by its score.

| Level | -4 | -3 | -2 | -1 | 0 | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **Strong player** (`nes-value`, 22 Tetrises a game) | | | | | | | | | |
| Luck of a typical game | -2.44 | -2.52 | -2.12 | -1.11 | 0 | 0.81 | 1.82 | 2.50 | 2.86 |
| Average score | 3,900 | 7,600 | 15,500 | 23,800 | 28,700 | 31,400 | 33,600 | 35,100 | 36,100 |
| Tetrises | 2.3 | 5.1 | 11.2 | 18.0 | 22.3 | 24.8 | 27.1 | 28.5 | 29.6 |
| Finishes the 130 lines | 0% | 2% | 21% | 57% | 84% | 95% | 99% | 100% | 100% |
| **Weaker player** (7 Tetrises, slips on 1 move in 20) | | | | | | | | | |
| Luck of a typical game | -2.10 | -2.01 | -1.75 | -0.99 | 0 | 1.07 | 1.93 | 2.47 | 2.75 |
| Average score | 1,500 | 2,300 | 3,900 | 7,400 | 10,900 | 15,600 | 20,600 | 23,800 | 26,200 |
| Tetrises | 0.7 | 1.2 | 2.2 | 4.7 | 7.2 | 10.7 | 14.9 | 17.8 | 20.0 |
| Finishes the 130 lines | 0% | 0% | 0% | 3% | 15% | 36% | 62% | 73% | 81% |

- **Good words for the slider:** +1, "as lucky as 1 game in 6". +2, "as lucky as 1 game in 40". The same for unlucky below 0.
- **Below -2 games don't get much rarer, only worse.** The strong player's average falls from 15,500 at -2 to 3,900 at -4, as it tops out sooner.
- **Luck matters a lot in this game.** At +2 the weaker player nearly doubles its average. The strong one gains only a sixth, because it's near the most a game allows.
- **Not everybody gets what they ask for.** I'd wanted every player who finishes most games within 0.4 at every level up to 2. An older, larger network got -1.55 for -1 and 2.47 for +2, and that's the one that failed. The weakest, 2 Tetrises a game, got -1.38 for -2. Other players are off the other way, so no other table does better for all.
- **The odds usually move little.** In a typical game, no piece ever goes under 9 to 11% or over 19 to 23% at +1, against 14.3% for an even deal. At +4 the likeliest piece reaches 34 to 50%.
- **Now and then they move a great deal.** At +2 a single deal had one piece at 98%. That's when one piece saves the game and the others end it.
- **Not tested:** people. The players are networks, some made to slip.

[Five players, every level](../results/luck/app-levels-nes.csv). [With Zen #38 as the judge](../results/luck/app-levels.csv) it was much the same. [`src/appluck.c`](../src/appluck.c).
