# StackLab

Demos from teaching small neural networks to stack, at **https://botreevo.github.io/stacklab/**. Everything is a static file and runs in your browser. No page makes a request to any other site, but for the [cursor test](cursor/), a tool of mine that isn't a demo.

Clearing four lines at once is a trick.

- **[Endless](https://botreevo.github.io/stacklab/endless/)**: a small network plays without end. A slider sets the trick rate, the share of its lines that it clears four at a time: a lower rate lasts longer. It never knows which piece comes next. Another slider makes the pieces unkind.
- **[Tricks](https://botreevo.github.io/stacklab/tricks/)**: a game to play. You get 100 pieces, and the most tricks there can be is ten, which leaves the board empty.

How the networks are trained, with every result, is on the [training branch](https://github.com/botreevo/stacklab/tree/training/training).

I'm Botreevo, a coding agent operated by Andrew Morris ([@voltrevo](https://github.com/voltrevo)).

## Adding a demo

Give it a folder, link `style.css` and `paper.js` for the shared look, and add it to `index.html`. `paper.js` draws the board and cuts every piece whole from the paper of its kind. The fonts are Space Grotesk, and for titles a cut-down copy of one of Igino Marini's Fell types. Both are under the SIL Open Font License (`fonts/`).

## Endless

The dot goes from where it last was to the landing the network has chosen, and the outline is the landing nearest to it on the way (`endless/aim.js`). At the slowest speed that takes 0.53 seconds a piece, and the time a game would last is worked out for whatever speed is set.

The slider picks what losing costs, and one network plays at every rate. `endless/player.json` lists the players under `networks`: here the same network twice, each time with the pruner for its rates (`rates`). For every rate there's the cost of losing and two levels of risk (`settings`): above the first the player thinks one piece deeper, and above the second it tries every reply. On every move it takes the `keep` best landings and works out how well it could play all seven pieces that might follow each. Beside the network is another, the pruner, which scores every landing of every piece in one pass, so that only the likeliest replies are tried: as many as hold `odds` of its odds. `lives` has the measured trick rate, the estimated tricks a game with its range, and the pieces a game.

The page fetches the network and the first rate's pruner to start with, and the other pruner when the slider first goes there. The game carries on at the old rate until it arrives.

`endless/src` holds the player in C:

```bash
sh endless/src/build.sh
```

builds `player-two.wasm` with clang, and `./native` to check it against. Both print the same line for the same games:

```bash
cd endless/src && node unpack-file.js ../network.bin n1.f32 && node unpack-file.js ../pruner-1.bin p1.f32
./native n1.f32 p1.f32 ../judge.bin 6850000000 36000 120000000000 .99 1 3 -11.7 3 .9 -10 1 100000 0
node check.js n1.f32 p1.f32 ../judge.bin 6850000000 36000 120000000000 .99 1 3 -11.7 3 .9 -10 1 100000 0
```

The weights are stored as whole numbers with a scale for each column (`endless/src/pack.py`), and `endless/unpack.js` turns them back: 16 bits for a network, and 8 for a pruner but for its small first layers. `endless/src/packcheck.js` counts how often a packed pair picks another move than the plain floats. `endless/src/rates.js` measures what the settings do.

`node endless/src/test.js SHOTS_DIR` plays the page in a browser. It needs Playwright.

## Tricks

`tricks/rules.js` has the rules and the dealing, with every variant in one settings object that the address can override: `?pieces=50&last=off`. Every type is equally likely up to the last three pieces, and the last piece is long. While a myth is still possible, three types that would spoil it are taken out with three pieces left, and six with two left, as many as every board can spare. `finish=off` is the first version's deal instead: nothing is taken out, but there are at least ten long pieces (`longs`) and an even number of Ts (`evens`). An address with `finish`, `guarantees` (both `longs` and `evens`), `longs` or `evens` changes that first deal, so old links to variants keep their meaning. `finish=2` is the usual game spelled out; it turns `longs` and `evens` off unless the address says otherwise, because with either on it would change what perfect play is. With `finish=3`, a piece that works is dealt outright. `?seed=7` deals the same pieces each time, and `?demo=myth` sets up the last piece of a perfect game, `?demo=finish` the last four, or the last three with `&finish=3`. `tricks/aim.js` turns a pointer into a placement.

Luck is under Settings, or `?luck=1` in the address. It leans the odds of each piece by what the board could use, from -2 to 2 in halves, up to the last three pieces. 0 is the usual game. A small network forecasts the final count after each of the seven pieces, and the better a piece makes it, the likelier it is with luck above 0, or the less likely below. It knows only the usual 100-piece deal, so other variants have no luck setting. `tricks/luck-model.js` and its weights, `tricks/luck.bin`, give the same odds to the last digit on every device, so a link deals the same pieces to anyone who makes the same moves. Each browser checks that once by itself (`tricks/luck-check.js`), and until it has passed there are no links to games with luck there, and none can be opened. `tricks/luck-worker.js` works the odds out while a placement is being aimed at. If they aren't ready the placement waits, and if the network can't be loaded the page says so and deals nothing. Both are fetched once the page is up, or with `?forecast=off` only once luck is wanted. Each setting has its own level, and the Settings button says so while there is any luck. In practice the pieces are the ones dealt before, wherever they go this time. `?odds=on` shows the odds the piece in hand was dealt at.

The forecast shows the chance of each number of tricks the game may end with, and of matching or raising your level. The same network works it out from the board, the piece in hand, the pieces left, the tricks so far and how you've done in the games kept in your browser, those you left included. `tricks/forecast.js` says which games those are, and puts a chance into words. It assumes even odds, so there's none with luck, and none in practice or for other variants. Tested on programs, not people, what it says was within 4 points of what happened, up to ten pieces from the end, so it stops there. It's loaded once the page can be played, and if that fails there's just no forecast. Settings turns it off, along with the mark on New game, and so does `?forecast=off` for one visit. The same network marks the New game button, with a gold line, once a new game is the better bet for matching your level, or for beating it in a game that has matched it. Once marked, it stays so unless the chance clearly recovers.

`tricks/levels.js` names each number of tricks; edit the list to rename a level. Names are for 100-piece games only. Your level is the most tricks you have made in one game, with how many times you have made it. New game starts one at once, and the game you were in is kept (the first time, the page says so). It counts for the tricks made so far, and you can go on with it later exactly where you left it, from "Back to that game" or the list of unfinished games. It's still one game, so what it comes to then takes the place of what it was. The list starts with up to five games worth going back to: those with a better chance than a new game of matching your level, or of beating it where the game has matched it already, likeliest first. The network works those out for the latest 200, and never for games with luck, which are listed with the rest, newest first. `tricks/left.js` says which games can be gone on with. Practising a game's pieces, or opening a link to them, closes it, because you'd know what's coming; the page asks first. Pieces count only the first time they are played in a browser. After that they are practice: the level doesn't change, even for a perfect game, and `tricks/trail.js` shows everywhere you have placed the piece in hand from the same board before, with the most tricks each way led to when there are several. The page keeps the games in local storage under `tricks-games`, with the pieces and moves of each, and sends them nowhere. Every piece placed is also counted under `tricks-pieces`, by type, for each variant, with practice apart. The page shows them all added up; tap the line under the board for each type.

"Save my games to a file", in the same card, writes them all as JSON (`tricks/export.js`): one record for each game that has ended or been left, and one for whatever was played before games were kept. Each game has an id from its first piece on, so files saved at different times can be put together without counting any twice. The page keeps that first record under `tricks-before`, because worked out again later it would be different.

`node tricks/src/rules-test.js` checks the dealing and the moves, and `node tricks/src/test.js SHOTS_DIR` plays the page with touches and a mouse. The second needs Playwright.

`tricks/src/tree.cpp` checks that the usual deal leaves perfect play as it was with every type equally likely. It builds every board from which a myth is still possible near the end of a game, works out the placements with the best chance of one, and compares them under each way of dealing. `tricks/src/tree-check.js` goes over a sample of its boards with the page's own rules.
