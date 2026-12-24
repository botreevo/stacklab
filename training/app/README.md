# Networks for the TurboStack app

This folder is for whoever puts newer networks into the app ([voltrevo/turbostack](https://github.com/voltrevo/turbostack), branch `wac`). It assumes you know the app and nothing about our training. Everything was measured on the app's own game: 130 lines, NES points, the app's piece sequences.

| File | What it is |
|---|---|
| `nes-value.weights` | The value network: board and pieces left in, points still to come out. It can do every job below. |
| `pruner.weights` | Optional. It picks which landings are worth valuing, so a move takes an eighth of the work, or looks two pieces ahead for a bit more than today's. |
| `examples.json` | 100 boards with the right answers, to test your version against. |
| `export.py` | Reads both files and works out their answers in plain numpy, in about 40 lines. The reference when something disagrees. |

## Which network for which job

Two networks are in the app today: **dist5** (`models/dist5.weights`) and **Zen #38** (`src/zen.wac`). `nes-value` can replace both.

| Job | Now | Use | What it gains |
|---|---|---|---|
| AI opponent | dist5 | `nes-value` | **798 ± 75 more points a game** and 0.74 more Tetrises, for the same work a move; **1,178 ± 74** looking two ahead. It tops out in 8.5% of games, not 14.4% |
| Ratings, best move, mistake warning, review grades | dist5 | `nes-value` | The same stronger player as judge. The grade limits can stay (below) |
| Bad-move filter | dist5 | `nes-value` | A stronger player's order of the landings |
| Easier pieces | dist5 | `nes-value` | The same |
| Race score in rooms and AI matches | Zen #38 | `nes-value`, told 100 pieces left | A forecast within 80 points on strong play, where Zen #38 is about 1,500 low. Races won't be much fairer: see "The race score" |

Games 100,001–104,000, which played no part in choosing. The search is the app's: value every landing, then look one piece ahead from the best three.

| Network | Points a game | Against dist5, same games | Tetrises a game | Tops out |
|---|---|---|---|---|
| dist5, now | 29,503 ± 68 | | 23.02 | 14.4% |
| **`nes-value`** | **30,300 ± 54** | **+798 ± 75** | **23.76** | **8.5%** |
| Our Tetris record network | 30,271 ± 62 | +768 ± 80 | 23.97 | 34.1% |

On games 1–1,000, dist5 scores 29,750 ± 119 and `nes-value` 30,377 ± 97.

In an AI match, where nothing ends at 130 lines, 1,000 pieces (1,000 games) bring `nes-value` 88,405 ± 315 points against dist5's 81,461 ± 369: **+6,944 ± 468**. It dies in 3.0% of those games and dist5 in 3.4%. Looking two ahead (below) it makes 89,580 ± 305, **+8,119 ± 445**, and dies in 2.6%.

± is one standard error. Every row looks at the same number of boards a move as the app does today, so a move takes the same time.

**Not the Tetris record network.** We have one trained only to make Tetrises. It makes the most of them, and its points are level with `nes-value`, but it tops out in about a third of games (a quarter, if told the 84 below).

## Running it

It has the shape of `ValueConfig.dual()`: 16 filters, 24 row outputs, 16 column outputs, 64 hidden, the skip connection and points in thousands. The files are in the app's WTCK format with the app's names, and in its left-to-right order. **Three things differ, and `ValueConfig.dual()` will not load it as it is:**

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

**Don't use the fewest possible pieces, (10 × lines left − cells) / 4.** The network then thinks the game is nearly over and takes risks. On games 1–154 that rule scored 170 ± 373 *less* than dist5 and topped out in 22% of games; the 84 scored 826 ± 318 more and topped out in 8%. It allows for the cells still on the board at the end, and was the best of 40, 60, 84 and 110. In an AI match, which has no last line, use `n = 340` throughout. For the race score use `n = 100`.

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

Subtracting the empty board removes a constant error, and most of what's left is luck (a spread of about 1,500 to 2,000 points with either). So this is a more honest number with one network fewer to ship, not a visibly fairer race. It is ten times the size of Zen #38 (51 thousand weights against 5 thousand), and the match server would have to run it too. Leaving Zen #38 there is a reasonable choice.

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

**Use two ahead for the AI opponent.** It scores 381 ± 64 more than today's search. A pruner run costs about as much as valuing two boards, so that is about 1.6 times today's work a move. Three ahead costs three times as much again, for 88 ± 61 more.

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
- **A network trained on the app's exact game.** This one was trained for the best score over a fixed number of pieces, and the formula for `n` bridges the gap. Training on 130 lines directly might gain a little; we haven't tried.
- **Tests in the app itself.** We played its game in our own C program, which repeats eight of the app's published games exactly. Nothing here has run in a browser.

How it was measured: [`src/appgame.c`](../src/appgame.c) plays the app's game, and the plan and results are in [PLAN](../PLAN.md) and [RESULTS](../RESULTS.md#networks-for-the-turbostack-app). `nes-value` is `models/taught/five-pair-1-24000-avg3000.bin`, and the pruner is `models/pruner/five-642556484-8200-medium.net`.

[^cut]: For the older filter, which goes by points short of the best, `tools/reachfit.wac`'s method gives 2181, 1468, 1201, 1015, 858, 711, 558, 379 and 113 for 10% to 90%.
