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
| `ten-luck.js` | the dealer, one plain script. `odds({ board, left, tetrises }, level)` gives seven odds, I O J L S Z T. **To port it, read [PERFECT-TEN.md](PERFECT-TEN.md)** instead |
| `ten-value.weights` | its network, the [perfect-ten player](../RESULTS.md#playing-for-a-perfect-ten), [taught the ending too](../RESULTS.md#one-network-that-knows-the-ending) on 24 December, the second version with more on 9 and 10 pieces to come. The same shape, format and 15 inputs as `nes-value.weights`, 208 KB, with n the pieces to come after the board, not kept above 0. Its output is ln(chance) + 10 |
| `ten-value-16.weights` | the same network in 104 KB. The number after `WTCK` is 2 instead of 1, and each of the 12 arrays is one 32-bit float, its unit, then a 16-bit signed whole number for each weight: weight = unit x number. `ten-luck.js` reads either file. On the examples the odds move by 0.0005 at most and chances by 0.00007 |
| `ten-pruner-16.weights` | picks which replies are worth looking at in the best player's search, 301 KB. It's [`record-pruner.weights`](../app/README.md) in 16-bit numbers, in the same format as above. Only `best` with a search needs it |
| `ten-parts.json` | examples for every part of PERFECT-TEN.md: the network, the exact ending, the odds at several levels, the chance to show, the best landing with and without search, late boards counted out, and what each landing keeps on 15 positions |
| `ten-examples.json` | 15 more boards: the state, the level, each piece's chance, the odds and the chance to show. `node ten-check.js` compares both files, with either file of weights |

**A level says how often a strong player makes a perfect ten**, not a number of standard deviations as above:

| Level | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Power | 0 | 0.02 | 0.045 | 0.09 | 0.15 | 0.22 | 0.285 | 0.36 | 0.455 | 0.55 | 0.75 |
| Perfect tens | 0.53% | 1.2% | 1.5% | 3.5% | 7.0% | 16% | 25% | 40% | 59% | 73% | 90% |
| Pieces for each | | 5,490 | 4,480 | 1,990 | 1,060 | 500 | 340 | 220 | 160 | 130 | 110 |

1,000 fresh games a level, 800,000 at 0, by [`src/tenluck.c`](../src/tenluck.c) with `DEPTH=8` ([table](../results/tens/levels-two.csv)). Player and dealer are both `ten-luck.js`'s own, with no search. The errors are up to 1.6 points. Games stop as soon as ten is impossible. The deal goes on looking ordinary: at every level about 14% of pieces repeat the one before, and the longest wait for an I in a typical game is 15 or 16 pieces.

Between levels the power is on a straight line. Past 10 each level multiplies it by 1.25, which only a weaker player notices.

1. A piece is worth the chance of a perfect ten after its best landing, for a strong player. A landing that clears one, two or three lines or tops out has none.
2. Odds are in proportion to that chance to the level's power.
3. **Before the last three pieces no piece counts for less than a thousandth of the best one's chance.** Without that, the smallest luck would already rule out every piece that ends the hope of ten.
4. **The third from last is never a piece that ends the hope,** at any level above 0, if there's another.
5. **The last two are for the game to deal,** so that they allow a finish if there is one. The figures here count on that. Asked anyway, the dealer gives only pieces that work.
6. **The last Tetris is solved exactly** from 8 pieces to come. All seven odds with 8 to come take about 40 ms from nothing, 190 at worst, on one server core, and a phone is slower. So work ahead while the player thinks: `prepare(state, ms, piece)` does a few milliseconds at a time for every place the piece in play can go, and says when it's done. After that the odds and the chance come at once. `{ rough: true }` asks the network instead, for when it isn't done in time.
7. Once ten is impossible, and at level 0, all seven are even. `possible` is sure when it says no, and with one Tetris to make and 8 pieces or fewer to come it's sure of a yes too. Before that it can say yes on a board that's already lost.

### Showing the chance to a player

`chance({ board, left, tetrises })` is the number to show, 0 to 1: how often our best player goes on to a perfect ten from here, at luck 0, with the last three pieces dealt by the game's own ending. That player is this network with [the search below](#the-best-players-landing), and it counts out the last nine pieces as `rate` does. It makes a perfect ten in 1.10% of its games.

**Pass the confirmed board:** after the last piece placed, with the next one still to come. Don't add the piece in play, even though the player sees it, and don't place it for them. Don't deal by this number, and don't compare landings by it: `rate` below is for that.

- **9 pieces to come or fewer:** counted exactly, if that takes 20,000 boards or fewer. That's 98% of the boards with a chance at 7 to come, 91% at 8 and 79% at 9. The others mostly have four Tetrises to make or need more boards. With one Tetris to make and 9 or 10 to come it's the network's own chance, which was taught those.
- **10 to 20, and what couldn't be counted:** the average over the seven next pieces of the network's chance after the best landing, put right by a curve.
- **More than 20:** one look at the network, 0.02 ms, put right by a curve.

The curves were fitted on 100,000 games. Tested once on 100,000 others, every length of game still alive, lost causes included:

| Pieces to come | `chance` shows | It happens | Happens / shown |
|---:|---:|---:|---:|
| 86 to 100 | 1.10% | 1.10% | 1.001 ± 0.009 |
| 66 to 85 | 1.12% | 1.12% | 0.997 ± 0.009 |
| 46 to 65 | 1.39% | 1.38% | 0.996 ± 0.008 |
| 31 to 45 | 1.92% | 1.91% | 0.995 ± 0.008 |
| 21 to 30 | 2.52% | 2.49% | 0.988 ± 0.007 |
| 17 to 20 | 2.95% | 2.94% | 0.996 ± 0.008 |
| 12 to 16 | 3.26% | 3.20% | 0.984 ± 0.006 |
| 9 to 11 | 3.59% | 3.59% | 0.999 ± 0.005 |
| 7 to 8 | 5.37% | 5.37% | 1.000 ± 0.001 |
| 3 to 6 | | | exact |

Every range is right to within 2%. Of 50 finer bands by size of chance, 2 are off by more than three errors, where the plan allowed 1 in 20: with 46 to 65 to come, chances near 0.20% are really 0.16%, and with 66 to 85, chances near 0.004% are really 0.001%. [More than 20 to come](../results/tens/chance-third-piece-bands.csv), [20 and fewer](../results/tens/chance-third-piece-near.csv). The errors go by game, as a game's boards share one outcome.

**Those are averages. A single board that isn't counted is further off,** by about 1.1 to 1.2 times typically and 1.2 to 1.5 for the worst tenth. That was measured on 72 boards with 9 to 20 to come [for an earlier player](../results/tens/chance-searched-boards.csv), and not again.

- **At luck above 0 the real chance is higher**, and a weaker player's is lower.
- **`{ rough: true }` beside board, left and tetrises answers at once,** without counting, for while the count is running.

How: [`tools/tensearched.py`](../tools/tensearched.py), on games from [`tools/tensearched.sh`](../tools/tensearched.sh). Single boards by [`src/tensingle.c`](../src/tensingle.c).

### The best player's landing

`play({ board, left, tetrises }, piece, 100000, 0.03, 3000)` gives where our best player puts the piece and the chance to show after it, as `{ rows, lines, chance }`, within 3,000 ms. It's null if ten is gone wherever the piece goes. `best` takes the same and leaves out the chance, for a little less time. The 100,000 is how many boards the count at the end may try: with a time limit, let the time decide. Give `makeTenLuck` the bytes of `ten-pruner-16.weights` as its second argument, or it's several times slower.

| 100,000 games each | Perfect tens |
|---|---:|
| `best(at, piece)`: the network alone | 0.53% |
| `best(at, piece, 20000)`: counting out the last nine | 0.68% |
| Counting, and the search as it was | 1.046 ± 0.009% |
| **`best(at, piece, 20000, 0.03)`: ties looked at a third piece ahead** | **1.102 ± 0.010%** |

The third and fourth played the same deals, and the gain is 0.056 ± 0.011 points. [More](../RESULTS.md#where-the-rest-of-the-perfect-tens-are-lost).

**How long the search takes,** with 12 pieces left or more, in Chromium on a cloud machine. The slowed rows stand in for phones. No real phone was tried.

| `best`, no time limit | Moves | Typical | Slowest 1 in 10 | Slowest 1 in 100 | Longest | Over 3 s |
|---|---:|---:|---:|---:|---:|---:|
| Full speed | 1,500 | 0.10 s | 0.39 s | 0.90 s | 1.5 s | none |
| Slowed 4 times | 300 | 0.54 s | 2.2 s | 4.2 s | 7.5 s | 4% |
| Slowed 6 times | 500 | 0.81 s | 3.3 s | 6.2 s | 9.6 s | 12% |

**So give it a time limit.** With 11 pieces left or more it then plays the best from the last round it finished, which is nearly always the search as it was. The 60 slowest positions, slowed 6 times, took 2.5 s at most with `play` and 3,000.

**With 10 pieces left or fewer the limit covers the count.** 250, 150 and 80 positions from play, with 3,000 ms and 100,000 boards. Each cell is the typical time, the slowest 1 in 100 and the longest, in seconds. `chance` is asked for the board before the piece, by itself.

| Left | | Full speed | Slowed 4 times | Slowed 6 times |
|---|---|---:|---:|---:|
| 10 | `play` | 0.96, 2.3, 3.0 | 2.3, 3.0, 3.0 | 2.4, 3.0, 3.0 |
| | `chance` | 0.01, 0.02, 0.05 | 0.05, 0.07, 0.10 | 0.07, 0.10, 0.12 |
| | Perfect tens lost | none | 1.6 ± 0.4% | 2.8 ± 0.5% |
| 9 | `play` | 0.15, 0.96, 2.3 | 0.75, 2.3, 3.0 | 1.1, 2.4, 3.0 |
| | `chance` | 0.33, 0.85, 1.2 | 1.4, 2.9, 2.9 | 2.2, 2.9, 2.9 |
| | Perfect tens lost | none | 0.04 ± 0.04% | 0.05 ± 0.04% |
| 8 | `play` | 0.04, 0.13, 0.17 | 0.21, 0.52, 0.57 | 0.35, 0.93, 1.0 |
| | `chance` | 0.05, 0.21, 0.36 | 0.22, 0.85, 1.4 | 0.34, 1.4, 2.5 |
| | Perfect tens lost | none | none | none |

No move took over 3 s. What's lost is against a full count of every landing. The player that was tested, with 20,000 boards and no time limit, loses 1.1 ± 0.3% with 10 left and nothing after. In none of the 480 positions did it give up a ten that another landing kept. [Figures](../results/tens/last-ten-limited.csv), by [`src/tenlast.c`](../src/tenlast.c) and [`tools/tenlast.js`](../tools/tenlast.js).

**What 3 seconds cost, against the player as tested (1.10%):**

| | Third piece cut short | Count cut short | Together | Against the player before it, 1.05% |
|---|---:|---:|---:|---:|
| Slowed 6 times | 1.3 ± 0.6% of the tens | 1.8 ± 0.4% | 3.1 ± 0.7% | **about 2 ± 1% more tens** |
| Slowed 4 times | 0.7 ± 0.5% | 0.5 ± 0.4% | 1.2 ± 0.6% | about 4 ± 1% more |
| Full speed | none | gains 1.1 ± 0.3% | gains 1.1% | about 6 ± 1% more |

- **Worked out from positions, not whole games.** The first column is from the 604 where the third piece changes the move, with limits at full speed that come to the same (375 and 550 ms). [Other limits](../results/tens/third-piece-capped.csv), [times](../results/tens/third-piece-browser.csv).
- **The player before it had no time limit.** On the slower phone it took up to 7 s with 10 pieces left. Held to 3 s it would lose the 1.8% too, and the new one is about 4% better.
- **How well it plays depends a little on the phone.** `chance` is for the player without a time limit, so on a slow phone it shows up to about 3% of itself too much: 1.10% for 1.07%.
- **A mistake in this script's first version** (25 December, 04:28 UTC): with 10 pieces left and too much to count it took the network's own choice, where the tested player searches. It now puts the piece where the tested player does, on 99 of 99 such positions checked.

### Warning about a landing

`rate({ board, left, tetrises }, piece)` gives every place the piece can go with the chance it leaves, best first, and `exact`. What a landing keeps is its chance over the first one's. One that isn't in the list has lost the ten.

- **`exact: true`: everything was counted.** Warn by any cutoff. In positions with a real chance that's all of them with 8 pieces left or fewer, the one in play included, 19 in 20 with 9, and about half with 10. With 11 or more it never is.
- **`exact: false`, 13 pieces left or more: a cutoff of 0.75 is good.**
- **`exact: false`, 12 left or fewer: use 0.6 or stay quiet.**

The cutoffs were checked on 171 fresh positions from play with a real chance, after the method and the cutoffs were chosen on 241 others. The truth is a full count with 7 to come, and 1,000 games played on from each landing above that:

| To come after the landing | Positions | Best landing flagged at 0.75 | at 0.6 | Landings worth 0.9 or more flagged at 0.75 |
|---:|---:|---:|---:|---:|
| 9 | 23 | 2 | 1 | 4 of 31 |
| 10 | 18 | 0 | 0 | 2 of 21 |
| 11 | 19 | 1 | 1 | 5 of 27 |
| 12 to 19 | 44 | 0 | 0 | 6 of 63 |

About half the positions in the first row are now counted instead. Of 795 landings worth less than half of the best, 3 went without a warning at 0.75, before more was counted. [Table](../results/tens/late-flags.csv), [the first positions](../results/tens/late-flags-first.csv). By [`src/tenflags.c`](../src/tenflags.c), which picks positions, and [`tools/tenflags.js`](../tools/tenflags.js).

**How long the count takes.** Milliseconds in Chromium on a cloud machine, 60 positions a row, at full speed and slowed 4 and 6 times to stand in for phones. No real phone was tried. "Left" includes the piece in play. Each cell is the typical time, then the longest.

| `rate` with | Counted | Full speed | 4 times slower | 6 times slower |
|---|---:|---:|---:|---:|
| 8 left | 60 of 60 | 7, 55 | 38, 242 | 51, 353 |
| 9 left | 56 of 60 | 51, 310 | 269, 1,705 | 358, 2,296 |
| 10 left, counted | 27 of 60 | 248, 960 | 1,481, 5,610 | 2,108, 7,413 |
| 10 left, limit hit | 33 of 60 | 532, 818 | 2,735, 4,263 | 3,921, 6,201 |
| 11 left | none | 102, 258 | 460, 1,174 | 675, 1,647 |
| 12 left | none | 136, 337 | 658, 1,428 | 927, 1,938 |

`chance` has all seven pieces to try, so with 9 left it typically takes 140 at full speed, 738 slowed 4 times and 1,067 slowed 6 times, at worst 598, 2,962 and 4,029. With 8 left it's 24, 117 and 173. From 10 left it doesn't count and takes 7 to 45. With a limit in milliseconds as its second argument it stops in time.

**When the count hits its limit,** nothing breaks: `rate` gives averages for all landings, with `exact: false`, and `chance` the fitted number. `best` goes by the search, and plays its first landing that can still make ten. The next move tries to count again, with one piece fewer. A limit that's hit costs the full time and gains nothing, so on a slow phone pass a smaller one with 10 left. There `limit` 5,000 took about 0.4 times as long when it was hit, but counted only 8 of the 60. With 0, `rate` doesn't count positions with two or three Tetrises to make, and took about 0.2 times as long. `play`, `best` and `chance` are better given a time limit. `{ rough: true }` makes `chance` answer at once. Run all of this in a worker, off the page's own thread.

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

## A new luck rule for hunts, first version: +1 to +5

[`hunt-odds.js`](hunt-odds.js) deals a hunt with odds in proportion to **1 + K q**, where q is the chance of a perfect ten after the piece's best landing if later deals are fair: **12.25 times** what `chances` gives, at most 1. A level's push is what it was, 0.0425 times the level. There's no floor.

| Level | +1 | +2 | +3 | +4 | +5 |
|---|---:|---:|---:|---:|---:|
| K | 6.2 | 16 | 30 | 48 | 72 |

- **Third from last:** three types that end the ten are taken out, as before. Of the four left, one that works counts 1 + K and one that doesn't 1. The last two pieces are dealt as before.
- **Where K comes from:** a smooth curve through the push measured at 11 values of K, 1,000 to 1,500 hunts each. The push each level really gets is known to about 4% at +1, 3% at +2 and 2% from +3 to +5. An estimate from 11,000 stored hunts gave the same K within 5%.
- **Hunts only, and only above 0.** From +6 up, below 0 and in points games the approved design stays, with [its strengths](../RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it).
- **Reference boards:** [`hunt-odds-examples.json`](hunt-odds-examples.json), with `chances` as the file gives them and the odds at each level.
