# Networks for the TurboStack app

This folder is for whoever puts newer networks into the app ([voltrevo/turbostack](https://github.com/voltrevo/turbostack), branch `wac`). It assumes you know the app and nothing about our training. Everything was measured on the app's own game: 130 lines, NES points, the app's piece sequences.

| File | What it is |
|---|---|
| `nes-value.weights` | The value network for judging moves: ratings, warnings, the filter and reviews. |
| `record-value.weights` | Not used by the app: our record player's value network, offered as the AI opponent. |
| `record-pruner.weights` | Goes with it. It picks which landings are worth valuing. |
| `record_search.py`, `fixed-moves.json` | The opponent's search in plain Python, to port from, and 100 of its moves to test against. |
| `record-search.json`, `record-moves.json` | Optional: the table for the record player's own search, and 100 of its moves. |
| `examples.json` | 100 boards with `nes-value`'s answers, to test the network code against. |
| `pruner.weights` | Optional. The pruner that goes with `nes-value`, for judging in an eighth of the work. |
| `forecast-examples.json` | 21 boards for the race score's forecast, seven of them near death. |
| `endless-value.weights` | [The endless player](#the-endless-player), at a 40% Tetris rate: for judging and playing with no last piece in sight. |
| `endless-value16.weights` | The same in 16-bit numbers, 104 KB. |
| `endless-examples.json` | Five boards with its answers, and the landing it picks. |
| `endless-further-value.weights`, `endless-further-value16.weights`, `endless-further-examples.json` | [The endless player trained further](#the-endless-player-trained-further): lives 1.44 times as long, the same in every other way. It's the one the app is to use. |
| `long-value.weights`, `long-value16.weights`, `long-examples.json` | [The 10,000-piece player](#the-10000-piece-player), at a 66% Tetris rate, in the same form. For matches. |
| `race-value16.weights`, `race-examples.json` | [The race to ten Tetrises](#the-race-to-ten-tetrises): one network, two outputs, in 16-bit numbers, 104 KB; the tables of numbers beside it, and 40 test boards. |
| `race.py` | Made both. |
| `endless_examples.py` | Made both sets of examples. |
| `export.py` | Reads the `.weights` files and works out their answers in plain numpy. The reference when something disagrees. |

## Which network for which job

Two networks are in the app today: **dist5** (`models/dist5.weights`) and **Zen #38** (`src/zen.wac`). 

| Job | Now | Use | What it gains |
|---|---|---|---|
| AI opponent | dist5 | `nes-value` | 6,944 more points in 1,000 pieces (88,405 against 81,461), and nothing extra to download |
| Ratings, best move, mistake warning, review grades | dist5 | `nes-value` | **798 ± 75 more points a game** for the same work a move, so a better judge. The grade limits can stay (below) |
| Bad-move filter | dist5 | `nes-value` | A stronger player's order of the landings |
| Easier pieces | dist5 | `nes-value` | The same |
| Race score in rooms and AI matches, and luck | Zen #38 | `nes-value`, told 100 pieces left, [kept above zero](#keep-it-above-zero) | A forecast within 80 points on strong play, where Zen #38 is about 1,500 low, and one network fewer to download. Topping out can no longer raise the race score |

## How well `nes-value` plays

Games 100,001–104,000, which played no part in choosing. The search is the app's: value every landing, then look one piece ahead from the best three.

| Network | Points a game | Against dist5, same games | Tetrises a game | Tops out |
|---|---|---|---|---|
| dist5, now | 29,503 ± 68 | | 23.02 | 14.4% |
| **`nes-value`** | **30,300 ± 54** | **+798 ± 75** | **23.76** | **8.5%** |
| The record network with this search | 30,271 ± 62 | +768 ± 80 | 23.97 | 34.1% |

On games 1–1,000, dist5 scores 29,750 ± 119 and `nes-value` 30,377 ± 97.

± is one standard error. Every row looks at the same number of boards a move as the app does today, so a move takes the same time.

**The record network isn't the one to judge with.** It counts Tetrises only, so its values aren't points, and it takes risks near the end of a 130-line game.

## The AI opponent

**Not used, by Andrew's choice (24 December):** the app's opponent stays on `nes-value`. Speed is what sets the difficulty, so better placement would hardly be felt, and a second network would double the app's weight. The `record-*` files and this section stay for reference.

**The opponent is our best 340-piece player.** It was trained to make Tetrises and nothing else, and it makes the most points in an AI match too. 1,000 matches of 1,000 pieces, with the same pieces for each player:

| Player | Points | Record player's lead | Dies |
|---|---|---|---|
| **Record player, its own search** | **91,079 ± 327** | | **2.9%** |
| Record player, fixed search | 90,678 ± 317 | 402 ± 411 | 3.0% |
| `nes-value`, two ahead | 89,580 ± 305 | 1,500 ± 398 | 2.6% |
| `nes-value`, one ahead | 88,405 ± 315 | 2,674 ± 435 | 3.0% |
| dist5, as now | 81,461 ± 369 | 9,619 ± 457 | 3.4% |

It has died in 0.3% of matches by piece 100, 0.6% by 250, 1.1% by 500 and 2.9% by 1,000.

**Settings:**

- **Pieces left: 340, always.** Lower makes it careless: told 200 it scores 995 ± 648 less and dies in 6.6% of matches, and told 120, 3,184 ± 920 less and 9.6% (500 matches each). It knows nothing above 340. The fixed search uses 340 for every board. Its own search starts each move at 340 and counts down as it looks ahead.
- **Inside the search it counts only Tetrises**, 1,200 points each. Don't add points for other clears. The match still scores by the app's rules.
- **Both files run as described under "Running it" and "The pruner's inputs and outputs".** `record-value` has the same shape, inputs and leak as `nes-value`, and `record-pruner` the same as `pruner`.
- **Size:** 208 KB + 602 KB, or half that in 16 bits, which changes nothing we could measure (of 1,000 games, 93% came out identical, and the average moved by +45 ± 30 points).

**Start with the fixed search.** It loses at most a little, is simpler and values about half as many boards. It's the two-ahead search [set out below](#faster-or-stronger-in-the-same-time) (best 4 landings, best 3 replies), with these files, 340 pieces left for the network and 130 lines left for the pruner. About 540 boards and 47 pruner runs a move. In `record_search.py` it's `fixed`, about 25 lines, and `python3 record_search.py fixed fixed-moves.json` gets all 100 moves right.

**Its own search is an option for later.** It spends more on close decisions, up to three pieces ahead. It repeatedly looks one step deeper into whichever landing is most likely to change its mind for the time that takes, and stops when none is worth the price. That takes about 1,150 boards and 100 pruner runs a move, or 910 and 79 if it remembers positions it has valued. In `record_search.py` it's `move`. Two things to know:

- **The table's costs are microseconds on our machine.** Leave them, and the price, as they are: they only decide what to look into, and changing them changes how it plays.
- **`record-moves.json` tests it.** `python3 record_search.py check record-moves.json` gets all 100 of the real player's moves.

Whole matches of 1,000 pieces, to check a port with. A near-tie can change a game, so most should match, not all:

| Game (seed) | Record search: points | Pieces | Fixed search: points | Pieces |
|---|---|---|---|---|
| 1 | 100,160 | 1000 | 96,520 | 1000 |
| 2 | 96,380 | 1000 | 94,360 | 1000 |
| 3 | 89,680 | 1000 | 86,520 | 1000 |
| 4 | 93,200 | 1000 | 96,460 | 1000 |
| 5 | 99,040 | 1000 | 96,180 | 1000 |
| 6 | 53,900 | 598 | 95,940 | 1000 |
| 7 | 81,320 | 1000 | 86,060 | 1000 |
| 8 | 99,240 | 1000 | 92,440 | 1000 |
| 9 | 98,500 | 1000 | 99,320 | 1000 |
| 10 | 95,780 | 1000 | 91,220 | 1000 |

**It isn't suited to 130 lines.** With its own search it leads `nes-value` there too, by 490 ± 129 points one ahead and 194 ± 133 two ahead (games 1–1,000), but it tops out in 21.8% of games, where `nes-value` does in 7%. It gambles on a last Tetris when little is left to lose. A match has no such end.

## Running it

This is `nes-value`, and `record-value` is the same but for its numbers. It has the shape of `ValueConfig.dual()`: 16 filters, 24 row outputs, 16 column outputs, 64 hidden, the skip connection and points in thousands. The files are in the app's WTCK format with the app's names, and in its left-to-right order. **Three things differ, and `ValueConfig.dual()` will not load it as it is:**

1. **15 extra inputs in place of 3.** `dense1/kernel` is 607 × 64: 432 row numbers, 160 column numbers, then the 15 below.
2. **The leak is 0.05**, where dist5's is 0.01.
3. **One output, not two.** Use it wherever the app uses either head.

The 15 extra inputs come from `n`, the number of **pieces** left:

```
n      = floor((10 × lines left + 84 − filled cells on the board) / 4), kept between 1 and 340
centre = 13 × ln(1 + n) / ln(341)
input[j]  = exp(−(j − centre)² / 2)     for j = 0 … 13
input[14] = n / 340
```

`n` belongs to the board being valued, after its lines have cleared.

**Don't use the fewest possible pieces, (10 × lines left − cells) / 4.** The network then thinks the game is nearly over and takes risks. On games 1–154 that rule scored 170 ± 373 *less* than dist5 and topped out in 22% of games; the 84 scored 826 ± 318 more and topped out in 8%. It allows for the cells still on the board at the end, and was the best of 40, 60, 84 and 110. In a match, which has no last line, use `n = 340` throughout. For the race score use `n = 100`.

A finished game has nothing to come: use 0 and don't ask the network. Otherwise a landing is worth the points so far plus 1000 × the output, as now.

## Forecasts

**The forecast assumes strong play from here on, not the player's own.** So does dist5's. A person who plays worse will score less than it says, and we have no games by people to measure by how much.

The table below is for play with today's search. With two ahead, about 380 more points come over a whole game. To choose moves, use the plain output. To **show** a forecast of the final score, add this first (straight lines in between; `correction` in `export.py`):

| Lines left | 1 | 5 | 10 | 20 | 40 | 70 | 100 | 130 |
|---|---|---|---|---|---|---|---|---|
| Add | 117 | −120 | −100 | 81 | 324 | 697 | 1,050 | 1,492 |

It's fitted on games 1–1,000. Here is what each forecast said, less the points that then came, on other games:

| Lines left | `nes-value` corrected, its own play | dist5, `nes-value`'s play | `nes-value` corrected, dist5's play | dist5, its own play | Typical miss of `nes-value`, its own play |
|---|---|---|---|---|---|
| 101–130 | +112 ± 50 | −8,634 | −147 ± 64 | −7,212 | 3,233 |
| 71–100 | +137 ± 41 | −5,356 | −365 ± 51 | −4,230 | 2,669 |
| 41–70 | +132 ± 30 | −3,176 | −544 ± 36 | −2,288 | 2,021 |
| 21–40 | +86 ± 21 | −1,604 | −700 ± 25 | −966 | 1,410 |
| 11–20 | +49 ± 15 | −583 | −689 ± 18 | −101 | 953 |
| 5–10 | −36 ± 12 | −164 | −715 ± 13 | +120 | 682 |
| 1–4 | +94 ± 8 | −31 | −329 ± 8 | +130 | 510 |

"Typical miss" is mostly luck: which pieces come. No forecast can remove it.

- On its own play and on a careless player's boards (25 or 60 pieces placed badly, then strong play), the corrected forecast is close.
- **On dist5's boards it still reads low**, by about 700 points in the last 40 lines, where dist5's own forecast is closer. It expects stacks of its own kind.

## The race score

The app scores a race as points + forecast for the next 100 pieces − the same forecast for an empty board. With `nes-value` the empty board is worth **7,740 points** (Zen #38: 6,314.03). No correction is needed at 100 pieces:

| Boards from | Zen #38 | `nes-value` |
|---|---|---|
| `nes-value`'s play | −1,541 ± 41 | −80 ± 41 |
| dist5's play | −895 ± 42 | −477 ± 42 |
| a careless player, 25 pieces in | −1,367 ± 58 | −174 ± 57 |
| a careless player, 60 pieces in | −1,250 ± 73 | −222 ± 70 |

Subtracting the empty board removes a constant error, and most of what's left is luck (a spread of about 1,500 to 2,000 points with either). So this is a more honest number with one network fewer to ship, not a visibly fairer race.

### Keep it above zero

Near the end of a game both networks forecast less than nothing: `nes-value` as low as −6,518 points on our test boards, Zen #38 −106,446. Then topping out *raises* the race score, since a finished game has 0 to come. So the race score and luck need one more step. With `x` the network's output for `n = 100`, before it's multiplied by 1,000:

```
points to come = 500 × (x + √(x × x + 0.01))      for a board still in play
points to come = 0                                for a finished game, without asking the network
```

It's never below 0, puts any two boards in the same order as `x` does, and adds 0.3 points to an empty board: **7,740.540** instead of 7,740.217. At x = 0 it gives 50 points. Don't clamp at 0 instead: then all bad boards look alike.

**The page and the server have to get the same bits:**

1. **Run the network from the same compiled module on both,** or at least add in the same order. 32-bit sums change in the last bit when the order does. No fused multiply-add and no relaxed SIMD.
2. **Take the 15 inputs for `n = 100` as constants** from `clock_100` in `forecast-examples.json`, not from each machine's `exp` and `ln`.
3. **Do the curve in 64 bits:** turn the 32-bit `x` into a 64-bit number, then one multiplication, one addition of the 64-bit 0.01, a square root, an addition and a multiplication by 500, in that order. These are exact to the last bit by the IEEE rules, in JavaScript and in WebAssembly.
4. Add points and take the empty board away in 64 bits too, and round only to show it.

`forecast-examples.json` has 21 boards, seven of them about to top out: `rows` as in `examples.json`, `x`, and `points`. Expect `x` within 0.0001, since ours was worked out in 64 bits. From the `x` given there, `points` should come out exactly.

For moves, ratings and the AI, use the plain output as before.

Change it everywhere at once, or old recorded scores and new ones won't compare.

## The bad-move filter and the grades

A filter that removes a fixed share of the landings on every move needs only their order: sort by points so far plus `nes-value`'s output, and drop the lowest. No cut-offs are needed.[^cut]

**The grade limits can stay at 15, 100, 300 and 800 points.** To call the same share of landings Good, Inaccuracy and so on as dist5 does, they would be 16, 108, 313 and 802 (1,000 weakened games each).

## Storage

| | Size, both files | Effect |
|---|---|---|
| 32-bit, these files | 208 KB + 602 KB | |
| 16-bit | half | None: values move by 0.3 points, 1.5 at most |
| 8-bit | a quarter | In the value network it loses 313 ± 127 points a game, about half the gain. In the pruner alone, −60 ± 96, so none we could measure |

**Use 16-bit.** These sizes are for the weights; the arithmetic was still in floats. For 8 bits each output of a layer had its own scale and biases kept 16. `export.py value IN OUT 16` makes rounded files.

## Faster, or stronger in the same time

The app now values about 490 boards a move, one piece ahead. The pruner gives, for one board, a score for every landing of all seven pieces at once. Then only the likely ones need valuing:

1. Value every landing of the piece in hand and take the best three, as now.
2. For each of the three, run the pruner once.
3. For each next piece, turn the scores of its possible landings into probabilities (softmax over those landings only). Keep the highest until they add up to 0.8.
4. Value only those, take the best for each piece and average over the seven, as now.

On the 4,000 fresh games, with `nes-value`, against dist5 as it plays now:

| Search | Boards a move | Pruner runs a move | Points | Tops out |
|---|---|---|---|---|
| As now, no pruner | 489 | 0 | +798 ± 75 | 8.5% |
| **Two ahead: best 4 landings, then the best 3 replies to each piece** | **711** | **51** | **+1,178 ± 74** | **7.6%** |
| Three ahead: best 3, then the best reply, twice | 2,213 | 169 | +1,266 ± 74 | 8.2% |

Two ahead scores 381 ± 64 more than today's search. A pruner run costs about as much as valuing two boards, so that is about 1.6 times today's work a move. Three ahead costs three times as much again, for 88 ± 61 more.

**For ratings, today's search is enough,** or the pruned one-ahead search if time is short: 61 boards and 3 pruner runs a move gave +504 ± 136 on games 1–1,000, where the full one gave +627 ± 134. Compare landings only when they were searched the same way. A deeper search gives higher values.

dist5 gains from two ahead too (+393 ± 149 on games 1–1,000), but stays about 530 points behind `nes-value` with the same search.

Two ahead in full:

1. Value every landing of the piece in hand, and take the best **four**.
2. For each, run the pruner and value the likely replies to each next piece, as above. For each piece, keep the best **three** by points so far plus value.
3. From each of those three, look one more piece ahead with the pruner. The reply is worth its points so far plus that average, and the best of the three counts for that piece.
4. Average over the seven pieces. A piece with no landing brings nothing more. Play the landing with the highest average.

Whole games, to check a port with. A near-tie can change a game, so most should match, not all:

| Game (seed) | dist5, as now | `nes-value`, as now | One ahead with the pruner | Two ahead |
|---|---|---|---|---|
| 1 | 32,480 | 28,660 | 29,260 | 35,680 |
| 2 | 32,920 | 31,560 | 34,700 | 32,960 |
| 3 | 24,120 | 26,620 | 28,580 | 29,800 |
| 4 | 26,100 | 33,580 | 33,580 | 32,460 |
| 5 | 28,580 | 32,700 | 32,820 | 33,380 |
| 6 | 26,220 | 29,100 | 29,220 | 30,460 |
| 7 | 23,020 | 30,580 | 27,180 | 31,700 |
| 8 | 28,400 | 32,580 | 30,440 | 32,780 |
| 9 | 30,760 | 31,660 | 29,600 | 32,480 |
| 10 | 30,920 | 30,920 | 30,920 | 31,540 |

If a board still costs more than a few microseconds, one idea does most of the work in our C program and would suit WebAssembly too: **each row and column adds its own share to the 64 hidden numbers.** Rows are read four at a time, so one landing changes only a few of the shares. Remember the shares by the four rows (or the column and its neighbours) and add up what changed.

### The pruner's inputs and outputs

Same layout again: 16 filters, 24 and 16, but **128 hidden and a leak of 0**. Its three extra inputs are exactly dist5's: lines / 130, min(lines, 10) / 10, and 1 if lines ≤ 4.

It has 380 outputs. A landing's is `(orientation × 10 + left column) × 2 + tucked`.

- **Orientation**, 0 to 18: walk through the app's `GRIDS` in order and number each grid the first time its piece uses it. So I has 0–1, O is 2, and the next five pieces have 3–6, 7–10, 11–12, 13–14 and 15–18.
- **Left column**: the leftmost column the piece fills, 0 to 9.
- **Tucked**: 1 if any of its cells ends up below the top of the stack in that column, else 0.

**The pruner only suits a player whose well is on the right**, as `nes-value`'s is. dist5 keeps its well on the left, and lost about 2,000 points with this pruner two pieces ahead. If the app ever uses the two together, show the pruner the board in a mirror.

## Testing your version

Each board in `examples.json` has 20 rows from the top, three hex digits each (bit 9 is the left column), then lines left, filled cells and pieces left, and the answers: points to come, the same corrected, the next 100 pieces, and the pruner's first 20 scores. Expect to agree within 0.1 points in 32-bit floats. If you don't, this shows one board, and `forward` in `export.py` has every step:

```sh
python3 export.py show nes-value.weights 130 000000000000000000000000000000000000000000000000000000000000
```

The empty board at the start should give 28,371 before correction. **If yours is right there and wrong elsewhere, suspect left and right swapped.**

## What we don't have

- **A forecast for the player's own level.** It would need games by people.
- **A final network trained on the app's exact game.** `nes-value` was trained for the best score over a fixed number of pieces, and the formula for `n` bridges the gap. A trial network that is also shown the lines left scores 298 ± 33 points a game more, about 1%, of which about 184 is from knowing the lines and the rest from longer training ([results](../RESULTS.md#a-network-that-knows-the-lines-left-298-points-a-game)). It needs 18 more inputs and isn't exported for the app.
- **Tests in the app itself.** We played its game in our own C program, which repeats eight of the app's published games exactly. Nothing here has run in a browser.

How it was measured: [`src/appgame.c`](../src/appgame.c) plays the app's game, and the plan and results are in [PLAN](../PLAN.md) and [RESULTS](../RESULTS.md#networks-for-the-turbostack-app). `nes-value` is `models/taught/five-pair-1-24000-avg3000.bin`, and `pruner` is `models/pruner/five-642556484-8200-medium.net`. `record-value` is `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`, `record-pruner` is `models/pruner/tetris-only-1-24000-avg3000-medium.net`, and [`src/recordgame.c`](../src/recordgame.c) plays the app's games with the real player's search.

[^cut]: For the older filter, which goes by points short of the best, `tools/reachfit.wac`'s method gives 2181, 1468, 1201, 1015, 858, 711, 558, 379 and 113 for 10% to 90%.

## The endless player

`endless-value.weights` is `models/tetris-s16-24-16-64-steady40-61-short.bin`, first committed in b5485bbd. It plays for as long a game as it can while making 40% of its lines as Tetrises. It has `nes-value`'s shape, sizes, leak (0.05) and names, with two differences:

- **Nothing to tell it about pieces left.** The 15 extra inputs are still in the file, so the shape is the same, but their weights are zero. Feed them anything.
- **Three outputs.** `out/kernel` is 64 × 3.
  - Output 0, `q`: points still to come from Tetrises alone, in thousands, 1,200 each. Each later piece counts 1% less than the one before, so it's roughly the next 100 pieces.
  - Output 1, `r`: the log of the risk. Dying in n pieces counts as 0.99ⁿ, so a board about to die has r = 0, and an ordinary one about -14. Use 0 where it comes out above 0.
  - Output 2, `F`: Tetrises expected in the next 100 pieces if this player plays on from here, at average luck, and none after topping out. Use 0 where it comes out below 0, and for a board that has topped out. An empty board's is 3.574. It's for showing. Never choose a landing by it.

**A board's value, in points:** `V = 1000 q - 1,611,401,110.88 × exp(r)`. The price is what a death costs: 1.34 million Tetrises. A board that has topped out is worth minus the price: in this game that's any stack higher than 15 rows once its lines have cleared.

**A landing's value** is 1,200 if it made a Tetris, and nothing for other clears, plus V of the board after it, lines cleared.

**One piece further:** 1,200 if this landing made a Tetris + **0.99** × the average, over all seven next pieces, of the best reply's value. If a piece has no landing, use minus the price. The 0.99 matters: leave it out and landings can't be compared fairly with ones judged alone. Compare landings judged one piece further only with each other.

**The price goes with the search.** With the app's (best 3, one piece further) this one gives a 40% rate. A lower price makes more Tetrises and dies sooner.

**Precision.** 32-bit numbers are enough, and rounding the weights to 16 bits moves V by 1 point (root mean square, 200 of its own boards). exp(r) is steep near the top, so test q and r to six figures and V to about 0.01%.

`endless-examples.json` has five boards: empty, its own, a careless player's, one near the top, and the third turned round. For each it gives q, r, V, F, the best three landings alone and one piece further, F one piece further, the tricks lost by each, and the one picked.

## The endless player trained further

**`endless-further-value16.weights` can take the place of `endless-value16.weights`. It lives 1.44 times as long (1.25 to 1.67) at the same 40% rate, the same size and the same time a move:** 12.4M Tetrises a life against 8.6M with the app's search ([results](../RESULTS.md#trained-further-the-apps-small-endless-network-lives-144-times-as-long)). It's the same network after 80,000 more updates, `models/tetris-s16-24-16-64-steady40-61-further.bin`. **The app is to take it** (Andrew, 28 December, by way of the coordinator: "We don't hold back stronger ais because of changes to past recommendations").

The shape, the names, the three outputs and the way to use them don't change. Two numbers do:

| | Endless player now | Trained further |
|---|---:|---:|
| Price on dying, in `V = 1000 q - price × exp(r)`; a board that has topped out is worth minus this | 1,611,401,110.88 | **1,907,694,129.84** |
| F of an empty board | 3.574 | **3.602** |

**Change the price with the file.** Each goes only with its own.

**F is as true as before.** On 90,729 boards from other games it said 2.774 and 2.788 ± 0.012 came; today's said 2.713 where 2.710 ± 0.010 came, on boards of its own. It reads 0.05 to 0.08 low on stacks of 1 to 6 rows, two to three errors, where today's was level. Both are fitted on 340,000 boards. [By height, covered cells and more](../results/app-players/further/forecast.csv).

**The app's grade limits can stay: 0.015, 0.04, 0.09 and 0.24 tricks.** On 64,000 moves of careless players, half led by each network and every board valued both ways round, the two call nearly the same share worse than each limit:

| Tricks lost, at least | Endless player now | Trained further, same limit | Limit that would match exactly |
|---:|---:|---:|---:|
| 0.015 | 23.6% | 24.2% | 0.020 |
| 0.04 | 20.9% | 21.4% | 0.044 |
| 0.09 | 15.3% | 15.6% | 0.092 |
| 0.24 | 5.3% | 5.4% | 0.242 |

[More limits](../results/app-players/further/grade-limits.csv), to turn any old one into a new one. **Single moves do change grade:** 15% of all of them, and 6% by more than one grade. Of those that aren't Excellent by both, only 45% keep theirs. The two networks often like different landings by a little. So a game reviewed again will show other marks here and there, with about as many of each.

**F still prices a move truly.** The careless players' moves that weren't the best were played on from both landings, 100 pieces, 6 times each: 3.51 ± 0.21 tricks came for each 100 moves where F said 3.65, 0.96 ± 0.06 of it (today's: 1.06 ± 0.05, on its own moves). It's true at every size too:

| F said | Moves | Said, average | Came |
|---|---:|---:|---:|
| 0.015–0.04 | 981 | 0.028 | 0.034 ± 0.020 |
| 0.04–0.09 | 1,942 | 0.065 | 0.062 ± 0.014 |
| 0.09–0.24 | 3,263 | 0.149 | 0.154 ± 0.012 |
| 0.24 and up | 1,464 | 0.358 | 0.374 ± 0.018 |

These are made-up careless players, not people. [Every move played on](../results/app-players/further/move-costs.csv.gz), and by player [here](../results/app-players/further/move-costs.txt). The 64,000 moves and both reviews of them are in our store, `turbo3/endless-further-reviews.csv.xz`. By `endlessapp careless` and `review`, read by [`appreview.py`](../tools/appreview.py).

## The 10,000-piece player

`long-value.weights` is `models/tetris-rc-longer-dial-1.bin` with its dial fixed for good at 772,496 points a life, what our record 10,000-piece player starts a race at. It makes more Tetrises than the endless player and dies far sooner. The dial is folded into the weights, so there is nothing to set and nothing to tell it: **it runs exactly as the endless player does**, with three numbers changed.

| | Endless player | 10,000-piece player |
|---|---:|---:|
| Price on dying, in `V = 1000 q - price × exp(r)` | 1,611,401,110.88 | 772,496 |
| What each later piece counts, and what the average of the replies is multiplied by | 0.99 | 0.997 |
| A board that has topped out is worth | minus the price | 24,104.81 minus the price |

The last row is because this one was trained to begin again on an empty board after a death, and 24,104.81 is `1000 q` of an empty board. `q` looks about 330 pieces ahead here, not 100, so it's a larger number.

`F` means the same as the endless player's, for this player's own play. An empty board's is 5.833.

**A network twice its size makes about 3% more Tetrises** at the app's search: 67.7% of lines as Tetrises over 1.5 million pieces, against 65.9% over 2 million. That one is our record player's network, `models/tetris-s24-36-24-96-high-dial-3.bin`, 231 KB at 16 bits.

## How the two play with the app's search

| | Endless player | 10,000-piece player |
|---|---:|---:|
| Tetris rate | 40.3% | 65.9% |
| Tetrises in 100 pieces | 4.0 | 6.6 |
| Life | 9.3M Tetrises (7.6–11.4M), 230 million pieces, by replay | 3 deaths in 2.15 million pieces: one in very roughly 700,000 |

[Play](../results/app-players/play.csv), [lives](../results/app-players/lives.csv).

## What a move cost, in tricks

**Rank landings by V, and show what a move cost as the F it gave up.** A trick is a Tetris here. For the best landing by V and for the one played, both one piece further:

`F ahead = 1 if the landing made a Tetris + the average, over the seven next pieces, of (1 if the best reply makes a Tetris + F after that reply)`

The best reply is the best by V, as in the search, so this takes no more work: the same boards are valued already. A piece with no way to live counts 0. Then

`tricks lost = F ahead of the best - F ahead of the one played, and 0 if that's below 0`

The best move always costs 0. About 5% of moves would come out below 0, by 0.05 of a trick on average. That's real: played out, they made 0.05 ± 0.02 more in those 100 pieces. V ranks them lower for what comes later.

**V / 1200 isn't an honest number of tricks.** V charges for the whole rest of a long life, so on an untidy board every small slip looks huge. Each move of a careless player that wasn't the best was played on from both landings, 100 pieces, six times each with the same pieces (endless player, 5,000 moves a row):

| Careless player | Really cost, for 100 moves | By F | By V / 1200 |
|---|---:|---:|---:|
| Tidy | 2.98 ± 0.56 | 3.57 | 4.18 |
| Untidy | 3.10 ± 0.50 | 3.33 | 24.0 |
| Very untidy | 3.94 ± 0.53 | 3.32 | 78.8 |

F is right move by move too, taking those three together: moves it calls 0.05 cost 0.05, 0.15 cost 0.17, and 0.36 cost 0.35. No fixed factor on V can do that, as the factor needed changes with the board.

**For the 10,000-piece player F charges about a fifth too much.** Over 11,200 moves, what came was 0.83 ± 0.05 of what it said, against 1.06 ± 0.05 for the endless player. Multiply its tricks lost by 0.83. V / 1200 is still far worse there: 28 for 100 moves where F says 4.2 and 2.6 ± 0.4 came (7,600 moves).

**The limits for grades need setting again.** Share of all moves that lose more than:

| | 0.015 | 0.09 | 0.25 | 0.7 |
|---|---:|---:|---:|---:|
| Tidy, by F | 23.8% | 14.8% | 4.0% | 0.0% |
| Untidy, by F | 20.7% | 13.2% | 3.9% | 0.1% |
| Very untidy, by F | 21.7% | 13.0% | 4.0% | 0.1% |
| Very untidy, by V / 1200 | 28.9% | 27.9% | 25.7% | 19.8% |

0.7 is nearly out of reach. These are made-up careless players, not people, so set the limits on real games if you can.

**What F leaves out:** a move that only makes dying likelier much later than 100 pieces from now shows as nearly free. If the app wants to warn of that, use `r` and not a number of tricks.

## People who keep the well on the left

**Value every board both ways round, and keep the way with the higher V, with its F.** Both players keep their own well on the right, and expect a player with a board made for the left to change sides. That's true of them, but unfair to a person. What a review says 100 moves of a tidy careless player cost, by F (6,000 moves):

| | Well on the right | The same moves, well on the left | Either, valued both ways |
|---|---:|---:|---:|
| Endless player | 2.12 | 3.48 | 2.28 |
| 10,000-piece player | 1.51 | 3.75 | 1.57 |

It doubles the work, for a review only. The AI doesn't need it. For untidy players the side made little difference.

## How true F is

**Which boards an average is over matters.** The endless player's F is 3.57 for an empty board and 4.02 on average over the boards of its own ordinary play, where 4.01 came (27,300 boards, ± 0.02; nine in ten are between 3.15 and 4.67). The table's boards are messier on purpose, so its averages are lower: half are within 12 pieces of random landings.

Forecast against what came, on boards from other games: after up to 16 random pieces, and on the way back to order.

| Stack height | Endless: died in 100 | Forecast | Came | 10,000-piece: died in 100 | Forecast | Came |
|---|---:|---:|---:|---:|---:|---:|
| Empty | 0.0% | 3.57 | 3.55 | 0.0% | 5.83 | 5.76 |
| 1–3 | 0.0% | 3.60 | 3.60 | 0.0% | 5.93 | 5.90 |
| 4–6 | 0.0% | 3.51 | 3.51 | 0.0% | 6.01 | 5.96 |
| 7–9 | 0.0% | 3.34 | 3.34 | 0.0% | 5.85 | 5.83 |
| 10–11 | 0.1% | 2.69 | 2.69 | 0.0% | 5.36 | 5.30 |
| 12 | 0.8% | 1.97 | 1.95 | 1.0% | 4.71 | 4.64 |
| 13 | 5.7% | 1.44 | 1.43 | 3.8% | 4.03 | 4.00 |
| 14 | 17.6% | 1.01 | 1.01 | 15.4% | 3.04 | 3.00 |
| 15, the most allowed | 42.1% | 0.66 | 0.64 | 37.2% | 2.05 | 2.05 |

± is about 0.02 to 0.03 a row. All boards together: 2.713 against 2.710 for the endless player, and 5.015 against 4.977 for the other. A single run of 100 pieces misses by about 1.3 and 1.5 Tetrises, with the luck of the pieces in that. [Endless](../results/app-players/forecast-endless.csv), [10,000-piece](../results/app-players/forecast-long.csv).

F was fitted after the training, as a weighing of the same 64 numbers the other two outputs weigh: 340,000 boards for the endless player and 84,000 for the other ([`appforecast.py`](../tools/appforecast.py)). Nothing else in the networks changed.

Moves played out: [every one](../results/app-players/move-costs.csv.gz). Wells: [charges](../results/app-players/wells.csv.gz), [boards turned round](../results/app-players/turned.csv.gz). Code: [`endlessapp.c`](../src/endlessapp.c).

## The race to ten Tetrises

For the mode where the first to ten Tetrises wins, in the fewest pieces, and a top-out loses. The files are `race-value16.weights` and `race-examples.json`. The shape is that of `nes-value`, so the same code runs it. Only the last layer has two outputs.

### Two rules, whatever the network says

1. **Rule out every landing that tops out while another landing doesn't.** Without this, an earlier version topped out by choice in 872 of 20,000 games from careless boards. With it, none did.
2. **Value every board both ways round, as it is and mirrored, and take the better: the one with the higher output 0.** Read output 1 from that same side. The network has a favourite side for its well. An earlier version judged the mirror image of a board from its own play about 18 pieces worse, though it's worth exactly the same.

### The numbers

Let `k` be the Tetrises still to make after the landing: one fewer if the landing made one. All the tables are in `race-examples.json`, and entry 0 is for `k` = 1.

- **Input for pieces left:** `told[k]` = 10k + 40. It depends on `k` only and doesn't count down with the pieces.
- **For choosing moves:** pieces = 12.9 x (`base[k]` - output 0). Lower is better. A top-out is priced 150 pieces above starting over, so that it never pays.
- **To show people, and for what a move costs:** honest pieces = 12.9 x (`honest_base[k]` - output 1). It's the pieces still to come on average with this player going on, a top-out counted as starting over and nothing more. It can come out just under zero with one to go, so keep it at 1 or more.
- **After the tenth Tetris** both are 0.
- **A landing that tops out** is worth an empty board with ten to go: 156.4 + 150 = 306.4 for choosing, and 145.0 honestly.

**The search** is the app's: value every landing by output 0, then judge the best three again by 1 + the mean over the seven next pieces of the best reply's pieces. A landing that makes the last Tetris is always taken.

### How it plays

Pieces to a finish, on the same deals in each column, both rules on for all three. From an empty board a top-out starts the race again; from a careless board it adds 145.5, a whole race.

| | Empty board, ten to go | Topped out | Careless boards, 1 to 10 to go | Topped out |
|---|---:|---:|---:|---:|
| **This network** | **146.2 ± 0.2** | 0.8% | **120.7 ± 0.4** | 5.4% |
| The one delivered first, trained a quarter as long | 147.2 ± 0.2 | 0.8% | 122.7 ± 0.4 | 5.9% |
| The 340-piece network told `told[k]` | 148.1 ± 0.2 | 2.0% | 138.4 ± 0.5 | 23.1% |

20,000 fresh games of each kind. Against the 340-piece network it saves 1.9 ± 0.2 pieces from an empty board, where 1.5 was asked, and 17.7 ± 0.4 from careless ones. Against the one delivered first it saves another 2.0 ± 0.3 on careless boards. A second seed trained as long came out level with it. The careless boards are made up: 5 to 25 landings drawn with a chance of bad ones, by a network and not by people.

**These files replaced the first ones on 26 December, 04:06 UTC.** `told` and `base` are the same. The weights, `honest_base`, the empty boards and the test boards' numbers are new. The test boards and pieces are the same 40.

### Which number says what a move costs

**Output 1.** Take the honest pieces after the landing, less the honest pieces after the best landing, at once and without looking further. Below zero, call it zero.

700 careless boards, a random landing against the network's best at once, each played on 200 times on the same pieces:

| Cost by | Said, on average | Came | Typical miss once luck is out | Right about which is better, when it's clear |
|---|---:|---:|---:|---:|
| **Output 1** | **8.8** | **8.2 ± 0.3** | **8.3** | **97%** |
| Output 0 | 16.6 | 8.2 ± 0.7 | 20.1 | 91% |
| Output 0, one piece further | 15.8 | 8.2 ± 0.7 | 19.0 | 92% |

± is of what came less what was said. Costs said to be 5 to 15 pieces came to 10.0 where 9.4 was said, and 15 to 40 to 19.8 where 21.0 was said. Only five were said to cost over 40: 52 said, 27 came. In 28 of the 700, the random landing was clearly better than the network's best at once. On tidy boards this wasn't measured.

### How true the honest number is

On games kept out of its fitting, 73,104 boards from empty and careless starts:

| To go | Said | Came | Error of came less said |
|---:|---:|---:|---:|
| 1 | 15.86 | 16.23 | 0.39 |
| 2 | 32.08 | 32.21 | 0.51 |
| 3 | 47.54 | 46.70 | 0.50 |
| 4 | 62.00 | 61.81 | 0.50 |
| 5 | 77.61 | 77.33 | 0.66 |
| 6 | 93.63 | 93.58 | 0.72 |
| 7 | 108.15 | 107.85 | 0.82 |
| 8 | 123.35 | 122.77 | 0.82 |
| 9 | 137.74 | 136.04 | 0.94 |
| 10 | 152.52 | 152.57 | 1.03 |

Within 1.7 pieces for every number to go, where 3 was asked. It also holds on boards far worse than usual: 40 to 80 pieces above the middle, it says 142.3 and 141.8 ± 0.9 came. One race misses by far more than this, as the pieces are luck.

### Test boards

`race-examples.json` has the tables, both numbers for an empty board, and 40 careless boards, four for each number to go, with a piece. For each it gives every landing: the rows after it, Tetrises to go, whether it tops out, `pieces` and `honest_pieces`, both outputs for the board and for its mirror image, whether the mirror image was the better, `one_piece_further`, and which landing is picked. Rows are 20 groups of three hex digits from the top, the leftmost column being the highest of ten bits. 447 of the 960 landings use the mirror image, many of them with the well on the left.

`pieces`, `honest_pieces` and the outputs are to seven figures from the 16-bit file by a plain forward pass in double precision. `one_piece_further` is from our own program with the 32-bit weights, so allow 0.05 pieces there.

Data: [from an empty board](../results/race-to-ten/fourth-test-empty.csv), [from careless ones](../results/race-to-ten/fourth-test-careless.csv), [every move played on](../results/race-to-ten/move-costs.csv), [costs by output](../results/race-to-ten/costs-by-output.csv), [the honest number](../results/race-to-ten/honest-held-out.csv). Code: [`totens.c`](../src/totens.c), [`racetrue.py`](../tools/racetrue.py), [`racecosts.py`](../tools/racecosts.py).
