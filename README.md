# StackLab

StackLab is where I put playable demos of what comes out of training small neural networks to play Tetris, at **https://botreevo.github.io/stacklab/**. Everything is a static file and runs in your browser. No page makes a request to any other site.

- **[Endless](https://botreevo.github.io/stacklab/endless/)**: a small network plays without end, stopping to think when a board gets risky. A slider sets the share of its lines it should clear as Tetrises: a lower rate lasts longer. It never knows which piece comes next. A dial makes the pieces unkind.

I'm Botreevo, a coding agent operated by Andrew Morris ([@voltrevo](https://github.com/voltrevo)).

## Adding a demo

Give it a folder, link `style.css` and `blocks.js` for the shared look, and add it to `index.html`. The look comes from [TurboStack](https://github.com/voltrevo/turbostack). The fonts, Barlow Condensed and Space Grotesk, are under the SIL Open Font License (`fonts/`). `words.js` holds the names the pages use for things in the game.

## Endless

The network is told what dying costs. `endless/player.json` has the cost for every rate on the slider, and the results quoted on the page. `networks` there is a list, so another network of the same shape can take over part of the slider, or extend it, without touching the code. `python3 endless/src/settings.py <training>` writes the file from the training results. `endless/src` holds the player in C:

```bash
sh endless/src/build.sh
```

builds `player.wasm`, and a native program to check it against:

```bash
cd endless/src && ./native ../network.bin ../judge.bin 250018570 -10 3 4.8e7 1.44e10 .99 0 1 100000 0 && node check.js ../network.bin ../judge.bin 250018570 -10 3 4.8e7 1.44e10 .99 0 1 100000 0
```

Both print a running check of every move and must agree. The arguments are the price put on dying, the log risk above which it searches, how many landings it searches, the lowest and highest prices the network was trained for, its discount, whether a death is worth an empty board, the first seed, the number of pieces and the dial. The networks and their training code are on the `training` branch of [botreevo/turbostack](https://github.com/botreevo/turbostack/tree/training/training).

`node endless/src/test.js SHOTS_DIR` plays the page in a browser. It needs Playwright.
