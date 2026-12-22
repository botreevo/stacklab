# Kind and unkind pieces on a budget: the plan, fixed before training

Written 22 December 2026, before any modifier was trained. Andrew chose the rule for the odds.

**The game.** Each piece has x = 1 + b. A modifier has a budget, fresh for each piece, to spend on the b's (each at least 0), and a piece's odds are in proportion to 1/x. A positive budget is spent for the player and a negative one against. [`src/budget.h`](../../src/budget.h) has this rule and two others, and spends the budget as well as can be done, given what each piece is worth.

**The player** is told the signed budget on the scale of log(1 + |budget|). Those inputs begin with weights of 0, so at the start it plays as before.

**The modifier** ([`src/modifier.h`](../../src/modifier.h)) is a small network of its own. It sees the board, the budget and the player's clock or dial if there is one, and says what each piece would be worth to the player: Tetrises to come and the risk of dying. It learns from where the player really puts each piece, not from what the player thinks of it.

**Taking turns.** Each update plays 1,000 boards with slow copies of both networks. Then the player learns from the modifier's odds and the modifier from the player's moves, on the same boards.

**Budgets.** A training game keeps one for about 300 pieces. Half the games have none, the rest are spread evenly on the log scale to ±30.

**Pilot:** 13,342 weights, two seeds, from `models/tetris-s8-12-8-32-3000-{1,2}.bin`, where a life is worth 3,000 Tetrises. The higher prices suit endless play, but with unkind pieces lives are short and they'd teach it only to survive. The modifier learns alone for 500 updates, then both for 3,900, the rate falling over the last 1,100. The control gets the same 3,900 with every budget 0. [`tools/budgettrain.sh`](../../tools/budgettrain.sh)

**Then** the Tetris-rate dial, `models/tetris-rc-high-dial-{1,2}.bin`, or the fused dial and clock if it passes its own test.

**What is reported, in this order:**
1. Zero budget, against the control and the starting network. It passes if the mean of the two seeds is not below either by more than two standard errors in paired races of 340 and 1,000 pieces, by Tetrises, nor by more than the 95% intervals allow in endless Tetrises a life.
2. Budgets of ±1, ±3, ±10 and ±30, each sign on its own: the trained player against the unchanged one, facing the same modifier. Tetrises and pieces survived. The rule is an exact mirror: a kind budget is the strong one with one piece to avoid, an unkind one with one piece wanted.
3. The trained modifier against one that uses the player's own values, and against a fixed judge, on the same player and budgets.
4. The final player against modifiers kept along the way, to see whether the two only chase each other in circles.
5. How often one piece is to be avoided, or wanted, or neither, from what the seven are worth.
