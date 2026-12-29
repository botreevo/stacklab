# Luck from a budget, for the endless game

The race to ten [uses this same table](../race/README.md), and so do [matches and co-op](../../../../PLAN.md#the-endless-games-luck-table-in-matches-and-co-op-fixed-29-december-0303-utc-after-trials-before-any-game-of-the-check) in Turbo3's trials. A level's push is the same for everyone. Each piece adds the level's share to a saved amount, and a deal can spend no more than there is. How much it spends goes by how far apart the seven pieces are, and by what the push would be worth later.

| File | What it is |
|---|---|
| [`table.txt`](table.txt) | What saved push is worth later, 700 bytes |
| [`examples.csv`](examples.csv) | 98 deals at 14 levels with their exact answers, to check a port against |
| [`tools/pursedeal.py`](../../../../tools/pursedeal.py) | The rule in plain Python, to port from |
| [`src/luckpurse.h`](../../../../src/luckpurse.h) | The same in C, which played the games |
| [`players.csv`](players.csv), [`check.csv`](check.csv) | The four players, and the comparison at the same push |
| [`jumps.txt`](jumps.txt), [`replay.txt`](replay.txt) | How the odds move with the level, and a long game gone over again |

## The rule

**The budget.** c = (0.0425 x level)². What's saved starts at 0. Each piece adds c before it's dealt. The deal then costs the mean square of its seven x's, known before the piece is drawn.

**A piece's worth** is the best over its landings of the Tetris it makes, if it makes one, plus the Tetrises the endless network expects in the next 100 pieces (its third output, never under 0). Value each board both ways round and read the third output from the side the network likes better. A landing that tops out is worth 0.

**What the table holds.** The two sizes, then the levels, then the amounts saved, in pieces' worth (S / c). Then a line for each level: g in millionths of a Tetris. What S saved is worth is |level| x g(S / c). Read straight between two levels. Between amounts use a smooth curve that never overshoots (Fritsch and Carlson), and go on straight past the last.

**The deal,** at level L with S saved, this piece's c included. Start with every x at 0, then 60 times, counting n from 0:

1. The pieces' odds p go as e^x. e = sum of p x worth.
2. The price is how fast |L| x g(s) rises with S, at S less the mean square of the x's.
3. Each x's aim is 7 p (worth - e) / (2 x price), the other way round below 0, kept within -12 and 12, less the average of the seven aims.
4. Move each x 4 / (8 + n) of the way to its aim. If the mean square is now over S, scale the x's down to it.

Deal by odds e^x, and take the mean square of the x's from what's saved. At level 0 the deal is fair. All in 64-bit numbers.

## Why it's the same push whoever plays

The table comes from asking what saved push gains later, when a Tetris one piece later counts 0.99 as much. That's how far the endless network itself looks ahead. The more is saved, the longer it takes to spend, so the less a little more is worth. The price falls until spending meets what comes in. A player whose pieces differ less ends up with a little more saved, and spends as much.

How it was found: the seven worths of 12,000 recorded deals a level, solved, played by the answer, and solved again. Nothing but the app's own player was used.

## The check

[The marks were fixed first](../../../../PLAN.md#luck-from-a-budget-in-every-mode-the-endless-game-first-fixed-29-december-0100-utc-after-trials-to-build-it-and-before-any-game-of-the-check), and [the result with every table is in RESULTS.md](../../../../RESULTS.md#luck-from-a-budget-for-the-endless-game-the-same-push-whoever-plays).
