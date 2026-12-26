# Today's network for perfect tens, asked the way round it knows

The fallback if [the average of two networks](../ten-both/README.md) doesn't go in. Weights and curves are today's; only the way round is new, and it cures the fault on mirrored boards.

1. **Which way round,** wherever the network is asked: take the heights of the leftmost and the rightmost column on the board after the landing, full rows gone, 0 for an empty one. Left higher: the board as it lies. Left lower: its mirror image. Level: both, and the larger claim.
2. **The cap** of [`../ten-both`](../ten-both/README.md) on every claim asked, as a guard. Nothing is known to reach it.

`ten-luck.js` is the reference code, and `node check.js` holds it to the 137 boards of `boards.json`. How it did is column B in [the test](../ten-both/README.md).
