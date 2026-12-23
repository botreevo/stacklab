# Luck by the pieces, for a browser

For the 100-piece deal: even odds, the last piece always an I. Luck changes the odds of each piece until three are left, and then leaves the ending alone.

| File | What it is |
|---|---|
| `luck.js` | the code: one plain script, no dependencies. `makeLuck` is a global in a page or a worker, and the export in Node |
| `luck.bin` | the weights, 401 KB of little-endian 32-bit floats |
| `check.js` | whether a device gives exactly the same odds as every other |
| `examples.json` | 11 worked examples with full-precision answers |

```js
const luck = makeLuck(arrayBuffer);          // the bytes of luck.bin, once: about 0.2 s
luck.odds(state, z);                         // 7 odds that add up to 1, for I O J L S Z T
luck.chances(state, player);                 // 11 chances, of finishing with 0, 1, ... 10 Tetrises, before the next piece is known
luck.chances(state, player, piece);          // the same once the piece (0 to 6) is known but not yet placed
luck.restart(state, player, goal);           // whether a new game is the better bet for `goal` or more Tetrises
luck.player({ best: 7, times: 3, pieces: 5000 }); // how good a player is: pass the result as `player`
```

- **`state`** is `{board, left, tetrises}`. `board` is 200 cells from the top left, row by row, 0 = empty. `left` counts the piece about to be dealt, so 100 before the first piece and 4 for the last one luck touches. `tetrises` is how many have been made.
- **`z`** is luck from -2 to +2. Beyond that it stays at the end. 0 gives exactly 1/7 each without running the network, and so do the last three pieces at any luck.
- **`player`** is what `luck.player` returns, or just the number of Tetrises they make in a usual game, 0 to 8. Only the chances use it. The odds never do, so the same moves meet the same odds for every player and in every replay.
- **Same in, same out.** There are no random numbers and nothing is kept between calls.
- **The same on every device, to the last bit.** The odds and the chances use only `+ - * /`, `Math.floor`, `Math.min` and `Math.max`, which the language defines exactly. `exp` is our own, and what depends on the pieces left is a table in `luck.bin`. To check a device, load `check.js` too: `luckCheck(luck, 300)` must return `LUCK_CHECK[300]`, `4eb08e9e`. It takes 2 to 8 s. The thorough one, 3,000 boards, is `b1a9dbbb`. Both match in Chromium, Node and Bun, which runs Safari's engine. Firefox hasn't been tried. `level` does use `Math.log`, so its last digits can differ, but no piece depends on it.
- **Speed.** `odds` takes about 15 ms on a shared server core and at most 30. A phone will be slower: run it in a worker. `chances` without a piece judges one board and takes under 1 ms.

## How good a player is

`luck.player({ kind, best, times, pieces })` works it out from three numbers and nothing else (Andrew's choice): `best`, the most Tetrises they've made in a game, `times`, how many games came to exactly that, and `pieces`, all the pieces they've played. 7x3 in 5,000 pieces is `{ best: 7, times: 3, pieces: 5000 }`. What it returns goes into `chances` and `restart` as `player`:

| | |
|---|---|
| `kind` | the kind used |
| `strength`, `strengthText` | the kind's own setting, as a number and to show, like `luck −1.9` |
| `average` | the Tetrises a game it stands for |
| `weights` | the chance of each average from 0 to 7, by quarters |

- **`luck.kinds`** lists the ways to describe a player, `[{ id, name, default }]`. Leave `kind` out for the default. More will come, with nothing else changed.
- **Someone new:** with no pieces, every average from 0 to 7 is as likely, 3.5 in the middle. With pieces but no Tetris yet, leave `best` at 0.
- **Count a game when it's over or quit:** its pieces, and its Tetrises as a result. Leave the game in hand out of all three, or its pieces count against the player before its result can count for them.
- **It never looks at the game in hand** to judge the player, so their strength stays put during a game.
- **It works from how likely it is** that a player of each strength has that best, that many times, and nothing better, in that many pieces. Someone who quits by `restart` needs fewer pieces for a rare result. It doesn't know who quits, so it gives half the weight to each. [How well it does](../RESULTS.md#strength-from-the-best-result).

## The older level, from every game

Not for the game any more: studies still use it.

`luck.level(games)` returns `{average, steady, varying, weights, games}`. `average` is the one to show, `weights` the chance of each level (averages of 0, .25, ... 7) and `games` how many it used. It works with no games at all, when every level is as likely as the next and `average` is 3.5. `chances` averages over the levels, so it's never too sure of a new player.

`games` is a list, **oldest first**, of games of the 100-piece deal only. Each is an object:

| Field | Meaning |
|---|---|
| `finished` | true if it was played out or topped out, false if abandoned |
| `tetrises` | Tetrises made |
| `left`, `board` | only needed for an abandoned game: pieces still to be dealt, and the 200 cells, where it was left |
| `luck` | the luck setting. Anything but 0 leaves the game out |
| `practice` | true leaves the game out |
| `seed` | only the first game on a seed counts, so replays are left out even when they're stored as ordinary games. Leave it undefined if unknown |

- **An abandoned game counts as how it could have ended** from there, not as its count so far. It's counted as a usual game of theirs, though. Someone who plays carelessly in some games and quits those comes out too high: [by 0.5 to 2.5 Tetrises](../RESULTS.md#games-set-aside-and-resumed) if they quit whenever `restart` says so. Those abandoned before the first piece are left out.
- **Recent games count for more:** a game counts half as much as one 20 games later, and only the latest 200 are used. That's a compromise. It leaves an error of about .25 however many games there are, against .17 with no fading. But for a player who rose from 2 to 5 over the last 100 games it says 4.25, where counting all alike says 3.5.
- **Call it once per game started, not per piece.** 200 abandoned games take 0.25 s, finished ones next to nothing.
- **What it can't see:** a game in hand that isn't in the list yet. Someone who walks away from bad games and leaves them there looks slightly better than they are.

How far off the average is, for the nine test players, typical error over 150 histories each:

| Games | 1 | 3 | 10 | 30 | 100 |
|---|---:|---:|---:|---:|---:|
| Players averaging 1.5 to 6 | 1.1 to 1.4 | .9 to 1.0 | .5 to .6 | .3 to .4 | .2 to .3 |
| Players averaging under 1 | 1.2 to 1.4 | .5 to .9 | .2 to .4 | .1 to .3 | .1 to .2 |
| Slips on 2% or 30% by the game | 1.7 | 1.4 | 1.0 | .5 | .4 |

Abandoning every game whose chance of a good result fell to a third of what it was changes the average found by .1 at most for steady players. [Every number](../results/luck/browser-levels.csv).

### Players who vary from game to game

`luck.level` allows for someone who is careful in some games and careless in others. It's **on unless switched off** with `luck.level(games, { varying: false })`. It adds two things, and neither works without the other:
- the player's level gets a spread as well as an average, both learned from their final counts. `steady` is then the chance that there's no spread;
- `chances` notices how the game in hand is going, from its board, pieces left and Tetrises so far, and leans towards the levels that fit.

The worst gap between what the chances say and what happens, up to ten pieces from the end, with 30 games known:

| Player | Off | On |
|---|---:|---:|
| Slips on 2% or 30% of moves, by the game | 14.5 | 2.1 |
| 13,342 weights in some games, 1,003 slipping 10% in others | 7.7 | 2.7 |
| Slips on 10% in three games of four, none in the fourth | 5.5 | 3.4 |
| 1,003 weights in some games, 13,342 slipping 5% in others | 1.7 | 1.9 |
| Eight steady players | 0.4 to 2.8 | 0.6 to 2.9 |

It missed the bar set for it beforehand: no steady player more than half a point worse. The one making 0.18 Tetrises a game goes from 0.8 to 1.9. The coordinator of this work chose to have it on all the same: real people's games surely differ, and that's a fair price. [Every player](../results/luck/browser-varying.csv).

## When to start again

`luck.restart(state, player, goal)` returns `{chance, fresh, goOnFrom, restart}`: the chance of finishing with `goal` or more, the same for a new game, the chance from which going on is worth it, and whether to suggest a new game.

**The rule: go on while the chance is at least 0.6 x a new game's chance x pieces left / 100.** It aims for the fewest pieces played for each game that makes the goal, with every piece of every quit game counted. Tried on 57 pairs of player and goal, from 1.0 to 6.4 Tetrises a game, it needs 1% more pieces than the best rule on average and 7% at worst. It uses the same chances as above, set to the player's average. Pieces played for each hit:

| Player | Average | Goal | Games that make it | Never quitting | This rule | Best rule | Games it quits |
|---|---:|---|---:|---:|---:|---:|---:|
| strong, slips 12.6% | 1.0 | 1 or more | 53% | 74 | 51 | 49 | 60% |
| strong, slips 12.6% | 1.0 | 2 or more | 27% | 199 | 133 | 129 | 80% |
| strong, slips 12.6% | 1.0 | 4 or more | 6% | 1,124 | 624 | 628 | 93% |
| strong, slips 6% | 2.9 | 3 or more | 54% | 121 | 102 | 102 | 55% |
| strong, slips 6% | 2.9 | 5 or more | 24% | 339 | 247 | 245 | 78% |
| strong, slips 6% | 2.9 | 7 or more | 5% | 1,799 | 927 | 908 | 94% |
| 1,003 weights | 4.9 | 5 or more | 62% | 136 | 122 | 121 | 38% |
| 1,003 weights | 4.9 | 7 or more | 22% | 428 | 295 | 292 | 79% |
| 1,003 weights | 4.9 | 8 or more | 7% | 1,293 | 699 | 675 | 93% |
| strong | 6.4 | 7 or more | 56% | 170 | 149 | 148 | 48% |
| strong | 6.4 | 8 or more | 28% | 357 | 266 | 263 | 75% |
| strong | 6.4 | 9 or more | 5% | 2,006 | 1,088 | 1,108 | 94% |

- **Quitting matters for goals above a player's usual count.** Halfway up it saves little, and below it the rule hardly ever says quit.
- **A long shot means quitting nearly every game.** Someone after a goal they make in 1 game of 20 should give up 19 of 20, many of them early. A person may not enjoy that, so it's best shown as a hint.
- **For beating a best of n**, the goal is n + 1. A player who has matched it already may still want to play on: the rule only knows the goal.
- It assumes even odds, like the chances. 12,000 games a player set the best rule and 12,000 others scored them all. [Every pair](../results/luck/newgame-levels.csv).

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

How far the chances are from what happened, in percentage points, at each stretch of the game. This was measured with these files, on 10,000 boards a player from fresh games, given only the player's true average. Events are "finishes with n or more" for every n not yet settled.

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
- **It's wrong for a player who is careful in some games and careless in others,** by up to 14 points, if [`varying`](#players-who-vary-from-game-to-game) is switched off or the player is given as a plain average.
- **The players are networks, with slips added to some. No person has been measured.** A person's mistakes may not look like slips.
- **The chances assume even odds from here on.** With luck on, a player does better or worse than they say. Hide them, or say so, when luck isn't 0.
- **In the last three pieces** they assume even odds too, so a rule that prunes the ending changes them on boards that can still make ten.

Every number: [luck](../results/luck/browser-luck.csv), [chances](../results/luck/browser-honest.csv), [by size of chance](../results/luck/browser-honest-bins.csv). Made and checked by [`tools/luckpack.py`](../tools/luckpack.py) and [`tests/luck.js`](../tests/luck.js): the JavaScript agrees with the C on 1,000 boards to 2 parts in a million.

# How kind a deal was, for a browser

`kind.js` and `kind.bin` (57 KB) say how likely the perfect-ten player is to make ten Tetrises on a deal, from its first 97 pieces alone.

```js
const kind = makeKind(arrayBuffer);          // the bytes of kind.bin, once
kind(pieces);                                // [chance], for 97 pieces as numbers 0 to 6 for I O J L S Z T. Later ones are ignored
kind.goals;                                  // [10]: what each chance is for
```

**For n or more below ten,** load `kind-goals.bin` (59 KB) instead. `kind.goals` is then 1 to 9, and `kind(pieces)` gives nine chances, for the [finished n-or-more player](../RESULTS.md#and-for-n-or-more-every-n-below-ten) without search. 2 or more can come out a hair above 1 or more, and ten above nine on 1 deal in 2,000, so for a tidy list take each as at most the one before. The notes below are about ten.

- **What it's about:** the player without search, the last piece a known I, and the kinder ending. With search the same player makes more: multiply by 1.57. Above 6% that gives about a tenth too much ([tested](../RESULTS.md#and-for-the-player-with-search)). An average deal gives 0.53%, half of all deals less than 0.12%, and one in a hundred more than 5.2%.
- **How honest it is:** on 800,000 unseen deals what it says is what happens, up to about 10%. Above that there are only 44 tens to go by. [The tests](../RESULTS.md#how-kind-is-a-deal-the-chance-of-ten-from-the-pieces-alone).
- It needs all 97, so it's for after a game, or for choosing a deal. It takes a few milliseconds. Devices may differ in the last digits.
