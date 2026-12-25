# The new best perfect-ten network, for the app

`ten-ending-3` makes 1.139 ± 0.005% perfect tens where `ten-ending-2`, the network in the folder above, makes 1.101 ± 0.006% on the same 60,000 deals: [3.6 ± 0.7% more](../../RESULTS.md#the-best-perfect-ten-player-confirmed-36-more-tens). Both with the search in [PERFECT-TEN.md](../PERFECT-TEN.md), without a time limit.

**For an app that asks only for chances, there's no need to swap.** The test found it [truer from 9 to 20 pieces to come, a hair worse above 20 and no better at ranking landings](../../RESULTS.md#should-the-apps-live--move-to-the-new-network-not-by-the-rule-truer-near-the-end-no-better-elsewhere).

**It needs its own curves,** in [`live-from-8.json`](../live-from-8.json) with its hash beside them. Those are for an app that counts from 8 pieces to come. The curves in `ten-luck.js` and `ten-parts.json` belong to `ten-ending-2`. **With this network they show almost twice the real chance:** 2.00% where 1.14% happens with 86 to 100 pieces to come.

| File | |
|---|---|
| `ten-value-16.weights` | the network, 104,044 bytes, 85,997 by brotli 11. sha256 `9a33c02cc85473356ce54f179aa854848580ba73d469f5267410a8ee13cb3319` |
| `moves.json` | 34 positions with the landing it should give, with the search and without, and the old network's; and its raw output for 119 boards |

- **It's a straight swap for `../ten-value-16.weights`:** the same format, arrays, shapes, inputs and size, for placing pieces. No code changes.
- **The search and the pruner's file stay as they are.** `../ten-pruner-16.weights` is optional, as before. Without it the search looks at every landing and takes several times as long.
- **16 bits are enough:** on the 34 positions the landings are those of the 32-bit file, and chances move by 0.2% of themselves at most.
- **Which network is loaded?** The empty board with 100 to come gives 2.61997 (`ten-ending-2`: 1.93824), and 7 of the 34 landings differ between the two.
- **Dealing by this network isn't checked.** The odds at a level come from its chances. On 68 stored positions they lean about as hard as with the old one, but single odds move by up to 0.08. The levels were measured with the old network. To keep luck exactly as it is, deal by the old one.
