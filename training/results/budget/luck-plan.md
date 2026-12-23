# Luck instead of a constant budget: the plan

Andrew is considering this; it isn't decided. Written 22 December 2026, before the measurements.

**Luck** of a deal is what the player expects once the piece is known, less the average over the seven. Summed over a game dealt at even odds it averages 0.

## Step 1: measuring it, with no training

340 pieces at even odds, valued by a network trained for Tetrises only, a few thousand races.
- The average total luck, which should be 0 within its error, and its spread in Tetrises.
- How much of the race-to-race variance in Tetrises it explains, for the judge's own player and for a weaker one under the same judge.
- Two players compared with and without subtracting luck: the same difference? How much smaller is the error, and what does it cost in evaluations?

## Step 2: dealing it, once there is a forecast of the number of Tetrises still to come

The final result becomes its rarity among that player's games at even odds, as a bell-curve number u (median 0, ties by midpoint or at random). Piece i is dealt in proportion to E[exp(z u) | piece i]. **The main check: Tetrises, top-outs and pieces of games dealt at z = -2, -1, 0, 1, 2 against stored even-odds races reweighted by exp(z u).** They should match, with u centred on z and a spread of 1. How uneven the odds get from deal to deal is reported too.

## Notes

1. Luck averages 0 for any judge, however poor, as long as the seven worths are taken before the piece is known and averaged at the odds dealt. So subtracting it never biases a comparison. A poor judge only removes less noise.
2. With a perfect forecast of a player that makes no random slips, the result is the opening value plus the total luck, exactly. So how much luck explains measures how good the forecast of that player is. For a slipping player, some of the rest is its slips.
3. Dealing in proportion to E[exp(z u) | piece] gives exactly the even-odds games reweighted by exp(z u), so each looks like a real game that happened to be lucky. That needs a forecast of the player who is playing; of E[exp(z u)] and not of u alone, so of the whole spread of results; and small errors, since they build up over the game.
4. That's for a player that isn't told z. One that's told and adapts drifts off z.
5. The odds have no bound. Late in a very unlucky game they can all but force one piece.

Step 2 is done: [Dealing luck](../../RESULTS.md#dealing-luck). It works from -2 to +1; +2 falls short.

## Names

Settled by Andrew on 22 December: the **dealer** is the network that changes the pieces, **favour** is the fixed budget with the 1/x rule, and **luck** is the version set by rarity.

## Luck in endless play: two candidates

Dealing by the rarity of a whole life breaks for endless games. If lives are memoryless, z = +1 would multiply the chance of dying by 0.03 at the start of a life, 0.15 at a tenth of an average life, 0.42 at one and 0.77 at ten, so the help fades as the life goes on. And a player whose lives last 100M pieces would never notice. Instead:
1. **A constant k on the chance of dying.** Piece i is dealt in proportion to 1 + (k - 1) x its chance of leading to a death. Lives stay memoryless and average 1/k times as long. k = 0.45 has the mean of z = +1 (2.23 average lives), k = 2.8 that of z = -1 (0.36).
2. **Luck over the next 340 pieces,** counted in Tetrises, so that a strong player feels it too. This now leads, as Andrew suggests: every piece is dealt as the first of a fresh 340 ([`src/luckylive.c`](../../src/luckylive.c)). A death is the bottom of the ranking, so its chance is multiplied by k = Phi(Phi^-1(p) - z) / p, p being the usual chance of dying in 340 pieces. The player's own network supplies the risk and the value of each piece. Tested: [In endless play](../../RESULTS.md#in-endless-play).
