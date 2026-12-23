# Luck by the pieces, for a browser

For the 100-piece deal: even odds, the last piece always an I. Luck changes the odds of each piece until three are left, and then leaves the ending alone.

| File | What it is |
|---|---|
| `luck.js` | the code: one plain script, no dependencies. `makeLuck` is a global in a page or a worker, and the export in Node |
| `luck.bin` | the weights, 293 KB of little-endian 32-bit floats |
| `examples.json` | 11 worked examples with full-precision answers |

```js
const luck = makeLuck(arrayBuffer);          // the bytes of luck.bin, once: about 0.2 s
luck.odds(state, z);                         // 7 odds that add up to 1, for I O J L S Z T
luck.chances(state, average);                // 11 chances, of finishing with 0, 1, ... 10 Tetrises, before the next piece is known
luck.chances(state, average, piece);         // the same once the piece (0 to 6) is known but not yet placed
```

- **`state`** is `{board, left, tetrises}`. `board` is 200 cells from the top left, row by row, 0 = empty. `left` counts the piece about to be dealt, so 100 before the first piece and 4 for the last one luck touches. `tetrises` is how many have been made.
- **`z`** is luck from -2 to +2. Beyond that it stays at the end. 0 gives exactly 1/7 each without running the network, and so do the last three pieces at any luck.
- **`average`** is how many Tetrises the player makes in a usual game, 0 to 8. Only the chances use it. The odds never do, so the same moves meet the same odds for every player and in every replay.
- **Same in, same out.** There are no random numbers and nothing is kept between calls.
- **Speed.** `odds` takes about 15 ms on a shared server core and at most 30. A phone will be slower: run it in a worker. `chances` without a piece judges one board and takes under 1 ms.

## How it works

1. For each of the seven pieces, the strongest network without search places it.
2. A small network on top of that one gives the chance of each final count from the board that's left. It's set to one fixed player, who averages 4.2.
3. Each count is a place on that player's bell curve of games. The average place after a piece is what the piece is worth.
4. The odds are in proportion to exp(pull x worth). The pull for each luck setting is in `luck.bin`.

To swap in another forecast, only step 2 changes: `finals` in `luck.js`.

## Does the luck arrive?

640 fresh games a cell, on this deal, with even odds for the last three pieces and an I at the end. Luck is a game's place among the same player's even-odds games, by how far its pieces moved what the network expected. Errors are about ±.05.

| Player | -2 | -1.5 | -1 | -0.5 | even | +0.5 | +1 | +1.5 | +2 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| strong | -1.99 | -1.41 | -1.00 | -0.45 | 0 | +0.57 | +1.02 | +1.43 | +1.82 |
| 4,178 weights | -1.95 | -1.35 | -0.87 | -0.47 | 0 | +0.61 | +1.04 | +1.48 | +1.87 |
| strong, 2% land anywhere | -1.99 | -1.59 | -1.05 | -0.62 | 0 | +0.45 | +0.91 | +1.45 | +1.89 |
| 1,003 weights | -2.08 | -1.52 | -1.03 | -0.55 | 0 | +0.44 | +0.91 | +1.51 | +1.93 |
| strong, slips 2.5% | -2.05 | -1.55 | -0.98 | -0.47 | 0 | +0.50 | +0.90 | +1.48 | +1.89 |
| 238 weights | -1.85 | -1.45 | -0.96 | -0.49 | 0 | +0.47 | +0.88 | +1.37 | +1.85 |
| strong, slips 6% | -1.57 | -1.16 | -0.81 | -0.36 | 0 | +0.44 | +0.93 | +1.46 | +1.92 |

It's right within .18 for players averaging 4.5 or more. A player averaging about 3 can't be made as unlucky as asked, as an unlucky game already has little to lose: -2 gives -1.6.

Tetrises made:

| Player | -2 | -1.5 | -1 | -0.5 | even | +0.5 | +1 | +1.5 | +2 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| strong | 3.0 | 4.0 | 4.8 | 5.7 | 6.4 | 7.2 | 7.7 | 8.2 | 8.6 |
| 4,178 weights | 2.3 | 3.4 | 4.2 | 5.0 | 5.8 | 6.7 | 7.3 | 7.8 | 8.2 |
| strong, 2% land anywhere | 2.4 | 2.9 | 3.7 | 4.4 | 5.3 | 6.0 | 6.5 | 7.1 | 7.5 |
| 1,003 weights | 2.0 | 2.7 | 3.5 | 4.1 | 5.1 | 5.6 | 6.3 | 7.0 | 7.5 |
| strong, slips 2.5% | 1.9 | 2.6 | 3.3 | 4.2 | 4.8 | 5.5 | 6.0 | 6.7 | 7.1 |
| 238 weights | 2.1 | 2.7 | 3.3 | 3.9 | 4.5 | 5.1 | 5.6 | 6.1 | 6.7 |
| strong, slips 6% | 1.0 | 1.4 | 1.8 | 2.4 | 2.9 | 3.4 | 4.0 | 4.6 | 5.2 |

Players averaging 4.5 to 5 gain about 1.1 Tetrises at +1 and 2.3 at +2, and lose 1.3 to 1.6 at -1. In the middle game the likeliest piece at any point gets 22% at ±1 and 35% at +2. Now and then it goes far higher: the most in any game was 55% at +1 and 83% at +2.

## Are the chances honest?

How far the chances are from what happened, in percentage points, at each stretch of the game. This was measured with these files, on 10,000 boards a player from fresh games, given only the player's average. Events are "finishes with n or more" for every n not yet settled.

| Player | Average | 100 left | 90–70 | 60–40 | 30–10 | 5–2 | Mean count said | Made |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 13,342 weights | 5.84 | 2.2 | 2.1 | 2.0 | 1.5 | 1.7 | 5.93 | 5.90 |
| 1,003 weights | 4.91 | 1.9 | 1.6 | 1.6 | 2.3 | 2.3 | 5.13 | 5.13 |
| 1,003 weights, slips 10% | 0.88 | 1.1 | 0.8 | 0.5 | 1.1 | 2.6 | 1.14 | 1.11 |
| 1,003 weights, slips 20% | 0.18 | 0.2 | 0.2 | 0.2 | 1.4 | 7.9 | 0.25 | 0.24 |
| 13,342 weights, slips 5% | 2.71 | 1.9 | 1.0 | 1.6 | 1.4 | 2.0 | 3.14 | 3.11 |
| 13,342 weights, slips 30% | 0.05 | 0.1 | 0.1 | 0.1 | 4.5 |  | 0.06 | 0.06 |
| strong, 10% land anywhere | 1.76 | 1.0 | 0.9 | 0.4 | 1.1 | 2.1 | 2.20 | 2.20 |
| strong, slips 2% or 30% by the game | 2.62 | 8.9 | 7.4 | 13.6 | 8.3 | 1.3 | 3.59 | 4.05 |
| strong, slips 10% | 1.52 | 0.8 | 0.8 | 0.4 | 0.8 | 1.4 | 1.91 | 1.93 |

All the steady players together:

| It says | It means, on average | It happens |
|---|---:|---:|
| 0-10% | 1% | 1% |
| 10-20% | 15% | 14% |
| 20-30% | 25% | 24% |
| 30-40% | 35% | 35% |
| 40-50% | 45% | 45% |
| 50-60% | 55% | 55% |
| 60-70% | 65% | 66% |
| 70-80% | 76% | 77% |
| 80-90% | 85% | 87% |
| 90-100% | 95% | 96% |

- **It's honest for steady players at every level**, within 2.3 points at every stretch. The exceptions are the two who make almost nothing: near the end they have very few chances left to judge, and the 4.5 and 7.9 rest on those.
- **It's wrong for a player who is careful in some games and careless in others:** up to 14 points.
- **The players are networks, with slips added to some. No person has been measured.** A person's mistakes may not look like slips.
- **The chances assume even odds from here on.** With luck on, a player does better or worse than they say. Hide them, or say so, when luck isn't 0.
- **In the last three pieces** they assume even odds too, so a rule that prunes the ending changes them on boards that can still make ten.

Every number: [luck](../results/luck/browser-luck.csv), [chances](../results/luck/browser-honest.csv), [by size of chance](../results/luck/browser-honest-bins.csv). Made and checked by [`tools/luckpack.py`](../tools/luckpack.py) and [`tests/luck.js`](../tests/luck.js): the JavaScript agrees with the C on 1,000 boards to 2 parts in a million.
