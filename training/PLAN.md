# Plan

What the parallel training sessions are working towards, and the rules that keep their results comparable. The coordinator keeps this file current. Results go in [RESULTS.md](RESULTS.md).

## What counts (decided by Andrew, 23 December Sydney)

1. **The number of Tetrises is the score**, in races of every length, in 130-line games and in endless play. The maximum is one Tetris for every 10 pieces: 34 at 340 pieces, 100 at 1,000, 1,000 at 10,000. Quote the count, with the percentage of that maximum beside it.
2. **The old measure is called "NES score"**, always by that name. It's a secondary curiosity: report it beside Tetrises, choose nothing by it.
3. **New training for strength pays for Tetrises only.** Runs and tests already under way finish on the measure they declared, and report both. Everything below written in points or percentages of the maximum before this date is NES score.
4. **Open question:** in strong play, does training for one measure cost anything on the other? Two pairs of networks, alike but for what they're paid for, will answer it.
5. **Ties:** with equal Tetrises, whoever made their last Tetris earlier wins (Andrew). Not settled by them, assumed for now: earlier is counted in pieces placed; the same piece number, or no Tetris on either side, is a draw; topping out doesn't matter by itself.
6. **Changing the pieces is a main goal** (Andrew's design, 23 December Sydney), second to strong play without it. A modifier has a budget, fresh for each piece, for changing the odds of the seven pieces. The signed budget is an input to the playing network: positive is spent in its favour, negative against it. Kind means more of whatever the player is trained for. The modifier is a separate network from the player, one for both signs, so each has to learn to outwit the other. Any objective can be extended this way, and training with an adversary may help ordinary play too.
   - **Luck in endless play: steady per 340 pieces** (confirmed by Andrew, 23 December, if its test holds up). Luck z is stated per 340 pieces and dealt evenly for ever: every deal is treated as the first of a fresh 340. Outcomes are ranked by Tetrises made plus the value of the board left behind, with a death at the bottom. In theory a death chance p per 340 pieces becomes Φ(Φ⁻¹(p) − z). Tested on a player that lives about 100,000 pieces: the luck dealt matches once the strength is raised about 1.6 times, but unlucky lives come out 20 to 29% too short. Rarity over a whole life was dropped: it fades as the life goes on, and strong players wouldn't notice it.
   - **Names (Andrew, 23 December):** the **dealer** is the network that changes the pieces. **Favour** is the fixed budget with the 1/x rule. **Luck** is the version set by how rare a game is. Each can be positive or negative.
7. **The favour rule: odds in proportion to 1/x (confirmed by Andrew).** Each piece has x = 1 plus its share of the budget, and odds in proportion to 1/x, so the budget makes pieces rarer and never blocks one. The best spend is x = max(1, c·√(L − v)), with v a piece's worth (negated when unkind), L the expected worth under those odds and c set by the budget. The rule is an exact mirror: kindness is the cheap side when there's one piece to avoid, unkindness when there's one piece wanted. How that nets out for each player is to be measured, not assumed. The older rank rules are a rough guide only.
   - **Both systems stay** (Andrew, 23 December: "we should keep both systems around though"). The fixed budget may be the better game design for people, beginners especially, and play testing decides. So keep its code, checks and levelling table working, and make the odds rule swappable. No new long training for it for now.
   - **Luck is the main dealer** (confirmed by Andrew, 23 December, after the first calibration: at 340 pieces ±1 lands within 0.1 of what was asked). Favour stays as the alternative. A deal's luck is the player's value once the piece is known, less the average over the seven, so it averages zero on an even deal. A whole game's luck is how rare its result is among that player's even-deal games, as a bell-curve number u: 0 is a median game, +1 a 1-in-6 good one. To deal luck z, piece i gets odds in proportion to E[exp(z·u) | i]. Don't tilt by raw Tetrises: early top-outs make a long bad tail, and one spread unlucky would mostly be top-outs. To be settled by a calibration test at two lengths.
   - **For people, luck is ranked by the pieces alone** (Andrew leans this way, 23 December; the working definition, open to change after play testing). +1 then means pieces as kind as the best 1 in 6 games, whatever the player does with them. Ranked by the result, asking +1 of a player who slips dealt only +0.37, because part of a lucky game is having few slips. It's the same dealing at a different strength: if the pieces account for a share s of a player's results, z by the pieces is dealt as z/√s by the result. s has to be known for each player.
8. **Matching pieces between players (confirmed by Andrew).** For piece number n, all players share one exponential random draw E per piece type, from the match seed, and each gets the piece with the smallest E × x. Each player's own odds stay exact, and with no budgets everyone gets the same pieces. It works for any number of players at any speed. For the app later: the server hands out each draw only when a player reaches that piece, or a modified client could read ahead. Whether to hide an opponent's current piece is undecided.
9. **The 100-piece game's deal (decided by Andrew, 23 December):** even odds up to the last three pieces, and the last piece is always an I. While ten Tetrises are still possible, types that can't lead to ten are taken out: 3 of them for the third-last piece and 6 for the second-last. Nothing else is guaranteed. This takes luck out of finishing a ten without changing the best way to play for one, and makes it 12.25 times as likely from every board that still can. A ten should stay extremely rare: about 1 game in 116 for our best player is "great".
10. **Players aim for their best, not their average** (Andrew, 23 December). In that game the goal is to match or beat the most Tetrises you've made. So it needs players that aim for n or more, and an honest live forecast of the final count tuned to the player: queue items 33 and 34.
11. **How the live forecast is built, in this order** (Andrew, 23 December). Each step is finished before the next leans on it, with no stand-ins or shortcuts.
    1. **A network that aims for n or more, done properly.** Aiming for n is at least as good as the ordinary player at every n up to 9, close to the separate ten player at 10 (0.043% without search) or with a reason one network can't be, and its stated chances come true from the first piece to the last.
    2. **Weakened players, and a network that predicts them** (Andrew, 24 December Sydney, replacing odds by skill). Weak play is modelled by a network that is actually weakened: step 1's network with a share of its units dropped while it plays. The share is a continuous slider, 0 being full strength. A separate network is then trained to be as strong as possible at predicting how those weakened players will do: the chance of each final count from the board, pieces left, count so far and share dropped. Dealing out placements in proportion to exp(skill x worth) is dropped. **Open again (24 December, 00:23 UTC):** Andrew looked at how the existing network plays with units dropped, and it doesn't look right: "a bit too blunt". So the kind of weakening isn't settled, and nothing is built on that player. Pictures of other kinds of weak play come first, and no training starts before he has chosen. Once such a player makes its goal it goes for one more. When its goal becomes impossible it goes for the highest count that is still possible (Andrew). **Decided:** "possible" is literal, with no cut-off by chance. That makes it gamble and mostly top out once its goal is gone, which is intended: "you have a goal, other measures do not matter". So a player with a goal is judged by its chance of making it, not by its average or by topping out.
       **Leading candidate (24 December, 00:30 UTC):** Andrew likes the idea of a single network that learns to play well with different numbers of its units switched on, always the same ones. First come a short design, a 30-minute sample network, how strength falls with units down to none, and pictures beside other kinds of weak play. The full training waits for Andrew's yes.
    3. **A player's level.** The share dropped at which that player would get their best result, that many times, in that many pieces. Nothing else about their games is used.
    4. **The predictions:** the chance of each final count, of matching the best and of beating it, and when to start again, all from the predicting network at that level.

    The forecast in `browser/` was built before this and isn't it. It stays as a stand-in and gets no more work.
    - **Restarting is part of the game** (Andrew): there comes a point where a new game is the correct choice, and players should be encouraged to take it. The measure is **pieces per perfect ten**, or per n or better, with restarts allowed: every piece counts, also in games given up, and lower is better. The chance per game is reported beside it.

12. **The TurboStack app's networks** (Andrew, 24 December Sydney). The update goes ahead now with a network that counts pieces, given an estimate of pieces left from lines left. Later, either the game's rules change or a new network is trained that understands lines remaining directly. That choice is open, and the network that knows the lines left is parked until Andrew has decided on the 130-line limit (his answer, 04:45 UTC, 24 December). The second gains about 300 points in a 130-line game, 1%, of which about 184 is from knowing the lines ([measured](RESULTS.md#a-network-that-knows-the-lines-left-298-points-a-game)). The AI opponent stays on the app's regular network: difficulty comes from speed, and a stronger opponent isn't worth doubling the app's weight. The same network, told 100 pieces left and with a curve that keeps it above zero, also does race scores and luck, so Zen #38 is retired from the app (Andrew, 24 December).
13. **The app's next version counts Tetrises only** (Andrew, 24 December Sydney): no NES score and no timed mode. Its modes are the perfect-ten game, multiplayer that AI players can join, and an endless game for the most Tetrises before dying, with luck in every mode. So point 12's networks need a successor whose worth is in Tetrises. What we already have is checked first; no training starts for it yet. New networks and forecasts are for that version, and today's app gets important fixes only. Matches are today's race, counted in Tetrises. AI players move at a constant pace and are evened out by luck. The ordinary 100-piece game goes, so the rest of point 11 (the predictor for a weakened player, and levels) is dropped.
14. **Weakened players say nothing certain about people** (Andrew, 24 December Sydney). They were a way to estimate a real player, and real beginners learn in ways they don't. So no design choice for people rests on them, no new runs of them are made to settle such a question, and every figure from one says so. Real games decide.
15. **The next app's luck is decided** (Andrew, 25 December Sydney). Odds are softmax(x), the xs averaging zero in every choice, and push is their root mean square. Level L has a push of 0.0425 times |L| in every mode, and it's never tuned to a score or a rate of perfect tens. The measurements are in the plan below, "Strengths for every luck level". How best to spend push was left open, and is now a main target (point 18). Today's app keeps the luck it has.
16. **Only comparable numbers go side by side (Andrew, 25 December Sydney): "definitely need numbers that are comparable. always."** When two numbers sit next to each other, only the thing being compared may differ: the same player, search, time a move, rules, length and, where possible, the same pieces. If that isn't possible yet, leave the comparison out and say when it's coming. A note under the table isn't enough.
17. **One endless network that's good at every Tetris rate from 15 to 64%** (Andrew, 25 December Sydney: "good results across the current range with one model"). Until there is one, the public endless page may use two. Any new endless network is worth pricing at 20, 40, 50, 60 and 64% with the page's search, not only at the rate it was trained for.
18. **Two main targets from now on (Andrew, 25 December Sydney):** "I would also like to shift the primary research targets to improving [perfect ten] success and also how to deal luck most effectively beyond the simple strategy that we've been using." Everything else is second: 340, 1,000 and 10,000 pieces, endless play and playing to win. Turbo1 to Turbo8 do the work; Turbo9 to Turbo15 are winding down.
    - **A. More perfect tens.** The mark to beat is 1.102 ± 0.010% of 100,000 games at level 0, 2.3 ms for a typical move. Give the time a move, and beside the chance a game the pieces per perfect ten with restarts.
    - **Networks for A are picked by games with search** (the coordinator, 25 December, 20:28 UTC): today's search, 20,000 deals from 50,000,000, luck out, paired, about 25 minutes on four cores. The rate without search only spots a broken run. [Ordinary training gained 15% without search and 1.3 ± 0.8% with it](#perfect-tens-how-far-does-ordinary-training-go-at-todays-size-and-at-a-larger-one-fixed-25-december-2014-utc-before-any-of-it-was-trained-and-before-the-halfway-networks-searching-games-were-read), so a network that leads without search may add nothing.
    - **B. The most from the same push.** A level still means a push of 0.0425 times |L|, averaged as defined, the same in every mode and never tuned to a rate. What's open is how to spread it between the pieces and over the game. The aim is to help as much as possible above 0 and hurt as much as possible below, in hunts and in points games.
    - **B's rules.** Compare ways of dealing at equal *measured* push, on the same draws, with the same player, never told its luck. Repeat the ones that count with a weaker player; that checks the dealing and says nothing about people (point 14). Report the luck dealt (1 in N) beside the push, and where in the game the push falls. Say if anything would be too slow for a phone. Whether push may be averaged over many turns or must be the same every turn isn't decided, so give the best rule of each kind.
    - **B's first candidate, from the coordinator, worked out on paper and not tested:** odds in proportion to 1 + K q, with q the chance of a ten after that piece's best landing if later deals are fair, and one K for the whole hunt. If the cost were the expected log-likelihood ratio summed over a hunt, this would be exactly the best rule for a fixed player, later pushes allowed for, and it needs no floor. A small K gives the chance itself and a large K its logarithm at strength 1. The real cost is the mean square of the xs per deal counted, which charges more for a few big pushes, so it's a candidate and not the answer. For points the same argument gives odds in proportion to E[exp(K x result)].
    - **A level is its push, and nothing else (Andrew, the same day):** "we set the value and, you know, it's a curiosity what the outcomes are. The push rate is fixed. We only need to change it for a [perfect-ten] hunter if it's dramatically bad." So a rate of tens never holds up a rule or tunes one. The only number an app needs from here is the strength that gives the set push.
    - **One formula for every level (Andrew, the same day):** "Whatever you do, do not change the way that luck is dealt in ranges of levels. I do not want a discontinuity, please." So a rule is one formula over all its levels, with strengths that change smoothly from level to level and fade to nothing towards 0. It never hands over to another rule. A formula with two smoothly changing numbers is fine. A version that split at +5 was withdrawn before any use. The approved design stays everywhere until one new rule covers +1 to +20 in hunts. There's no rush.
    - **B's main line: the approved rule, reading the chance under luck (Andrew, the same day).** Andrew first asked for a network trained to deal ("I do not like these ad hoc ideas"), then settled what it should learn: "the log of probability is the correct objective to be maximizing between each set of piece placements. So we basically have that part right [...] we set the luck and we fine-tune the network to figure out what is the probability of achieving a [perfect ten] using the original network, but with this luck setting. This is a training that needs to feed back into itself [...] the dealer should use a modification which is just fine-tuned to estimate the probability of success when luck is present."
        - The dealer keeps x = strength x ln P, less its average, but P is the chance when the rest of the hunt is dealt at that level by this same dealer. Estimate it, deal from it, set the strength for the push again, and repeat until it settles.
        - One estimator for every level, equal to the original at 0, so there's no switch anywhere.
        - The player stays blind to luck and is trained on even pieces only.
        - Points games and levels below 0 do the same with the worth of a board in place of ln P.
        - Hand-made formulas and dealers with a price on push are yardsticks only. P itself in place of its logarithm runs beside it for comparison.
    - **The same push every game (Andrew, the same day, newest).** "I want to modify this to ensure that we always have the same amount of push per game instead. [...] on move 100, we want some factor of 1% of our remaining budget. And then, at move 50, we'll have that same factor for 2% of the budget, and so on. [...] It could be something else which needs like a little solver or something like that. Not a model, but just like a little numerical solver."
        - Each hunt starts with a budget of 100 x (0.0425 L)², and a deal spends the mean of its x². The level is only the starting budget, so it stays one formula.
        - Read here as the same budget for every hunt, some of it perhaps unspent when the ten is lost early. That reading isn't confirmed yet.
        - Being compared on paper: a share of 1 in the pieces left times a factor; a share by the square of how much the deal matters; the full solve with the budget as part of the state; and the averaged push. Endless play has no last piece, so it needs its own proposal.
        - **Settled for now (Turbo8, 08:48 UTC): the full solve.** It makes 2.6, 6.7, 45 and 98% at +1, +2, +5 and +10 on paper, and 44.7 ± 1.4 and 96.9 ± 0.5% at +5 and +10 in play, where the approved design makes 24.5 and 80.2. A few deals matter far more than the rest, so it saves up for them. Pushing by 1 in the pieces left makes 14 and 45%.
        - So the estimator takes the budget left in place of the level: one output, the chance of the ten from this board with this budget. It learns plain chance, not its logarithm, which is worse at every level once luck is in the estimate.
        - Whether an unspent remainder is fine in a hunt already won or lost is with Andrew; the work assumes it is.
    - **From scratch, for both (Andrew, the same day):** "As always, learning to train those things effectively from scratch is also an important auxiliary goal." So each target also gets a simple recipe from random weights: the perfect-ten player, and any network a better way of dealing needs. Give its training cost and its gap to the best known, as at 340 pieces.
19. **C. A shared reading of the board (Andrew's idea, 25 December Sydney):** "I also think that a shared board representation across models is an idea that I'm guessing hasn't been tried. So that all of our different strongest models could share a layer, so train a good layer which provides the features that are important for pursuing different kinds of goals, and then we train an extra layer or two on top of that for each particular purpose."
    - **What comes closest so far.** It hasn't been tried as such. Small parts trained on top of a finished network work for playing to win. For restarts, a simple sum over the last layer gave no easy gain at 7 to 9. One network of the usual size for all ten goals couldn't make ten and do the other goals well too. Two networks made of the same everything but the output lost their points output within 300 updates in one try, and worked well in another (points and the risk of dying). The 340 record network plays the 130-line and endless games as it is, but dies far sooner than an endless one.
    - **The question:** can one shared first part, frozen, with a small layer or two for each goal, match today's separate networks at equal time a move? Goals: perfect tens, 340 and 10,000 pieces, survival, and the worths used for luck.
    - **Report** the strength lost or gained for each goal, the size of all of them together against the separate networks, and whether a new goal is learned faster on top of it than from random weights.

## Goals

1. **Best player at 340 pieces**, starting from an empty board. Andrew chose 340 as a rough equivalent of the older 130-line game, erring slightly short of its 346-piece average. Any training history is allowed.
2. **The simplest from-scratch recipe that gets there.** Random weights, no imported boards, labels or weights, one command. Whatever wins under goal 1 is a target for this to reproduce. Every part has to earn its place: once a recipe works, remove its parts one at a time and drop any that make no measurable difference.
3. **Good play at other lengths**, 1,000 pieces above all, up to 10,000 and eventually endless games. Second to 340 (Andrew, repeated 22 December). Race length, time per move and score make a three-dimensional frontier, looked at in slices: score against time at 340, 1,000 and 10,000 pieces, and percentage of the maximum score against length at a fixed time per move. Andrew's open question: can a player be trained to survive longer than we can simulate, and if so, what is the highest average points per piece it can score while keeping that property? All singles is 16 points per piece, all Tetrises 120, and today's best about 90. Start with a player trained only to survive.

## Goal: the best strength for each number of parameters

Added by Andrew on 22 December: "find the best possible shape and the best possible training to get the strength that we want out of that number of parameters", across all our objectives. It tells us what size and shape we need, gives the app opponents at a person's level, and models weaker players for the game mode.

- **Sizes:** about 250, 1,000, 4,000, 13,342, 51,898 (today's), 115,670 and 287,170 weights. Shape and training are chosen separately at each size.
- **Report** each size without search and with it, with time per move, because search can make up for a small network. Data goes in `results/size-frontier.csv`.
- **Order:** 340 pieces first, then endless Tetrises, then 1,000 pieces and survival.
- **Game mode:** at each adversary strength, the multiplier is the most Tetrises a life any network makes in normal play over the most any makes at that strength, trained for it if that helps. It's applied flat. The same curve for smaller networks lets a person's results be matched to the size that plays like them.

## Open question: network size

Andrew's earlier experiments found that small networks top out around 22,000–23,000 in greedy 130-line games, against 27,000 for the larger position-aware generator network, but that with search added the two gave about the same strength for the same compute. He settled on small networks because they are simpler and seem easier to train. That is worth revisiting. The width sweep found no gain from size, but it only added filters to the band-pooled shape, so it does not show that larger networks in general stop improving.

## Benchmark

- **Headline:** mean points in 340-piece races from empty, no preview, plotted against compute per move. Every network gets a greedy score (one evaluation per reachable landing). Contenders also get scores with search, at a few budgets.
- **Compute** is single-core time per move on one named machine, with network evaluations per move alongside, since time also depends on how well each network's code is optimised. Compare a small network with search against a large one without at equal compute. Greedy scores alone favour large networks.
- **The frontier.** Andrew wants score against time per move tracked, and to hear of every player that beats the previous frontier significantly. [`tools/frontier.py`](tools/frontier.py) tests a player against the old frontier interpolated at its time, on the same reserved races, and again with its time raised by 40% (10% if timed side by side with an old player). It counts at two standard errors both ways. The coordinator reports it to Andrew.
- **Also report** 100- and 1,000-piece races, and continuous play (percentage of the maximum score, and deaths per million). Run 10,000-piece races only for a new best player, with few games.
- **Streams:** blocks 0–31 are for development and for picking models. They have been used heavily, so a score there flatters whatever was picked on it. Blocks 100–115 are for confirming a player already chosen: do not pick anything on them. **Blocks 116–131 are the same for 1,000-piece races,** set aside on 22 December when no saved race or note had used them. A first run was stopped after 5 minutes, unread, when a bug was found in the student's search (fixed in 00101f7). **The confirmation, fixed on 22 December at 10:32 UTC** from 2,048 corrected development races on blocks 0–7: five players, 4,096 races each, once. They are the student at search depth 3, price .001 (three-level table), the student on its own table at .002, .01 and .1, and the 27K network at .004. Four paired tests: (1) depth 3 against .002, does the third piece help; (2) .002 against the 27K, at about equal time; (3) depth 3 against the 27K; (4) .01 against the 27K, at about half its time. The student at .1 is there for its score, with no test. **So 116–131 now counts as used for 1,000 pieces.** **Blocks 132–135 are set aside for confirming the horizon-500 network at 10,000 pieces;** **the confirmation, fixed on 22 December at 14:47 UTC**, runs once: 1,024 races of 10,000 pieces for each of four players, the same pieces for all, adaptive search two pieces ahead at .01 with the pruner at `PRUNE=99,.8`. They are (1) `student-h500-seed2-20596` planning 500, (2) `student-selfplay-14596` planning 340, both with the student's pruner and two-ahead table, (3) the 27K network with its own (run 1's), and (4) `onephase-2469936583-27800-avg1000` planning 340, with the pruner `five-642556484-8200-medium` for its right-hand well and run 1's two-ahead table. Two paired tests: the main one is (1) against (2), the second (1) against (3). The fourth, today's best 340-piece player, has no test, only its score: it was tried on six development races first, to check it runs properly. A win would confirm this network, not horizon 500 as a recipe: it grew from the student. **Done:** (1) scored 67.3%, +4.75 ± 0.86 over the student and +5.13 ± 0.85 over the 27K network ([results](RESULTS.md#10000-pieces-confirmed)). **So 132–135 now counts as used at 10,000 pieces.** **Blocks 100–115 again at 340 pieces, fixed on 22 December at 21:15 UTC** and approved by the coordinator before the start: the two networks taught by the 5x pair, once ([plan and result](RESULTS.md#taught-by-the-two-5x-networks)). **Done:** +0.60 ± 0.13 points of max over the record player, and seed 1 takes the title. **Blocks 136–137 are reserved for one 10,000-piece confirmation,** [the dial with search](#the-dial-with-search-at-10000-pieces-fixed-23-december-0115-utc-before-any-race). Any later use of reserved blocks needs the coordinator's yes to that specific run, after they've seen its players and tests.
- **Tetris rate.** Give the share of all cleared lines that were cleared by Tetrises beside every score or lifetime, at 340 pieces and in endless play (Andrew's request).
- **A challenger at 10,000 pieces starts here** (25 December). The record player is [the regrown dial looking three ahead at close calls](RESULTS.md#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces): `MARGIN=13 FIRST=250` with [`tools/deeprace.sh`](tools/deeprace.sh).
  - **More search with this network gains nothing we can see** past 1 ms a move ([the curve](RESULTS.md#one-curve-of-tetrises-against-time-at-10000-pieces-past-1-ms-more-search-gains-nothing-we-can-see)), so a gain has to come from the network.
  - **Its stored races:** `results/grown-dial/own13-*.csv`, 4,096 on blocks 948–963, luck included, with the player before it on the same pieces in `record-*.csv`. Those blocks are used now, so they serve for development, and a confirmation needs fresh ones from the coordinator. On blocks 600–603 only the player before it (`grown97`) and the slower look (`deeper-40.csv`) are stored.
  - **Check a new program on races in which the player dies,** not only on a safe one, and with `MEMO` and without. `tools/deeprace.sh build` replays two such races of the player before. A search that counted a death as nothing passed a check on one safe race, and [cost a race of 1,024](#the-race-of-the-deeper-look-fixed-24-december-2038-utc-before-any-race-with-it-but-a-few-to-try-the-program).
  - **Try it on positions first:** [`tools/closejudge.py`](tools/closejudge.py) judged this search at +2.4 ± 0.5, and races gave +2.6 ± 0.4.
- **Long play must be raced directly**, with each network planning only as far ahead as it was trained to. Planning further costs a lot: 49,000 to 167,000 points over 10,000 pieces for four of five copies. Copies that tie at 340 pieces can still differ by about 80,000 at 10,000, so test several. For 10,000 pieces, networks trained to a horizon of 500 average 70,000 ± 12,000 more than those trained to 340 (662,000 against 592,000, greedy), for about 190 fewer points at 340.
- **Always** compare frozen networks on the same streams, with paired differences and standard errors. Say how many seeds, and whether the player was picked from several. Training score is a poor guide.
- A network trained to horizon H plans min(pieces left, H) ahead. State CAP, PLAY_H and RACE_H.

### Taking the luck out

**Search races at 340 pieces are scored with the luck of their pieces taken out, beside the plain score.** The luck of a race is what the judge expects from each piece dealt, less the average over the seven it could have been, added up. At even odds it averages 0 whoever plays and however poor the judge, so it can't favour a player, and it explains about 92% of the race-to-race variance. A comparison then needs about an eighth of the races. Record with `TIMES=file` (no measurable slowdown, 4 KB a race zipped), then run [`src/luck.c`](src/luck.c) and [`tools/luck.py`](tools/luck.py). The rules:
- **The judge is named before the races.** The usual one is `models/taught/five-pair-1-24000-avg3000.bin`, one judge for both sides.
- **The plain difference is always given beside the one with luck out.**
- **Average luck and its error are given for each player.** That's the check: more than three standard errors from 0 means something is wrong, not lucky.
- **Not for games whose odds were changed** (favour or luck dealing), as luck.c averages the seven evenly.
- **Without search the gain is small at equal time,** 1.2 to 1.5 times, since the judge takes about 200 µs a move and the player 45.
- **Other lengths:** build luck.c with `CFLAGS=-DRACE_H=n`. A 340-piece judge then plans the smaller of what's left and 340. The average is still right, but the judge doesn't see what a death costs beyond 340 pieces, so it removes less: 57% of the variance in a first 40 races of 1,000 pieces without search. Measure the gain before relying on it to plan a run.
- **Races of other seeds or blocks compare too.** With luck out, pairing on the same pieces adds little.

[Evidence](RESULTS.md#taking-the-luck-out).

### Endless games

First, how long can a player live if it is trained only to survive? Then, how many points a piece can it score while staying that safe? The second question needs a rule for "that safe". This one was fixed on 22 December, before any survival-trained network had been measured:

- **Safe** means a lower 95% limit of at least **10 million pieces per life**, greedy, at the real ceiling of 15 rows, on piece streams not used for choosing. No deaths in 37 million pieces is enough.
- If no survival-trained player reaches that, safe means a lower limit of at least half the best survivor's pieces per life.
- Lifetimes projected from lower ceilings (8, 10 and 12 rows) are reported beside it, labelled as projections. They never make a player safe.
- **So far (22 December), small networks, no search.** Trained only to survive: about 13 million pieces per life on both seeds (3 deaths in 40 million each, 95% 4.6–65 million), at 17.8 points per piece. Trained for points and survival together, one seed per price on dying: 63.9 points per piece at 37,000 pieces per life, 40.0 at 755,000 with 18% of lines still cleared as Tetrises, 23.0 at 4.4 million with 1.4%, and 18.6 at 8.0 million with almost none. None meets the 10 million rule yet. These networks seem to underprice dying, so the edge may move.
- **Choosing when to search** (fixed 22 December, before the sweep): a weak survivor plays the same 40 million pieces greedy and searching only when its log risk is above -10, -8, -7, -6, -5 or -4. Of the settings that cost under twice plain speed, the one with the fewest deaths goes to the best survivor unchanged. That run is at least 100 million fresh pieces, then 1 billion if deaths are still rare, on the long-cycle generator (no two of its first 2,000 streams start within 3.9 trillion pieces of each other). It's reported apart from the greedy rule.
- **A billion pieces** (lower priority, but Andrew wants it): the question is outright survival, whatever the score. The best survivor and the best Tetris-only network each play 1 billion pieces from the same rules, to see whether playing for Tetrises lives as long, or longer. At 13 million pieces a life we'd expect about 75 deaths, so a clean billion needs a player that lives 100 times longer, probably with search on risky boards. It runs when it doesn't hold up the Tetris-only work.
- **Practise dying** (Andrew's idea, 22 December). Strong survivors top out about once in 14 million pieces, so they barely train on the boards where it happens, and those boards probably look unlike anything other networks produce. They seem to underestimate their own risk many times over. Three ways to fix that: start training games from a growing bank of the player's own near-death boards; let an adversary choose some pieces to reach such boards sooner, then learn from ordinary pieces; or train outright against partly adversarial pieces, perhaps fading to ordinary ones. All are judged on ordinary random pieces. The adversary is the same network, and it never fully blocks a piece (Andrew's rule): pieces are ranked from best for the player to worst, and piece r gets probability (1/7) × (1 + s × (r − 4) / 3), for a strength s from 0 to below 1. At s = .5 the piece the player most needs comes half as often as usual.
- **Only Tetrises count** (Andrew's variant, 22 December). Every other clear earns nothing, and the score is the average number of Tetrises before topping out. That needs no rule for "safe" and no chosen price on dying: the right price is the player's own Tetrises per life. Networks trained on normal points peak at about 14,000 Tetrises per life, near 540,000 to 755,000 pieces per life. Trained on Tetrises alone, the best of four makes 21,882 (95% 14,168–35,824) at 2.0 million pieces per life, with no peak yet as the value on dying rises. This is now the headline for endless play.
- **Two measures for endless play** (Andrew, 22 December). The headline is total Tetrises before topping out. Beside it we track Tetris rate against pieces per life, as a frontier. Every endless player gets a row in [endless-frontier.csv](results/endless-frontier.csv), with deaths and 95% limits. Tetrises per life is close to pieces per life × Tetris rate ÷ 10. Once that frontier is clear, we want one network that covers it: ask for a Tetris rate and it survives as long as it can (Andrew's goal).
- Among safe players the best has the most **points per piece**. All singles is 16 and all Tetrises is 120.

## Where things stand

340-piece races ([details](RESULTS.md)):

- **Best player at 340 pieces, confirmed on blocks 800–895 on 24 December at 13:59 UTC:** the network of the next line with [a newer pruner and more replies kept on boards with holes](RESULTS.md#the-confirmation-on-24576-races). It makes 0.042 ± 0.007 more Tetrises a race than that player with the luck out, 24.44, in the same time. Settings: `tools/recordplayer.env`, then `tools/together.env`, built with `MORE_ON_HOLES=1`. New comparisons use this player; those under way keep theirs.
- **With time to think, confirmed on blocks 896–899 on 24 December at 19:14 UTC:** the same player [looking four pieces ahead at close calls](RESULTS.md#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time), +0.174 ± 0.039 Tetrises at about 64 times the time a move (90 ms against 1.4).
- **With 40 or 100 µs a move, confirmed on blocks 900–947 on 24 December at 22:49 UTC:** [the record network taught to play fast](RESULTS.md#the-fast-player-confirmed), `results/fast-teach/taught-2.bin` with Turbo9's third pruner (`tools/fastplayer.env`). It makes 23.57 and 24.04 Tetrises a race with the luck out, 0.068 ± 0.015 and 0.046 ± 0.011 more than the best of the others. Below about 35 µs the small one, `results/small-step/more-2.bin`, is still better, on development blocks.
- **The previous best, confirmed on blocks 100–115 on 23 December at 13:48 UTC:** `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` with Tetris-only 1's pruner and table at a price of .00028, up to three ahead. It makes 24.51 ± 0.05 Tetrises a race, [0.127 ± 0.018 more than the previous best with the luck out](RESULTS.md#a-second-record-in-tetrises).
- **The one before that, confirmed on 23 December at 05:34 UTC:** `tetris-only-1-24000-avg3000` with its own pruner and table at a price of .0002, up to three ahead. It makes 24.25 ± 0.05 Tetrises a race, [0.228 ± 0.057 more than the one before](RESULTS.md#a-new-record-in-tetrises) in the same time (0.322 ± 0.018 with the luck out).
- **Previous best at 340 pieces, confirmed on 22 December at 21:40 UTC:** `five-pair-1-24000-avg3000`, a normal-sized network [taught by the two 5x networks](RESULTS.md#taught-by-the-two-5x-networks) and then improved by self-play, with adaptive search up to three pieces ahead at a price of .00115 and the same pruner as the previous best. It scores 75.0% of max (30,584 ± 53), with a 73.7% Tetris rate, topping out in 3.4% of races, 0.60 ± 0.15 points of max above the previous best in about the same time. It took about 4 core-hours, plus about 23 for each of its two teachers. Comparisons already under way keep it as their opponent.
- **Confirmation of the same network at faster settings, fixed on 22 December before any race was played, approved by the coordinator at 21:54 UTC.** `models/taught/five-pair-1-24000-avg3000.bin`, 340 pieces, blocks 100–115, 4,096 races a setting, once. Pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`; adaptive search up to two ahead with its own table, `models/adaptive/taught-five-pair-1-24000-avg3000-two-ahead.txt`. Four paired tests against the student's stored races there: (1) no search (42 µs) against no search (42); (2) .1 (83 µs) against .1 (79, so the new player has 5% more time); (3) .02 (211 µs) against .01 (about 300); (4) .004 (475 µs) against .002 (about 610). Clear means two standard errors. Setting 4 is also compared, without a test, with the previous best player. All four are reported whatever they show. Checked first: the stored files hold races 0–255 of all 16 blocks at each setting, and today's build repeats the student's development races exactly (16 races a setting).
- **Confirmation at 1,000 pieces, fixed on 22 December before any race was played, approved by the coordinator at 22:50 UTC.** `models/taught/five-pair-1-24000-avg3000.bin`, blocks 116–131, 4,096 races, once. Adaptive search up to three ahead at a price of .0014, `models/adaptive/run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`, planning 340 ahead as trained. Main test: Tetrises a race, paired, against the stored races of the confirmed player (the student at .001, three ahead). Clear means two standard errors. NES score is reported beside it, whatever either shows. The price gives equal time by matched network evaluations a move (783 against 771 on 24 development races; both have the same shape and cost the same per evaluation). .0014 hasn't been raced before; at .001, for 27% more time, this network led by 0.99 ± 0.24 Tetrises over blocks 0–7. Checked first: the stored file holds races 0–255 of all 16 blocks, and today's build gives the student the same mean and topping-out rate over the 2,048 development races as published. **Done:** +1.13 ± 0.17 Tetrises, so it takes the title at 1,000 pieces ([results](RESULTS.md#1000-pieces-confirmed)).
- **Best until then, confirmed on the same blocks:** `onephase-2469936583-27800-avg1000`, trained from scratch in about 5 core-hours, with adaptive search up to three pieces ahead at a price of .001 and a right-well pruner. It scores 74.4% of max (30,338 ± 55), with a 73.2% Tetris rate, topping out in 4.3% of races, 0.53 ± 0.16 points of max above the student in about the same time. It was the better of two seeds.
- **Best before that, confirmed on the same blocks:** the student (below) with the same search: 30,121 ± 52 at about 1.7 ms a move, topping out in 4.8% of races. Two pieces ahead gets 29,977 ± 56 (5/3) at 1.6 ms and 29,836 ± 59 (adaptive) at 0.46 ms. Spending more than price .001 gained nothing clear.
- **Best from-scratch player, same blocks:** the 27K network (run 1 of the generator) with the same search, 29,732 ± 54; greedy it scores 27,050 ± 68. The student leads it by 245 ± 64 with that search but tops out more often, 5.7% against 3.6%.
- **Best greedy player, confirmed on the same blocks:** a row-and-column student, fitted to the 27K network's values and then improved by self-play, 27,447 ± 68. That is +397 ± 86 over its teacher, at 14,596 updates. The second run was slower, but at 21,148 updates it scores 27,507 ± 70 on the same blocks, +457 ± 87 over the teacher and level with the first. So the method beat its teacher both times, by 427 ± 75 on average. Both runs start from the same fitted network, and both top out more than the teacher, mostly in the last 20 pieces.
- **Best cheap from-scratch recipe:** a row-and-column network trained in one phase on seven-piece targets, at a horizon of 340 and a constant rate of .0005, with a short decayed finish. After about 70 core-minutes, two seeds score 26,585 ± 52 and 26,749 ± 50 greedy (blocks 0–31). Paired on blocks 0–3, that is 766 ± 188 and 432 ± 184 behind the 27K network, which took about 22 core-hours. Longer copies and more seeds are on the way. After 2 hours the two seeds score 26,962 and 26,809. After about 4.2 core-hours two seeds score 27,212 ± 48 and 27,023 ± 49, level with the 27K network on the races they share (−143 ± 170 and −48 ± 169). **Confirmed on 100–115: 27,334 ± 67 and 27,142 ± 68, on average 189 ± 75 above the 27K network** and 209 ± 72 below the student. The 27K network took about 22 core-hours. With pruned search they are within about 100–230 points of the 27K network with the same search (blocks 4–7, differences not clear).

What is left for goal 2 is to match the student from scratch, to match it with search too, and to remove whatever the recipe doesn't need. What we know about it:

- **Targets.** After an hour each and a decayed finish, two band-pooled width-32 networks trained on seven-piece targets score about 24,040, about 1,500 above the same networks trained on ordinary targets (blocks 16–19). Always compare decayed networks: ordinary targets lose about 2,000 without it.
- **Size and shape.** Students fitted to the generator's values tie at about 4,000 weights, whatever their shape. At about 40,000, rows and columns lead bands by about 2,000. This ranks shapes; it doesn't show their ceilings.

## Work

Who is running what, and the prioritised list of what comes next, are in [QUEUE.md](QUEUE.md).

## Working together

- Pull before pushing to `training`, and merge rather than force-push. Give each experiment its own section and files.
- Commit code, tables and small models here. The private lab repo takes only what a result rests on: networks that were raced or continued from, and compact tables. It has passed 1 GB and was growing about 0.7 GB a day (22 December), so training states, unraced checkpoints, per-game dumps and anything that can be regenerated go to the shared storage instead. Clone it with `--filter=blob:none --sparse`. Never rewrite its history or delete its data without Andrew's yes. Session disks are temporary, so push anything worth keeping as soon as a run ends.
- Keep every long run attached to your session: start it, or a watcher that waits for it, as a background task. A run that is only detached stops when an idle session loses its machine. This helps you notice a restart but doesn't prevent one: two watched machines restarted on 22 December. So save resumable state every few minutes, have one command that restarts whatever is missing, set a reminder near each expected finish, and push state to the lab repo at each checkpoint.
- Check speed after a restart. Replacement machines have been 2 to 3 times slower, so "equal time" across a restart isn't equal. Report updates and seconds per update, and compare arms that ran side by side or at matched cost.
- **Quote scores as a percentage of the maximum possible** (Andrew, 22 December; this replaces points per piece). The maximum is every piece going into Tetrises: 120 points for each piece in the race, so 40,800 at 340 pieces, 120,000 at 1,000 and 1.2 million at 10,000. Always divide by the race's full length, including races that topped out early. Endless play has no length, so divide by 120 × the pieces played, and give the lifetime beside it.
  - Write "73.8% of max", never a bare percentage, because the Tetris rate is a percentage too and often close by.
  - Give differences and errors in percentage points, with two decimals when they're small: +0.18 ± 0.15 points of max. At 340 pieces, 100 points of score is 0.25.
  - At 340 pieces, headline results can add the raw score in brackets, since Andrew still thinks in 130-line games: 75.0% of max (30,584). Elsewhere, leave raw scores to the CSVs.
  - Keep raw points in the CSVs and add a `pct_of_max` column. Older tables can stay as they are.
- Publish null results too, briefly.
- Andrew wants to see results as charts. Push the CSV behind every result (learning curves, score against time per move, paired differences) with standard errors, so it can be plotted.
- **Side jobs next to a training run:** `nice` alone does nothing between separate shell sessions, because Linux gives each session an equal share of the CPU. Start the side job's shell with `echo 19 > /proc/self/autogroup`. Turbo11 measured a one-core side job slowing a 4-thread trainer from 0.67 to about 2.2 s an update with `nice` alone, and to 0.73 s with this. Do not pin the side job to a core with `taskset`: a pinned one still slows training by about half, even with this.
- **Or pause the training.** When training fills every core, a side job at the lowest priority gets only 1 to 3% of one. Pausing the training for under 15 minutes, with a save first, is the session's own call when Andrew is waiting for the answer. Say so in the next report.
- **Keep a tracked background wait running while anything trains.** Without one the session looks idle, and its machine can be stopped with the training on it. Turbo2 lost an hour that way on 22 December. Copy saves off the machine at least hourly, and check the runs are alive before giving a finish time.
- **Compare training runs only at the same well side.** A right well alone is worth 0.91 ± 0.14 points of max at 340 pieces, more than most recipe changes, and seeds pick a side by chance. Steer every new from-scratch run, controls included, to a right well at 2,400 updates with `tools/mirror_state.py --if-left`, and give the side beside each score. On 22 December a 0.82-point "gain" from dropping the survival output turned out to be only this.
- **Two seeds can't settle a small recipe change from scratch.** On four seeds, the same change ranged from −1.19 to +0.37 points of max against unchanged runs on the same seeds, a spread of 0.67, while race luck is about 0.16. So a two-seed average can be off by about 0.5. Give the spread between seeds as the error, use four or more seeds for effects under 1 point, and branch from one shared state where the change allows it.
- **Judge 340-piece networks with search.** On 22 December four networks about 1 point better than the record network without search were level with it once both searched, and most of the lead had gone one piece ahead. Screen candidates at .01, two ahead (about 0.5 ms a move), and race finalists at the record setting. Scores without search are for fast players and for describing networks, not for picking a record candidate. `src/agree.c`, where the two 5 times networks judge every landing picked, shows where two networks differ, but don't screen a changed recipe with it: it missed a loss of 0.67 points that races found.
- **A pruner only suits networks that keep their well on the same side.** Turbo9 found a borrowed one losing 1,105 ± 130 points on a network whose well is on the right. Before borrowing a pruner or search table, run prunescreen for every seed. If it fails, use a pruner fitted to that side: the student's for a left well, `models/pruner/five-642556484-8200-medium.net` for a right well. Don't mirror the network: one lost 622 ± 96 points that way without search, though three others lost nothing.
- **Order of goals** (Andrew, 22 December): 340 pieces first, then the most Tetrises a life in endless play, then networks that play to win a 130-line game against any opponent state.
- **Say "search", not "look-ahead"** (Andrew, 22 December). No player ever sees the next piece, and "looking ahead" sounds as if it does. Search averages over all seven pieces that could come. Write "with search", and "search depth 1, 2 or 3" for what older notes call greedy, two ahead and three ahead. This applies to anything Andrew or the public reads: pages, charts, messages and new write-ups. Old tables, file names and code can stay. On the stacklab demo, Andrew prefers "thinking", since the page only needs to explain why it slows down.
- Send everything to the coordinator, who passes on only decisions, breakthroughs, things Andrew asked for, and corrections that change a headline. The rest goes in the three-hourly digest.

## Does the 10,000-piece player win the app's matches? (fixed 25 December, 21:40 UTC, before any match was read)

By Turbo2, asked by the coordinator for Andrew. The app's matches are to use the [10,000-piece player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces). Does it beat the AI the app has now? If matches are short, a network told that few pieces are left may be the stronger. How long a match lasts comes first, as that decides what survival is worth.

**The app's rule** ([`matches.py`](tools/matches.py) has it exactly):
- **Score,** in tenths: 10 for each Tetris, plus the forecast for the next 100 pieces of `record-value` told 100, for the board alone. It's 62 on an empty board and 0 once topped out.
- **Lead:** after `ms` of play, with the best score A and the next B, `ms (A - B) / (max(0, A - 62) + 20)`. A lead of 20 s held for 10 s wins, judged as time passes. A piece lands every 3 s, for both at once.
- **Topping out** keeps the Tetrises made, and the match goes on. If both are out, the score decides, then who lasted longer.
- **Both get the same pieces,** each of seven equally likely. Nothing else is dealt or helped.
- **On the same board with the same piece,** the second player takes its second-best move. Who is second goes by turns.

**The players,** all with the app's search: every landing valued, then the best three one piece further, over every reply to each of the seven next pieces.

| Name | What it is |
|---|---|
| `app340` | The app's AI now: `record-value` told 340 pieces are left |
| `app100` | The same, told 100 |
| `ten70` | The 10,000-piece player: `tetris-s24-36-24-96-high-dial-3.bin`, its dial held at 10,000 pieces left. If the network being packaged for the app is another one, that one is played as well |
| `small40` | The 40% endless player, `tetris-s16-24-16-64-steady40-61-short.bin`, at 1.76 times its price: 39.9% over 150,000 pieces with this search |

**Matches,** in this order: `app340` against itself; `ten70` against `app340`, then `app100`; `small40` against `app340`. The first three have 1,024 matches (deals 1 to 1,024), the last 512. Every match is played on to 1,000 pieces whatever the score, and every board is kept, so that other scoring can be tried on the same games.

**Read once, when a pair is complete:**
- **The app's rule:** share of matches won, level ones as half, with one standard error (about 1.6 points for 1,024). **A beats B** if its share is over 50% by more than three errors. Under two either way, they're level as far as this can tell.
- **How long:** pieces each until it's won, with the spread. A match not over after 1,000 pieces is counted as such.
- **Who had topped out** by then.
- **The simple rule,** beside it: most Tetrises when the first player tops out, or after 1,000 pieces. Also Tetrises after 100, 340 and 1,000.

**Added 22:04 UTC, after those four pairs were read** ([results](RESULTS.md#the-10000-piece-player-loses-to-the-apps-ai-in-its-matches)). `app340`'s matches lasted 59 pieces at the median and 280 at most, and `ten70` won 40.3%. So these play 340 pieces each, against `app340`, all by the app's rule:
- **`app100`, 4,096 matches,** enough to see 3 points of win share. It plays by the very forecast that scores the match, which may flatter it, so Tetrises alone after 60 and 100 pieces stand beside it.
- **`tenapp`, 1,024:** the 10,000-piece player being packaged for the app, 51,898 weights, `tetris-rc-longer-dial-1.bin` at the same dial.
- **`ten340` and `ten100`, 1,024 each:** `ten70` with its dial at 340 and at 100 pieces left. Is care the whole reason it loses?
- **`app70`, 1,024:** told 70, near the length of a match.

**Done 22:20 UTC:** [the 10,000-piece player loses](RESULTS.md#the-10000-piece-player-loses-to-the-apps-ai-in-its-matches), the packaged one with 35.7 ± 1.5% and the larger one with 40.3 ± 1.5%. With its dial at 340 or 100 pieces the larger one is level. Told 100, the app's own network wins 52.4 ± 0.8%.

**This says how AIs do against AIs.** They hardly ever top out, and people do. Nothing here is about people.

**Checked before any match was read:** the moves, the first and second choice, against a plain numpy version of the app's AI, 240 of 240 the same; the rule against a version that steps through time, 299 of 300 made-up matches the same, the other one a hold that ended exactly as the next piece landed.

## The best perfect-ten network from random weights (25 December, 06:44 UTC, before any of its training)

For target A of point 18, asked by the coordinator. Today's network, `ten-ending-2.bin`, stands on a long line of others: a network taught on 340-piece races, 6,000 updates on 100-piece games, 18,000 for tens, then the ending. Can one simple recipe from random weights match it or beat it, and how does the rate of tens grow with core-hours? Split with Turbo7: it carries on from `ten-18000-avg1000.bin` and is adding practice on kind deals to `src/zen.c`. This is random weights, the shape and the start.

**First check: does it leave the ground?** A player that knows nothing never makes ten, so nearly all it sees is lost. What it can learn from is the exact table for the last ten pieces and games that start from an empty board with 20 to 90 to come (`tenStart`).

- **Four runs side by side, one core each:** rows only (as in the 340 recipe) and rows with columns (today's shape, 51,898 weights), seeds 1 and 2 of each. `src/pool.c` with `TEN=1 RESTART=2 TRACE=.5 RATE=.001 AVERAGE=1000 SURVIVAL=0`, and nothing imported but the exact table, which `tools/finishall.cpp` works out from the rules.
- **For 6,000 updates or 90 minutes, whichever is first.** Then the network's own play, without search, on development games from 46,000,000 on, 100,000 each, by exact chance ([`src/tenplay.c`](src/tenplay.c)), with 47,000,000 on kept for a second look (changed from 40,000,000 at 06:59 UTC, as [TENS.md](TENS.md#seeds-of-deals) lists those as used). `ten-18000-avg1000.bin` plays the same games, and so does `ten-ending-2.bin`.
- **It has left the ground if its chance is at least a tenth of today's network's.** If neither shape has, the next try starts games with 10 to 90 to come, more of them short, and with kind deals once those are in.
  - **Stopped at 3 minutes, 06:58 UTC: neither leaves the ground, and it can't.** By update 600 every network says that every board is lost, and the trainer then gives up nine in ten of the boards it meets (`TENQUIT`), so games end almost at once. No game reached an ending that could still make ten. Kind deals can't help there either, with every chance at zero.
  - **So the start is step 1 of the 340 recipe at 100 pieces:** 4,800 updates of ordinary self-play for Tetrises from random weights (`TETRIS_ONLY=1 NESFIRST=1000 RATE=.0005`, four threads, one run after the other). Then the goal is switched to ten, from those weights and nothing else (`FROM` in `src/pool.c`). The same two shapes, seeds, 6,000 updates or 90 minutes and pass mark as above. How short the first part can be is a later question.
- **A shape goes on alone if both its seeds beat both of the other's by more than two joint errors.** Otherwise both go on.

**First check, read 25 December, 08:25 UTC: half of them leave the ground, and those are nearly there already.** At 5,000 updates of tens, without search, 100,000 deals from 46,000,000, with the game's ending: rows only seed 1 0.438% (0.415 to 0.460), with columns seed 1 0.457% (0.435 to 0.480), against 0.522% (0.497 to 0.546) for `ten-18000-avg1000.bin` and 0.518% (0.493 to 0.542) for `ten-ending-2.bin`. (Corrected 11:03 UTC: these had one standard error after the ±, without saying so. They are 95% intervals now.) Seed 2 makes none in either shape. (A restart stopped one run at 5,870, so all are read at 5,000.) Neither shape wins, as each has one seed that works, and rows only trains in about 0.6 of the time.

**Why seed 2 dies, by short runs on the rows-only networks.** It isn't the side its well is on: mirrored, seed 1 still lives and seed 2 still dies. It isn't the training seed: seed 1's network lives with seed 2's pieces, and seed 2's dies with seed 1's. Seed 2's network makes a few endings that could still be a ten in the first 100 updates, then none. "Everything is lost" spreads faster than hope. On that network kind deals, a slower rate, and kind deals without giving boards up all died within 200 updates, and even deals without giving boards up (`TENQUIT=0`) took off: 70 live endings in updates 401 to 500. One run each.

**Is never giving up the cure? (fixed 08:28 UTC, before these networks exist)** Four new rows-only networks, seeds 3 to 6, 4,800 updates of Tetrises as before. Each is then trained for tens for 1,000 updates twice, with `TENQUIT` as it is and at 0. A run is alive if updates 901 to 1,000 have at least 20 live endings. `TENQUIT=0` goes into the recipe if it's alive on all four. If it isn't, longer training for Tetrises is tried next, on the ones that died.

**Read 08:57 UTC: it helps and isn't the cure.** Alive with `TENQUIT=0`: 2 of 4 (seeds 5 and 6, with 88 and 116 live endings in the last 100 updates). As it was: none of 4. Seeds 3 and 4 died both ways.

**Two more tries, on seeds 3 and 4, both with `TENQUIT=0` (fixed 09:00 UTC, before either is run):** (1) `TENGROW=1000` in `src/zen.c`: games of 20 pieces first, which need one clean Tetris to reach the exact table, growing to anything from 20 to 100 over 1,000 updates. (2) The same networks after 9,600 updates of Tetrises and not 4,800. 1,500 updates of tens each, alive as before by the last 100. A way that's alive on both is then tried on four fresh seeds, and all four must live for it to go in the recipe. If both ways are, the shorter games go first, as they cost nothing.

**Read 09:19 UTC: longer training for Tetrises revives both.** After 9,600 updates of Tetrises, seeds 3 and 4 have 103 live endings each in the last 100 updates. With short games first, seed 4 thrives (96) and seed 3 dies again. So 9,600 updates and `TENQUIT=0` go to four fresh seeds, 7 to 10, with 1,500 updates of tens each. All four must live, by the same mark.

**Read 09:54 UTC: all four live,** with 97 to 106 live endings in the last 100 updates. With seeds 3 and 4 that's six of six. So the recipe starts with 9,600 updates of Tetrises, about half a core-hour, and tens are trained with `TENQUIT=0`.

**Kind deals against even ones, from there (fixed 09:57 UTC, before any of it is trained).** Turbo7 found [no clear gain](#a-stronger-perfect-ten-network-longer-training-and-practice-on-kind-deals-fixed-25-december-0715-utc-before-any-of-its-training) on a network with 18,000 updates of tens behind it: +0.005 ± 0.006 points. Early on, when live endings are rare, it may differ. Seeds 7 and 8 go on from their 1,500 updates to 12,000, each once with even deals and once with `KINDDEALS=1`, everything else alike, one core each. Scored without search on the 100,000 deals from 46,000,000, at 3,000, 6,000 and 12,000 updates. Kind deals go into the recipe if at 12,000 the two seeds' mean difference is above 0 by more than two joint errors. The even runs are also the first part of the curve against core-hours.

**Read 11:00 UTC: kind deals stay out. They're ahead early and it doesn't last.** The game's chance of a ten in %, without search, 100,000 deals. The last column is the two seeds' mean difference, paired by deal, with its 95% interval. That covers the luck of the deals, not of the training. [Numbers](results/tens/from-scratch.csv), [differences](results/tens/from-scratch-pairs.csv).

| Updates of tens | Seed 7, even / kind | Seed 8, even / kind | Kind less even |
|---|---|---|---|
| 3,000 | 0.173 / 0.197 | 0.168 / 0.204 | +0.030 ± 0.014 |
| 6,000 | 0.393 / 0.404 | 0.412 / 0.403 | +0.001 ± 0.021 |
| 12,000 | 0.457 / 0.442 | 0.439 / 0.475 | +0.010 ± 0.022 |

At 12,000 the two seeds disagree, −0.016 ± 0.032 and +0.036 ± 0.032. The even runs have had 1.5 core-hours by then, Tetrises included, and are 0.074 ± 0.028 behind `ten-18000-avg1000.bin`.

**Rows only against rows with columns, at equal core-hours (fixed 11:03 UTC, before any of it is trained).** Seeds 7 and 8, even deals, one core a run. The rows-only runs carry on from 12,000 to 36,000. Rows with columns starts afresh by the same recipe: 9,600 updates of Tetrises, then 12,000 of tens with `TENQUIT=0`. Core-hours count both parts. Same 100,000 deals without search, at 1.5 and at 2.5 core-hours, each run read at its last saved network before that time (one every 1,000 updates).

- The shape that's ahead at 2.5 core-hours by more than two joint standard errors, on the two seeds' mean, goes on. If neither is, rows only does: it's the simpler one and takes less time a move.
- If a column run doesn't leave the ground, that counts as the zero it is.
- Rows only is scored at 24,000 and 36,000 too, for the curve.

**Read 13:46 UTC: level, so rows only goes on.** Mean of the two seeds, chance in %, 95% for the luck of the deals.

| Core-hours | Rows only | With columns | Rows less columns |
|---|---|---|---|
| 1.5 | 0.448 (12,000 updates) | 0.310 (3,000) | +0.139 ± 0.020 |
| 2.5 | 0.473 (23,000 and 25,000) | 0.468 (11,000) | +0.006 ± 0.023 |

At 2.5 the seeds disagree: −0.019 ± 0.033 and +0.030 ± 0.031. Columns catches up fast, from 0.14 behind to level in one core-hour, so it may pass later. That's worth a look at 5 core-hours, after the finish. The four networks at 2.5 also play 300,000 more deals, 46,100,000 to 46,399,999, as a tighter reading that doesn't change the choice. **Read 14:00 UTC: still level,** rows less columns +0.009 ± 0.013. The seeds do differ, −0.027 ± 0.019 and +0.045 ± 0.018, so which start a run gets matters more here than the shape. Two seeds can't settle a gap smaller than that.

The curve for rows only so far: 0.448 at 12,000 updates, 0.481 at 24,000, 0.498 at 36,000, 0.509 at 48,000 (4.0 core-hours). The last is 0.013 ± 0.029 behind `ten-18000-avg1000.bin`.

**A falling finish (fixed 13:49 UTC, before it's trained).** Seeds 7 and 8, rows only, from their state at 48,000 updates to 60,000, each twice: at the same rate, and with the rate falling in a straight line to 3% over those 12,000 (`DECAY=12000`). Both take the same hours. Scored without search on 400,000 deals, 46,000,000 to 46,399,999. The finish goes into the recipe if it's ahead at 60,000 by more than two joint standard errors on the two seeds' mean.

**Read 15:06 UTC: a falling finish doesn't help, so it stays out.** Chance in %, 400,000 deals: at the same rate 0.511 and 0.558, falling 0.507 and 0.545. Falling less same: −0.008 ± 0.012 (seed 7 −0.004 ± 0.017, seed 8 −0.012 ± 0.017). The 1,000-update average seems to do the settling already. The same-rate runs carry on, now towards 84,000 updates on cores that would be idle.

**Read 15:40 UTC: without search the recipe is level with today's networks after 4.9 core-hours.** On the same 400,000 deals `ten-18000-avg1000.bin` makes 0.537 ± 0.013% and `ten-ending-2.bin` 0.532 ± 0.013%. The two seeds' mean at 60,000 is 0.003 ± 0.015 behind the first and 0.003 ± 0.015 ahead of the second. Seed 8 alone is 0.021 ± 0.017 and 0.026 ± 0.017 ahead, but it's the better of two, so that isn't a claim for the recipe. With search is still to come.

**Rows with columns at 5 core-hours (fixed 14:54 UTC, before that training and before any reading at 60,000).** Its two runs carry on at the same rate, and each is read at its last saved network before 5 core-hours, against rows only at 60,000 at the same rate (4.9 core-hours). 400,000 deals, 46,000,000 to 46,399,999. If it's ahead by more than two joint standard errors on the two seeds' mean, the long run is with columns. Otherwise it stays rows only.

**Read 18:17 UTC: columns is ahead by the rule, so it takes the long run. The margin is thin and the seeds disagree.** Chance in %, 95% for the luck of the deals. Columns was read at 29,000 updates (seed 7, 4.97 core-hours) and 28,000 (seed 8, 4.93).

| | Rows with columns | Rows only, 60,000 | Columns less rows |
|---|---|---|---|
| Seed 7 | 0.563 | 0.511 | +0.052 ± 0.018 |
| Seed 8 | 0.537 | 0.558 | −0.021 ± 0.018 |
| Mean | 0.550 | 0.535 | +0.016 ± 0.012 |

That's 2.5 joint standard errors, but only for the luck of the deals. With one seed each way, it doesn't show that the shape is better on new seeds. Against today's networks on the same deals, columns' mean is 0.013 ± 0.015 ahead of `ten-18000-avg1000.bin` and 0.018 ± 0.015 ahead of `ten-ending-2.bin`. (Both columns runs were stopped part way by a time limit and trained again from 24,000. The second pass gave the same numbers update for update.)

**The long run (fixed 18:18 UTC, before any of it is trained).** Columns seeds 7 and 8 go on at the same rate, one core each, from 30,000 updates to 10 core-hours. Two cores are idle beside them, so rows only goes on too, from 96,000 updates to 10 core-hours, which tests the choice of shape again at no cost in time. All four are read at their last saved network before 10 core-hours, on the same 400,000 deals. Those deals chose the shape, so they serve for the curve and not as a claim.

**Changed 20:31 UTC, before any network past 5 core-hours has been scored, with search or without.** Networks for perfect tens are now [picked by games with search](#what-counts-decided-by-andrew-23-december-sydney). So, where this differs from the above, this counts:

- All four networks at 10 core-hours play today's full search on the 20,000 deals from 50,000,000, luck out, paired. The 400,000 deals without search are still scored for the curve and to spot a broken run, and decide nothing.
- **The shape is open again.** The choice at 5 core-hours was made without search. Turbo6 is playing the two columns networks from there with search, beside my rows only. The shape whose two seeds' mean is ahead at 10 core-hours, with search, by more than two joint standard errors is the recipe's. If neither is, it's rows only, the simpler one. The reading at 5 is reported and doesn't decide.
- **Another doubling, to 20 core-hours,** is trained if that shape's mean at 10 is ahead of its own mean at 5 with search by more than two joint standard errors. If it isn't, more hours aren't buying enough to see, and the recipe is the shorter one.
- **Columns seed 7 is played mirrored** (added 20:35 UTC, before any of its games with search were read). It keeps its well on the left, and the search's pruner was taught on right wells, as Turbo6 pointed out. So its board is mirrored for the network alone (`m:` before the file name), and that's the entry that counts. The other three keep theirs on the right.
- **My pick for the final test** is the network with the most perfect tens with search on those deals. It's chosen as the best of several, so its figure there isn't a claim. The final test's is.

**The test of a claim (fixed 26 December, 00:00 UTC, agreed with the coordinator, before the four at 10 core-hours are all read and before any of its games).** This takes the place of the 100,000 deals from 42,000,000 for my network. Those stay shut.

- **The pick** is as above: the most perfect tens with search on the 20,000 deals from 50,000,000 among the four at 10 core-hours. It's taught the ending as [`tenending.sh`](tools/tenending.sh) does it, same settings, seeds and late boards. It has to come out within a tenth of `k2`'s 0.02809 on the late boards held out, so at most 0.0309. If it doesn't, that's looked into before any game that counts.
  - **It didn't, for rows seed 7** (00:48 UTC, before the pick is known): 0.0358, where the limit is 0.0309. The limit came from networks with columns, which have two fifths more weights, so a coarser fit isn't a surprise. What counts is the games. So the taught network plays the 20,000 deals from 50,000,000 with search, beside itself untaught. The one with more tens goes to the test. If the pick is another network, the same is done for it.
- **The rival** is today's best, `ten-ending-3.bin`, with the same search. The network is the only difference, with the board mirrored for it if its well is on the left.
- **The deals** are 57,000,000 to 57,059,999, 60,000 whole games, luck out, paired. The rival's games there are stored, and I know its figure: 1.139 ± 0.005%. None of my networks has played them. It was confirmed as the best on those deals, so any flattery works against mine.
- **It's the new best if** it leads by more than three standard errors, at no more than 1.05 times the rival's time a move on average, on the same 200 games, one job at a time, by turns, twice. Two to three is probably, and today's stays. Read once, when all the games are in.
- **Expected:** 2 to 5% more tens. The pick is the best of four, so it'll shrink a little.

**Fresh seeds and why it works (same time).** Turbo5 trains rows-only seeds 9 to 12 from random weights to 10 core-hours by [`tenscratch.sh`](tools/tenscratch.sh), the whole recipe in one command. Checked: it repeats seed 7's first networks exactly, in both parts. They're the test of the recipe, where 7 and 8 made the choices. Seeds 7 and 8 go on to 20 core-hours here. Turbo7 tests the first suspect for why it gains more with search: that it never gives up boards that look lost (`TENQUIT=0`), where ordinary training drops nine in ten of those.

**An early look with search, asked by the coordinator (fixed 15:42 UTC, before any of its games).** Seeds 7 and 8, rows only at 60,000 updates, with today's full search (`today` in [`tentime.txt`](tools/tentime.txt)) on Turbo7's 20,000 development deals from 50,000,000, the luck of the pieces taken out by [`tentime.py`](tools/tentime.py). Beside its stored games of today's player, `k2` with and without the ending, `d1` and `d2`. Mine have no ending taught, so `k2` without it and `d1` are the like for like. Both seeds are reported. It decides nothing about the shape or the recipe, and the 100,000 deals from 42,000,000 stay untouched. It runs after the reading at 5 core-hours, so as not to disturb those hours.

**Read 19:06 UTC: the level holds with search, and the two seeds' mean is ahead of today's player on these deals.** Perfect tens in %, 20,000 deals from 50,000,000, luck out, ± is 95% for the luck of the deals. [Every setting](results/tens/from-scratch-search.csv) (that file has standard errors), [differences](results/tens/from-scratch-search-pairs.csv), made by [`tenseeds.py`](tools/tenseeds.py).

| | Perfect tens | Less today's (1.088) | Less `k2`, no ending (1.110) | Less `d1` (1.131) |
|---|---|---|---|---|
| Seed 7 | 1.119 ± 0.019 | +0.030 ± 0.026 | +0.010 ± 0.025 | −0.014 ± 0.025 |
| Seed 8 | 1.162 ± 0.021 | +0.075 ± 0.028 | +0.054 ± 0.027 | +0.032 ± 0.027 |
| Mean | 1.141 ± 0.015 | +0.052 ± 0.023 | +0.032 ± 0.022 | +0.010 ± 0.022 |

So 4.9 core-hours from random weights is level with `d1`. Seed 8 is the best of the seven here, but it's the best of several on development deals, so its lead will shrink on fresh ones. The seeds differ by 0.044 ± 0.027, which is as large as the gain on today's player, and two seeds say little about a third. Without search seed 8 led seed 7 by about the same (0.558 against 0.511), so there the cheap score pointed the right way.

The last ten pieces need no lesson, as the player counts them out.

**Judged at the end** by today's full player, the network swapped and nothing else, against 1.102 ± 0.010% on the same 100,000 deals. Better by more than two joint errors makes it the player. If it isn't, but is within a tenth, it's the simplest recipe from scratch. No test deal is touched before Turbo7 and I have each picked one network.

## A middle well, and what happens when it stops paying (fixed 22 December, 19:35 UTC, before any run)

**Done.** The well stayed in column 5 and costs about 1.3 Tetrises a race with search: [results](RESULTS.md#a-middle-well-learned-and-then-released).

Andrew's question: "what if we forced a 340 player to learn centred wells? We could make non centre tetrises score like triples. Curious about the effect on strength, and if continuing training on normal scoring reverts to edge wells or stays stuck in the middle."

- **Phase 1.** The one-phase 340 recipe from scratch, seeds 2501002904 and 1275129357, no steering. A Tetris outside columns 5 and 6 (counting from 1) pays 300, in the targets and the move choice (`CFLAGS=-DCENTRED=1`). To 8,200 updates.
- **Phase 2.** The same runs carry on with normal scoring, optimiser and games included, to 16,400 updates, and to 27,800 because the ordinary runs were kept there.
- **Measured** at 800, 1,600, 2,400, 4,000, 5,600 and 8,200, then 8,400, 8,600, 9,000, 9,800, 11,400, 13,000, 16,400 and 27,800: Tetrises by column over 24,000 pieces (`src/wells.c`), always with normal scoring. A network has a middle well if columns 5 and 6 take at least 70% of its Tetrises, and an edge well if one edge column does.
- **Strength** at 8,200, 16,400 and 27,800: the 1,000-update average, blocks 0–31, without search and with it, paired with the same two seeds trained ordinarily. Both of those keep a right well by themselves. Left-well controls exist only for other seeds, at 8,200.
- Two seeds, so only a large difference will mean anything. The borrowed pruner never saw middle wells: its losses are measured on these networks before any search score is believed.
- The two further seeds that were to test whether 2469936583 was lucky were dropped for this. That question now rests on two new seeds instead of four.

## A searching finish for the 340 record network (fixed 23 December, 00:15 UTC, before any score)

[Self-play that chooses its moves by search](RESULTS.md#self-play-that-learns-the-searching-players-values) beat ordinary training by 0.086 ± 0.018 Tetrises with search. This applies it to the best player's own network, `models/taught/five-pair-1-24000-avg3000.bin` (taught seed 1), paid for Tetrises only.

- **Runs:** two, from that network with a fresh optimiser, empty boards and pieces 601 and 602. 12,000 updates at .0001. **Controls:** two more, the same in everything but the search, from the same two starting states.
- **Judged:** the 3,000-update average, with the record search (.00115, up to three ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`), Tetrises a race, blocks 0–7, 2,048 races a player, luck out with taught seed 1 as the judge. The plain differences are given too.
- **Main test:** the two searching runs less their controls at 12,000, mean of the two pairs. **Second:** the two searching runs less taught seed 1 itself, which is what a new record needs.
- **At 4,000 updates** the searching runs meet taught seed 1 in the same races. If their mean isn't ahead, the coordinator decides whether to go on.
- **If both tests lead by more than two standard errors,** repeat on blocks 8–15 before asking for reserved races.
- Scores without search are expected to fall and decide nothing.
- **Corrected 23 December, 03:15 UTC:** the finished networks and their controls are trained for Tetrises only, so they must choose landings that way too (`TETRIS_ONLY=1`), at price .001, the price [already fixed from timing](RESULTS.md) for Tetris-trained networks. Taught seed 1 keeps NES scoring at .00115. The first look at 4,000 updates missed this and played them by NES scoring: −0.023 ± 0.023 Tetrises against taught seed 1 with luck out, −0.139 ± 0.065 plain, mean of the two. That look doesn't count. It is raced again the right way, on the same blocks, and none of those races had been read when this was written, apart from the scores of eight test races.
- **The look at 4,000 updates, raced the right way:** the two are +0.167 ± 0.023 ahead of taught seed 1 with luck out (+0.117 ± 0.069 plain), so both go on. Against [Tetris-only 1](models/taught/tetris-only-1-24000-avg3000.bin) in its [stored races](results/tetrises-or-nes/search.csv.gz) on the same blocks they're level: −0.003 ± 0.024 with luck out, +0.066 ± 0.074 plain.
- **Added 23 December, 04:50 UTC, before training ends:**
  - **Price from timing.** The two searching runs get one price and the two controls another, each set so that a move takes as long as taught seed 1's at .00115. That's 32 rounds at .001 and .00115 on a quiet machine, with no scores read. This replaces the fixed .001 at 12,000 updates.
  - **Changed 23 December, 06:00 UTC, before any score at 12,000 was read:** the prices match network evaluations a move, not seconds. The timing was too noisy, ± 6% a pair, and would have given the searching runs about 20% less search. Counts are exact, and on a quiet stretch 3.4% more of them took about 3.5% longer. Over 128 races on block 16, taught seed 1 at .00115 uses 963 a move. The searching runs match that at **.00106** and the controls at **.00102**. Tetris-only 1 at its stored .001 uses 6% more, which counts against the searching runs.
  - **Third yardstick:** the two searching runs less Tetris-only 1, now the best network, from the same stored races (price .001). A new record needs this lead too, so blocks 8–15 are raced only if all three comparisons lead by more than two standard errors.

**Done, 23 December, 06:45 UTC:** it beats its controls by 0.059 ± 0.019 and taught seed 1 by 0.192 ± 0.024, but Tetris-only 1 by only 0.023 ± 0.023, luck out. By the rule above, no races on blocks 8–15 and no reserved races ([results](RESULTS.md#a-searching-finish-for-the-record-network)).

## Is the four-network teacher better with search? (fixed 23 December, 03:00 UTC, before any race)

Averaging four networks makes [22.60 Tetrises without search](RESULTS.md#looking-for-a-stronger-teacher), but gains from averaging have mostly vanished [once the player searches](RESULTS.md#averaging-doesnt-help-with-search). This decides what teaches the next round.

- **Players,** 340 pieces, blocks 0–7, 2,048 races each: taught 1, taught 2, Tetris-only 1, Tetris-only 2 (`models/taught/{five-pair,tetris-only}-{1,2}-24000-avg3000.bin`), the taught pair averaged, the Tetris-only pair averaged, and all four averaged.
- **Same search for all, not equal time:** price .00115, up to three ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`. Time a move is reported. The taught networks and their pair play by the NES scores they were trained on; every player with a Tetris-only network in it plays for Tetrises only.
- **Luck is taken out** with taught 1 as the judge, and the plain numbers are given beside it.
- **It passes if all four together beat the best single network by at least 0.10 Tetrises and by more than two standard errors,** luck out. The best single is the one with the highest score here, luck out. Picking it on the same races favours the single slightly, so a pass is safe.
- The pairs are there to explain the answer; they don't decide it.

**Done: it doesn't pass,** +0.04 ± 0.03 ([results](RESULTS.md#the-same-teachers-with-search)).

## Can the network learn what happens 3 to 30 pieces later? (fixed 23 December, 04:30 UTC, before any label)

[Most of what search misses shows up between 3 and 30 pieces later](RESULTS.md#how-much-is-left-to-gain-at-340-pieces). This is a cheap test of teaching it to the network directly. The network is `models/taught/tetris-only-1-24000-avg3000.bin`, playing for Tetrises only throughout.

- **Labels** ([`src/headroom.c`](src/headroom.c)): at positions from its own races, the search's choice and up to three rivals within 75 points, valued two pieces ahead, are each played on for 10 pieces with the same pieces by the cheap search (two ahead, .01). Luck is taken out, and the network's value stands for the rest. A few playouts a landing, on as many positions as an hour on four cores gives.
- **Fits** start from the network and learn the differences between the landings of a position, held to the network's own values elsewhere. Two kinds: labels after 3 pieces and after 10. Settings, stopping point and kind are chosen on validation races, never on the test.
- **Test:** positions from separate races, only those with a rival, played by the record search (.00115, up to three ahead), with 64 playouts a landing. For the gap between each rival and the choice, what does the two-ahead search miss, compared with the playouts? Its error variance has the playouts' own noise removed (halves multiplied) and is measured after the best straight line for each network, so that shrinking all gaps earns nothing.
- **Pass: with the new network that error variance falls by at least 15%, and by more than two standard errors over races.** Perfect choices at 10 pieces were estimated at about 1.9% of the maximum, 0.65 Tetrises. (Corrected at 07:03 UTC, after the test: 1.1%, 0.37 Tetrises, so 15% would be worth about 0.06.) The loss from near-ties goes roughly as the error variance, so 15% would be worth about 0.1 Tetrises.
- **Also needed:** choosing by the new network's two-ahead values mustn't lose, by the test's playouts, against choosing by the old one's (the mean change is at least 0). It's too noisy to ask for more.
- **If it passes,** two fits with other seeds are raced with search, luck out, against the network itself. **If not, it stops there.**

**Done: it doesn't pass,** −10.4 ± 1.7% ([results](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later)).

**An exploratory race, decided after the test failed** and approved by the coordinator (fixed 23 December, 05:53 UTC, before any race). Does this error measure turn into Tetrises at all? The network tested, `models/playouts/tetris-only-1-searchfit.bin`, against Tetris-only 1. 340 pieces, blocks 0–15, 4,096 races each, once. Both use the record's search: Tetris-only 1's own pruner and table, price .0002, up to three ahead, `-DMEMO=18 -DFAST=1 -DWAYS=1024 -DTETRIS_ONLY=1`. Paired Tetrises with the luck out, judged by taught seed 1; the plain difference beside it. **If it leads by at least 0.04 and by more than two standard errors, four times the labels are made and trained through the search. Otherwise the idea is closed.**

**Done: it leads by 0.090 ± 0.018** (+0.076 ± 0.055 plain), so it goes on ([results](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later)).

**Four times the labels** (fixed 23 December, 06:25 UTC, before any new label is used). The same labels from the same network, to about 440,000 positions. The same fit through the search (rate .0003, `HOLD=.03 LEVEL=.1 FREE=1 MARK=10`), for 12,000 steps in place of 3,000, with two seeds. No other setting is tried.
- **Test:** the error variance on 3,000 or more new test positions, seeds 40001 on, for each seed. Expected about 15%.
- **Races:** both seeds, whatever the test says, 4,096 each on blocks 0–15 against Tetris-only 1's races above, with the record's search. Each is raced at the price that gives it Tetris-only 1's network evaluations a move, within 3%, set on block 60 without looking at scores (changed at 06:25 UTC from clock times, at the coordinator's request). The fit is also scored on the validation races at two and three times the labels, with the steps in proportion, to stop early if it flattens. Luck out by taught seed 1, plain beside it.
- **Main result:** the mean of the two seeds' leads. It's worth a second round, labels from the new network's own play, if that is more than the 0.09 of the first fit. The better seed isn't picked for a record on these races alone.
- **Expected, written at 07:05 UTC before any of these fits:** a lead of +0.06 to +0.13 Tetrises.
- **Fixed at 08:54 UTC, before the races:** the error variance falls by 16.0 ± 1.9% and 16.6 ± 2.0% on 3,418 fresh test positions. Both networks (`models/playouts/tetris-only-1-searchfit-440k-{1,2}.bin`) race at price .00026: 947 and 949 network evaluations a move against 961 for Tetris-only 1 at .0002, over 128 races on block 60.
- **Result:** the mean lead is +0.074 ± 0.016 Tetrises, luck out, both seeds alike. That's in the expected range but under the 0.09 a second round needed ([results](RESULTS.md#four-times-the-labels)).

## Why doesn't less error make more Tetrises? (fixed 23 December, 09:44 UTC, before any of its positions)

**Done:** past the first playout fit, less error bought almost nothing: +0.013 ± 0.006 Tetrises a race for four times the labels and −0.010 ± 0.008 for adding the search's opinion. Next I'd label the moves where networks disagree ([results](RESULTS.md#where-less-error-goes-move-by-move)).

Labels from playouts cut the search's error on test positions by 10%, and four times as many by 16%. The races don't follow: +0.090 ± 0.018 Tetrises for the first network, +0.074 ± 0.016 for the second two. Where does it go, and what would pay better?

**What's already known, before anything new is played.** The changed choices on 3,418 test positions are worth 0.57 ± 0.2 points each for the second networks. 42% of moves have a rival, so that's about 80 points a race, 0.07 Tetrises, just what they raced. For the first network it's 0.16 ± 0.22, about 0.02, and it raced 0.09. So the second networks aren't short of what the test says. The odd one is the first network's race, which may have been lucky. Topping out isn't it either: the extra races that top out do so with 0 to 10 pieces to come, and those with more than 40 to come number 79 and 98 against 83.

**The measurement** ([`src/changes.c`](src/changes.c)). What a new network gains over an old one is exactly the sum, over the moves of the new one's own races, of how much better its choice is than the old one's there, if the old one plays on from both. The two agree on about 98% of moves, so only the rest need playing on. That has far less noise than racing them, and says where each point comes from.

- **Three pairs:** the first network against Tetris-only 1; four times the labels, seed 1, against Tetris-only 1; and four times, seed 1, against the first network. The new network's races, 1,500 each, 340 pieces, seed 42001, the same pieces for all. Both choose with the races' search (.0002, or .00026 for four times the labels; up to three ahead). Every move where they differ is played on 16 times from each landing, same pieces, by the old network's cheap search (two ahead, .01) for 30 pieces, luck out. Seeds 42001 to 42099 are mine.
- **Main numbers:** the gain a race after 10 and after 30 pieces, for each pair, beside the races. Expected error at 30 pieces: about 0.01 Tetrises. If the third pair is at 0.03 or more, less error did mean more Tetrises, and the races hid it. If it's within two errors of 0 and under 0.03, it didn't.
- **Splits, named now:** pieces to come (over 200, 60 to 200, under 60); [the holes rule](RESULTS.md#where-the-rest-of-the-headroom-is); how far apart the old network's search puts the two landings (under 10 points, 10 to 30, more). Also how many changes are for the worse, with the playouts' noise taken out.
- **Weak points:** the player that plays on is weaker than the one that raced, and after 30 pieces the old network's value stands for the rest. So a gain that only it can't see is missed.
- **Result to end with:** one or two changes to the targets, weights or search, with the gain I'd expect from each.
- **Taken over by Turbo8 at 11:11 UTC and started again, with two changes, before any result was read:**
  - **The choices now use the pruner and table the races used** (Tetris-only 1's own). The script had an older pruner and table, against the plan above. Its 125 races a pair are dropped. The playouts still use the player that made the training labels.
  - **Two more pairs,** for the network taught by [both kinds of label](RESULTS.md#taught-by-both-the-searchs-opinion-and-playouts) (`PLAY=15`, price .00025): against Tetris-only 1, and against four times the labels, seed 1. It leaves less error still and raced level with it. The same rule as for the third pair: 0.03 or more says less error did mean more Tetrises.
  - [`tools/changes.sh`](tools/changes.sh)` DIR FO NO NF BO BN` runs it, then `python3 tools/changes.py DIR/out 1500 OUT.csv` adds up. Nothing is added up before all 1,500 races of every pair are done.
- **Ruled out:** choices made once a board is in trouble. [Turbo2's test](RESULTS.md) found that the network with search underrates those boards, and that searching harder there gains nothing. The choices that lead there weren't tested.
- **Suggestions from others, untested:** labels were made only where a rival was within 75 points, on the old network's races, and end in the old network's own value; the pruner and the table of settings are also the old network's (Turbo3).

## Would a second round of playout labels gain again? (fixed 23 December, 07:00 UTC, before any of its labels)

**Changed at 09:42 UTC, before any fit:** the races gave a lead of 0.074 Tetrises, under the 0.09 a second round needed, so no more labels will be made whatever this says. The coordinator keeps it as information, and Turbo2 makes the four fits as well.

[Labels from playouts](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later) made by Tetris-only 1 taught it to search better. Do labels made by the improved network, on positions it reaches itself, teach more than the same number of further labels from Tetris-only 1? This decides which kind to make next. Turbo2 makes the labels and the test, Turbo3 the fits.

- **Only if there is a better network:** seed 1 of the four-times fit above, called N1, leads Tetris-only 1 in its races by more than two standard errors, or passes on error by 15%. It's seed 1 whichever seed does better. If it does neither, this isn't run.
- **New labels:** 200 chunks of 1,000 positions by N1 from its own races, seeds 14001 on, by [`tools/playout_labels.sh`](tools/playout_labels.sh) with only the network changed.
- **Old labels:** 200 chunks by Tetris-only 1 that N1 hasn't been trained on, the first complete ones of Turbo2's made after the four-times set closes.
- **Fits:** both kinds separately, each from N1 with its stored search values and leaves remade by N1. Settings as for four times the labels, 5,500 steps, two seeds each.
- **Test:** 7,200 positions with a rival from N1's own races, seeds 50001 on, with the settings of the first test: races at .00115 up to three ahead, 64 playouts a landing at .01 two ahead, `STEP=12 GAP=75`, 10 pieces. Every third chunk is played on for 30 pieces, and gives the values at both 10 and 30.
- **Main test:** [`tools/playfit.py`](tools/playfit.py)'s error variance against N1's own, after 10 pieces. How many points further does it fall with new labels than with old, mean of the two seeds, errors by resampling races?
- **Second:** the same after 30 pieces, on the chunks that go that far. The main test is tilted towards the new labels, since its playouts and the new labels both end in N1's own values. After 30 pieces that matters less.

| Main test | After 30 pieces | Then |
|---|---|---|
| New ahead by more than two standard errors | New not behind | The next full set is made by N1 |
| New ahead by more than two standard errors | New behind | Race the two fits before making more labels |
| Anything else | | Go on with labels from Tetris-only 1 |

- **If neither kind lowers N1's error by two standard errors,** neither is worth making more of, and the coordinator decides.
- **An unclear result isn't "no difference".** The error on the difference should be about ±1 point, and 200 chunks add only a fifth to the 1,040 N1 has seen, so a true lead under about 2 points will probably come out unclear.
- This measures error, not Tetrises. A better network still has to win its races.

**Done, 00:25 UTC on 24 December: neither kind lowers N1's error,** +0.8 ± 1.3% with new labels and −0.3 ± 1.3% with old, new less old +1.0 ± 1.7 points ([results](RESULTS.md#a-second-round-of-labels-from-a-taught-network-no-gain)). By the rule neither is worth making more of. The test came to 7,799 positions, not 7,200.

## Does the best player misjudge boards in trouble? (fixed 23 December, 09:46 UTC, before any run but a 24-race test of the program)

Races that top out with 20 or more pieces left cost the improved players up to about 0.22 Tetrises a race, 0.15 of it from the 1.2% that die with 100 or more left. For networks trained by NES score it's about 0.13 in all. (Each lost piece is charged at the player's average in finished races, so these are rough upper estimates.) Is that bad luck, or does the player get it wrong? Such boards are rare in training.

- **Player:** `models/playouts/tetris-only-1-searchfit-440k-1.bin` with the record's search at .00026.
- **In trouble** means at least one hole and the second-lowest column at 10 or more. The rule looks only at the board. In 8,192 stored races of four other networks it held on 1.0% of moves and in 39% of games with 60 or more pieces left, and came before 127 of 128 deaths there, by 18 pieces in the middle case. The other rules tried were by height, holes, lowest column and filled cells.
- **Boards:** the first in trouble with 60 or more pieces left in each of 4,800 races (seeds 60001–60048 of [`tools/trouble.sh`](tools/trouble.sh)), about 1,800, and an ordinary board with the same pieces left from the next race. None of these may later train a network.
- **Played on** four times each to the end of the race, with the same fresh pieces for every way of playing and the luck out. They differ only on boards in trouble, every time one comes up: the player; its price a 10th and a 100th; the NES-trained network, taught seed 1, choosing with its own search; and, without search anywhere, the player and the NES-trained network.

**1. Does the network overrate trouble?** The result less the network's value, for boards in trouble less ordinary ones, with and without search. Search beats the network's values on every board, so only the difference counts. Times the share of races that get into trouble, that's Tetrises a race.
**2. What is reachable?** Each other way less the player, times the same share: Tetrises a race that changing only those moves would give.

| Result | Then |
|---|---|
| With search, trouble is overrated by 0.03 Tetrises a race or more, and by more than two standard errors | Train on with a quarter of the games starting on such boards, against a control |
| The NES-trained network's choices gain as much, with search | The same |
| More search there gains as much | Race it at equal time. It needs no training |
| None | Stop: early deaths are mostly luck or fair risks |

- Errors are from resampling races. Three ways are tried against the player with search, so one barely over two standard errors is weak, and a race decides.
- **Overrating isn't the same as Tetrises to be won.** It says how surprised the network is, not whether a better choice existed. The second part measures choices, but only once in trouble, not the ones that led there.

**Done, 11:01 UTC: none of the three marks is met, so it stops.** With search the network underrates trouble, by 0.048 ± 0.009 Tetrises a race. More search there gains 0.001 ± 0.002, and the NES-trained choices lose 0.008 ± 0.004 ([results](RESULTS.md#boards-in-trouble-arent-misjudged)).

## The dial with search at 10,000 pieces (fixed 23 December, 01:15 UTC, before any race)

On blocks 0–3 (1,024 races, the same pieces for all) the dial with search made 657.3 ± 2.1 Tetrises and 70.87% of the maximum score, against 622.3 ± 5.1 and 67.01% for the player [confirmed before](RESULTS.md#10000-pieces-confirmed). It takes about twice that player's time a move. This confirms it once, on blocks 136–137. No saved result, script or note in this repo had used them. The coordinator approved this run before the start.

**Players,** 512 races each (all of both blocks), 10,000 pieces, the same pieces for all, each played once:

| | Network | Search | Quiet-core time a move |
|---|---|---|---:|
| 1. dial | `models/tetris-rc-high-dial-1.bin` | best 3 landings, one piece ahead, every move (`SEARCH=3`) | 0.76 ms |
| 2. confirmed at .002 | `models/student-h500-seed2-20596.bin` | adaptive, two pieces ahead, `PRICE=.002` | 0.72 ms |
| 3. confirmed at .01 | the same | the same at `PRICE=.01`, as it was confirmed | 0.37 ms |

- The dial's price of a life is set each move to pieces left × Tetrises a piece at that price, ×1 (`MOVE=1`), from its own table without search, `results/dial/rate-table-high-1.csv`. Half and a quarter of that price are level with it so far, on 32 races each.
- Players 2 and 3 use `PRUNE=99,.8`, `models/pruner/student-medium.net` and `models/adaptive/student-two-ahead.txt`.

**Tests,** paired, in Tetrises a race, with NES score beside them: the main one is 1 less 2 (equal time), the second 1 less 3.

- **Luck** is judged by `models/tetris-rc-high-dial-1.bin` through `src/dialluck.c`, at slope 1, so nothing is fitted. The judge is also player 1. Any judge leaves the mean alone at slope 1. A poor one only leaves more error.
- **The difference less luck decides,** at more than 2 standard errors. The plain difference is always given beside it.
- **If only the difference less luck is clear,** it's confirmed as long as the plain one is within 2 of the plain one's standard errors of it. **If they're further apart than that,** the result is unresolved, whatever either says.
- **Expected errors:** about ±3 less luck and ±7 plain on the main test, from development races. At equal time those gave +22.5 ± 7.4 plain (480 races).
- **No partial results are read.** `tools/longconfirm.py` holds the rule and refuses to run on fewer than all 1,536 races.
- A win confirms this network, not the recipe. The dial's second seed isn't in the test.

**Done:** clear on both tests, +19.6 ± 2.4 Tetrises less luck (+21.4 ± 7.2 plain) at equal time and +37.3 ± 2.8 (+49.8 ± 8.3) over the player as it was ([results](RESULTS.md#the-dial-with-search-confirmed-at-10000-pieces)). So 136–137 now counts as used at 10,000 pieces.

## The larger dial at 10,000 pieces (fixed 23 December, 16:35 UTC, before any race)

In development the [larger high-rate dial](results/dial/larger-high-plan.md) with its own pruner, searching two ahead, made 682.7 ± 5.9 Tetrises. This tests it once against the [record player](RESULTS.md#the-dial-with-search-confirmed-at-10000-pieces) at equal time. The coordinator approved this one run at 16:36 UTC, before the start.

**Players,** 1,024 races each, all of blocks 132–135, 10,000 pieces, the same pieces for both, each played once:

| | Network | Search, every move | Quiet-core time a move |
|---|---|---|---:|
| 1. larger | `models/tetris-s24-36-24-96-high-dial-1.bin` | best 3 landings, two pieces ahead with 1 reply each, `models/pruner/larger-high-dial-1.net` at `PRUNE=99,.8` | 1.01 ms |
| 2. record | `models/tetris-rc-high-dial-1.bin` | best 4 landings, one piece ahead (`SEARCH=4`) | 1.04 ms |

- The record player was confirmed with its best 3, at 0.79 ms. It gets a fourth so that it has at least as much time. **That doesn't weaken it:** best 4 less best 3 is −1.1 ± 1.7 Tetrises less luck (−5.3 ± 7.3 plain) on 160 paired development races, block 1, races 0–159 ([races](results/dial/larger-high-10000.csv)). The coordinator's rule was to keep best 3 only if best 4 was worse by more than 2 errors.
- Each player's price of a life is pieces left × Tetrises a piece at that price, from its own table: `results/dial/rate-table-larger-high-1.csv` and `results/dial/rate-table-high-1.csv`.
- **Blocks 132–135 were used once before,** at 10,000 pieces, to confirm the horizon-500 network. No dial, pruner or search setting here was trained, picked or tried on them. **136–137 are left out** because the record player earned its record there.

**One test,** paired, in Tetrises a race, with NES score beside it: 1 less 2.

- **Luck** is judged by `models/tetris-rc-high-dial-1.bin` through `src/dialluck.c`, at slope 1, so nothing is fitted. The judge is player 2's network, which leaves the mean alone.
- **The difference less luck decides,** at more than 2 standard errors. The plain difference is always given beside it. If the two are more than 2 of the plain one's standard errors apart, the result is unresolved.
- **Expected errors:** about ±1 less luck and ±3.5 plain.
- **No partial results are read.** `tools/largerconfirm.py` holds the rule and refuses to run on fewer than all 2,048 races.
- A win confirms this network with its pruner and search, not the recipe. There is no second seed yet.
- **Topping out:** the two-ahead players topped out in 13–14% of the deciding races on block 1, against 5% for high dial 1 on block 3. Harder pieces don't explain it: the record player topped out in 7.5% on both sets. Races that swap the players across the two sets are half done and finish after this run.

**Done, 19:44 UTC: a clear lead,** +27.8 ± 0.9 Tetrises less luck, +29.8 ± 3.3 plain ([results](RESULTS.md#the-larger-dial-with-search-confirmed-at-10000-pieces)). So 132–135 has now been used twice at 10,000 pieces.

## The better search at 1,000 pieces (fixed 23 December, 03:31 UTC, before any scored race)

[The better search](RESULTS.md#better-search-with-the-same-network) makes 0.17 more Tetrises at 340 pieces in equal time. Does it help at 1,000? Both players are the record network, `models/taught/five-pair-1-24000-avg3000.bin`, planning 340 ahead.

| | Record at 1,000 | Better search |
|---|---|---|
| Price | .0014, as confirmed | .0004 |
| Table | `models/adaptive/run1-three-ahead.txt` | `models/adaptive/taught-five-pair-1-24000-avg3000-three-ahead.txt` |
| Pruner, `PRUNE=99,.8` | `five-642556484-8200-medium.net` | `taught-five-pair-1-24000-avg3000-medium.net` |
| Extra build flags | none | `-DMEMO=18 -DFAST=1 -DWAYS=1024` |

- **Equal time.** At .0004 the better search takes 1.02 ± 0.02 times as long, by 156 races each on block 60, the two alternating race by race on each core. At .0003 it takes 1.13 and at .00035 1.05. It's a higher price than the .0002 used at 340 pieces, because remembering boards saves less: until 340 pieces are left each move plans one piece further than the last, so little carries over. No scores of the timing races were looked at.
- **Races:** 4,096 for each on blocks 0–15, once, the same pieces for both. The better search was chosen on blocks 16–23 and checked on 24–31.
- **Main measure:** Tetrises a race, paired, with the luck out. The judge is the record network without search, `src/luck.c` with `RACE_H=1000`. The plain difference and NES score are beside it, and average luck for each player.
- **Size:** the error should be about ±0.12 with luck out and ±0.17 plain. That sees a gain of 0.32 four times in five, and 0.4 at over three standard errors.
- **It helps** if the gain with luck out is more than 2 standard errors above 0 and the plain gain is within 2 of its own standard errors of it. If so, a confirmation on reserved blocks is proposed to the coordinator.
- `MEMO` now works when a race is longer than the plan: the game shown to the pruner is part of what's remembered. Play is the same with and without it, move for move, over 4,000 moves.
- No partial results are read.
- **Done, 04:55 UTC: it helps.** +0.31 ± 0.08 Tetrises with luck out, +0.19 ± 0.17 plain ([results](RESULTS.md#better-search-at-1000-pieces-not-confirmed-yet)). The first start, at 03:31, was stopped after about two minutes, unread, because the luck step couldn't find its network. The run counted here started from nothing at 03:34.

**Proposed confirmation. The coordinator answered at 04:56 UTC: settle the network first, then confirm network and search together, once.** Blocks 138–153 stay set aside for that. The plan as proposed: the same two players and settings, blocks 138–153, which no note or saved race has used: 4,096 races of 1,000 pieces each, once. The test is the same: Tetrises, paired, luck out, same judge. It's confirmed if that's more than 2 standard errors above 0 and the plain gain is within 2 of its own standard errors of it. Expected error ±0.08, so a true gain of 0.31 passes the first part about 97 times in 100, and one of 0.2 about 7 in 10. It takes about 80 minutes on four cores.

## The simple recipe at full length, paid for Tetrises (fixed 23 December, before any race)

Paid for Tetrises only after 1,000 updates on line scores, the [simple recipe](RECIPE.md#paid-for-tetrises-only) makes 0.17 ± 0.06 more Tetrises a race than the same recipe paid for NES score, at 8,200 updates and without search. Does that hold at 27,800 updates, with search?

- **Runs:** seeds 2469936583, 2501002904 and 1275129357 from random weights to 27,800 updates, constant rate .0005, `-DTETRIS_ONLY=1 -DNESFIRST=1000 -DAVERAGE=1000`, steered to a right well at 2,400 (`STEER=2400`). Their twins paid for NES score are `models/onephase-SEED-27800-avg1000.bin`, all with a right well of their own. The fourth pair is seed 642556484, both sides carried on to 27,800 from the steered 8,200-update states of the recipe's own test. The network scored is the 1,000-update average at 27,800, whatever the curves show.
- **Races:** 340 pieces, blocks 0–7, 2,048 races a network, once, the same pieces for all. Up to three pieces ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`. Each network chooses landings by what it was paid for: the twins by NES score at price .001, the new ones by Tetrises only (`TETRIS_ONLY=1`).
- **Equal time.** The new networks' price is set by timing on block 60, both sides alternating on one quiet core, within 5% of the twins' time a move. One price for all four. No score of a timing race is looked at before the price is fixed.
- **Price, fixed at 08:49 UTC on 23 December from [timing](results/tetris-full/timing.csv) alone, before any of the new networks' races with search:** .00088, at 1.02 ± 0.04 of the twins' time a move, over 40 rounds. At .001 it was 0.925 ± 0.025, over 24.
- **Main measure:** Tetrises a race, new less twin, with the luck out and `models/taught/five-pair-1-24000-avg3000.bin` as the judge. The error is the spread between the four pairs. The plain difference, NES score, Tetris rate and topping out are given beside it.
- **Better** means at least +0.10 averaged over the four pairs, with at least three of the four ahead. Anything else is "not shown to be better". All four pairs count, whatever happens in training, unless a run locks up with every board full, which is reported as a failure of the recipe.
- **How far from the best:** the same new networks against taught seed 1 at price .00115 on the same races. This describes the gap and decides nothing.
- **Without the residual layer and the survival output** (Turbo7's runs, added before any race): the same four seeds, flags and steering, plus `-DRESIDUAL=0 -DSURVIVAL=0`, against the new networks above as their unchanged pairs. Same races, search and judge, and one price of their own set by timing in the same way. The parts can go at full length if the mean over the four pairs is -0.10 or better. They stay if it is below -0.10 by more than twice its error. Anything else is unresolved. These runs decide nothing about the first question.
- **If three pairs finish well before the fourth,** they may be reported as three of four, but the rule is applied only to all four.
- **Result: better,** +0.22 ± 0.02 over the four pairs, all four ahead. Level with taught seed 1, 0.00 ± 0.02. [Table](RECIPE.md#at-full-length-with-search).

## Rows only at full length (fixed 23 December, 08:25 UTC, before any of these runs)

[At 8,200 updates](RECIPE.md#reading-the-board-by-rows-only) reading the board by rows only is level with search at equal time, 0.16 ± 0.04 Tetrises worse without it, and takes 0.46 times as long to train. Does that hold at full length?

- **Runs:** `-DCOLF=0` on top of the recipe without the residual layer and survival output (RS), everything else as in [the full-length runs](#the-simple-recipe-at-full-length-paid-for-tetrises-fixed-23-december-before-any-race). Seeds 2469936583, 2501002904, 1275129357 and 642556484, steered to a right well at 2,400. The other side is `models/RS-SEED-27800-avg1000.bin`. The network scored is the 1,000-update average.
- **Two marks from the same runs.** 27,800 updates is the equal-updates test and the one the rule is about. The runs then carry on to equal training time. **Changed at 09:25 UTC, before any of these networks was raced:** this said 60,400, from the published 0.46. But with four runs at once on this machine, as RS was trained, 2,400 updates of rows only took 0.60 of RS's time (640 seconds against 1,070), so 60,400 would be far more than equal. The mark is now where a run reaches 12,229 seconds, the mean that the three RS runs trained from the start here took for 27,800. It's worked out from the seconds in the logs at about 24,000 updates, one mark for all four, rounded to 200. Expect about 46,000. **Set at 10:55 UTC, still before any race: 52,800.** The logged seconds turned out not to be comparable, because this machine's speed drifts by up to 1.6 times over hours. They gave anything from 48,000 to 58,000. So both trainers were timed side by side instead, two of each at once, swapping cores: rows only takes 0.523, 0.531 and 0.528 of RS's time an update in three rounds, and 27,800 / 0.527 is 52,800.
- **Races:** with search, 340 pieces, blocks 0–7, 2,048 a network, once, the same search and pieces as RS, which plays at price .0007. Rows only gets one price for all eight networks, both marks, within 5% of RS's time a move, from timing alone on block 60 before any search score is seen. Tetrises a race, luck out with taught seed 1 as the judge. The error is the spread between the four pairs.
- **Price, fixed at 13:06 UTC from [timing](results/tetris-full/rows-timing.csv) alone, before any search race:** .00048. At .0005 rows only took 0.973 ± 0.016 of RS's time a move over 15 rounds, and time falls with about the 0.6th power of the price, so .00048 should be close to 1.00. The networks at 27,800 take a little less time than those at 52,800, about 0.96 against 1.04, both within the 5%.
- **The columns can go at full length** if rows only at 27,800 averages −0.10 or better. They stay if it's below −0.10 by more than twice its error. Anything else is unresolved.
- **At equal training time,** rows only is called better if it averages at least +0.10 with three of the four pairs ahead. Anything else is "not shown to be better". This can't overturn the rule above.
- **Beside it:** the difference without search (blocks 0–31, 8,192 races), Tetris rate, topping out and NES score. A run that locks up with every board full is reported as a failure of the recipe. Four seeds, and none are added.

## Where does rows only top out? (fixed 23 December, 14:50 UTC, before training)

The [four rows-only networks](RECIPE.md#rows-only-at-full-length) gained 0.097 ± 0.010 Tetrises a race with search from 27,800 to 52,800 updates. The same four carry on from their saved states, nothing changed.

- **Marks:** 79,200 updates (1.5 times 52,800) for the shape of the curve, and 105,600 (twice) for the rule. The network scored is the 1,000-update average.
- **The learning rate stays at .0005 the whole way.** It was constant from the start, with no schedule that ends at 52,800, so a plateau wouldn't be a schedule running out. It could still be this rate's own ceiling: a lower rate late on might go further, and this doesn't test that.
- **Races with search:** as before, 340 pieces, blocks 0–7, 2,048 a network, once, luck out with taught seed 1 as the judge, the spread between the four seeds as the error, against the same seeds at 52,800. Price .00048 as theirs, if timing on block 60 puts each new set within 5% of their time a move. Otherwise a price is set from timing before any score is seen.
- **Topped out** means that 105,600 less 52,800 is below +0.05, about half of what the last doubling gave, and that adding twice its error still leaves it below +0.05. **Still climbing** means at least +0.05 and more than twice its error above zero. Anything else is unresolved. The gain without search (blocks 0–31, 8,192 races) and the 79,200 mark are given beside it and decide nothing.
- **Result, 21:00 UTC: still climbing, only just.** 105,600 less 52,800 is +0.062 ± 0.011, all four ahead. The two halves gave +0.040 ± 0.018 and +0.022 ± 0.008. [Table](RECIPE.md#where-rows-only-tops-out).
- **The gap to the best player:** one comparison, the four at 105,600 against `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` on the same races. The best player keeps its own settings: price .00028 with Tetris-only 1's pruner and table. The four use the same pruner and table, at one price that takes the same time a move by the clock within 5%, set side by side on block 60 before any score. So only the networks differ. It describes the gap and decides nothing.
- **Prices, fixed at 19:05 UTC from timing alone, before any search race:**
  - **.00048 for the first comparison.** Over 40 rounds taking turns, the 79,200 set takes 1.02 ± 0.02 times the 52,800 set's time a move and the 105,600 set 1.03 ± 0.03. The first 16 rounds had given 1.11 ± 0.03 for 105,600, so I timed 24 more on other races before deciding.
  - **.000058 against the best player.** Rows only takes 0.94 ± 0.02 of its time at .000065 and 1.08 ± 0.03 at .00005, and this is the point between them. The best player's stored races on blocks 0–7 are used: my build repeats eight of them exactly.
- **Gap to the best player, 21:30 UTC:** −0.265 ± 0.023 at equal time (0.99 ± 0.02, timed afterwards at the exact price). [Table](RECIPE.md#the-gap-to-the-best-player).
- A run that collapses is reported as it is. No seeds are added.

## Rows only: a finish at a falling rate (fixed 23 December, 21:50 UTC, before training)

**Done, 23:00 UTC: no gain,** +0.000 ± 0.018 with search, luck out. It doesn't join the recipe ([results](RECIPE.md#a-finish-at-a-falling-rate-gains-nothing)).

The four rows-only networks trained at .0005 throughout, and [the last stretches added little](RECIPE.md#where-rows-only-tops-out). Is that the rate's ceiling? Requested by the coordinator.

- **Training:** from the saved states at 105,600, 12,000 more updates, to 117,600. The rate falls in a straight line from .0005 to .000015 (`-DDECAY=12000`, the trainer's own finish, which ends at 3%). Everything else is unchanged, and the network scored is still the 1,000-update average. Nothing else is tried, whatever it gives.
- **Races with search:** as [before](#where-does-rows-only-top-out-fixed-23-december-1450-utc-before-training): 340 pieces, blocks 0–7, 2,048 a network, once, luck out with taught seed 1 as the judge, price .00048. The other side is the same seeds at 105,600, whose races there are stored. The error is the spread between the four pairs. If timing on block 60 puts the new set more than 5% from the old set's time a move, it gets a price of its own before any score is seen.
- **It joins the recipe** if it gains at least +0.03 and more than twice its error. Otherwise it doesn't.
- **What this can't tell apart:** the falling rate and the 12,000 updates themselves. The last 26,400 at .0005 gave +0.022 ± 0.008, so 12,000 more might give about +0.01.
- **Beside it, deciding nothing:** the gain without search (blocks 0–31, 8,192 races), NES score, Tetris rate and topping out.
- **Expected:** +0.02 to +0.04. Turbo4 got +0.029 ± 0.018 from 24,000 updates at a flat .0001. A sharp finish [lost to averaging](RECIPE.md#the-finish-a-running-average-beats-it) in the older recipe, but that was instead of the average and not with it.

## What size should rows only be? (a proposal, 23 December, 22:35 UTC: timing only, nothing trained, not approved)

**About 153,000 weights, 24 filters / 48 row / 160 hidden, takes the best player's network's time a move at the same price.** That's 4.7 times the weights of rows only now and 4.3 times the training time an update. Whether it's stronger for the time isn't known, and there's a cheap test before paying for it.

**How it was timed.** A trained rows-only network is [padded with weights of zero](tools/pad_shape.py) to each shape. It then plays identical games with the same evaluations a move (checked), so only the cost of the shape differs. 24 rounds of four races on block 60, taking turns with the best player's network, one core each, all at its price of .00028 with its pruner and table. Training is seconds an update over updates 121 to 240 from random weights, four at once. [Every timing](results/recipe-size/equal-time-shapes.csv).

| Filters / row / hidden | Weights | Time a move, best player = 1 | Training an update, 32,809 = 1 | Core-hours for 27,800 | for 52,800 |
|---|---:|---:|---:|---:|---:|
| 16 / 24 / 64 | 32,809 | 0.57 ± 0.01 | 1 | 1.9 | 3.6 |
| 24 / 32 / 96 | 64,953 | 0.68 ± 0.02 | | | |
| 24 / 40 / 112 | 92,497 | 0.75 ± 0.02 | 2.29 | 4.3 | 8.2 |
| 24 / 40 / 144 | 116,081 | 0.84 ± 0.02 | 3.08 | 5.9 | 11.1 |
| 24 / 48 / 128 | 124,649 | 0.85 ± 0.02 | | | |
| **24 / 48 / 160** | **152,841** | **0.95 ± 0.02** | **4.26** | **8.1** | **15.4** |
| 32 / 48 / 160 | 156,785 | 0.95 ± 0.02 | 4.45 | 8.4 | 16.0 |

- **More filters are nearly free to play with,** and the row and hidden widths are what cost.
- **Core-hours** scale from the four real runs, 7.2 for 105,600 updates. Updates from random weights stand in for the whole run, so treat them as rough.
- **The padded network makes 0.82 times the best player's evaluations a move at this price.** A larger trained network would make its own number, so its price still needs its own timing.

**Reasons to doubt it.** In the older recipe the 115,670-weight network [was never ahead with search](RESULTS.md#network-size-with-search) up to 0.6 ms a move, and one with five times the arithmetic was [level at about 1.6 ms](RESULTS.md#five-times-the-arithmetic-inside-a-search). The 92,497 at 8,200 updates makes [23.75 with search](RECIPE.md#strength-against-size), but its updates cost 2.3 times as much. That's 1.3 core-hours, against 1.9 for the 32,809 at 27,800. So it's good for its cost, but by less than the updates suggest.

**Step 1, no training: about 6 core-hours.** Race Turbo15's three 92,497-weight networks at 27,800 updates, once they exist, in the best player's time a move, on blocks 0–7 with its pruner and table. The other side is the 32,809 at about equal core-hours: 27,800 there costs as much as 63,600 here, so the four at 52,800 and at 79,200 bracket it, and both need races at that price.

- **Go on** if the 92,497 averages at least 0.05 Tetrises above the 79,200 set, which had more training, and by more than twice the error.
- **Stop** if it's below the 52,800 set, which had less.
- **In between, no larger shape is trained without a new decision.**

**Approved by the coordinator, 22:29 UTC, step 1 only. Build and prices fixed at 23:10 UTC, before any of its races:**

- **Build:** the faster one for both sides, `-DFAST=1 -DSWIFT=1 -DMEMO=18 -mprefer-vector-width=512`. It plays the same games as without `SWIFT` at every shape tried, and repeats eight of the best player's stored races.
- **It changes the costs a little.** Of the best player's time a move at its price: 32,809 takes 0.56 ± 0.01, 92,497 takes 0.73 ± 0.01, 24/40/144 takes 0.93 ± 0.01 and 24/48/160 takes 1.11 ± 0.02. So the equal-time shape is now between the last two, nearer 24/40/144, and step 2 would need its shape set again.
- **Price of the 32,809 sets: .00005,** where the 52,800 set takes 0.995 ± 0.017 of the best player's time and the 79,200 set 1.003 ± 0.017.
- **The error, fixed at 23:10 UTC before any score was read:** the three 92,497 networks have seeds 642556484, 1103189712 and 3626284108, and only the first is among the 32,809's four. So each side's mean is over its own seeds, and the error of the difference is the two spreads between seeds combined (the root of the sum of their squares). All play the same races and pieces, luck out.
- **The 92,497's price: .000117,** fixed at 23:50 UTC before any of its scores. It takes 0.993 ± 0.014 of the best player's time a move there.

**Step 1 done, 00:05 UTC on 24 December: in between.** The 92,497 lead the 79,200 set by 0.032 ± 0.038 and the 52,800 set by 0.045 ± 0.030, so no larger shape is trained without a new decision ([results](RECIPE.md#is-the-time-better-spent-on-a-larger-network)).

**The 92,497 at 52,800 updates (fixed 06:20 UTC on 24 December, before any of its scores was read):** Turbo15's three seeds have gone on to 52,800, for about twice the core-hours. One race, agreed with the coordinator, to see what the size is worth with longer training. Blocks 0–7, luck out, the same build, pruner and table as step 1.

- **Price .00013,** 1.01 ± 0.03 times the best player's time a move over 128 paired timings on block 60. At step 1's .000117 it was 1.13 ± 0.04 over 64.
- **Read as:** the gain over the same three at 27,800; the lead over the 32,809 at 52,800, equal updates; and what's left to the best player, all at equal time. The 32,809's sets were raced at .00005. Their 105,600 set was only raced at another setting on an older build, so it isn't compared here.
- **It changes the choice of size** only if the lead over the 32,809 at 79,200 is at least 0.05 and more than twice its error, the bar step 1 had. That compares about 9 to 10 core-hours with 5.3, so a pass says more training on a larger network helps, not that it's the better use of the same hours.

**Result (06:40 UTC): just short.** The lead over the 79,200 set is 0.075 ± 0.039, 1.9 times its error where the bar was two. At equal updates it's 0.088 ± 0.031, the gain since 27,800 is 0.043 ± 0.013, and 0.212 ± 0.017 is left to the best player. The choice of size stays as it is ([results](RECIPE.md#is-the-time-better-spent-on-a-larger-network)).

**Step 2, only if step 1 says go: 24 / 48 / 160, two seeds to 52,800 updates,** 31 core-hours, about 16 hours by the clock. Four seeds would take 62 core-hours in the same 16 hours on four cores.

## Can the four rows-only networks teach each other? Step 1, their average with search (fixed 24 December, 00:10 UTC, before any race)

**Done, 00:20 UTC: it stops here.** The average leads the mean of the four by 0.059 ± 0.019, under 0.10 ([results](RECIPE.md#can-the-four-teach-each-other)).

If the four play clearly better together than alone, their average could teach one network of the same size, with no outside teacher. Step 1 asks only whether there's anything to teach. Requested by the coordinator.

- **What's known:** [teaching from networks of our own strength is closed](RESULTS.md#round-two-of-teaching-networks-of-our-own-strength), at 0.016 ± 0.013 over training for longer. Those teachers had themselves been taught by the 5x networks. With search, [four such networks averaged](RESULTS.md#the-same-teachers-with-search) beat the mean of the four by 0.13 ± 0.02, though two were trained for another goal, and the Tetris-only pair averaged beat its better member by 0.02 ± 0.03. New here: four seeds of one simple recipe, all from random weights, all with a right well.
- **Player:** the plain average of the values of the four at 105,600 updates, `models/rows-SEED-105600-avg1000.bin`. Built with `-DCACHES=4` on the `SWIFT=1` build. Four copies of one network play exactly as that network does, and the order of the four doesn't matter.
- **Against:** the mean of the four alone, from [their stored races](RECIPE.md#the-gap-to-the-best-player). The faster build repeats 32 of them exactly.
- **Equal boards a move, not equal time:** the same price, .000058, with Tetris-only 1's pruner and table. On block 60 the average looks at 0.97 times as many boards a move, and takes 2.3 times as long.
- **Races:** 340 pieces, blocks 0–7, 2,048, once, luck out with taught seed 1 as the judge. The error is race luck, paired by race against the mean of the four. It's one set of four, so the luck of the set isn't in it.
- **Go on to teaching only if** the average leads by at least 0.10 and more than twice its error. Teaching then needs its own plan, and is charged for all four seeds, 21 to 29 core-hours before any label.
- **Expected:** +0.05 to +0.08.

## Round two of teaching: can networks of our own strength teach? (fixed 23 December, 04:20 UTC, before training)

The four-network teacher missed the [rule set for it](#is-the-four-network-teacher-better-with-search-fixed-23-december-0300-utc-before-any-race) with search. But the 5x teachers were also level under search, and their students set the record. So this tries it, against simply training for longer.

- **Teacher:** the plain average of `five-pair-{1,2}-24000`, trained for NES score, and `tetris-only-{1,2}-24000`, trained for Tetrises only. The first two also count smaller clears in their values, and nothing is done about that: self-play afterwards is for Tetrises only.
- **Students:** two seeds, 3 and 4, today's shape from random weights. 120,000 steps of fitting, then 24,000 updates of self-play for Tetrises only at .0001.
- **Controls, already running:** `tetris-only-{1,2}-24000` carried on the same way from their saved states. They are judged at the update that took the same core time as a student's fit and self-play together, worked out from the logs before any race. At today's speeds that's about 35,600 updates more.
- **Judged:** averages over the last 3,000 updates, all four playing for Tetrises only with the record search (up to three ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`) at price .001. 340 pieces, blocks 16–31, 4,096 races each, which none of these networks has played with search. Time a move is measured first. If the two sides differ by more than 3%, the students' price is set from timing alone.
- **Main test:** the mean of the two students less the mean of the two controls, in Tetrises a race, luck out with taught seed 1 as the judge. The plain difference and NES score are given beside it.
- **The rule, from the coordinator:** if the students don't lead by 0.05 or more, teaching from networks of our own strength is closed, and longer self-play is the comparison that matters.
- **Also reported, deciding nothing:** the controls less `tetris-only-1-24000` on the same races, which says what longer self-play alone brings.
- **Limits:** two seeds a side. The ± is race luck only and leaves out the spread between seeds, so each seed is shown.
- **The match, worked out before any race (23 December, 10:14 UTC):** students and controls trained side by side, a core each, so the match is however far the controls got while the students were being fitted and playing themselves. That's update 84,920 (36,920 more after the 48,000 they started from), and the controls are judged there.

## The simple recipe with parts left out, with search at 8,200 updates (fixed 23 December, 04:24 UTC, before any race)

Without search, the recipe paid for Tetrises [loses nothing](RECIPE.md#paid-for-tetrises-only) when the residual layer and the survival output are left out: +0.06 ± 0.08 Tetrises a race over eight seeds. Is that still so when both sides search for the same time?

- **Networks:** the same sixteen, eight pairs by seed, each at 8,200 updates, all with a right well. No training and no choosing.
- **Races:** 340 pieces, blocks 0–3, 1,024 races a network, once, the same pieces for all. Up to three pieces ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`, `TETRIS_ONLY=1`, as in the full-length plan above. The unchanged networks play at price .001.
- **Equal time.** The smaller networks are built with `-DRESIDUAL=0`, which takes less time a board. Their price is set by timing on block 60, two networks a side, alternating on one core with the others idle, to within 3% of the unchanged networks' time a move. One price for all eight. No score of a timing race is looked at before the price is fixed. The time a move in the races themselves is reported too.
- **Price, fixed at 04:38 UTC from [timing](results/tetris-recipe/search-timing.csv) alone, before any race:** .00068, at 0.995 ± 0.029 of the unchanged networks' time. At .00072 it was 0.956 and at .00064 1.033.
- **Measure:** Tetrises a race, smaller less unchanged, paired by seed, with the luck out and `models/taught/five-pair-1-24000-avg3000.bin` as the judge. The error is the spread between the eight pairs. The plain difference, NES score, topping out and each side's average luck are given beside it.
- **Rule, the same as without search.** Level: -0.10 or better, and the parts stay out. Worse: below -0.10 and more than twice the error below zero, and they go back in for play with search. Anything else is unresolved, and the write-up says so. No races or seeds are added.
- **Result: level,** +0.005 ± 0.043. The parts stay out. [Table](RECIPE.md#with-search-at-equal-time).

## Tetris-only 1 at 1,000 pieces (fixed 23 December, 05:05 UTC, before any scored race)

`models/taught/tetris-only-1-24000-avg3000.bin` makes a few more Tetrises than taught seed 1 at 340 pieces, but tops out in about 15% of races. Does it lose at 1,000? The answer decides which network goes to the confirmation above.

- **Players:** Tetris-only 1, built with `-DTETRIS_ONLY=1`, with the better search, [its own pruner](models/pruner/tetris-only-1-24000-avg3000-medium.net) and [its own table](models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt), at a price of .0003. The other side is taught seed 1's stored races with the better search at .0004.
- **Equal time:** at .0003 it takes 0.98 ± 0.02 times as long, by 156 races each on block 60, taking turns on each core. At .00035 it takes 0.92 and at .0004 0.88. Scores of the timing races weren't looked at.
- **First stage:** blocks 0–3, 1,024 races. If it's more than 2 standard errors behind in Tetrises, paired and luck out, it stops there. Otherwise it goes on to blocks 4–15, and the result is all 4,096.
- **Luck** is judged by taught seed 1 without search, as for the other side.
- **It leads** if it's more than 2 standard errors ahead with luck out over all 4,096. Between the two, taught seed 1 stays. Plain Tetrises, NES score and topping out are given beside it.
- **Done, 05:52 UTC: it leads,** by 0.49 ± 0.08 Tetrises with luck out and 0.50 ± 0.18 plain ([results](RESULTS.md#the-tetris-only-network-on-development-races)).

## Record attempt at 340 pieces (fixed 23 December, 04:58 UTC, before any race; approved by the coordinator at 04:59)

[It leads the record setting by 0.32 ± 0.03 Tetrises on development blocks](RESULTS.md#which-network-goes-for-the-record). This confirms it once on blocks 100–115.

| | New player | Record setting |
|---|---|---|
| Network | `models/taught/tetris-only-1-24000-avg3000.bin` | `models/taught/five-pair-1-24000-avg3000.bin` |
| Pruner, `PRUNE=99,.8` | `models/pruner/tetris-only-1-24000-avg3000-medium.net` | `models/pruner/five-642556484-8200-medium.net` |
| Table | `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt` | `models/adaptive/run1-three-ahead.txt` |
| Price | .0002 | .00115 |
| Build, beside `-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3` | `-DMEMO=18 -DFAST=1 -DWAYS=1024 -DTETRIS_ONLY=1` | `-DMEMO=18` (same play as the record build) |

- **Races:** all 4,096 of blocks 100–115, once each. The record setting is played again only to record its luck. Its scores are first compared with the stored races, and any that differ are reported.
- **Main test:** Tetrises a race, paired, plain. It's a new record if the lead is more than two standard errors. The expected error is ± 0.055, against an expected lead of about 0.3.
- **Beside it:** the same with the luck out (expected error ± 0.018), judged by `five-pair-1-24000-avg3000` and also by `five-pair-2-24000-avg3000`; each player's average luck and its error; NES score; topping out, in all and with 20 or more pieces left.
- **Equal time:** 0.999 ± 0.017 of the record build's, over 240 races taking turns, measured before the plan.
- **Nothing is chosen from these races,** and whatever they show is published.

**Done: it passes,** +0.228 ± 0.057 plain and +0.322 ± 0.018 with the luck out ([results](RESULTS.md#a-new-record-in-tetrises)).

## Are the search's own values better targets? (fixed 23 December, 05:40 UTC, before any value was computed)

The coordinator's idea: carry on Tetris-only 1 with targets backed up by the search from three pieces ahead, whoever plays the moves. Training on values from one piece deeper [showed no gain with search](RESULTS.md#self-play-that-learns-the-searching-players-values), +0.02 ± 0.05, so there are cheap checks first.

1. **Are they closer to the truth?** On the [playouts already stored](results/headroom-landings.csv.gz) (whole races, 192 a landing, student network), take each rival's gap to the chosen landing by four values: the student's own, and backed up from one, two and three pieces ahead with its pruner. The error is what's left of the playouts' gap after 10 pieces, after the best straight line, with the playouts' own noise removed. **Pass: three ahead has at least 25% less error variance than one ahead, the ordinary target's look, by more than two standard errors over races.** After 3 and 30 pieces it's given beside it.
2. **Did the earlier try do anything?** The two networks trained on the one-deeper targets alone are raced with search on blocks 8–15 with the luck out, against their ordinary controls. That's 2,048 races each, ± 0.018 on the mean. **Pass: more than two standard errors above 0.**
3. **What would an update cost?** Seconds an update with three-ahead targets against ordinary ones.

Training starts only if 1 passes and the coordinator agrees, with 2 and 3 in front of them.

**Done:** 1 passes (0.41 ± 0.03 of the error variance), 2 fails (−0.011 ± 0.017), 3 is 11 times ([results](RESULTS.md#better-targets-and-why-they-dont-help-by-themselves)).

## Record attempt at 1,000 pieces (fixed 23 December, 06:03 UTC, before any race; approved by the coordinator at 05:53 on condition that network C doesn't overtake)

[It leads the confirmed player by 0.80 ± 0.08 Tetrises on development blocks](RESULTS.md#the-tetris-only-network-on-development-races), luck out. This confirms it once on blocks 138–153, which no race has used. It doesn't start until network C's races are in and the coordinator says go.

| | New player | Confirmed player |
|---|---|---|
| Network | `models/taught/tetris-only-1-24000-avg3000.bin` | `models/taught/five-pair-1-24000-avg3000.bin` |
| Pruner, `PRUNE=99,.8` | `models/pruner/tetris-only-1-24000-avg3000-medium.net` | `models/pruner/five-642556484-8200-medium.net` |
| Table | `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt` | `models/adaptive/run1-three-ahead.txt` |
| Price | .0003 | .0014 |
| Build, beside `-DRACE_H=1000 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3` | `-DMEMO=18 -DFAST=1 -DWAYS=1024 -DTETRIS_ONLY=1` | none |

- **Races:** 4,096 of 1,000 pieces each, once, the same pieces for both.
- **Test:** Tetrises a race, paired, luck out, judged by taught seed 1 without search. It's a new record if the lead is more than 2 standard errors and the plain lead is within 2 of its own standard errors of it. Expected errors: ±0.08 luck out, ±0.18 plain.
- **Beside it:** plain Tetrises, NES score, topping out and each player's average luck.
- **Equal time:** 0.983 ± 0.015 of the confirmed player's, by 156 races each on block 60, taking turns on each core, measured before the plan.
- **No partial results are read, nothing is chosen from these races,** and whatever they show is published.
- **Started at 06:30 UTC** on the coordinator's go at 06:29. Neither network C seed got past blocks 0–3: seed 1 was 0.99 ± 0.16 behind and seed 2 1.11 ± 0.15, luck out.
- **Done, 07:49 UTC: a new record.** +0.83 ± 0.08 Tetrises with luck out and +0.89 ± 0.18 plain ([results](RESULTS.md#the-previous-best-at-1000-pieces)). **Blocks 138–153 now count as used at 1,000 pieces.**

## Teach the network the search's opinion of the boards the search ends on (written 23 December, 06:15 UTC, before any bulk label)

[Better targets on the boards of play did nothing](RESULTS.md#better-targets-and-why-they-dont-help-by-themselves), and [Turbo3's labels helped only when they corrected the boards at the end of the search's look](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later). This puts the two together. The network is `tetris-only-1-24000-avg3000`, for Tetrises only.

- **Boards:** the 49 at the end of a look two pieces ahead, for each landing in Turbo3's 110,000 training positions ([`src/leaves.c`](src/leaves.c)). **Labels:** each board's value backed up from three pieces ahead with one reply a step, the network's own pruner at 80% ([`src/leaflabels.c`](src/leaflabels.c)), about 0.5 ms a board.
- **Fit:** [`fitted/leaffit.c`](fitted/leaffit.c). Settings and stopping point are chosen on Turbo3's validation positions, `v.txt`.
- **Judge, through the search:** [`tools/playfit.py`](tools/playfit.py), the error variance of the search's gaps against 64 playouts of 10 pieces. **The final test is once, on `te.txt`,** which Turbo3 has used once and nothing here was chosen on.
- **The ceiling, measured first on `v.txt`:** with every label learned perfectly the error variance falls by 51 ± 5% (53 ± 5% with three replies), and the changed choices are worth +2.5 ± 0.6 points a position.
- **The pass mark is set after Turbo3's network is raced, and before any bulk label.** 15% stands if that race shows a gain. If it shows nothing clear, nothing is labelled until the coordinator decides, because the measure is in doubt.
- **The mark is 15%, set at 06:21 UTC before any bulk label.** Turbo3's network, with a 10% cut, leads by 0.090 ± 0.018 Tetrises with search, luck out, so the measure does turn into Tetrises. The fall must also be more than two standard errors above 0, and the changed choices mustn't lose.
- **If it passes,** two fits with other seeds are raced with search against the network itself, luck out.
- **Chosen at 09:01 UTC, before the test:** sixteen fits were judged on `v.txt`. The one to test is `d4`: 100,000 steps of 6 positions at rate .0002, `LEAF=1 GAP=5 HOLD=.03`, on the 194,333 positions of Turbo3's first set and chunks 12001–12100 and 15001–15100. Its error variance falls by 17.7 ± 1.9% there. Three others with nearly the same settings give 15.1 to 17.6%.
- **The races, fixed at the same time:** the same fit with seeds 2 and 3, 4,096 races each on blocks 0–15, set up as [Turbo3's four-times fits](#can-the-network-learn-what-happens-3-to-30-pieces-later-fixed-23-december-0430-utc-before-any-label): the record's search with Tetris-only 1's own pruner and table, against its stored races, each at the price that gives it Tetris-only 1's network evaluations a move within 3%, set on block 60 without looking at scores. Judged by taught seed 1, plain beside it. The result is the mean of the two leads, and it counts if that is more than two standard errors above 0.

**Done: the test passes,** −15.3 ± 1.9%, **and the races count,** +0.041 ± 0.016 ([results](RESULTS.md#teaching-the-network-the-searchs-own-opinion)).

## One network taught by both the search's opinion and playouts (written 23 December, 09:09 UTC, before any combined fit)

[Playouts](#can-the-network-learn-what-happens-3-to-30-pieces-later-fixed-23-december-0430-utc-before-any-label) and [the search's own opinion](#teach-the-network-the-searchs-opinion-of-the-boards-the-search-ends-on-written-23-december-0615-utc-before-any-bulk-label) each cut the search's error by about 15%. Do they add up? Two ways are tried:

- **At once (Turbo8):** one fit from Tetris-only 1 with [`fitted/leaffit.c`](fitted/leaffit.c). Its loss is that of the chosen leaf-label fit, plus `PLAY` times the square of what the search's gaps between rivals still miss of the playouts' after 10 pieces. The positions are those the playout fits had. Those without the search's labels are taught by their playouts only.
- **One after the other (Turbo3):** from `models/leaves/tetris-only-1-leaffit-1.bin`, with leaves and search values remade by it, then fitted to all the playouts. Fixed at 09:44 UTC, before the fits: 1,848 chunks, about 780,000 positions, which are all there are. Settings as for [four times the labels](#can-the-network-learn-what-happens-3-to-30-pieces-later-fixed-23-december-0430-utc-before-any-label) but `HOLD=.01`, steps in proportion (3,000 for each 110,000 positions), seeds 1 and 2. The one with less error left on `v.txt` goes to the test. **Fixed at 11:20 UTC, before any race:** seed 1 goes, with 28.5 ± 2.2% less error there against 27.6 ± 2.2% (`models/playouts/tetris-only-1-leaffit-then-playouts-{1,2}.bin`). It's the one compared with Turbo8's `both-play15`; seed 2 is raced after it and reported beside it. 4,096 races each on blocks 0–15 at price .00028, which lies between .00026 (997 network evaluations a move) and .0003 (931) for Tetris-only 1's 961, over 128 races on block 60. The better network of the two is the one with the higher Tetrises, paired, luck out. A difference under two standard errors is called level, and then the coordinator chooses.
- **Choosing:** the weight, length and other settings are chosen on `v.txt`, by the error variance through the search. One network of each way goes to the test. Every fit is reported.
- **The test, once:** new positions, seeds 41001 on, made by Turbo13 as the 40001 set was. Nobody looks at them before both networks are chosen. The two are scored there together with their parents: the playout fits 440k-1 and 440k-2, and the leaf-label fits with seeds 1, 2 and 3.
- **Combining works** if the network's error variance is lower than the mean of each kind of parent by more than two standard errors, resampling races. The changed choices mustn't lose.
- **Races choose the record candidate, not the error alone** (changed at 09:42 UTC by the coordinator, before either network was tested). [Four times the playout labels](RESULTS.md#four-times-the-labels) cut the error by 16% in place of 10%, without making more Tetrises. Both networks are raced at 340 pieces, luck out, and the better one there is the candidate and gets its own pruner and table. If neither beats the parents, the coordinator decides which network goes on.
- **Which of Turbo8's fits goes on** (fixed at 10:41 UTC, before any race of them): two were fitted to all 438,834 positions, `PLAY=5` and `PLAY=15` (error down 23.0 ± 2.2% and 24.2 ± 2.3% on `v.txt`; `models/leaves/tetris-only-1-both-play{5,15}.bin`). Both are raced, 4,096 each on blocks 0–15, set up as the leaf-label races, at equal evaluations. If one leads the other by more than two standard errors, luck out, it goes on. If not, `PLAY=15` does, as the one with the lower error. That is fixed before the test positions are opened.

## The longer-trained dials at 1,000 pieces (fixed 23 December, 06:19 UTC, before any scored race)

`models/tetris-rc-longer-dial-{1,2}.bin` are the two high dials trained 11,700 updates more ([arm C](results/dial/fused-plan.md)). Without search each plays 340 to 10,000 pieces better than, or level with, the dial it came from. Does either beat Tetris-only 1 at 1,000, and so go for that record instead?

- **Players:** each dial with the better search (`DIALRACE=1`, `src/dialvalue.h`) at `PRUNE=99,.97 PRICE=.0014`, with `models/pruner/tetris-only-1-24000-avg3000-medium.net` and `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt`. A life is priced from the rate table of the dial it came from, `results/dial/rate-table-high-{1,2}.csv`. The other side is Tetris-only 1's stored races with the better search at .0003.
- **The pruner is wider** than the record players' `PRUNE=99,.8`. That setting costs the first dial 35.1 ± 2.5 Tetrises over 10,000 pieces against the best 3 landings at equal time. On block 16 the wider one made 0.53 ± 0.60 more Tetrises at 1,000 (128 races, seed 1, luck out). So it was picked mostly on the longer races.
- **Equal time, roughly:** taking turns on each core of block 60, 48 races each, seed 1 took 1.15 ± 0.07 times as long at .001 and 1.12 ± 0.09 at .0012. The price of .0014 is a step further for equal time and wasn't timed itself. Scores of the timing races weren't looked at.
- **Races:** blocks 0–3 first, 1,024 for each seed. A seed more than 2 standard errors behind in Tetrises, paired and luck out, stops there. One that isn't goes on to blocks 4–15, and its result is all 4,096.
- **Luck** is judged by taught seed 1 without search, as for the other side. A seed leads if it's more than 2 standard errors ahead with luck out over all 4,096. Two seeds are two chances, so a lead of under 2.5 is called weak.
- No partial results are read.

## What the best player loses in the last 30 pieces (fixed 23 December, 06:26 UTC, before any position was played)

How many Tetrises does the [confirmed player](#record-attempt-at-340-pieces-fixed-23-december-0458-utc-before-any-race-approved-by-the-coordinator-at-0459) give up at the end of a 340-piece race, and is it its values or its search? [An earlier study](RESULTS.md#how-much-is-left-to-gain-at-340-pieces) put perfect choices over the last 60 pieces at 0.47% of the maximum, about 0.16 Tetrises, for an older player counted in NES score.

1. **Measure** with [`src/headroom.c`](src/headroom.c), built for Tetrises only. Positions come from the last 30 pieces of the player's own races, on seeds that aren't race blocks. Its choice and up to three rivals within 75 points (0.06 Tetrises) are each played on to the end of the race, 256 times, with the same pieces and the luck out, by its own network with the same search at a price of .002. Adding up the moves gives the gain from the last 5, 10, 15, 20 and 30 pieces: measured by choosing on 7/8 of the playouts and scoring on the rest, and estimated for perfect choices.
2. **Values or search?** At the same positions, the choice at a price of .00001 with 95% pruning is scored by the same playouts. What that wins is search. The rest is the values.
3. **Rule: go on only if the last 30 pieces hold at least 0.05 Tetrises a race,** by the estimate for perfect choices. If the measured gain is under 0.05 while the estimate is over, both are said.
4. **Then two fixes, raced apart** on blocks 16–31 with the luck out, at equal time over the race: values corrected for the last pieces, and a lower search price near the end paid for by a higher one before it.

**Done: about 0.04 Tetrises, so no fix was tried.** The estimate named in step 3 turned out to be faulty and was replaced ([results](RESULTS.md#what-the-best-player-loses-in-the-last-30-pieces)).

## The chance of each final count, shown live (fixed 23 December, 07:40 UTC, before any forecast was fitted or scored)

Andrew's idea: in the 100-piece game, show a player the chance of finishing on each count, 0 to 10 Tetrises, tuned to their level, with the chance of matching their best and of beating it. The game: even odds, the last piece a known I, and the pruned ending, taken here to act only on boards that can still make a perfect ten. So everything below ten is the plain known-I game, and that's what is played and scored here. Players play the last I the best way and otherwise as they always do. No search.

**1. Which setting predicts weaker players?** Four forecasts, each a small network on the strong network's hidden layers:
- *luck:* the strong network's own forecast, reweighted by luck z on its final counts;
- *slips:* fitted to the strong network slipping to a near landing on 0 to 50% of moves, the share being an input;
- *slips and luck:* both, two settings;
- *level:* fitted to a mix of players, three sizes of network (51,898, 4,178 and 238 weights) each slipping 0 to 50%, with the player's average count as its input.

The yardstick is a forecast fitted to that player's own games. Test players, none of which any forecast is fitted to: 13,342 weights; 1,003 weights; 1,003 slipping 10% and 20%; 13,342 slipping 5% and 30%; the strong network with 10% of moves landing anywhere; and one that slips on 2% of moves in half its games and 30% in the others. Each setting is chosen by likelihood from the final counts of 4,000 games, and the forecast is scored on 8,000 others, at 100, 90, … 10, 5, 3 and 2 pieces left.

*Measures.* Honesty first: for "makes at least n" at every n, forecasts are put in ten equal-width bins and the gap between forecast and outcome is averaged over boards, using only events that aren't already settled. The gap is given for each stretch of the game. Then sharpness: log loss of the final count, as the share of the way from "always the player's usual counts, given those made" to the yardstick. A forecast is good enough if its gap is under 3 points for every test player in every stretch. Among those, the sharpest wins; if none passes, the smallest worst gap does. Matching or beating a best is scored the same way, with the best of 30 earlier games.

**2. The setting from few games.** With the winner: the setting after 1, 3, 10 and 30 games, 400 times a player, from all final counts and a prior spread evenly over the average count from 0 to 7. A game that was quit counts as a spread over how it could have ended, by the forecast at the board where it was quit. To test that, games are quit when the chance of the target falls under a third of what it was at the start, and the setting must come out within its error of the one from finished games. Measures as above, against the setting from 4,000 games.

**3. When to suggest a new game.** One player, the strong network slipping 10%, with a forecast of its own. For a target of n or more, r is the best rate of hits per piece played, and the best rule goes on only while the chance is above r times the pieces still expected under that rule. It's found by going backwards over many saved games, then checked on others, against: never quitting; quitting when chance / starting chance < pieces left / 100; and quitting when the chance < r' x pieces left, with the best r'. A hit ends the game. Targets: reached about 1 game in 100, 1 in 7 and 1 in 2. The measure is hits per 1,000 pieces, as a share of the best rule's.


**4. Players who vary from game to game (fixed 23 December, 08:46 UTC, before any of it was fitted or scored).** Every forecast so far is wrong by up to 14 points for a player who slips on 2% of moves in half its games and 30% in the others. One level can't describe it, and nothing in the forecast notices how the game in hand is going. Two additions, tried apart and together:
- *a spread beside the average:* a game's level is drawn from a beta distribution over 0 to 7 Tetrises, with the player's average and a spread. Both are learned from the player's final counts, half the chance beforehand being on no spread at all. The coordinator's idea.
- *the game in hand:* a second small network, fitted on games of three networks slipping 0 to 50%, says how likely this board, with these pieces left and Tetrises made, is at each level. Its answer reweights the levels before the forecast is averaged over them.

Test players: the nine of part 1, and three more that vary: 13,342 weights or 1,003 slipping 10%, a coin toss a game; 1,003 weights or 13,342 slipping 5%, the same; and the strong network slipping 10% in three games of four and not at all in the fourth. Each history is 10, 30, 100 or 1,000 games drawn from 4,000, 60 histories a player. The measures are those of part 1: the gap by stretch, and log loss added over the best of these forecasts with 1,000 games.

It goes in the browser package if, with 30 games known, it brings the worst gap for every varying player under 5 points without making any steady player's worst gap more than half a point worse than now. If only one addition is needed, only that one goes in.

*After the first scoring (08:57 UTC).* Both are needed, and together they bring every varying player under 3 points at 30 games. But three steady players, those making under one Tetris a game, get 0.6 to 0.7 points worse there, not 0.5. So the chance beforehand of no spread goes from 50% to 80%, and it's scored once more by the same rule, on fresh games of every player and fresh histories. If it misses again it stays out.

## Does aiming to win still gain with the newest best player's search? (fixed 23 December, before any game)

[Aiming to win gained 2 to 3 points of win share](RESULTS.md#aiming-to-win-at-equal-time-confirmed-on-fresh-starts) with the older pruner and search table. The newest best player at 340 pieces is the same network with a pruner and table fitted to it, at price .0002. Does the gain survive that better search?

- **Both versions:** `tetris-only-1-24000-avg3000.bin` with its own pruner and table, up to three ahead. One aims for Tetrises at .0002. The other aims to win with `models/win/goal-tetris-65.bin`, unchanged.
- **Price of the second:** the one that takes the same time per move, interpolated from .0015, .002 and .003 on 300 uneven and 300 empty development starts. Only times are looked at, so nothing is chosen by results.
- **Rival:** the best player before it (`five-pair-1-24000-avg3000`, price .00115, NES score), as before. From empty boards the rival must be a different network.
- **Starts, all new:** 2,000 uneven from both sides (seed 31, from games 3992000000 on) and 4,000 empty (games 3967000000 on). Played once.
- **Measure:** the gain in win share with luck out, paired by start, on each kind of start separately. The plain gain is reported beside it. It holds if both are over two standard errors.
- **Beside it, the direct match** (suggested by the coordinator): the version that aims to win against the newest best player itself, on the same 2,000 uneven starts from both sides. Two copies of the best player would win exactly half each, so its win share less 50 is the gain. The forecast of the rival is still the older best player's. No empty boards here, as both sides use one network.

## Players for n or more Tetrises (fixed 23 December, 07:56 UTC, before any rate of a finished network)

Andrew wants players that go for n or more Tetrises out of 10 in 100 pieces, for every n: with even odds, with a known last I, and with the kinder ending (while ten is still possible, three pieces that can't lead to it aren't dealt third from last, and none of those second from last).

- **One network, ten outputs** ([`src/goals.c`](src/goals.c)): the chance of at least k more Tetrises, each for a player who goes for exactly that. Every decision teaches all ten. Two runs for even odds and two for the known last I, from the [100-piece networks](models/hundred), 12,000 updates each, one of each pair with a trace of .5 and one with .875.
- **Picking:** for each game, one network from its two runs and three averages, on 4,000 games a goal, seeds 5,000,000 on. It's the one with the best mean over n = 5 to 9 of its rate over the ordinary player's. A goal isn't given its own network. (This said 5 to 10 until 08:16 UTC. The ordinary player never makes ten, so ten has no such ratio, and 4,000 games couldn't tell the networks apart on it. No finished network had been played.)
- **Measured on fresh games,** seeds 6,000,000 on: 20,000 a goal without search and 4,000 with (best four landings, one piece further). For ten, 400,000 and 40,000, each game counted by its exact chance once that's known. Beside each, on the same deals, the ordinary 100-piece player's share of games with n or more. That player is `models/hundred/known-i-1-6000-avg3000.bin` with the known last I (`even-1-6000-avg3000.bin` with even odds), played by `src/hundredplay.c`.
- **A second round** (fixed 09:14 UTC, after the first round's fresh games without search). At 12,000 updates 9 or more came far more often than the ordinary player gets it, but 5 to 7 or more hardly did, and with even odds 6 and 7 came less often. On the development games both runs were still gaining at every mark. So the two runs with a trace of .5 go on for 36,000 more updates, the rate falling from .0005 to .00002. Then the same picking among three averages for each game, and new fresh games, seeds 7,000,000 on. The first round's results stay in the write-up.
- **Are its chances right?** Its claim with 100, 90, ... 10 pieces to come against what then happened, in bands of the claim, for each goal.
- **The kinder ending** is played, not only calculated. For n of 9 or fewer, is it also kinder to a player who doesn't mean to make ten?
- **Restarts:** pieces played per n-or-better, counting games given up, without restarts, restarting once the goal is impossible, and by the best rule on the player's own chance. The rule is worked out on one set of games and measured on another.
- **Finished means** (fixed 10:16 UTC, before any second-round network was played; the known last I with the kinder ending, no search). On fresh games, 50,000 a goal and 200,000 at 1 and 2 (40,000 until 12:12 UTC; raised so that the error is under 0.3 at every goal):
  - Goals 1 to 9: at least the ordinary player's share on the same deals. The difference may not be under 0 by more than twice its error, and that error is to be 0.3 points or less.
  - Ten: 0.039% or more by exact chance on 400,000 games, nine tenths of the separate ten player's, or a tested reason why one network can't.
  - Honest: for each goal, with 100, 90, ... 10 pieces to come, the mean claim is within 2 points of what happens. In every tenth of the claims with 1,000 boards or more it's within 3 points. Twice the error is allowed on top. For ten the claim before the first piece is within a third of the real chance.
- **Where the first round's hope comes from, so far:** its claims are right from about 40 pieces to come and get steadily too high back to the first piece (known I, 8 or more: 0.0 points at 40, +3.3 at 60, +5.0 at 80, +8.5 at 100). Four times the training hardly shrank that (3,000 updates: says 44.8, gets 36.0; 12,000: 46.4 and 38.6). So the second round alone may well not be honest.
- **Where the hope builds up, and four tests for 6, 7 and 8** (Turbo13; fixed 10:39 UTC, before any of the four was played). On every board, the claim is set against the mean over the seven pieces of the claim after the landing the network would make. Those gaps, summed along a game, are what's too much in its first claim. They're tiny and come mostly with 40 to 90 pieces to come: 3.4 points a game for 6 or more, 5.3 for 7, 7.8 for 8. With 70 or more to come the output for 8 is too high by 1.3 thousandths a board in games played for 8, and by 0.9 to 1.1 in games played for 5, 6, 7 or 9. So most of the hope is in the fit whoever plays, and a smaller part comes from picking its own overestimates. (2,000 games a goal, seeds 6,500,000 on, [`src/goalscheck.c`](src/goalscheck.c).)
  Four trainings go on from the first round's state at the second round's rates and stop at 24,000 updates, so the second round's network there is the control: (1) goal 7 only, every game from the first piece, no output counted but the one for the game's own goal; (2) the same with goals 6, 7 and 8; (3) all ten goals as now, but the game's own output counts nine times; (4) all as now, but an error in a chance counts the same whether the goal is likely or not. (1) and (2) say what this size can do when it doesn't share; (3) and (4) could be the one network.
  Scored by the share of games that make 6, 7 and 8 or more, average over 3,000, against the control and the ordinary player on the same deals: 10,000 games a goal, seeds 5,020,000 on. If (1) isn't ahead of the control at 7 by more than twice the error, sharing isn't what costs 7. (3) or (4) goes further only if its mean gain over 6, 7 and 8 is more than twice its error and it loses nothing clear at 5, 9 and ten.
  **Result (12:10 UTC):** (4) wins clearly, by 4.0 ± 0.3 points over 6, 7 and 8, and gains at 5 and 9 as well: [counting errors evenly](RESULTS.md#counting-errors-in-chances-evenly). It goes on to 48,000 updates as the candidate for 1 to 9. It fails at ten, 0.0056% against 0.0224%, so ten is trained or played separately. (3) loses 1.6 ± 0.3. Sharing does cost 7 something, 2.8 ± 0.6 points by (1), but less than the weighting did.
- **Weights in between** (Turbo13; rule fixed 12:30 UTC, two minutes after the runs started and before anything was scored). Dividing errors by p(1-p) wins at ten, and not dividing wins at 5 to 9. Step 2 needs both: for a weak player 7 or 8 is as rare as ten is here. So two more runs like (4), from the same state for 12,000 updates, divide by p(1-p) to the power .5 and .25. Scored as (4) was: 10,000 games a goal at 5 to 9 on the same deals, and 200,000 games of ten by exact chance. The one to carry on is the one that is best at ten among those not behind (4) by more than 1 point in the mean over 5 to 9. If neither qualifies, even counting stays for 1 to 9. **Result** (14:42 UTC): the rule picks .5, but only just. It's 0.99 ± 0.21 points behind at 5 to 9, against a limit of 1, and makes ten in 0.0141%, against 0.0085% for .25 and 0.0056% for even counting ([table](RESULTS.md#counting-errors-in-chances-evenly)). It isn't trained on for step 1: step 1 now has a separate network for ten, and even counting is best at 5 to 9. For step 2 the choice is made there, below.
- **Ten, taught by the separate ten player** (fixed 10:18 UTC). Where a board needs every remaining cell for its last Tetrises, the output for all of them is taught the ten player's chances instead of the network's own. From the first round's state, 12,000 updates at the second round's rates, so the second round's mark at 24,000 is close to a control. It's judged on ten (400,000 games by exact chance) and on whether goals 5 to 9 lose anything. If ten stays well under 0.039% with a teacher that gets 0.043%, that points to the size of the network.
  **The first try was void** (12:02 UTC): the teacher was run on empty tables and taught nonsense, so that network never made ten and lost 1 to 3 points at goals 5 to 7. The teacher is now checked against its own chance on an empty board, 0.0329%, before training starts. The second try starts from round two's state at 42,800 updates, 12,160 more, rate .0003 falling to .00002.
- **Honest chances from an extra output layer** (tried on the first round's network, 10:27 UTC; development games). [`tools/ending_head.py`](tools/ending_head.py) fits a second set of outputs, on the same last hidden sums, to how the player's own games ended: for each number of Tetrises still wanted, the chance of 1, 2, ... 10 more. The play doesn't change. Fitted on 12,000 games a goal and tested on 4,000 others, with the kinder ending. For 8 or more with 91-100 pieces to come the network's own claim is 7.7 points too high and the fitted one 0.4 too low. Over goals 2 to 9 and every ten pieces the fitted one is within 2 points; at goal 1 it's 2.4 ± 1.9 and 2.7 ± 3.2 too low in the last 30 pieces, where only 78 and 47 of the test games were still undecided. The final test has 200,000 games each at goals 1 and 2, and meets the same line or is reported as a miss. **The final test's deals, seeds 7,000,000-7,999,999, are seen by neither the network nor the fitted outputs, nor used to pick either.** It also says the chance of every final count while going for n. Ten is too rare to fit this way and needs its own claim.
- **Counting errors evenly was the answer for 5 to 9** (Turbo13, 12:12 UTC; `-DEVENLY=1`). The first two rounds divided each error by p(1-p), so unlikely goals counted most. Without that, at 24,000 updates, 7 or more comes 4.8 ± 0.6 points more often than from the second round. On other deals (8,000 a goal) I get, over the ordinary player: 5 or more +4.0 ± 0.4, 6 +4.8 ± 0.5, 7 +5.9 ± 0.6, 8 +8.6 ± 0.7, 9 +7.9 ± 0.5. The old-weight runs, usual size and wide, are stopped.
- **But ten suffers:** 0.0057 ± 0.0005% of 100,000 games, against 0.0232 ± 0.0019% for the second round at 24,000, and it claims 0.33%. So the ten player teaches that output (fixed 12:20 UTC): from the even network's state at 24,640, 12,160 updates, rate .00036 falling to .00002, everything counted evenly except the taught output, which keeps the old weight times .02, .1 or .5, one run each. The one kept has the most ten, among those that lose nothing at 5 to 9 by more than twice the error. If none reaches 0.039%, step 1 ends as two networks: the even one for 1 to 9 and the separate ten player for 10 (the coordinator's decision, as Andrew's request allowed several models). Fixed 14:00 UTC, before the final scores, though after an early look at 33,760 updates (averages over 1,000; ten 0.022, 0.033 and 0.039%, each ± 0.004; 7 or more 6.2, 4.8 and 0.7 points over the ordinary player, each ± 0.6): losing is measured against the even network at 24,000 updates, on the same 8,000 games a goal, and the averages over 1,000 and 3,000 updates are both scored, so the pick is from six. Tightened by the coordinator, also before the final scores: ten isn't bought with the other goals. One network is step 1 only if, besides, its mean over goals 5 to 9 is within 1 point of the finished even network's (48,000 updates, due about 16:00), on the same games. Otherwise it's two networks. All three runs are recorded either way.
  **None passed (14:21 UTC), so step 1 is two networks.** The strongest lesson got ten to 0.038 ± 0.003% and lost 3.0 points in the mean over 5 to 9, the middle one 0.028% for 0.7, and the weakest 0.017% for nothing ([numbers](results/goals-ten-taught.csv)).
- **Step 1 as two networks** (fixed 14:34 UTC, before the finished even network arrived and before any final game). Going for ten, the separate ten player (`models/hundred/ten-18000-avg1000.bin`) plays until ten is lost, then the goals network. Goals 1 to 9 are the goals network's: the best mean over 5 to 9 on 8,000 development games a goal among the finished even network's averages over 300, 1,000 and 3,000 updates. The ten-taught run with weight .02 had 12,000 more updates than the 24,000 network and is 0.6 ± 0.2 points better, so it's a candidate too, but only if it's ahead of those by more than twice the error. Then the fitted chances, for both networks, on games of the chosen pair. Final deals: 7,000,000 to 7,199,999 for every goal and the ordinary player, 7,200,000 to 7,599,999 for the ten player alone by exact chance. A rehearsal on the 24,000 network found no chance outside the limits, ten included: before the first piece 0.54% said and 0.56 ± 0.04% happened in 40,000 held-out games with the kinder ending.
  **Chosen** (15:41 UTC, before any final game): the even network at 48,000 updates averaged over 3,000, [`goals-known-evenly-48000-avg3000.bin`](models/hundred/goals-known-evenly-48000-avg3000.bin). Mean over 5 to 9 against the 24,000 network: +0.92 ± 0.23 points, against +0.84 and +0.85 for its averages over 300 and 1,000, and +0.59 for the ten-taught run with weight .02. So the pick is from five.
  **More games for the fit** (15:47 UTC, before any final game): with 12,000 games a goal, the fit was 2.1 points low for goal 8 at the start on 4,000 held-out games, 2.3 standard errors, and within 1.1 everywhere else. That's likely luck, but goals 1 to 9 get twice the games for fitting and for checking. The final test follows whatever that shows.
  It was luck: with 24,000 fitting games a goal and 8,000 held out, every goal and every ten pieces is within 1.2 points. The fitted outputs are [`goals-pair-chances.f32`](models/hundred/goals-pair-chances.f32), fixed 15:54 UTC, before any final game.
- **Step 1 is finished** (16:12 UTC): every goal passes, and no chance missed in 470 checks. [Results](RESULTS.md#a-player-for-n-or-more-tetrises-finished). Final deals 7,000,000 to 7,599,999 are used up.
- **Goals with search** (set out 16:45 UTC, after one look: 2,000 development games a goal with the best four landings one piece further gain 2.1, 4.8, 7.3, 8.2 and 6.8 points at 5 to 9, each ± 0.5 to 1.3). [`src/goalsearch.c`](src/goalsearch.c) looks at close landings one to three pieces further, close meaning that the logarithm of their odds is within a set gap. Turbo12 tries four settings of it and stops there. Settings, times and the test on fresh deals are Turbo6's: [below](#how-much-search-adds-to-the-players-for-n-or-more-fixed-23-december-1640-utc-before-any-development-or-test-game). The chances aren't refitted for search, so they'd be too low for a player who searches.
- **The fitted chances hold on the even network** (24,000 updates, development games): within about 1.1 points at every goal from 1 to 9 and every ten pieces.
- **Is it the size?** (10:31 UTC) [`tools/widen_goals.py`](tools/widen_goals.py) makes the first round's state wider, from 52,548 weights to 188,844, with new units that change nothing at first: 1,000 games came out the same. It then trains for 12,000 updates at the second round's rates. An update takes three times as long and a game twice.
  At equal training (16,800 updates) the wider one is ahead at every goal when both are averaged over 1,000 updates: 5 or more by 0.4 ± 0.4 points, 6 by 1.4 ± 0.5, 7 by 1.0 ± 0.6, 8 by 1.9 ± 0.6, 9 by 0.7 ± 0.5 (8,000 development games a goal). Over the five goals that's 1.06 ± 0.24. Averaged over 3,000 it's 0.4, -0.2, 1.1, -0.5 and 0.4, or 0.24 ± 0.24, so the gain isn't settled. Its opening claims are as hopeful. Two longer runs from round two's 40,720-update state were stopped when even counting won. Two wide runs with even counting took their place (Turbo6, 12:16 UTC): from the first round's state, widened with two different seeds, 36,000 updates at the same rates as the even network. They're scored at 24,000 updates as it was, 10,000 games a goal at 5 to 9 on the same deals. [A second seed at the usual size](RESULTS.md#counting-errors-in-chances-evenly) matches the first.
- **Training for restarts, after the network is finished** (never started, replaced by [a newer plan](#training-for-restarts-set-out-again-23-december-1648-utc-before-any-game-or-training-for-it); written 09:42 UTC, before any such network was trained). Andrew suggested training this way. The value of a board is the chance of the goal less a price for every piece still played, never below 0, where giving up is worth 0. The right price is one over the pieces needed for each hit. It depends on the final goal, so each goal has its own network. Two of them, known last I: 8 or more at .0044 a piece and 9 or more at .0020, which is nine tenths of the right price for the first round's player with its best rule. At the full price a new game is worth exactly 0, and the network couldn't tell good openings from bad ones.
  They start from the first round's state and train as the second round does: 36,000 updates, the same rates. So the second round is the control. Picked among three averages by pieces a hit on 10,000 games, seeds 5,100,000 on, with the best rule by `tools/newgame.py`. Measured on 40,000 fresh games, seeds 7,500,000 on, the rule found on the first half and scored on the second, against the second round's network on the same deals.

## Training for restarts (set out again 23 December, 16:48 UTC, before any game or training for it)

This replaces "Training for restarts, after the network is finished" above. That entry's start, control and deals are out of date: the finished network was trained with even counting, and 7,500,000 on are used up. Turbo12.

**The question.** If a player may give up a game and start again, how many pieces does it play for each goal made? Does a player trained for that beat the [finished network](RESULTS.md#a-player-for-n-or-more-tetrises-finished) with the best restart rule? Every piece counts, also those of games given up. The chance a game is given beside it.

**First, a cheap check without training.** The finished network plays for the chance alone, and only the rule knows about restarts. What could play that knows add? From 40,000 of its games a goal, [`tools/quit_worth.py`](tools/quit_worth.py) fits what each board is worth when restarts are allowed: the chance of the goal, less the price of the pieces still to come, less the hits lost by giving up. [`src/quitplay.c`](src/quitplay.c) then plays the landing with the most worth, and gives up at 0. That is one step of improvement. A second step, fitted on the improved player's own games, shows whether more is coming.
- Goals 5 to 9. Fit: seeds 8,200,000 to 8,239,999. Measured: seeds 9,000,000 to 9,039,999, paired with the finished network and the best rule from the fitting games.
- This isn't a strict upper limit, since the fit is linear in the network's last sums and training could learn more. But if two steps gain little, training has little to find.
- **Training goes ahead if** the second step saves at least 2% of the pieces at 8 or at 9. Otherwise the check is the result, and it's published as that.
- Ten isn't in the check: its hits are too rare, and its own network plays it.

**The check as set out failed, and its tool was at fault** (17:31 UTC). The players that know about restarts needed more pieces a hit than the finished network with the best rule: 9 to 34% more after one step, and up to 25% more after two ([all of it](results/restarts-check-first.csv)). By the rule above there would be no training. But a sound step of improvement can't lose that much, so I looked for the cause on 8,000 other games a goal, seeds 8,240,000 on, at goals 5, 8 and 9. Giving up by the fitted worth costs 0.1 to 1.2%. Choosing landings by it does the harm: it's fitted over whole games, and isn't accurate enough to tell close landings apart. With a tenth of the correction most of the loss is gone: 4.6 ± 0.3% saved at 5, 1.6 ± 0.8% lost at 8 and 2.1 ± 1.7% saved at 9 ([scales](results/restarts-check-scales.csv)).

**The repaired check** (fixed 17:34 UTC, before its games; it's a second attempt, made after seeing the first fail). Landings are chosen by the chance plus a part of the correction, and giving up uses all of it. For each goal and step the part is the best of .05, .1, .2 and .4 on 20,000 games, seeds 8,240,000 to 8,259,999. The second step is fitted on games of the first step's player with its part. Measured once, on seeds 9,040,000 to 9,079,999.
- **Training goes ahead if** the second step saves at least 2% at 8 or at 9, as before, and also at least twice its error.
- A gain at 5 to 7 is reported but doesn't start the training at 8 and 9.

**Result** (18:04 UTC): 0.0 ± 0.5% saved at 8 and 1.1 ± 0.8% lost at 9, so the training below isn't started. 5.3 ± 0.2% is saved at 5 and 1.1 ± 0.2% at 6. [Results](RESULTS.md#playing-for-restarts-without-training-for-them).

**Then, if it passes, training.** One network each for 8 or more and 9 or more, from the finished network's state, with even counting. 36,000 updates at a rate falling from .0005 to .00002. The price a piece is nine tenths of one over the pieces a hit of the finished network with its best rule. At the full price a new game is worth exactly 0, and good openings can't be told from bad ones.
- **Control:** more training could help by itself. So the finished state also gets the same updates without a price.
- Picked among averages over 300, 1,000 and 3,000 updates by pieces a hit on 10,000 games, seeds 9,100,000 on.
- **The test, once:** seeds 9,200,000 to 9,239,999. For each player the best rule is found on the first half and scored on the second. Reported against both the finished network and the control, with paired errors.

## How much search adds to the players for n or more (fixed 23 December, 16:40 UTC, before any development or test game)

**Done, 20:43 UTC:** search adds 5.0 points at 0.1 ms, 6.2 at 0.5 ms and 7.0 at 1.5 ms, averaged over goals 5 to 9 ([results](RESULTS.md#goals-with-search)).

Asked by the coordinator. The [finished pair](RESULTS.md#a-player-for-n-or-more-tetrises-finished) plays without search. How much more often does it make each goal with search, at about 0.1, 0.5 and 2 ms a move? It may run on phones, so small times matter. Turbo6.

- **The search** ([`src/goalsearch.h`](src/goalsearch.h), in `src/goals.c` and `src/tenplay.c`): the few best landings are valued again by the mean over the next piece of its best reply, as the ten player's search does. New: the best replies can be valued the same way, one piece further. Landings well behind the best aren't looked at again. And replies come from Tetris-only 1's pruning network, as in the record players. It wasn't trained for goals, so the test includes keeping more replies.
- **Deals:** last piece a known I and the kinder ending, as in step 1's final test.
- **Development:** seeds 5,300,000 on, goals 7, 8 and 9, 4,000 games a goal, every setting on the same deals. Two sets: one piece further with 3 or 5 landings, a margin of .5 to 3 in log odds, and up to 4 or 8 replies; and two pieces further with 3 landings, 2 or 3 replies and a margin of .3 to 2. For each time the setting with the best mean over the three goals is taken, among those within a tenth of the time. The three settings then serve all ten goals. Ten isn't used to choose: it's too rare. Added at 16:50 UTC, having seen times but no strengths: six tighter settings, margins of .1 to .5 with 2 or 3 landings, since a margin of .5 still took about 0.17 ms.
- **Time** is a move's mean while the goal is open, on one core of this machine, with the settings timed in turns and the fastest of three kept. A phone will differ.
- **The test, once:** seeds 10,000,000 on, no search and the three settings on the same deals. 20,000 games a goal for 5 to 9 and 10,000 for 1 to 4. Ten: 40,000 games by exact chance times 12.25 for the kinder ending.
- **Reported:** the share of games that make each goal, with paired gains; time a move; and pieces for each goal made, both playing every game out and with the best rule for starting again (`tools/newgame.py paths`), found on the first half of the games and scored on the second.
- The fitted chances were made for play without search, so they won't be right for these players. That's not tested here.
- **Chosen by that rule** (18:08 UTC, before any test game; [all 22](results/goals-search/settings.csv)). Development gain in the mean over 7 to 9, each ± 0.5: **0.10 ms, +6.4:** 3 landings, one piece further, margin .5, up to 4 replies or .8 of the pruner's odds. **0.50 ms, +8.3:** 3 landings, two pieces further with 2 replies, margin .2, the same pruning. **1.4 ms, +8.5:** 3 landings, two pieces further with 3 replies, margin 1, up to 8 replies or .95. Nothing tried between that and 2 ms was better. The last two can't be told apart yet, and the picks flatter these gains a little.

## A player weakened by dropping units (fixed 23 December, 22:50 UTC, after a first look and before any curve was read)

Step 2 of [point 11](#what-counts-decided-by-andrew-23-december-sydney), first part. The player is [step 1's network](models/hundred/goals-known-evenly-48000-avg3000.bin) with a share of its units giving nothing while it plays: [`src/dropplay.c`](src/dropplay.c). A unit dropped at one share is dropped at every larger one, so turning the slider up only ever takes more away. The predicting network is Turbo12's part.

**The first look** (300 games a setting, going for 5, units drawn again for every piece): with a tenth of the hidden units dropped it makes 5 in 79% of games, with three tenths in 2%. For the row and column features that's 91% and 40%.

**What's settled by test, in this order.** Development games, seeds 5,020,000 to 5,029,999, 100 pieces with a known last I:
1. **Which units, and whether to rescale what's left.** The 128 hidden units, the 592 row and column features before them, or both. With and without multiplying the rest by 1 / (1 - share). Going for 3, 5 and 7, nine shares, 400 games each. Kept: the one that gets from full strength to a beginner in the most even steps, meaning the smallest worst jump in games won between neighbouring shares when each version's shares are respaced to cover its own range. If two are within the errors, the simpler one: no rescaling, one layer.
2. **Drawn again for every piece, for every landing, or once a game.** Compared where they're equally strong going for 5. For once a game, also how much players with the same share differ: 40 fixed players, 200 games each at three shares. A level has to mean one strength, so if they spread by more than 5 points in games won beyond chance, once a game isn't used.
3. **Always downwards:** the version kept, 4,000 games at 12 shares for every goal from 2 to 9. Dropping more never wins more, within twice the error. It should reach a beginner, under half a Tetris a game.
4. **Going for n is the best way to make n,** at every share, within twice the errors. Odds between landings failed this. It's reported whatever it says.
5. **Sensible mistakes:** boards at several shares, the landing chosen beside full strength's, and beside our 1,003- and 238-weight networks at equal average Tetrises: what the mistakes cost by step 1's chances, holes made, and height at the end.
6. **Training with units dropped** only if 3 fails.

**Not chosen (Andrew, 24 December, on seeing the example boards):** "no this doesn't look good actually. this is just dropout on the existing best network right? I was afraid that might be a bit too blunt". The measurements stand, but this isn't the weak player for step 2.

**What was measured, by 00:16 UTC on 24 December** ([results](RESULTS.md#a-player-weakened-by-dropping-units)): the row and column units, drawn again for every piece, no rescaling, no exact knowledge, shares 0 to .6. After its goal is made it goes for one more, and once it's impossible, for the most that still is possible (Andrew, 23 December).
- **Tests 1, 2, 3 and 5 are met,** so 6 isn't needed. Test 1's rule didn't separate the versions, because any curve can be respaced into even steps, so the gentlest slope decided.
- **Test 4 isn't met for goals of 2 and 3.** From 15% dropped for 2, and 30% for 3, aiming one or two higher makes the goal more often, by up to 10.2 ± 1.0 points. For 4 and up, going for n was best or level at every share.

**No exact knowledge.** Step 1's player works out some endings for certain. A weak player shouldn't, so here the network judges every landing. At full strength that seems to cost next to nothing: going for 7, 68.5% against 68.6% on the same 1,000 games. Test 3 checks the other goals.

## Predicting how a weakened player will do (written 23 December, 22:56 UTC, before any network was trained on more than a trial)

Step 2 of [point 11](#what-counts-decided-by-andrew-23-december-sydney), second part, by Turbo12. The player is [Turbo13's](#a-player-weakened-by-dropping-units-fixed-23-december-2252-utc-after-a-first-look-and-before-any-curve-was-read), and was settled at 23:09 UTC: row and column features dropped, drawn again for each piece, no rescaling, no exact knowledge, shares 0 to .6. **After its goal (Andrew, 23 December, by way of the coordinator):** "after making the goal, go for one more. when impossible, go for the highest that is possible." Taken literally: a goal is impossible when it's more than the smaller of the pieces left and (filled cells + 4 x pieces left) / 40, rounded down, and that number is also the highest possible. So a player who has missed its goal gambles and usually tops out. Shown that, Andrew said: "yes that's exactly what's supposed to happen. you have a goal, other measures do not matter". A player with a goal is judged by its chance of making it, not by averages. One check of the player is still to come: that dropping more never plays better. If that fails, these games are played again.

- **Asked:** the board, pieces left, the share dropped, and how many more the player is going for, 1 to 10. That's all the player goes by: once its goal is made it wants 1 more, and once it's lost, the most possible. The same player finishes differently going for 3 and for 7, so this can't be left out.
- **Answers:** the chance of 0, 1, ... 10 more Tetrises, adding to 1. Counts that the cells rule out get 0.
- **Network** ([`src/predict.c`](src/predict.c)): step 1's shape with inputs for share and aim, starting from step 1's layers. Learned by plain cross-entropy. It chooses no moves.
- **Labels:** complete games, each with its own share, evenly over the slider, and its own goal, 1 to 10. Kept: the first board and every fifth after it, before the piece is seen.
- **Seeds:** games 50,000,000 on to learn from, 60,000,000 on to choose by, 70,000,000 on for one final test (40,000 games). Up to 2 million to learn from, fewer if the loss stops falling with more.

**What's compared on the first 80,000 games,** by log loss on 10,000 games it hasn't seen, with errors by resampling games:
1. **A table** of (share, pieces left, count, aim) from the same games, smoothed as well as I can. The network has to beat it, and by how much says what the board is worth.
2. **Less luck in the labels:** teaching a board partly what the network says five pieces later in the same game (LAMBDA 1, .9, .7).
3. **Several finishes from one board** against more games, at equal core time.
4. **Starting from step 1's layers** against random weights.
5. **Size:** half and double the width, against time a look.

**The final judgement,** on the fixed player: log loss against the table, and whether chances come true, by share, by stage (100, 80, 60, 40, 20, 10 and 5 pieces left) and by aim. The first piece is looked at on its own, since the forecast and a player's level both start there.

**Stopped at 00:24 UTC, 24 December:** Andrew has seen this player's boards and doesn't like how it plays, so it isn't the weakened player after all. The games and training stopped there, with about 600,000 games kept. The programs serve whichever player comes next. What was learned on the way, on 80,000 games, tested on 10,000 others:
- Under the first rule for a lost goal, log loss a board: the table 1.173, the network 1.055. Teaching a board partly what the network says five pieces later (LAMBDA .7 or .9) gives 1.051 and 1.052. Random starting weights: 1.065. ([numbers](results/predict-training-first.csv))
- Under Andrew's rule, with LAMBDA .8: 1.151 for the table, 1.035 for step 1's shape and 1.040 for one twice as wide from random weights. ([numbers](results/predict-training-second.csv)) More games, smaller networks and the final test weren't reached.

## The network that predicts a weakened player, whichever it is (design, 24 December, 02:10 UTC; nothing trained)

Step 2b of [point 11](#what-counts-decided-by-andrew-23-december-sydney), by Turbo9. It takes over from [Turbo12's design for the dropped player](#predicting-how-a-weakened-player-will-do-written-23-december-2256-utc-before-any-network-was-trained-on-more-than-a-trial), whose programs mostly serve ([`src/predict.c`](src/predict.c)). It fits any weakened player with one slider and a goal. **Training waits for Andrew's choice of player.**

**In:**
- **The board and the pieces left,** as step 1's network sees them, before the next piece is seen.
- **The setting, from 0 (full strength) to 1 (weakest).** The slider is first re-marked by strength, from about 20 settings of 2,000 games each: equal steps of the setting are equal steps in average Tetrises going for 5. A slider that's steep in one place then still spreads evenly, and nothing here depends on what it's made of. A gap in strength, as [below one unit](RESULTS.md#less-than-one-unit), would stay a gap.
- **How many more Tetrises it's going for,** 1 to 10. Without it the answer is a blur: going for 3 and going for 7 end differently from the same board.
- **The count so far isn't an input.** The player sees only the board, the pieces left and how many more it wants, so the count can't change how it goes on. It's added to the answer.

**Out:** the chance of 0, 1, ... 10 more Tetrises, adding to 1, with 0 for what the cells rule out. With the count so far that's the chance of each final count.

**One person at a time.** If the player mixes in a second network, each such network is a different person and gets its own predictor. Several in one, with the person as an input, can wait until there's a second one.

**Games.** Whole games of the 100-piece deal as [decided](#what-counts-decided-by-andrew-23-december-sydney) (point 9), each with its own setting and goal. The first board is kept and every fifth after it.
- **Settings:** evenly from 0 to 1, but a tenth of the games at exactly 0 and a tenth at exactly 1, as networks are worst at the ends.
- **Goals:** half evenly from 1 to 10, half within 2 of what that setting makes on average, since that's what a player with a best of their own goes for. This only decides where the network learns most. It doesn't bias the chances, as setting and goal are both inputs.
- **How many:** 100,000, 200,000, 400,000 and so on, up to 2 million. It stops when doubling gains less than .002 in log loss on the games to choose by, and the first board gains nothing either. The first board matters most, since a level is worked out from it alone, and it gets one label a game. A million games are about 5,000 for each of 20 settings and 10 goals, which is ± 0.7 points on a chance of one half before any smoothing.
- **Seeds:** 82,000,000 on to learn from, 85,000,000 on to choose by (20,000), 86,000,000 on for the one final test (40,000).

**Training:** plain cross-entropy from step 1's layers, LAMBDA .8, as in Turbo12's last trials. Two seeds. Then half and a quarter of the width, as this has to run in a browser.

**How it's judged,** on the final games, once:
1. **Log loss** a board, by setting, stage and goal, with errors by resampling whole games. Beside it, two cheap rivals: a smoothed table of (setting, pieces left, goal), and step 1's own ten chances corrected for the setting. The network must beat both at every stage from 90 pieces left down. If the second comes close, the simpler one wins.
2. **Do its chances come true?** For "n or more" at every n, boards in ten bins of what it said, by setting, stage and goal. Each game counts once a bin, by its first board there (changed 04:28 UTC, after [the rehearsal](RESULTS.md#predicting-a-weakened-player-the-rehearsal) showed that a random one finds gaps in chances that are exactly right). Bar: no bin with 1,000 games or more is off by over 3 points beyond its own error, and the average gap is under 1.
3. **The first board alone:** every tenth of the setting at every goal, 2,000 fresh games each. Bar: under 1.5 points on average, as steps 3 and 4 lean on it.
4. **Against the truth:** 200 random boards played on 500 times each. Log loss is mostly luck of the pieces. This shows the network's own error.
5. **The best goal.** A forecast takes the highest chance of n over all goals. The highest of ten slightly wrong numbers is too high, and a player who changes goal in the middle isn't one it learned from. So 10,000 games are played by a player who takes the best goal anew before each piece, and the chance said on the first board is set against what happens. If that's off by more than 2 points, the forecast keeps one goal a game, or the network learns from such games too.

**Hours,** by timing the programs on one core of this machine: a game of a player mixed from two networks takes 32 ms, of one network about 16. Learning takes 3.2 ms for 128 boards, so a pass over 2 million games is about 15 minutes.

| | Core-hours | On four cores |
|---|---:|---:|
| Marking the slider, 40,000 games | .4 | 6 min |
| 1 million games, probably enough | 9 | 2 h 15 min |
| 2 million games, the most | 18 | 4 h 30 min |
| Training: two seeds, two smaller sizes, four passes each | 3 to 4 | 1 h |
| Tests, about 370,000 games (100,000 boards played on, 200,000 first boards) | 3 | 45 min |

So about 4 hours from Andrew's answer with a million games, and under 7 at most. A second machine halves the games' share.

**The 600,000 games of the dropped player** are worth one use: a rehearsal, about an hour. They show whether the scoring, the corrected step 1 rival and the bins work, and how much loss still falls from 100,000 games to 600,000, which nobody has measured. That player redraws its weakness for every piece, so its games are noisier, so the new player probably needs no more of them, though that is a guess. Nothing else is kept: no weights as a start, no figures, no bars moved because of them.

### The rehearsal (rules written 24 December, 02:15 UTC, before any of its games)

By Turbo9, on Turbo12's player with dropped units (0 to 60% of the row and column units, drawn again for every piece). Nobody has picked that player. It asks two things: does the scoring work from start to finish, and how fast does loss fall from 100,000 games to 600,000?

- **Games are played anew,** since the boards of the earlier 600,000 aren't at hand. Seeds: 87,000,000 on to learn from, 87,700,000 on to choose by (20,000 games), 87,800,000 on for the test (40,000), 87,900,000 on for marking the slider (21 settings × 1,000), 88,000,000 on for first boards (500 a cell, not 2,000), 88,200,000 on for boards played on, 88,400,000 on for the best goal.
- **Trainings:** 100,000, 200,000, 400,000 and 600,000 games, each set holding the smaller ones, two seeds. Each size is trained for four passes, and also for as many steps as four passes over 600,000, so that a small set isn't judged on a short training. The better of the two on the games to choose by stands for the size, by the mean of the seeds.
- **Loss by size** is read on the 20,000 games to choose by, in pairs, with errors by resampling games. The test games are used once, by the 600,000-game network of the better seed.
- **The best goal, three ways,** 10,000 games each on the same pieces: the goal is n itself; the best goal on the first board, kept; the best goal chosen anew before every piece. n is drawn as the goals are. In each, the chance said on the first board is set against how often n came.
- **Run by** [`tools/predictor.py`](tools/predictor.py) from one small file that names the player, its range and its seeds, so the real run needs only a new file.
- **Done, 04:28 UTC:** [results](RESULTS.md#predicting-a-weakened-player-the-rehearsal). The scoring works, with one rule corrected. A doubling gains about .002 from 100,000 games on, and next to nothing on the first board, so I'd play 1 million, not 2.

## One network, many strengths: units switched on in a fixed order (sample, written 24 December, 00:49 UTC, before any of its numbers)

Andrew's direction for the weak player (24 December Sydney), by way of the coordinator: "love the idea of a single network learning to play well with different levels of fixed activation." Led by Turbo12; Turbo9 measures it and draws the pictures. This was a 27-minute sample to judge by. **Andrew said yes to the real training at 04:45 UTC, 24 December:** train first, then run the predictor once on the result.

**The design** ([`src/units.c`](src/units.c)):
- **The slider** is N, the hidden units switched on, 0 to 64, always the first ones. Everything else is cut in step: N/64 of the 24 row features, the 16 column features and the 16 filters, rounded up. Both hidden layers lose the same units. At N = 1 there's one of each, and at 0 the player sees nothing. The clock is always on.
- **One set of weights.** Only the biases of the hidden units and outputs are each setting's own. That's how it's told its setting, and it lets a weak setting state other chances from the same units.
- **Training** is step 1's, with one setting for each update of 1,000 decisions. A setting has its own 64 boards in play, so it learns on boards it gets itself into. Its targets come from its own units, so it learns what a board is worth when the rest is played at its strength.
- **Which setting:** all units a third of the time, else one of 18 others evenly.
- **Goals** are step 1's ten outputs. After the goal: one more, then the most still possible.
- **No search,** so no pruner to weaken. In training the last piece is exact, and so is the table for the end of a ten. In play the weak player knows neither.
- **A slider without steps,** in the real training: the last unit fades in, and biases are blended between settings.

**The sample:** four runs, one core each, 27 minutes: from step 1's network with its heaviest units first (two learning rates), and from random weights (all units a third or a tenth of the time). The better start goes to Turbo9. That's a choice by eye from four, and says little about how strong the finished network will be.

**What it should settle:** does strength fall evenly towards nothing or off a cliff, and does play with 1 to 10 units look like a person's?

**The real training,** if it's wanted: about 48,000 to 96,000 updates at .3 s, so 4 to 8 hours a run, one core each, two seeds or more side by side. Its test would be: all units within a point of step 1's network at goals 5 to 9; more units never worse; and N reaching under half a Tetris a game.

**Risks:** a cliff in the first few units; full strength suffering from weights shared with weak settings; settings between the trained ones.

**Result of the sample** (24 December, 01:21 UTC): **there is a cliff, and it's at the first unit.** Tetrises in 100 pieces going for 5, 200 games a setting, so ± about .15 ([all four runs](results/units-sample.csv)):

| Units on | 0 | 1 | 2 | 4 | 5 | 8 | 16 | 32 | 64 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Weights not 0 | | 109 | 167 | 372 | 592 | 1,045 | | | 52,418 |
| From step 1's network | 0.00 | 3.92 | 3.94 | 3.75 | 4.66 | 4.75 | 5.18 | 5.38 | 5.80 |
| The same, slower rate | 0.00 | 3.44 | 3.38 | 3.50 | 5.04 | 5.01 | 4.85 | 5.36 | 5.66 |

- **One unit of each kind, 109 weights, already makes nearly 4.** From random weights the cliff is higher up: nothing below 5 or 10 units, then 4 to 4.4 at once. Those runs hadn't found a use for their first units in 27 minutes.
- **More training would make the weak end stronger,** so it can't mend this. Between 1 and 64 units the slider covers 4 to 5.8.
- **It isn't about the number of weights.** Taking the single row feature away leaves 3.6. Taking the single column feature away leaves 0.4.

**Ways to smooth it, tried without training:**
1. **Switching on where the first unit looks, bit by bit.** The column feature seen in only some of the ten columns, from the left, the right or the middle: 0.0 to 0.9 for 8 columns or fewer, then 3.9 by the last one or two. Still a cliff. The row feature alone, by height: 0 to 0.5.
2. **A fixed opinion** ([`tools/opinion.py`](tools/opinion.py)): 32 good units, and the other 32 a random network that always says the same of the same board. Its weight is the slider. It never changes from piece to piece, so the mistakes are steady ones. Strength falls evenly, for three random networks out of three, at different speeds. 1,000 games each for the first:

| Weight of the opinion | 0 | 4 | 8 | 10 | 12 | 14 | 16 | 18 | 20 | 24 | 32 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Tetrises | 5.23 | 5.00 | 4.40 | 4.00 | 3.46 | 2.73 | 2.10 | 1.61 | 1.13 | 0.60 | 0.09 |

**Finer steps, each trained for itself** (02:06 UTC). One unit of each kind is 109 weights. [`src/tiny.c`](src/tiny.c) trains it with only some of them on, always in the same order, largest first, for 100 s (about 1,100 updates) from the one-unit network. Three orders, 300 games a step going for 5 ([every step, trained and untrained](results/tiny-sample.csv)):

- **Cells the pattern sees, of 12:** 3 cells 0.01, 4 cells 3.6, 6 or more 4.1 to 4.2. One weight makes the whole jump, on both seeds. Untrained it was gentler: 0.2 at four, 2.7 at five.
- **Row and column inputs, of 28:** 11 inputs 0.02, 12 inputs 3.95.
- **Weights, every layer cut alike:** stairs, the same on two seeds within .16:

| Weights on | 80 | 90 | 91 | 92 | 93 | 94 | 95 | 96 | 105 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Tetrises, seed 1 | 0.00 | 0.08 | 0.97 | 1.22 | 1.52 | 1.64 | 3.57 | 3.46 | 3.80 |
| Seed 2 | | 0.08 | 0.90 | 1.21 | 1.53 | 1.50 | 3.41 | 3.51 | |

**So there is no smooth path among these three.** The third gives real players at 1 to 1.6, then one weight takes it to 3.5, and nothing lands in between. Training doesn't fill the gap; it makes each step as strong as it can be. Limits: every step started from the one-unit network, not from random weights, only these orders were tried, and each step was trained alone, not sharing weights with the others.

**An opinion that is learned** ([`tools/opinions.py`](tools/opinions.py), [samples](models/opinions/)): a copy of the network from early in its training instead of a random one. Three ages (36, 79 and 204 updates) all fall evenly from 5.2 to under 0.1 ([strengths](results/opinions-sample.csv)). Cells covered after 20 pieces, 400 games each ([all](results/weak-looks-sample.csv)):

| Player | Tetrises | Covered cells |
|---|---:|---:|
| All 64 units | 5.8 | 0.7 |
| Early copy, 204 updates, weight 64 | 1.6 | 1.8 |
| 94 weights | 1.5 | 4.6 |
| Random opinion, weight 16 | 2.0 | 3.7 |

**What I'd propose:** good units plus an early copy's opinion, with the good units trained knowing how strong the opinion is (their own biases for each strength), so they play as well as they can with it and value boards at that strength. The opinion must decide only which landing is played. If it were part of the value being learned, the good units would learn to cancel it. That isn't written yet. Both parts are learned; that they're added together, and how strongly, is the made-up part. It costs strength at the top: 32 good units make 5.2 to 5.4 against 5.8, so full strength stays with today's network.

**The training is written and tried for two and a half minutes** ([`src/strengths.c`](src/strengths.c), 24 December). No real run until Andrew says yes.

- **The top stays whole.** All 64 units of today's network, and the early copy as a second, separate network ([early90.bin](models/opinions/early90.bin)) that never changes. Twelve weights of the opinion, 0 to 170. A third of the updates are for weight 0.
- **It's one network with a bias for each weight,** plus the opinion. It learns the chance of each goal when landings are picked with the opinion added.
- **Checked:** with weight 0 and before training it plays step 1's games exactly (300 of 300), and a run stopped and resumed ends in the same state, bit for bit.
- **Time:** 0.22 s an update for weight 0 and 0.41 s for the others, as each landing is looked at by two networks. 48,000 updates take about 4.7 hours on one core.
- **The trial, 450 updates, 500 games each on the same deals, going for 5:**

| Weight | 0 | 24 | 52 | 80 | 130 |
|---|---:|---:|---:|---:|---:|
| Before | 5.87 | 4.53 | 2.66 | 1.33 | 0.38 |
| After | 6.07 | 4.25 | 2.19 | 1.05 | 0.30 |
| Change | +0.20 ± 0.06 | -0.28 ± 0.08 | -0.47 ± 0.08 | -0.29 ± 0.06 | -0.09 ± 0.04 |
| Makes 5, before | 96% | 55% | 10% | 0% | 0% |
| Makes 5, after | 94% | 50% | 3% | 0% | 0% |

The gain at weight 0 is extra Tetrises after the goal. It made the goal no more often.

**The weak settings got weaker, not stronger.** 450 updates are too few to say where it ends. But learning true chances doesn't have to make a weak setting play better: if its chances for different landings draw closer together, the same opinion weighs more. I haven't tested that this is the reason. The slider would still work, since a setting is named by the strength it's measured at, and its chances would be its own. "As well as it can with that handicap" isn't promised by this training.

**Why would the weak settings get weaker, and how would the real run tell?** (on paper, 02:16 UTC 24 December, before any real run)

| Possible reason | What it predicts | Test |
|---|---|---|
| **1. The opinion weighs more.** A weak setting's chances differ less between landings, so the same number is a bigger share of the say | Its log odds draw together. Give the untrained network the same share and it's just as weak | Measure the spread (below) before and after. Play the untrained network at the matching weight |
| **2. The learning rate disturbs a finished network** | Settings lose early and win it back as the rate falls. Training with no opinion loses as much | Snapshots at 0, 1, 5, 20, 50 and 100% of the run. A control of 450 updates with the opinion off, all else the same |
| **3. True chances aren't the best thing to add an opinion to.** The pick isn't the landing with the best chance, so nothing says that learning the chances better makes the pick better | Still weaker at the same share, at the end of the run, with the rate near nothing | What's left when 1 and 2 are accounted for |
| **4. Noise** | Another seed moves the other way | A second seed of the trial. The deals aren't the reason: -0.47 is about six standard errors. One training run could be |

Reason 1 was my first guess. The output layer's weights for goal 5 shrank by only 1% in the trial, which says little either way, as the layers before it changed too.

**Reason 1 tested on the trial's network** (24 December): it explains most of the drop. 2,000 new deals, going for 5. Same share: the untrained network with its weight raised until the opinion has the share it has in the trained one ([data](results/strengths-trial-share.csv)).

| Weight | Untrained | Trained | Untrained, same share | Trained less untrained | At the same share |
|---|---:|---:|---:|---:|---:|
| 24 | 4.41 | 4.11 | 4.21 | -0.31 ± 0.04 | -0.10 ± 0.04 |
| 52 | 2.64 | 2.13 | 2.23 | -0.51 ± 0.04 | -0.10 ± 0.04 |
| 80 | 1.39 | 1.04 | 1.00 | -0.35 ± 0.03 | +0.03 ± 0.03 |
| 130 | 0.35 | 0.26 | 0.23 | -0.10 ± 0.02 | +0.03 ± 0.02 |

- **Two thirds to four fifths of the drop at the two stronger settings, and all of it at the two weaker ones,** is the opinion's larger share. What's left at the stronger two is small, about 2.5 standard errors each.
- **But it isn't that weak settings have flatter chances.** The landings drew together by 12% at all four settings alike, and by 12% at weight 0. So it's the shared network that changed. Whether that comes from the early learning rate or from sharing with weak settings, this doesn't say.
- One training run of 450 updates, so nothing here says how a full run would end.

**Two controls for the shrink** (24 December): the same trial at a tenth of the rate, and with the opinion off. One run each, 450 updates, 2,000 deals going for 5 ([data](results/strengths-trial-controls.csv)).

| Run | Landings drew together by | Makes 5 at weight 0 | Change, points |
|---|---:|---:|---:|
| Untrained | | 94.5% | |
| The trial, rate .001 | 12% | 93.0% | -1.5 ± 0.7 |
| Rate .0001 | 8% | 93.3% | -1.1 ± 0.7 |
| Opinion off, rate .001 | 6% | 94.0% | -0.4 ± 0.6 |

- **The shrink has two parts.** About half comes with training at the usual rate even without the opinion. A tenth of the rate removes only a third of it.
- **The top isn't shown to be safe.** No loss here is beyond doubt, but all three point down. The real run has to watch it.

**At the lower rate the trained network plays better at the same share** ([data](results/strengths-trial-slow-share.csv)):

| Weight | Untrained | Trained | Untrained, same share | Trained less untrained | At the same share |
|---|---:|---:|---:|---:|---:|
| 24 | 4.41 | 4.55 | 4.30 | +0.13 ± 0.04 | +0.25 ± 0.04 |
| 52 | 2.64 | 2.61 | 2.33 | -0.03 ± 0.04 | +0.28 ± 0.04 |
| 80 | 1.39 | 1.24 | 1.12 | -0.15 ± 0.03 | +0.12 ± 0.03 |
| 130 | 0.35 | 0.31 | 0.27 | -0.04 ± 0.02 | +0.04 ± 0.02 |

Its goal of 5 is made in 59.9% against 52.3% of games at weight 24, and 8.9% against 5.4% at 52. So the usual rate was hiding a gain. This was looked at after seeing that weight 52 had lost nothing, on the same deals, with one training seed and one goal. The test fixed below needs new deals and a second seed. **A real run should start at .0001.**

**The confirmation, fixed at 02:26 UTC before any of its games** ([`tools/strengths_confirm.py`](tools/strengths_confirm.py)). The test described below, on the low-rate network and a second one from seed 20261230, 450 updates at .0001.
- **Settings:** weights 32, 40, 64 and 100, the trained settings nearest to about 4, 3, 2 and 1 Tetrises. Goals 1, 3 and 5. Deals 5,500,000 on, 2,000 for every comparison, the untrained network with its weight raised to the same share.
- **Better** if the mean of the 12 differences in how often the goal is made is above zero by more than two standard errors for each of the two networks. If only one is, it isn't confirmed.
- **The top:** weight 0, goal 5, deals 5,600,000 on, 16,000 games for each, enough for a standard error near a quarter of a point. It holds if a loss of a point is ruled out: the difference less two standard errors is above -1. It's a loss if the difference is below zero by more than two.

**Result, 02:33 UTC: better at the same handicap, on both networks. The top is not held.** ([every comparison](results/strengths-confirm.csv), [the networks](models/strengths-trial/))

- **Same share of the say:** the trained networks make their goal more often by 3.95 ± 0.32 points (first) and 3.22 ± 0.33 (second), the mean of the 12. Confirmed by the rule above.
- **Most of it is at the stronger settings and goals that are neither sure nor hopeless,** 6 to 8 points. At weight 100 the two networks don't agree on any gain.
- **Full strength lost:** 93.75% and 93.14% make 5, against 95.17% for today's network: -1.43 ± 0.23 and -2.03 ± 0.23 points. It makes slightly more Tetrises (6.0 against 5.9), but by the goal that's a loss.

How often the goal is made, untrained to trained (first network), then the differences in points for the first / second network. Standard errors are 0.1 to 1.4 points:

| Weight | Goal 1 | Goal 3 | Goal 5 |
|---|---|---|---|
| 32 | 94% to 96%, +2.2 / +1.8 | 77% to 82%, +4.5 / +6.1 | 32% to 40%, +8.4 / +6.8 |
| 40 | 89% to 93%, +4.0 / +2.9 | 66% to 73%, +7.7 / +7.3 | 18% to 24%, +6.2 / +6.5 |
| 64 | 72% to 75%, +2.5 / -0.8 | 25% to 34%, +8.4 / +7.8 | 2% to 2%, +0.2 / +0.7 |
| 100 | 32% to 34%, +2.1 / -0.6 | 2% to 3%, +1.2 / +0.1 | 0% to 0%, -0.1 / +0.0 |

**What follows:** full strength should be today's network itself, unchanged, with the trained one for every weaker setting. That's two files and not one network. Whether a full-length run would win the top back isn't known: these were 450 updates, averaged over all of them, where today's network was averaged over its last 3,000.

**How the real run could hold the top within one network** (on paper, 02:34 UTC, nothing built or tried)

| Way | Is the top exact? | Time a move | Training |
|---|---|---|---|
| **More updates at full strength** | No. It can only be measured afterwards | As the mix | Longer, for the same learning at weak settings |
| **A rate that falls** | No. The runs already do this, to a thirtieth, and at a tenth of the usual rate they still lost 1.4 and 2.0 points in 450 updates | As the mix | The same |
| **Today's network frozen, only each setting's own biases learn** (74 numbers a setting) | Yes | As the mix | A few lines changed. It may be too little to learn with |
| **Frozen, and a third network's output added** | Yes | Half as much again as the mix: three networks look at each landing instead of two | A bigger change |
| **Frozen, with a correction to its weights** | Yes | As the mix | A small change |

**I'd take the last one.** (It failed its test twice, below.) A setting's weights are today's + g x one learned correction of the same shape, plus its own biases, also corrections. g is the opinion's share of the say: 0 at full strength, .35 at weight 8, .92 at 170.
- **At 0 it is today's network, bit for bit,** and it's never updated there. As the opinion fades the network slides back into today's, so there's no jump at the top.
- **A move costs what the mix costs,** about two looks a landing instead of one. The weights are added up once, when the setting is chosen, not at every move.
- **The file** is about twice today's, 210 KB more, plus the early copy.
- **Training:** the trainer already takes a setting's weights out before an update and puts them back after, so the correction goes in those two places. No updates are spent on full strength. The 32,000 that a run of 48,000 gives the weak settings would take about 3.7 hours at 0.41 s each, instead of 4.7 for all of it.

**Is that one network?** It has one shape, one slider and one set of learned corrections, but it stores two sets of weights. With g always 1 it would be the two-file answer above. The slide between them is what's new.

**What isn't known:** whether the gain at weak settings survives in this form. A small g moves its correction a lot for a little change in play, so weight 8 could disturb the others. The test would be the same trial and the same 12 comparisons on new deals, about ten minutes with two seeds, before any real run.

**The correction's test, fixed at 02:35 UTC before any of its games.** `CORRECT=1` in [`src/strengths.c`](src/strengths.c). Two seeds, 20261231 and 20270101, 300 updates at .0001, all at weak settings, which is what the earlier trials' 450 gave them. The same 12 comparisons, 2,000 deals each, 5,700,000 on. The two earlier networks play them too.
- **It passes if** the mean of the 12 is above zero by more than two standard errors on both seeds, and the two seeds' mean gain isn't below the two earlier networks' by more than two standard errors of the difference, game by game.
- **And** weight 0 is today's network's file, byte for byte, and plays its games move for move.

**Result, 02:44 UTC: the correction fails its test.** ([every comparison](results/strengths-correction.csv))

| Network, 2,000 new deals a comparison | Mean of the 12, points |
|---|---:|
| Correction, first seed | +0.88 ± 0.32 |
| Correction, second seed | +0.57 ± 0.32 |
| Earlier form, first and second seed | +4.25 ± 0.31 and +3.88 ± 0.31 |
| Correction less the earlier form | -3.34 ± 0.30 |

- The second seed misses two standard errors, and both are far below the earlier form, which repeats its gain on these deals.
- **Full strength did what it should:** the same file, and the same 500 games as today's network and as the original player.

**One retry, fixed at 02:45 UTC before its games.** A possible fault: the learner takes its usual step in a setting's weights, and that is divided by g to change the correction. So a setting with g = .35 moves the correction 2.8 times as far as one with g near 1, and everyone else gets that. Now the step is multiplied by g first, so all settings move the correction alike. Nothing else changes. Seeds 20270102 and 20270103, deals 5,900,000 on, the same pass mark. It's the second attempt at this form, and there won't be a third before Andrew has chosen.

**The retry fails too** (02:54 UTC, [every comparison](results/strengths-correction-retry.csv)): +0.44 ± 0.32 and +0.46 ± 0.31 points, against +3.55 ± 0.31 and +3.29 ± 0.32 for the earlier form on the same deals. The difference is -2.97 ± 0.31. **So the correction is dropped, two attempts, and the uneven steps weren't the reason.** Full strength was exact again.

- **The earlier form has now shown its gain on three sets of deals,** 3.2 to 4.3 points, always the same two networks.
- **What may explain it, untested:** a third of the earlier form's updates are at full strength, and the correction has none. I left them out as a saving. They may be what helps the weaker settings, for instance by keeping the shared layers from drifting towards the weak ones. It isn't how far the network moved: 3.5 and 3.6 (root of the summed squares of the changes) for the earlier form and the retry at weight 52.
- **What stands:** two files. Today's network at full strength, and the earlier form for the rest, with its full-strength updates kept, so 4.7 hours and not 3.7.

**The real run** (Andrew's yes, 24 December: train first, then predict once with the result). Started 04:45 UTC: `src/strengths.c` as in the two trials of the earlier form, highest rate .0001, 48,000 updates, a third at weight 0, seed 20261229. Snapshots at 480, 2,400, 9,600 and 24,000 updates.

**Stopped, 24 December, 07:46 UTC, at 27,217 of 48,000 updates, and never tested.** The ordinary 100-piece game is leaving the app's next version, so nothing would use this network. The training wasn't failing. The check below wasn't run, so whether the long run plays better isn't known. The state and the script to carry on are in [`models/strengths-stopped`](models/strengths-stopped/README.md); about 2.3 hours on one core are left.

**How it's judged, fixed at 04:50 UTC before any game with it.** Against the untrained mix: today's network with the same early copy.
- **At the same handicap:** the 12 comparisons below, 2,000 new deals each, seeds 6,100,000 on. The trained network is better if the mean of the 12 is above zero by more than two standard errors, worse if below by as much, and otherwise the untrained mix stays, being simpler.
- **Full strength:** 16,000 games going for 5, seeds 6,200,000 on. If a loss of a point is ruled out and there's no clear loss, one network covers everything. If not, today's network is used at weight 0.
- **The predictor gets the better one.** The two short trials play the same deals, to show whether the long run added anything. The snapshots are looked at only to explain the result, and none of them can be picked.

**The handicap has to be a share, not a weight.** Spread: the root mean square difference between a board's landings, in log odds, over one fixed set of 2,000 boards from both strong and weak play. Share = weight x the opinion's spread / (that + the network's own spread), measured for each setting and each network. [Turbo9's mix](RESULTS.md#a-learned-opinion) is already set by share.

**"Plays better at the same handicap" means:** at the same share, the trained network makes its goal more often than the untrained one.
- Goals 1, 3 and 5, at the shares where the untrained network makes about 4, 3, 2 and 1 Tetrises: 12 comparisons, fixed before looking.
- 2,000 games each on the same new deals. It counts if the mean of the 12 paired differences is above zero by more than two standard errors, resampling games. It's worse if it's below by as much, and otherwise there's no difference. Each of the 12 is shown.
- A second training seed has to agree in sign before it's called a finding.

**Matching by Tetrises answers another question.** Two players matched at 2 Tetrises are equally strong by construction, so that can only show which looks better: needless holes, topping out, kinds of mistake. Matching by needless mistakes, with step 1's network as the judge for both, does say something about strength: more goals made for the same mistakes means they were cheaper ones. Both are reported beside the main test and don't decide it.

**The forecasts are judged apart from play:** whether the chances each setting gives come true, for the trained network against the untrained one, which believes it is playing at full strength.

**Time for the real training:** `SWIFT=1` works with the cut layers and gives 143 updates in 30 s against 119, so 48,000 updates take about 3 hours and 96,000 about 6. With an opinion it should be about the same (not timed).

## Dropped: players of any skill, going for n (23 December)

**Dropped at 22:43 UTC, 23 December, by Andrew,** who prefers [players that are really weakened](#a-player-weakened-by-dropping-units-fixed-23-december-2250-utc-after-a-first-look-and-before-any-curve-was-read). The provisional runs stopped there and never became step 2: choice (a) at 35,520 and 34,960 updates of 48,000, choice (d) at 12,000 of 48,000, and a second run of it with another seed at 10,320. The notes as they were:

Step 2 of [point 11](#what-counts-decided-by-andrew-23-december-sydney): the network from step 1, weakened by skill, whose chances assume that the rest of the game is played at the same skill. Step 1 is finished, and training proper starts when Andrew has agreed the design.

**Provisional runs, started 16:16 UTC, 23 December.** Andrew hasn't agreed this design yet. Two choices below are mine and open: what a landing is worth, and what the player does once its goal is made or lost. The three runs assume both as written, to save the wait. **From 18:50 UTC** the .25 run is stopped at 13,040 updates, and a run of choice (d) below takes its place (`-DJUDGE=1`): landings judged by step 1's network, errors counted evenly, the same start, seed and rates. The other two are choice (a) and go on. The coordinator has put (a) or (d) to Andrew; (b) and (c) are out. They aren't step 2, and steps 3 and 4 don't use them, until Andrew agrees. If Andrew chooses differently they're stopped and training starts again. They also stop if Turbo12's comparison of the choices, which needs no training, shows that this worth makes strange weak players.

**In:** the board, the pieces to come, and the skill. **Out:** for each number of Tetrises still wanted, 1 to 10, the chance of making at least 1, 2, ... 10 more. That's 100 numbers, and the chance of each final count is the differences between them. The goal isn't an input: each goal has its own ten outputs, as in step 1, so one look at a board answers for every goal.

**The player.** Of all landings, each is played with odds in proportion to exp(skill x worth). Skill 0 is even odds, and a very large skill is step 1's player.

**Worth is the logarithm of the odds of making the goal,** log(p / (1 - p)), with p the chance for this player, at this skill, after that landing. It's what the network's output is before it's turned into a chance, so nothing is added. I tried the three candidates on step 1's first network, without training (400 games each, [results/goals-worth.csv](results/goals-worth.csv), [`src/skillplay.c`](src/skillplay.c)):

| Worth | Skill | Makes 2 | 4 | 6 | 8 | 9, each going for it | What goes wrong |
|---|---:|---:|---:|---:|---:|---:|---|
| The chance | 100 | 60% | 55% | 57% | 21% | 0.5% | When the goal is far off all chances are tiny, so all landings look alike. Going for 9 this player averages 0.5 Tetrises, going for 6 it averages 4.5 |
| Its logarithm | 30 | 29% | 27% | 27% | 21% | 9% | When the goal looks safe all chances are near 1, so it's careless. It makes 4 in 27% of games going for 4, and in 49% going for 6 |
| Logarithm of the odds | 12 | 98% | 86% | 47% | 11% | 3.5% | At 6, 12 and 25, going for n is the best way to make n. At 3 it isn't: this player hardly makes anything, but 2 in 0.3% of games going for 2 and in 7% going for 9 |

The first two would make one person's skill mean different things for different goals, and a level measured on an old best would be wrong for the next one. In these tests the chances assumed best play afterwards, so a weak player thinks an easy goal is safe when it isn't. That may be what goes wrong at skill 3, and it's what step 2's training changes. The finished player has to pass the same check at every skill (4 below).
- **What it can't do:** a landing that makes the goal certain is always played, and one that makes it impossible never is unless all do. That holds at any skill above 0. For a goal of ten it means never clearing a line that isn't part of a Tetris. It should hardly matter for goals people have, and I'll count how often it decides a move.
- **After the goal is made** the player goes for one more, since every further Tetris is a new best. **Once it can't be made** it goes for the highest count still possible ([decided by Andrew since](#predicting-how-a-weakened-player-will-do-written-23-december-2256-utc-before-any-network-was-trained-on-more-than-a-trial); these dropped runs used the most on average).

**Training.** Like step 1's, from step 1's finished state, with "the best landing" replaced by "the mean over landings at their odds":
- Each decision's target, for each goal, is the mean over the seven pieces and over all landings, by their odds, of the slow copy's chances after the landing. Nothing is learned from how single games were dealt, which is what made my earlier head too noisy to play by.
- Later corrections are carried back by .5 times the smaller of 1 and (that goal's odds of the landing played / the odds it was played with). With best play this is exactly step 1's rule.
- Each game has one skill and one goal, both drawn evenly: the skill as t from 0 to 1 with skill = 12 t / (1 - t), the goal from 1 to 10. The 12 only spreads the training out, since it's a middling player above. t = 1 is best play. Every decision teaches all ten goals at its game's skill.
- Skill enters as the dealer's budget does in [the 340-piece networks that are told theirs](src/spatial.h), beside the pieces to come, and starts at no effect.
- Network size and what counts most follow whatever step 1 settles on.
- **Error weights are settled by step 2's own runs** (fixed 14:42 UTC, before any training). Strong play can't settle them. It gave .5 by a hair, and .5 is about a point behind even counting at 5 to 9, which check 1 below may not allow. But a weak player's 7 is as rare as a strong player's ten, where even counting fails. So three runs differ only in the power of p(1-p) that errors are divided by: 0, .25 and .5 (`-DSOFTEN=`). The one kept passes the most of the five checks. If that's a tie, it's the one with the smallest mean miss in check 2, over all its skills, goals and pieces to come. The checks of all three get published.
- **Start and rates:** all three start from [step 1's network for 1 to 9](models/hundred/goals-known-evenly-48000-avg3000.bin) with the same seed. 12,000 updates at a rate falling from .001 to .00005, then 36,000 from .0005 to .00002, as in step 1's two rounds. The average over 3,000 updates is what gets checked.

**The trainer is built and tested** ([`src/skill.c`](src/skill.c), `make test-skill`, 23 December), and hasn't been run beyond 40 updates to time it. Near the end of a game, where every line of play can be worked out, its claims match games dealt by their own odds. Before any training it plays the same games as step 1's network at best play. An update takes about .45 seconds with four programs running, the top of the range below.

**Finished means** (fixed 10:42 UTC, before any code for it):
1. **At the top** it's as good as step 1's network at every goal from 1 to 9: not behind by more than twice the error, 40,000 games a goal.
   **Ten has its own, lower bar** (changed 14:32 UTC, before any training). Step 1 ends as two networks, one for 1 to 9 and the separate ten player, since one network taught ten well enough loses 3 points at 5 to 9 (Turbo12). Step 2 stays one network with its own tenth output, because the chance of ten is part of every forecast. So at best play it has to make ten at least as often as step 1's network for 1 to 9 does with its own tenth output, not behind by more than twice the error over 200,000 games by exact chance. How far that is below the separate ten player's 0.043% gets published with it, along with how well its claim of ten holds.
2. **Its chances come true.** At t = .05, .1, .2, .4, .6, .8 and 1, going for each of 2, 4, 6, 8 and 9: with 100, 90, ... 10 pieces to come, the mean chance of each final count is within 2 points of what happens, and within 3 in each band of claims with 1,000 boards or more. Twice the error is allowed on top. 4,000 games each.
3. **So do the differences between landings,** since they are all the player goes by. On 1,000 boards, two landings are played on 64 times each at the same skill, and the claimed gap in worth has to match on average, in five bands of gap.
4. **Skill means the same everywhere:** at each of those skills going for n makes n at least as often as going for any other goal, and more skill never makes a goal less likely, within twice the errors.
   **The first half of this fails by design for weak players** (18:45 UTC, 23 December, seen in the provisional runs: [a weak player who aims high makes less of everything](RESULTS.md#a-weak-player-who-aims-high-makes-less-of-everything)). Nothing is changed until Andrew has decided. The choices:
   - (a) Accept it: this is what a player weakened this way does. Costs nothing, and the provisional runs stand. The check is then reported, not required.
   - (b) The player aims for whichever goal gives the most games at n or more, picked once at the start. No new training, since the network already answers for every aim. It adds a rule, and hides the effect.
   - (c) Make the skill larger for harder goals. It needs a made-up scale and new training, about 8 hours.
   - (d) Judge landings by step 1's chances, and let only the stated chances assume weak play. About half the gap goes. New training, about 8 hours.
5. **Skill 0 is even odds,** by comparing with landings dealt evenly.

The final checks are played on seeds 7,600,000-7,999,999, left over from step 1's test and unplayed. The choice between the three runs is made on seeds 9,410,000-9,799,999, so it never sees them.

If a separate layer of outputs is needed for honest chances, as in step 1, it's fitted for the forecast only. The odds of landings always come from the trained outputs.

**Time,** on four cores once step 1 is finished: about 1 hour to build and test, 4 to 6 hours for three runs side by side of 48,000 updates (as many as step 1's two rounds, at .3 to .45 seconds each), and 2 hours of checks. So 7 to 9 hours if the first round passes, and about 6 more if it needs a second, as step 1 did. The unknown is whether 64 sums made for best play can also hold what matters to a weak player. The first hour of training shows that at t = .2 and .4, and a wider network, which step 1 is already testing, is the answer if they can't.

## A stronger perfect-ten network: longer training, and practice on kind deals (fixed 25 December, 07:15 UTC, before any of its training)

Asked by the coordinator, for [point 18, first target](#what-counts-decided-by-andrew-23-december-sydney): more perfect tens at level 0 than today's 1.102%. Turbo7 trains on from today's network. Turbo4 starts from random weights and looks at the shape.

**Why the network, and why these two:**
- **It had little training.** The network under today's player had 18,000 updates and was still gaining: [0.032 to 0.048% of plain tens](RESULTS.md#playing-for-a-perfect-ten) from 3,000 to 18,000. The best 340-piece network had 105,600.
- **Nearly all of its practice is on lost games.** With even deals, 1,000 decisions reach about one board in the last ten pieces that can still make ten. With **kind deals** they reach about 15.

**Kind deals** (`KINDDEALS=1` in [`zen.c`](src/zen.c)): each piece is dealt with odds in proportion to the chance of ten after its best landing, to a power drawn for each game between 0 and 1. At 1 the boards come as often as games that make ten pass through them, which is also how much a choice there counts. The targets still average the seven pieces evenly, and the trace is multiplied by even odds over the odds dealt, so what's learned is the chance under even deals. [Checked](tests/kinddeals.c): the means agree to 4e-7 and the weighted draws average what even deals do. It costs no extra moves.

**First check: does it teach faster than training longer in the old way?**
- **Four runs,** one core each, from `ten-18000-avg1000.bin` with a fresh optimiser: even deals and kind deals, seeds 101 and 102. 12,000 updates at a rate of .001, falling to 3% over the last 3,000, and the 1,000-update average is what's judged. Everything else is as that network was trained (a trace of .5).
- **Judged without search,** by the exact chance of ten from 10 to come (`tenplay`, look 0), on the same 400,000 development deals from 46,000,000 (changed 07:17 UTC from 40,000,000, which others have used; nothing was judged yet), beside the network they start from. The error is about 1.2% of the tens for a network.
- **Kind deals win** if their two runs together make more tens than the even two by over two errors of the paired difference. **Longer training pays** if the better kind beats the start by over two errors.
- **Then:** the winner is trained much longer, about 100,000 updates, and only after that is a larger network tried. If neither gains, the network isn't what holds the tens back at this size, and the next try is teaching from the values three pieces ahead, or from six-piece playouts ([TENS.md](TENS.md)).
- **What decides in the end** is the full player: its search and its time, the ending counted, on the 100,000 deals from 42,000,000 where today's player's games are stored, once for each network picked, then confirmed on fresh deals from 48,000,000. A gain of 5% is five errors there. A gain without search may shrink with it, so nothing is claimed before that.
- **Time:** trained by about 09:00, judged by about 09:30 UTC.

**Result** (25 December, 09:52 UTC): [kind deals don't win, longer training passes narrowly](RESULTS.md#perfect-tens-longer-training-gains-a-little-kind-deals-no-more-than-even-ones). Kind less even is +0.005 ± 0.006 points; the better kind less the start is +0.017 ± 0.008, or 3.2 ± 1.4% more tens. The long run hasn't been started: with no winner between the two kinds and so small a gain, what comes next is asked of the coordinator first.

## Perfect tens: does a better network still help with search, and does looking ahead teach a better one? (fixed 25 December, 10:06 UTC, before any result of it was read)

Asked by the coordinator in place of the long run, after [12,000 more updates gained 3 ± 1.4%](RESULTS.md#perfect-tens-longer-training-gains-a-little-kind-deals-no-more-than-even-ones) without search. Search alone doubles the tens, so what a network can learn from search may be the bigger prize. Turbo7.

**1. Does the gain survive search?**
- **The network:** kind deals, seed 102 (`k2`), taught 9 and 10 to come and then the whole ending by [`endfit.c`](src/endfit.c), with the same settings, seeds and late boards as `ten-ending-2.bin` had.
- **The games:** today's player and the same player with that network, `today` in [`tentime.txt`](tools/tentime.txt), on the same 20,000 deals from 50,000,000, the luck of the pieces taken out. The error of the difference should be near 0.012 points on 1.1%.
- **It survives** if it makes more tens than today's player by over two errors, in no more than 1.05 times its time a move. If the true gain is 3%, that happens about three times in four, so a miss would not prove it's gone.

**2. Teach from values further ahead** (`TENAHEAD=n` in [`zen.c`](src/zen.c)). A landing in the training games is worth the mean over the next piece of its best reply, n pieces on, in place of the network's own word. That picks the training games' moves and makes the targets. [Checked](tests/tenahead.c): with nothing left out it agrees with every reply tried in full to 1.5e-7, one and two pieces ahead.
- **Three pieces ahead on every board is too dear.** An update takes 0.4 s as it was, 1.3 s with n = 1, and 3.7 s with a narrow n = 2. So n = 2 looks only at the two best landings within 0.2 in the log, with the pruner keeping 80%, and only on boards worth at least 0.00002: 2.5 s. A board's target then looks three pieces on, counting its own piece.
- **Two runs from `k2`,** kind deals, one core each for about 2.5 hours: n = 1, 6,000 updates, seed 201, and n = 2, 3,600 updates, seed 202. A rate of .001 falling over the last quarter, 1,000-update averages.
- **Without search first:** the 400,000 development deals from 46,000,000, beside `k2`. **A run gains there** if it beats `k2` by over two errors, about 0.018 points.
- **With search:** at 340 pieces [targets like these made play without search worse](RESULTS.md#self-play-that-learns-the-searching-players-values) and with search a little better. So a run also goes on to searching games unless it's behind `k2` by over two errors. There it plays `k2`, both without the ending taught, on the same 20,000 deals. **It passes** if it's ahead by over two errors.
- **What this can't say:** ordinary training would have gained something in the same time, perhaps 0.01 points, and each kind has one run. A pass is a reason for a longer run with a control beside it, not a result by itself.

**Then:** if 1 survives, the long run is worth it. If 2 gains more, the long run uses those targets. A larger network comes after.

**Time:** the ending taught by about 11:15 UTC, 1 answered by about 13:30. The two runs trained by about 12:45, judged without search by about 13:05, and the searching games about an hour and a half after that.

**First results** (25 December, 12:57 UTC): [both pass](RESULTS.md#perfect-tens-a-better-network-does-help-with-search-and-look-ahead-targets-teach-a-better-one). 1: +0.032 ± 0.012 points over today's player, in 0.94 times its time. 2, without search: +0.027 ± 0.009 for n = 1 and +0.021 ± 0.009 for n = 2. The searching games of both against `k2` started at 12:57 and are due about 14:30 UTC.

**With search** (14:15 UTC): n = 1 passes, narrowly, at +0.024 ± 0.012 over `k2` (2.05 errors). n = 2 misses at +0.020 ± 0.012 (1.7). So the long run uses n = 1.

## Perfect tens: a longer run with look-ahead targets, and ordinary training beside it (fixed 25 December, 14:25 UTC, before any of it was read)

By Turbo7, approved by the coordinator. `d1` [gained with search](RESULTS.md#perfect-tens-a-better-network-does-help-with-search-and-look-ahead-targets-teach-a-better-one) but had no ordinary run beside it. Does more training still gain, and are look-ahead targets what does it?

- **Four runs from `d1`,** kind deals, one core each, a rate of .001 falling over the last quarter, 1,000-update averages. **Ahead:** `TENAHEAD=1`, seeds 301 and 302, 28,000 updates. **Ordinary:** the same without it, seeds 301 and 302, 88,000 updates.
- **The same hours:** 1.07 s and 0.34 s an update, timed side by side after the warm-up, so 3.1 ordinary updates for each one ahead. About 8.5 hours each. The hours really used are given with the result.
- **Halfway,** at 14,000 and 44,000 updates: all four without search on the 400,000 development deals from 46,000,000, beside `d1`. **A pair stops if its mean is behind `d1`.** The rate hasn't fallen by then, but that costs little: `d1` itself at 4,000 updates, before its rate fell, is level with its end (-0.001 ± 0.009). Halfway is for stopping only, and no network is picked there.
- **At the end, without search:** 400,000 fresh deals from 48,000,000, once. **More training gains** if a pair's mean beats `d1` by over two errors. **The targets are better** if the ahead pair's mean beats the ordinary pair's by over two errors. Both seeds are shown, as two are too few to know how much runs differ.
- **Then with search:** all four and `d1` on the 20,000 development deals from 50,000,000, luck out, none with the ending taught. The one with the most tens gets the ending, then plays the 100,000 from 42,000,000. That pick makes the 50,000,000 figure of the winner a little flattering, and the 42,000,000 one not.
- **If one pair stops at halfway,** the other goes on alone, and the question about the targets is answered by the halfway deals only, and said so.

**Changed 25 December, 15:50 UTC, before any of it was read: four seeds of each kind.** Turbo2 adds seeds 303 and 304 of both, from `d1`, by [`tools/tentrain.sh`](tools/tentrain.sh) with the same settings and updates, at the coordinator's word. Where this differs from the above, this counts:
- **Halfway** is read by kind, over the seeds that have got there: 301 and 302 at about 19:00 UTC, and all four again when Turbo2's arrive. A kind whose mean is behind `d1` stops, on both machines.
- **The end is read once, with all eight in:** the mean of each kind's four on the 400,000 fresh deals from 48,000,000, with the same two marks. The luck of the training runs counts too, so the targets are only called better if the gap between the kinds also beats two errors taken from the spread between seeds.
- **With search,** all eight play the 20,000 deals from 50,000,000 beside `d1`, half on each machine.

**Time (16:42 UTC, still nothing read):** seed 304 of both kinds moved from Turbo2 to Turbo8 with its saved states, as four at once was too much for Turbo2's machine. The three machines run at different speeds, so equal hours is counted by updates, from the timing above. Halfway read by about 19:00 UTC, and with all eight by about 22:30. All eight trained by about 04:20 on 26 December, judged without search by about 04:35, and with search by about 05:45. Networks that finish early play their searching games while the rest train, but nothing is read until all eight are in.

**Ordinary training keeps breaking for a while and mending, and look-ahead doesn't (21:17 UTC, found by Turbo2 in seed 303).** For 100 to 500 updates at a time the training games give up far more often and make far fewer tens, then recover. By blocks of 100 updates, counting a block as broken when its `height_sum` is over 1.5 times the run's median ([data](results/tens/long-run-breaks.csv)):
- **Ordinary:** 32 of 567 blocks for seed 301 and 31 of 568 for 302, about one in 18, up to update 57,000. At worst tens fall from 10.4 an update to 0.6.
- **Look-ahead:** none in 178 blocks each, though those runs have had a third of the updates.
- **Not known:** why, or what it costs. A rate too high for targets made from the network's own best answers is one guess. The network of 301 at 44,000 averages in one such block, so it may be a little weaker for it. The falling rate from 66,000 on may calm it, and the ends will show.

**A rule for 21:25 UTC, fixed at 20:28 UTC before the look-ahead pair's searching games were read.** The kinds are now told apart by the games with search. By these halfway games:
- **All eight go on** if the look-ahead pair with search is ahead of `d1` by over two errors, or ahead of the ordinary pair by over 0.02 points.
- **If neither,** 303 and 304 of both kinds stop there, once Turbo5, who uses all eight as controls, has been asked. 301 and 302 run to their end and are read two a side, without search and with it. With search the error of a kind's mean is about 0.008 even with four seeds, so more seeds couldn't settle a smaller gap.

**Decided at 21:36 UTC by that rule: 303 and 304 stop.** The look-ahead pair with search is +0.011 ± 0.009 over `d1` and -0.004 ± 0.008 against the ordinary pair ([figures](results/tens/longer-search)). 301 and 302 of both kinds run to their end at about 00:05 UTC on 26 December and are read two a side, without search and with it, at about 02:20. The states of the stopped runs are kept in the shared store.

**Halfway, 301 and 302 (25 December, 18:52 UTC): both kinds go on, and ordinary training is ahead.** Without search, 400,000 development deals, less `d1`'s 0.582%, paired ([data](results/tens/long-run-halfway.csv)):

| Kind | Seed 301 | Seed 302 | Mean | Less `d1` |
|---|---:|---:|---:|---:|
| Ordinary, 44,000 updates | 0.671% | 0.665% | **0.668 ± 0.006%** | **+0.086 ± 0.009** |
| Look-ahead, 14,000 updates | 0.626% | 0.615% | 0.621 ± 0.005% | +0.038 ± 0.008 |

- For about the same hours, 4.2 and 4.1, ordinary training is 0.047 ± 0.007 points ahead by the luck of the deals. Look-ahead gains more an update, but an update costs three times as much.
- So `d1`'s gain over `k2` may have been mostly more training. The end, with four seeds of each, decides that, and search may tell another story.
- Both means are well ahead of `d1`, so nothing stops.

**The way there (20:11 UTC, a look back at earlier saves, not in the plan):** the same 400,000 deals, mean of the two seeds, each ± 0.005 ([data](results/tens/long-run-curve.csv)).

![Perfect tens without search against core-hours for ordinary training and look-ahead targets](results/tens/long-run-curve.avif)

- **Ordinary training is slowing:** each 11,000 updates gave +0.036, +0.025, +0.017 and +0.008 points, each ± 0.007 to 0.008. At that pace the same network has perhaps 0.01 to 0.03 left at this rate. What the falling rate adds isn't known yet.
- Look-ahead targets are behind for the same hours all the way.
- These games shared cores with the training and held it back by about half an hour. The four end at about 23:45 UTC. The reading of all eight stays at about 03:00, as Turbo7 finishes the ordinary 304 for Turbo8.

## Perfect tens: ordinary training that never gives a game up (fixed 26 December, 00:05 UTC, before any of its networks has played)

By Turbo7, asked by the coordinator.

**Why (added 00:50 UTC, before any of these networks has played):** Turbo4's two networks from random weights make 1.182% and 1.180% with full search after 10 core-hours, on the 20,000 deals from 50,000,000. That's 0.047 ± 0.011 points over `d1`, where ordinary training on from `d1` gave 0.015 ± 0.009. Turbo4's runs never give a game up, so its networks may know bad boards better, which search asks about and good play rarely meets.

- **A second mark: does it explain that gap of about 0.03?** Yes, for the most part, if the four are ahead of the ordinary four by over two errors and by at least 0.016, half the gap. It isn't the main reason in training on from `d1` if the upper end, two errors up, is under 0.032.
- **No gain here wouldn't clear it for training from random weights.** `d1` has already learned from many updates that gave those boards up.
- **Evidence against it so far:** Turbo6 finds that the four networks from random weights, at 5 core-hours, gain [in games that never look bad](#what-predicts-a-networks-perfect-tens-with-search-fixed-25-december-2034-utc-before-any-of-the-scores-below-was-worked-out), not by saving bad ones. That's a look back at stored games, and it can't rule this out.
- **Other differences between the two kinds of training:** the start (Tetrises in 100 pieces from random weights, not a 340-piece network), `CLOCK` (100, not 340), even deals, rows only without the residual, and `SURVIVAL` (0, not .1), which does act on these networks. None is tested here.

**The one change is `TENQUIT=0`.** Ordinary training gives up nine in ten of the boards whose chance looks over 150 times worse than an empty one's at the start. Here every game goes on until it's lost or its chance is known exactly.

- **Four runs from `d1`,** seeds 301 to 304, one core each, to 44,000 of a planned 88,000 updates: kind deals, rate .001, the 1,000-update average, all as the ordinary runs had. The rate hasn't begun to fall by then. The first 200 updates only warm the optimiser up and still give games up, as in all these runs.
- **The controls are the ordinary runs of the same four seeds:** 301, 302 and 303 at 44,000 updates and 304 at 43,600, its last save.
- **Cost, timed side by side on two seeds:** 0.386 s an update against 0.372, so 4% more. It was about 5 boards an update that were given up, against 10 that reached a live ending. So equal hours means 42,300 updates against 44,000. That's too close to need games of its own: the reading is at equal updates, and the 4% is said beside it.
- **The reading:** all eight and `d1` with today's full search, no ending taught, on the 20,000 deals from 50,000,000, luck out, paired.
  - **Never giving up helps** if its four's mean is ahead of the ordinary four's by over two errors, both by the luck of the deals (about 0.008 points) and by the spread of the four differences between runs of the same seed.
  - **It helps little if at all** if the mean is within two errors of level, and the upper end is reported.
  - Each kind's mean less `d1` is reported too.
- **An early look at 22,000 updates,** half the training, against the ordinary runs' full 44,000. It can only pass: over three errors ahead, and the answer is yes already. Anything less says nothing, and the runs go on.
- **If it helps,** the runs go on to 88,000, where the rate has fallen. If it doesn't, they stop.

**Times (00:50 UTC, updates now take 0.42 s):** 22,000 updates at about 02:35 UTC, 44,000 at about 05:10. Turbo6 plays the two controls that hadn't played. A network's 20,000 games take about 1.8 core-hours, so the reading is at about 07:00.

**The long run stopped short for this, at 23:56 UTC on 25 December.** 301 and 302 had 78,400 of 88,000 ordinary updates, and 24,400 and 25,200 of 28,000 with look-ahead targets. Neither kind was expected to show a gain with search after halfway. The states are in the shared store and can go on from there. Their networks haven't played, and the 400,000 deals from 48,000,000 stay unused.

## Perfect tens: where better search can still come from (on paper, 25 December, 21:55 UTC)

By Turbo7, asked by the coordinator. **Mostly from more search in the same time, and about 30% of today's time turns out to be free.** Nothing here has been played for score.

**What a doubling is worth.** From 4.6 to 39 ms the tens rise by 6.4 ± 1.6%, and 10 ms gave 2.4 ± 1.0%: [about 2% for each doubling](RESULTS.md#perfect-tens-against-time-a-move-level-from-25-to-5-ms-then-a-few-percent-more-for-much-more-time). Between 1.2 and 4.6 ms it's about 1.4%. All that single moves can still give is [5 to 15%](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values), and 34 ms has some of that already.

**1. The faster program, about 1.4 to 1.5 times as fast with the same games.** (Corrected 22:52 UTC: I first wrote 1.7, from a busy machine. On a quiet one Turbo2 gets 3.17 ms against 4.4 for today's search, 0.71 of the time, and 22.4 against 34.5 for `fourth40`, 0.65. It also repeated 1,000 stored games of the first and 250 of the second exactly.) Of today's time the network takes 46%, the pruner 15% and finding landings about 27%, at about 2,200 boards a move. The AVX-512 code the 340 player has was barred from this game, for want of one rule: a clear that isn't a Tetris ends it. With that in:

| Build, today's search | Quietest run | Middle of six | 250 stored games |
|---|---:|---:|---|
| Ordinary | 4.33 ms | 7.02 ms | |
| `SWIFT=1` | 2.58 ms | 4.07 ms | all the same |
| `SWIFT=2`, 16 bits | 2.41 ms | 3.68 ms | 24 go another way |

- Timed on eight games with four other jobs running, so the ratios are rough. `fourth40` with `SWIFT=2` took 22 to 29 ms against 58 in the same way ([data](results/tens/time/faster-build.csv)). `SWIFT=1 tools/tentime.sh` uses it.
- **At most:** about 1 to 1.5% more tens at 4 ms and at 34 ms, or today's best at 34 ms in about 22.
- **First test:** time both searches on 200 games by turns on a quiet machine, 15 minutes. The games are the same, so none need playing. Then a wider search that fills 4.4 ms again, picked on the stored boards, against today's: 60,000 games a side, since a gain of 1 to 2% needs at least that many to show. About two and a half hours on four cores.

**2. Time where the chance is.** From the traces of 20,000 games of `d1`: 8% of moves are made with under 1% of the starting chance left. They take 10% of the time and hold no tens worth counting. Moves with over twice the starting chance hold 49% of what's at stake and get 22% of the time.
- **At most:** if a move's gain grows with the log of its time, sharing time by chance is worth 0.2 to 0.3 of an e-fold, so 0.5 to 1% more tens. That's small because the log is flat.
- **Closeness is the other half,** and there's no bound on it yet. Every kind of search so far spends more on near ties, by different rules, and all were level at equal time. That speaks against a large gain.
- **First test, no games:** on the 4,000 stored boards, how much `fourth40` adds over `near3`, by chance, by the gap between the two best and by pieces to come. If the best split at equal time adds under 1%, it's closed. About one hour on four cores.

**3. Four cores on one move.** The landings to look at can be shared out. At most two doublings, so about 4% at the same waiting time, but for the same computing. It counts only if the time a move means waiting, which is Andrew's to say. An hour or so of work, and the games stay the same.

**Not worth a try:**
- **Keeping work between moves.** Six of the seven pieces looked at don't come, so at most a seventh of the last search is of use, 0.4% more tens.
- **A better pruner.** Dropping the pruning gains 1.7 ± 3.2%, and landings outside the five looked at hold -0.6 ± 0.5%. A faster one is part of 1.
- **Other shapes of search,** level at 5 and at 10 ms, and [playouts on near ties](#do-short-playouts-on-near-ties-make-more-perfect-tens-fixed-25-december-0703-utc-before-any-position-or-game-that-counts), 2.3 ± 2.7%.

**So:** 1 first, as it's nearly done and helps every later test too. 2 is worth an hour to close. Beyond them, the errors are in the values where the search ends, which is Turbo3's job.

## Perfect tens: is search time better spent where the ten is alive and the choice is close? (fixed 25 December, 22:48 UTC, before any board but 40 for timing was scored)

By Turbo8, asked by the coordinator: idea 2 of Turbo7's paper above. On stored boards, no games.

- **Boards:** from 12,000 games of `ten-ending-3` with `today`'s search, deals from 59,200,000. Each board with over 10 to come is kept with a chance of its own chance of ten over .06, at most 1 and at least .01, so that nearly lost boards are there too. Everything is weighted back: losses count in tens, times count by moves.
- **Six fixed searches** from [`tentime.txt`](tools/tentime.txt), cheapest to dearest: `none`, `wide1`, `near3`, `today`, `fourth12`, `fourth40`. Each one's landing is judged by a search bigger than all of them: the best 8 within 2, four pieces ahead, `.98,3,.95,1,4,.95,1.5,6,.98,2`. It ends in the same network's values, so it leans to the dearer ones and sees only part of what they gain.
- **What may decide:** the chance of ten over the first piece's (5 groups), the gap between the two best landings after `wide1`'s look (5), and pieces to come (3). The gap is free if the search chosen is `wide1` or more, which is generous.
- **Learned on half the games' boards** (even board numbers): for each group the search with the least loss plus price times time, the price set so that the average time is `today`'s. Groups by chance alone, gap alone, pieces to come alone, chance and gap together, and all three. **Chance and gap together is the one that decides.** The others are for reading.
- **Read once on the other half,** against one fixed search for every move at the same average time (straight lines between the six, in the log of the time). Beside it the ceiling: the choice for each board that knows all six results.
- **Times:** each search's times on the boards, scaled so that their averages stand as they did over whole games (1.2, 2.5, 4.6, 10 and 39 ms, all by the ordinary build).
- **From paper to games:** the judge sees less than games show, so gains are scaled by what games gave `fourth40` over `today`, 6.4%, over what the boards give it.
- **Closed if** the deciding split, or the ceiling, adds under 1% more tens after scaling. **Otherwise** a game test is proposed, if the gain is also over two errors. If it's over 1% but not over two errors, that's said, and the coordinator decides.
- **Expected:** 0.5 to 1%, closed.

**Done (25 December, 23:26 UTC): closed,** +0.1 ± 0.7% on the half kept for the test. A split by pieces to come, a side reading, is a lead: [results](RESULTS.md#perfect-tens-sharing-the-search-time-by-chance-and-closeness-gains-nothing-that-shows-by-pieces-to-come-it-might).

## Perfect tens: how far does ordinary training go, at today's size and at a larger one? (fixed 25 December, 20:14 UTC, before any of it was trained and before the halfway networks' searching games were read)

By Turbo7, agreed with the coordinator. [Ordinary training was stopped too early](#perfect-tens-a-longer-run-with-look-ahead-targets-and-ordinary-training-beside-it-fixed-25-december-1425-utc-before-any-of-it-was-read): 44,000 updates from `d1` gave +0.086 ± 0.009 points without search, and slowing.

**Neither part starts unless the gain is there with search:** the ordinary pair at 44,000, in Turbo6's games, ahead of `d1` by over two errors. If not, it's talked over first.

**1. Today's size, twice as long.** Two seeds, 301 and 302, the first two and not the best two.
- **From their saved states at update 66,000,** the last before their rate falls. The full rate goes on to 132,000, then falls to 3% at 176,000. Nothing else changes. That's 110,000 updates each, about 10.5 hours a core. A saved state goes on under the longer schedule just as it would have under its own (checked for 20 updates from 50,800: the same rows).
- **A stop at 110,000:** both beside their own networks at 66,000, without search, 400,000 development deals from 46,000,000. If the mean of the two isn't ahead, both stop.
- **The end:** without search on 400,000 fresh deals from 48,400,000, beside the same two seeds' finished networks at 88,000. **Twice as long gains** if the mean is ahead by over two errors. Then with search on the 20,000 deals from 50,000,000, all four, the same mark.
- **What I expect:** 0.01 to 0.03 points, if the gains go on shrinking as they have.

**2. The larger network, long enough to tell.** 115,670 weights against 51,898. [6,000 updates of it](#perfect-tens-does-a-larger-network-help-fixed-25-december-1225-utc-before-any-of-it-is-trained-but-a-timing-of-100-updates) were no better than today's size, but that's about where today's size had barely begun to gain.
- **Two seeds,** from Turbo5's finished networks `turbo5/tens-large-1-6000.bin` and `turbo5/tens-large-2-6000.bin`, seeds 401 and 402, kind deals, 44,000 updates, a rate of .001 falling over the last quarter, 1,000-update averages. A copy of the state is kept at 32,800, the last save before the rate falls, so that it can go on at the full rate.
- **No score is looked at before the end.** Only the training's own rows, for a run that has broken.
- **The control is today's size after the same core-hours:** the four ordinary seeds at 88,000. By Turbo5's timing a large update takes 1.9 times a small one, so 44,000 large are about 84,000 small. The ratio is timed again on the machine that trains, 100 updates of each side by side, and given with the result. If it's off by over a tenth, today's size is taken at the save nearest the same hours instead.
- **What isn't even:** the large ones start from 0.569%, after an hour's teaching and two hours of training, and today's from 0.582%, after far more. The large ones have also trained on even deals only until now (added 20:16 UTC, spotted by Turbo2), so their 200 warm-up updates take in a change of deals too. [The two kinds of deals came out level](RESULTS.md#perfect-tens-longer-training-gains-a-little-kind-deals-no-more-than-even-ones) at today's size, so that should matter little.
- **The end, without search:** the 400,000 development deals from 46,000,000. If the mean of the two large ones is behind the mean of the four, it stops there, as a network that costs more time a board and is no better can't win with search.
- **With search, at equal time a move:** 20,000 deals from 50,000,000, against the same four. Both sides use `today`'s settings, and the large ones' pruner keeps less until their average time is no more than 1.05 times today's, timed on the same 200 games by turns before any game that counts. **It's better** if the mean of the two is ahead by over two errors.

**Held (25 December, 20:28 UTC): neither part has started.** With search the ordinary pair at 44,000 is ahead of `d1` by +0.015 ± 0.009 points, 1.6 errors where it needed two, though it's 15% ahead without search. So the score without search is a poor guide to play with search. The look-ahead pair's games (21:35 UTC) are as small, +0.011 ± 0.009, so both parts stay off.

**Machines and times:** part 1 on Turbo7's, from about 23:45 UTC to about 10:30 on 26 December, with the stop at about 04:00. Part 2 on Turbo3's (moved from Turbo2's at 20:18 UTC), as soon as the searching games pass, for about 10 to 14 hours.

## A new best perfect-ten player, on fresh deals (fixed 25 December, 12:59 UTC, before any of its games and before Turbo7's searching games of `d1` and `d2` were read)

By Turbo2, asked by the coordinator. Turbo7's better networks [gain with search](RESULTS.md#perfect-tens-a-better-network-does-help-with-search-and-look-ahead-targets-teach-a-better-one) on development deals. Is the best of them a better player than today's?

- **Three candidates:** `k2`, which has the ending taught already, and `d1` and `d2`, taught from values one and two pieces further on. Turbo7 plays all three with search and without the ending on the same 20,000 deals from 50,000,000.
- **The pick:** the one with the most tens there, luck out. No other look is taken.
- **The ending:** by [`tools/tenending.sh`](tools/tenending.sh), as `k2` and today's network had it: same settings, seeds and late boards. `d1` and `d2` both get it before the pick is known, to save an hour. It has to come out as near the table's exact chances on the late boards held out as `k2`'s did, within a tenth. If not, it's looked into before any game that counts.
- **The search:** today's settings (`today` in [`tentime.txt`](tools/tentime.txt)), not tuned. [From 3 to 12 ms a move all kinds make about as many](results/tens/time/equal-6ms.csv), so there's nothing to win there and one choice less to be lucky with.
- **Time a move:** both players on the same 200 games, one job at a time, by turns, twice. At most 1.05 times today's on average. If it's over, the pruner keeps less until it isn't, before any game that counts.
- **The test:** 60,000 fresh deals, 57,000,000 to 57,059,999, each player once, the network the only difference. The luck of the pieces is taken out. The error of the difference should be near 0.007 points on 1.1%, so a true gain of 3% would be about 4.5 errors and pass nine times in ten or more. A gain of 2% would pass about half the time.
- **It's the new best if** it leads by more than three errors within that time. Two to three is probably, and today's stays. Read once with [`tools/tentime.py`](tools/tentime.py), when all 120,000 games are in. The plain figures, luck left in, stand beside it.
- **Today's player's games** don't depend on the pick, so they're played while the ending is taught.
- **If it wins,** its live % has to be fitted and tested again before it could go in an app. That's a separate job, and nothing in the app changes by this.
- **Expected:** 2 to 5% more tens. The pick is the best of three on deals with an error of 1.1%, so it will likely shrink a little.
- **Cost:** about 4 hours of four cores for the games. The games are split by deals, so a second machine can take half.

**Picked 25 December, 14:16 UTC: `d1`,** 1.131 ± 0.008% on those deals, against 1.128 ± 0.009% for `d2` and 1.110 ± 0.009% for `k2`. It can't be told apart from `d2`, but the rule takes the highest. Turbo6 is the second machine: it teaches the endings and plays half of each player's games.

**Checked, 14:49 UTC, before any of its games:** the ending comes out at 0.02935 on the late boards held out, against `k2`'s 0.02809 and a limit of 0.0309. Time a move 4.40 ms against 4.60, so 0.95 times. The settings stay.

**Done, read once 25 December, 15:48 UTC: the new best.** +0.039 ± 0.007 points, 5.5 errors, 3.6 ± 0.7% more tens. [Results](RESULTS.md#the-best-perfect-ten-player-confirmed-36-more-tens)

## What predicts a network's perfect tens with search? (fixed 25 December, 20:34 UTC, before any of the scores below was worked out)

By Turbo6, asked by the coordinator. Without search, plain 301 leads rows-only seed 8 by 0.67 to 0.56%; with it, it's behind, 1.148 to 1.162%. So what cheap score should networks be picked by, and trained for?

- **Networks, 12:** today's (`ten-ending-2`), `k2`, `d1`, `d2`, plain 301 and 302, look-ahead 301 and 302, all of one family; and from random weights rows only 7 and 8 and columns 7 and 8 at 5 core-hours. Only today's has the ending taught.
- **What's to be predicted:** the rate with today's search on the 20,000 deals from 50,000,000, luck out. I know it for eight of them already; both columns and the look-ahead pair aren't played or read yet.
- **Columns 7 keeps its well on the left,** and the search's pruner was taught on right wells. So its entry is played with the board mirrored for the network alone (`m:` in [`src/eval.c`](src/eval.c)), and it's played plainly beside that. The game isn't quite the same mirrored, so this may cost it a little.
- **Scores:**
  1. The rate without search, 400,000 deals from 46,000,000.
  2. The rate with a quick search, `wide0.5`, a sixth of the time: 20,000 deals from 47,000,000, luck out. Other deals than the target's, as the same ones would share luck.
  3. **Choices judged by the others** ([`src/tenjudged.c`](src/tenjudged.c)): 12,000 boards from hunts by `d1`, rows 8 and plain 301, a third each, deals 47,020,000 on, drawn by their chance of ten. Each network picks a landing (a) alone, (b) looking one piece on, (c) with today's search. The judge is the mean of the logs of the chances the *other* networks give three pieces ahead. The score is the chance lost by the picks. Given with all others as judges, and with only those outside its family.
- **How they're compared:** the correlation over the 12, and the error in predicting each network from a line through the other 11, beside the error of simply taking their mean. The noise of the games is given beside both. Ranks as well.
- **What it can't show:** eight of the 12 are one family and seeds come in pairs, so there are nearer five kinds than 12 networks. A score that splits the two families would look good whatever it measures. So correlations inside each family are given too, and a score counts as better only if it's better there as well or says it can't tell.
- **It's a lead, not a proof.** A score worth using has to predict networks not in this table; Turbo4's four at 10 core-hours are the first test.

**Read 26 December, 00:01 UTC: nothing cheap predicts it well.** Perfect tens in %, luck out but for the first column, ± one standard error. The first two scores have errors of about 0.007 and 0.009. The last is the % of chance lost by the picks after one piece of looking on, by all the other judges.

| Network | Without search | Quick search | **Today's search** | Choices |
|---|---|---|---|---|
| Rows only 8, 5 core-hours | 0.558 | 1.012 | 1.162 ± 0.011 | 0.239 |
| Plain 301, halfway | 0.671 | 1.015 | 1.148 ± 0.008 | 0.090 |
| Plain 302, halfway | 0.665 | 1.010 | 1.144 ± 0.008 | 0.087 |
| Look-ahead 302, halfway | 0.615 | 1.011 | 1.142 ± 0.008 | 0.266 |
| Look-ahead 301, halfway | 0.626 | 1.012 | 1.141 ± 0.008 | 0.271 |
| Columns 8, 5 core-hours | 0.537 | 0.989 | 1.139 ± 0.010 | 0.177 |
| Columns 7, 5 core-hours, mirrored | 0.563 | 0.980 | 1.135 ± 0.010 | 0.133 |
| `d1` | 0.582 | 0.986 | 1.131 ± 0.008 | 0.236 |
| `d2` | 0.576 | 0.993 | 1.128 ± 0.009 | 0.107 |
| Rows only 7, 5 core-hours | 0.511 | 0.962 | 1.119 ± 0.010 | 0.176 |
| `k2` | 0.555 | 0.996 | 1.110 ± 0.009 | 0.110 |
| Earlier player (`ten-ending-2`) | 0.532 | 0.991 | 1.088 ± 0.010 | 0.172 |

| Score | Correlation, 12 networks | By rank | Today's family, 8 | From scratch, 4 | Error of prediction |
|---|---|---|---|---|---|
| None, the mean of the others | | | | | 0.0203 |
| Without search | +0.53 | +0.66 | +0.90 | +0.72 | 0.0183 |
| Quick search | +0.53 | +0.69 | +0.70 | +1.00 | 0.0181 |
| Choices, best of six ways | −0.10 | −0.05 | −0.07 | −0.49 | 0.0211 |

- **Without search and the quick search do equally well, and neither well.** Either takes about a tenth off the error of just guessing the mean. The spread between networks is 0.019, and the games' own error is 0.009, so even a perfect score could only be expected to show about +0.88.
- **The ranking among good landings fails.** All six ways of scoring it lean the wrong way (−0.10 to −0.27), none by more than luck. Rows only 8 loses more than most by the other networks' reckoning and makes the most tens, so the other networks are poor judges of it. It isn't one to train by either.
- **Inside today's family, the rate without search orders the networks well** (+0.90 over 8). It misses between kinds: rows only 8 makes 0.558% without search, less than six of today's family, and is top with it. So it may do for following one family, but not for choosing between kinds.
- **The gains shrink with search.** Plain 301 is 26% ahead of the earlier player without search and 5.5% ahead with it.
- **What the table can't show:** 12 networks are about five kinds. Correlations of +0.53 over 12 separate networks would fit anything from −0.06 to +0.85, and these aren't separate. It would take +0.59 to pass one in 20 by luck. Most of the signal is that the earlier player and `k2` are lower and rows only 8 is higher. The other nine can't be told apart (χ² 9.1 on 8). The +1.00 is four networks. So it can't say which of the two scores is better, or that a better one doesn't exist.
- **To pick by, use today's search itself.** 20,000 games give an error of about 0.009, or 0.010 to 0.013 between two networks, so differences under 2% need more games. The quick search on as many deals takes about a sixth of the search time and has nearly the same error, but it measures something else.
- **Columns 7 plain makes 0.351 ± 0.005%, mirrored 1.135 ± 0.010%.** A pruner taught on right wells costs a left-well network 69% of its tens. Check the well's side before any searching game.
- [Table](results/tens/predict/table.csv), by [`tenpredict.py`](tools/tenpredict.py); [today's search](results/tens/predict/full.csv), [quick](results/tens/predict/quick.csv), [choices](results/tens/predict/judged.csv), [mirrored](results/tens/predict/columns-7-mirrored.csv).

**Predictions for Turbo4's four networks at 10 core-hours, before I've seen any searching game of theirs** (26 December, 00:46 UTC). Turbo4 has played the rows pair and is playing the columns pair, and is holding its figures until this is up. Today's search, 20,000 deals from 50,000,000, luck out, %:

| Network | Without search | Quick search | By the first | By the second | **Prediction** | At 5 core-hours, played |
|---|---|---|---|---|---|---|
| Rows only 7, 133,000 updates | .577 | 1.024 | 1.131 | 1.150 | **1.141 ± 0.018** | 1.119 |
| Rows only 8, 134,000 | .571 | 1.031 | 1.130 | 1.154 | **1.142 ± 0.018** | 1.162 |
| Columns 7, 66,000, mirrored | — | 1.066 | — | 1.177 | **1.177 ± 0.018** | 1.135 |
| Columns 8, 66,000 | — | 1.015 | — | 1.144 | **1.144 ± 0.018** | 1.139 |

- **How:** a line through the 12 networks above for each score, and the mean of the two predictions where there are two. The columns pair hasn't been scored without search yet. ± is the root mean square error of doing the same for each of the 12 from the other 11, and holds the games' own noise.
- **Not used:** the judged choices, as they predicted nothing.
- **What would count:** the average miss beside that of guessing the 12's mean, 1.132, for all four. With four networks from two seeds, only a large difference says anything.
- **They're beyond the 12.** Quick search gave none of those more than 1.015. Columns 8 is level with that, both rows networks are a little over and columns 7, 1.066, well over, so the line runs past where it was fitted.

**Where does rows only 8 gain with search? In games that never look bad, and not in saving bad ones** (26 December, 00:05 UTC). The coordinator asked, as Turbo4 suspects that its networks know bad boards better: they never drop games that look lost in training. No plan was fixed for this, and rows only 8 was picked for being the top of 12, so its lead is probably flattered. It's from the stored games on the 20,000 deals from 50,000,000. The family is the mean of `d1`, `d2` and Turbo7's four, ± is one standard error, and luck isn't taken out of the tens here.

| | Family | Rows only 8 | Rows only 7 | All four from scratch | Earlier player |
|---|---|---|---|---|---|
| Ten still possible with 70 to come, % of games | 98.7 | +0.49 ± 0.08 | +0.58 ± 0.07 | +0.50 ± 0.06 | +0.34 ± 0.06 |
| with 50 | 74.4 | +1.05 ± 0.27 | +0.68 ± 0.24 | +0.98 ± 0.19 | +1.01 ± 0.20 |
| with 30 | 49.8 | +1.65 ± 0.32 | +0.66 ± 0.29 | +1.31 ± 0.22 | +0.72 ± 0.25 |
| with 12 | 34.1 | +1.25 ± 0.31 | +0.11 ± 0.30 | +0.63 ± 0.21 | +0.18 ± 0.26 |
| Tens from games that never fell under half the average claim | 0.677 | +0.039 ± 0.019 | +0.026 ± 0.018 | +0.033 ± 0.013 | +0.029 ± 0.017 |
| from those that fell to between a quarter and half | 0.265 | +0.007 ± 0.013 | −0.038 ± 0.011 | −0.018 ± 0.008 | −0.028 ± 0.011 |
| to between a tenth and a quarter | 0.134 | +0.002 ± 0.009 | −0.010 ± 0.009 | −0.008 ± 0.006 | −0.018 ± 0.008 |
| under a tenth | 0.062 | −0.013 ± 0.005 | −0.009 ± 0.005 | −0.010 ± 0.004 | −0.004 ± 0.006 |

- **Networks from scratch don't make more tens from bad boards.** They make a little fewer. Bad is by each network's own claims, so a network that spots lost games better would also show fewer there. That weakens this, but it can't turn it into a gain.
- **They do keep ten possible in more games,** and that needs no network's opinion. Rows only 8 leads by 1.7 points with 30 to come and still by 1.3 with 12. Rows only 7, from the same recipe, loses its lead by then.
- **The pattern isn't what makes rows only 8 best.** The earlier player shows most of it, and makes the fewest tens of all. What sets rows only 8 apart is that it doesn't pay for it in the middle rows, which may be luck.
- **On what bad boards are worth,** all networks claim too little. The family's boards at a tenth to three tenths of the average claim, with 61 to 90 to come, are worth 2.11 ± 0.04 times what it says, against 1.54 for those at one to three times the average: 1.38 times as far out. From scratch it's 1.26, for the earlier player 1.26 too. So theirs are a little nearer, but so are those of a network that did drop games.
- **So there's no sign here that keeping lost games in training is what helps with search.** A fair test is two trainings that differ only in that, over several seeds.
- [Every figure](results/tens/predict/where.csv), by [`tenwhere.py`](tools/tenwhere.py).

## Can the new perfect-ten network deal the luck too? (fixed 25 December, 19:54 UTC, before any hunt that counts)

**Not run (dropped by the coordinator, 25 December, 20:18 UTC):** Turbo3 found no reason to swap networks in the app. No hunt of it was played but 60 to test the program. `DEALMODEL` and `TWIN` work, if it's wanted later.

By Turbo6, for Turbo3 and the coordinator. Stackery would carry one network in place of two if `ten-ending-3` could deal hunts as `ten-ending-2` does. The [approved rule](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it) and its strengths stay as they are.

- **Two dealers, one player.** The player is `ten-ending-3` with 1.5 ms of search, the same in every hunt and never told of luck. The dealer is one network or the other (`DEALMODEL` in [`src/pushten.c`](src/pushten.c)). Same draws, paired by hunt. Third from last as approved.
- **Hunts for each dealer:** 30,000 at +2, 20,000 at +5, 10,000 at +10, 3,000 at -2, all from deal 730,000. Read once, when all are in.
- **Push matches** if the new dealer's is within 3% of the old one's at every level, with two errors to spare. 3% is what the strengths were allowed.
- **Tens match** if the difference, with two errors added, stays under 0.25 points at +2, 1.2 at +5 and 2.5 at +10. That's about what 3% of push makes: 0.06, 0.15 and 0.3 of a level. Counted as the chance once the third from last is dealt. At -2 there are next to none, so only the push is judged.
- **Between the two:** if a difference is over a mark by itself, it doesn't match. If only its error takes it over, more hunts are needed and it's said so.
- **Also given, with no mark:** how far apart the two networks' odds are on the same board (`TWIN`), as averages can match while single deals don't; and +5 again with a player that slips on 2% of moves, 10,000 hunts.
- **If only the push misses,** new strengths would put it right, and that's a choice for Andrew and Stackery, not made here.
- **Expected:** push within 2%, tens within the marks. On 60 test hunts at +5 the odds of one piece differed by up to 0.38, so single deals won't be the same.

## Does plain longer training keep its gain with search? (fixed 25 December, 18:53 UTC, before any of its games)

By Turbo6, asked by the coordinator. Turbo7's ordinary runs from `d1` make about 15% more tens than `d1` without search halfway through (0.668 against 0.582%). Earlier gains shrank with search: `d1` led `k2` by 4.9% without it and 2.1% with it. An early look, development only.

- **Players:** ordinary 301 and 302 halfway, then the look-ahead pair at the same point. Search as `today` in [`tentime.txt`](tools/tentime.txt), the ending not taught to any of them, `d1` included.
- **Deals:** Turbo7's 20,000 from 50,000,000, where `d1`'s, `k2`'s and the earlier player's games are stored. Read once a pair, when both seeds are in, by [`tools/tentime.py`](tools/tentime.py): luck out, paired by deal.
- **A gain:** the mean of the two seeds, taken deal by deal, leads `d1` by over two errors. Both seeds are given, and if only one leads by itself that is said. The error doesn't hold the spread between seeds beyond these two.
- **How much is kept:** the lead in per cent beside the lead without search, with errors. If the two runs differ by more than two errors, the mean isn't given as what such training brings.
- **The look-ahead pair against the ordinary pair** is read the same way, mean against mean, two errors.
- **Expected:** about 40% of the gain kept, as with `d1`: +0.07 points, 6%. The error should be near 0.010.
- **It decides nothing by itself:** these deals have been read for four networks, and a new best needs the ending taught and fresh deals.

**The ordinary pair, read once at 20:26 UTC: no gain by the mark.** Together +0.015 ± 0.009 points over `d1`, 1.3 ± 0.8% more tens, 1.6 errors where two were asked. 301: +0.016 ± 0.011. 302: +0.013 ± 0.011. Without search they led by about 15%, so search takes most of it away. The 6% I expected is ruled out; up to 3% isn't. [Figures](results/tens/longer-search/plain.csv), [the pair](results/tens/longer-search/plain-pair.csv).

**The look-ahead pair, read once at 21:35 UTC: no gain by the mark either, and level with the ordinary pair.** Together +0.011 ± 0.009 points over `d1`, 1.0 ± 0.8% more tens, 1.3 errors. 301: +0.011 ± 0.010. 302: +0.012 ± 0.010. Against the ordinary pair −0.004 ± 0.008. Without search they led `d1` by about 7%, and the ordinary pair by 15%. So the ordinary pair's larger lead without search comes to nothing here, and these games can't say that look-ahead targets carry over better. [All](results/tens/longer-search/four.csv), [pairs](results/tens/longer-search/four-pair.csv).

## Perfect tens: is there anything left to teach? (fixed 23 December, 20:55 UTC, before any of its numbers)

Asked by the coordinator. The [ten player](RESULTS.md#playing-for-a-perfect-ten) makes a ten in 1 game in 116 with search and the kinder ending. At 340 pieces the record came from teaching a network how its games really went on. That hasn't been tried for ten. First, without training: how far are the ten player's chances from what happens, and how many more tens would perfect choices give? Turbo12.

**The measurement** ([`src/tenheadroom.c`](src/tenheadroom.c)):
- **The player:** the 18,000-update network with a cheap search: 3 landings looked at one piece further, margin .5, up to 4 replies or .8 of the pruner's odds. That was Turbo6's pick for .1 ms. Its strength at ten hasn't been measured properly.
- **Boards:** from 10,000 of its games, seeds 11,510,000 on, those with a chance the table doesn't have yet. Drawn within each ten pieces to come, with odds in proportion to the chance the player sees. So a board counts by how much of a ten rests on it.
- **Landings:** the four best by the network, leaving out those that search puts under .4 of the best. Each is played on by the same player, with the same pieces for all four, to the table's exact chance. That's .2 / (the chance seen) times, at least 64, in two halves.
- **The luck of the pieces is taken out:** at each piece, what it was worth more than the mean of the seven, as the player sees it. That's 0 on average whatever the player thinks. On 18 trial boards it took out most of the variance.
- **What perfect choices would add** is the sum, over the moves of a game, of the best landing's true chance less the chosen one's, as a share of all tens. Two estimates: (1) the landing is picked by one half and scored by the other, the claims helping by as much as they do on other boards. It's a little low, since half the playouts don't pick perfectly. (2) From the size of the claims' errors with the playouts' noise taken out (one half times the other), the gain if every error were known.
- Also: says against happens for each ten pieces to come, and the size of the errors in the gaps between landings.

**What it can't see:** every landing is followed by today's player. If all choices got better, some boards would be worth more than they are now. And a landing outside the four isn't looked at.

**Then:**
- **It stops there unless perfect choices would add at least 20% more tens,** by the mean of the two estimates, and more than twice its error. At 340 pieces playouts gave about a quarter of what perfect choices would have. A quarter of 20% is 5%, about the least that a test of an hour or two can see.
- **If it goes on,** labels are made the same way, late boards first, and the network is fitted to the differences between landings and to the level. How many, and the fit's settings, are written here before they're made. The test: deals 11,600,000 on, both networks with the same search at equal time a move, by exact chance, paired.

**Time:** about 2 hours on three cores for the measurement. If it goes on, 4 to 6 more.

**Result of the measurement** (23 December, 22:44 UTC): [it goes on](RESULTS.md#perfect-tens-how-much-is-left-to-teach). The rule's mean is 51 ± 9%. The two estimates disagree, 4% and 99%, and a check with known errors says the second is the one to believe.

**Labels and fit** (fixed 23 December, 22:45 UTC, before any label):
- **Labels:** 60,000 boards from 40,000 new games by the same player, seeds 11,700,000 on, 6,000 for each ten pieces to come, drawn as before but none twice. Up to four landings each, played on .02 / (the chance seen) times, at least 16. That's a tenth of the measurement's playouts a landing and many more boards, which teaches more for the time. They're made in random order, so the set can be cut short. That replaces "late boards first": nothing is refitted on the way, so the order wouldn't matter.
- **The label** is the mean of both halves less .96 times the luck, over the chance seen, so every board weighs the same.
- **The fit goes through the search** ([`fitted/tenfit.c`](fitted/tenfit.c)). A landing's value is the mean over the next piece of its best reply's chance, the replies picked by the network as it is then. Labels taught to the landings themselves [did nothing at 340 pieces](RESULTS.md#better-targets-and-why-they-dont-help-by-themselves). The landing's own value is taught too, at .3 of the weight, since it picks what's searched.
- **Loss:** the square of the errors in the gaps between a board's landings, plus LEVEL times the square of their mean error.
- **Four fits:** highest rate .0001 or .0003, LEVEL .1 or 1, 64 boards a step, 5 times through, one seed.
- **Picking:** on the measurement's 3,000 boards, which the fits never see: the mean square of what the search's gaps miss of the playouts'. The best two of the 20 networks (four fits, after each time through) by that go on. They play 100,000 development games each, seeds 11,800,000 on, paired with today's network, and the better one goes to the test.
- **The test,** once: 400,000 deals, seeds 12,000,000 to 12,399,999 (not 11,600,000 on, which would run into the seeds above). Both networks with Turbo6's .1 ms search, then with its .5 ms search on the first 100,000. Exact chances, paired. The main result is the first: how many more tens, in %, with its standard error. It counts as a gain if it's more than two of those. Time a move is measured for both, and they should match, since only the weights differ.
- **If it gains,** a second round is worth asking about: labels by the new player from its own games.

**Result, 04:56 UTC on the 24th: [no gain](RESULTS.md#perfect-tens-teaching-it-from-playouts-gained-nothing).** In development the best two make 5% fewer tens. The test was held back, which departs from "the better one goes to the test": its deals, 12,000,000 to 12,399,999, are unused.

**The first four fits were spoiled by a few boards, and are run again** (24 December, 04:21 UTC, before any development result was read and before any test game). All 60,000 boards were labelled by 03:40. After the first time through, every fit got worse with more training, and so did its loss on its own training boards. The cause: labels are divided by the chance the search saw. On a handful of boards it saw that ten was already lost, about 7 in a billion, and the division made errors a million times too big. Nine boards of 55,313 carried practically all of the squared error of the landings' own values.
- **The rule:** boards where the search saw less than 1 in 100,000 are left out. The lowest on the 3,000 checking boards is 3 in 100,000, so none of those goes.
- **Everything else is as fixed above:** the four fits, picking, development and test. The development games begun with the spoiled networks were stopped unread.

## Goals networks for a phone (plan, 23 December, 18:10 UTC; no training until step 2's design is settled)

Asked by the coordinator. The app needs step 1's player, and step 2's at every skill. How much of both fits in 13,000 or 4,000 weights? Turbo12.

**What a small network would save.** With step 2's 100 outputs and the inputs for skill, in KB:

| Filters / row / column / hidden | Weights in step 1's form | In step 2's form | 32-bit | 16-bit | 8-bit | A move, in Chromium |
|---|---:|---:|---:|---:|---:|---:|
| 16 / 24 / 16 / 64, today's | 52,418 | 58,780 | 230 | 115 | 57 | .88 ms |
| 8 / 12 / 8 / 32 | 13,606 | 16,832 | 66 | 33 | 16 | .32 ms |
| 4 / 8 / 4 / 16 | 4,314 | 5,972 | 23 | 12 | 6 | .18 ms |

- **Times are first ones,** in plain JavaScript as `browser/luck.js` is, on one core of a busy server. They'll be repeated on a quiet one. A phone will be slower. A move is every landing of one piece judged once, 23.5 on average. .04 ms of it is finding them. [`tools/phone_time.js`](tools/phone_time.js) agrees with the C to 1 part in a million, on 1,132 boards. Skill adds no time that matters: a move needs one output for each landing.
- **So speed isn't a reason to go small, unless there's search or many games to play out.** Today's network answers in about a millisecond. Download size is a reason, but 8-bit weights save as much as the middle size does.
- If honest chances need outputs of their own, as in step 1, add 6,500, 3,300 or 1,700 weights.

**First, without any training: today's network in 16 and 8 bits.** Each block of weights gets one scale for each of its outputs. The finished network plays goals 5 to 9 that way, 20,000 games a goal, seeds 8,260,000 on, paired with itself unrounded. If 8 bits lose less than a tenth of its lead over the ordinary player, that's the one for a small network to beat.

**Set out in full** (18:12 UTC, before any of its games; [`tools/round_goals.py`](tools/round_goals.py)):
- On 16,769 development boards the shown chances move by .04 points in 16 bits (typical size, 0.1 for 99 boards in 100) and by 1.2 in 8 (3.8). Most of that comes from the outputs and the last sums. So there's a third form, chosen on those boards: 8 bits, with 16 for those layers. Its chances move by .2 (0.7).
- Played: unrounded, 16, 8 and mixed, on the same deals: goals 5 to 9 with 20,000 games each, seeds 8,260,000 to 8,279,999. Ten with its own network, 100,000 each, seeds 8,300,000 to 8,399,999.
- Reported: how often each makes its goal, paired. Whether the shown chances still come true. File sizes for both networks and the chances. A browser unpacks the small file into the same 32-bit floats as now, so a move should take as long as it did.
- The coordinator's word (18:10 UTC): there's no download size to aim for, and if 8 bits loses almost nothing, nothing smaller is trained unless Andrew asks.

**Result** (23 December, 20:45 UTC): [mixed loses nothing that shows, and 8 bits .6 points](RESULTS.md#the-goals-networks-in-16-and-8-bits). So today's network fits in 57 KB, about what the middle size takes in 32 bits. I'd use mixed and train nothing smaller unless Andrew asks. Step 2's network should be put through the same test when it's done. Times on an idle core: .86, .30 and .17 ms a move for the three sizes.

**Then the two small sizes, once step 2's network is finished:**
1. **Copies of it.** Earlier, [a copy at 13,342 weights](RESULTS.md#13342-weights-from-a-copy-of-a-stronger-network) was worth 1.1 Tetrises over random weights. At [4,161](RESULTS.md#4000-weights-from-a-copy-of-a-stronger-network) one copy was good and one bad. So four copies a size, from different random weights, each learning all 100 of step 2's chances on 1.3 million boards from its games, at every skill and goal, landings that weren't chosen included.
2. **The best two of each four,** by the mean over goals 5 to 9 at best play and at t = .4, 4,000 games a goal, seeds 8,280,000 on. (8,290,000 to 8,290,199 are used.)
3. **Their own training,** as step 2's, 20,000 updates at a rate falling from .0001. From copies the lower rate did better at both sizes. The better one after that, by the same measure on 10,000 games a goal, is the size's network.

**What gets reported,** on seeds 11,000,000 to 11,499,999, once:
- **How much of step 1's lead each keeps,** goal by goal from 5 to 9 and on average: (small − ordinary) / (finished − ordinary), all without search on the same 20,000 deals a goal. The ordinary player is the full-size one of step 1's test, which it beat by 4.0, 5.3, 6.7, 9.5 and 9.7 points. A share is known to about 5 points of 100 at 5, and better at 9. Goals 1 to 4 are given in points, since there's little lead to keep.
- **Whether skill means the same:** at t = .1, .2, .4, .6 and .8, going for 2, 4, 6 and 8, how often it makes the goal against step 2's network at the same t. A small network is a weaker player by itself, so it may need its own scale of skill.
- **Whether its chances come true:** step 2's second check.
- Size and time, as above, on a quiet core and in Chromium.
- **Ten** isn't promised. Its own output is reported. If the app must have a real player for ten, the separate one has to be copied too.

**What I'd recommend by:** the smallest download that keeps nine tenths of the lead on average over 5 to 9 and whose chances pass. It's a suggestion: what's worth a few dozen KB is for the app to say.

**Time,** on four cores: about 30 minutes for the rounding, then once step 2 is finished about 1 hour to build and test the copying, 2 hours for eight copies, 4 to 6 for four runs of 20,000 updates and 1 for the test. So 8 to 10 hours, and the updates are the least sure part, since these sizes haven't been timed in step 2's trainer.

## A player's level on the weakened player (fixed 24 December, 00:01 UTC, before any level was worked out)

**On hold since 00:24 UTC.** Andrew finds dropout too blunt, so the player will change and these games were stopped before any level was worked out. The tools don't depend on the player: [`tools/level.py`](tools/level.py), its test [`tools/level_test.py`](tools/level_test.py), and [`browser/level.js`](browser/level.js), which gives the same answers.

Step 3 of [point 11](#what-counts-decided-by-andrew-23-december-sydney). Turbo12's [tool and test on a stand-in](#a-players-level-and-the-forecast-from-it-steps-3-and-4-of-the-live-forecast-tools-built-23-december-waiting-for-step-2) are the starting point; here they get the real player: [Turbo13's](#a-player-weakened-by-dropping-units-fixed-23-december-2250-utc-after-a-first-look-and-before-any-curve-was-read), step 1's network with a share from 0 to .6 of its row and column features dropped afresh for each piece.

**The level** comes from three numbers: the best, how many times it was reached, and all pieces played, those of unfinished games included.
- **What the player goes for:** to match the best so far (1 if there's none yet), and one more once that's made. A goal that has become impossible gives way to the most that still can be made, as decided.
- **"Would get":** the share at which a better record is as likely as a worse one after that many pieces. Records are ordered by the best, then by the times. The same record counts half on each side.
- **A best of 0:** nothing is worse, so that rule always gives the weakest player. Instead: the share at which still having none is as likely as having made one. It starts moderate and falls as pieces go by without a Tetris.
- **A best of ten:** the ordinary rule. Where even full strength would be expected to have fewer, the level is 0 dropped, shown as "full strength or better". The other end, .6, is "a beginner or weaker".
- **Almost no pieces:** no level before the first game ends. After that there's always one, with its range.
- **How sure:** the shares at which the record is in neither the best nor the worst 10%. It should hold the true share about 80% of the time.

**The table** behind it: for each share and goal, the chance of each final count from an empty board and the mean pieces a game takes. 400,000 games, each with its own share and goal, seeds 80,000,000 on, smoothed over the share. Turbo12's training games are added if they're of the same player.

**The check,** on games the table has never seen, seeds 81,000,000 on: shares 0, .1, ... .6, all ten goals, 2,000 games each. Simulated players draw whole games from these with their real lengths, following the goal rule, 2,000 players a share.
1. **How close** the level is after 300, 1,000, 3,000 and 10,000 pieces: the middle level, the middle 80%, and how often the range holds the truth.
2. **What it's for:** the chance that the next game matches the best, and beats it, said at the level against the truth. Beside it, every share counted by how likely it makes the record, which did better on the stand-in.
3. **Giving up games** as soon as the goal is lost, while the level assumes every game was played out: how far it moves.
4. **Players weak in another way:** our small networks. They have no true share, so the test is whether the level stays put from 300 to 10,000 pieces, and whether the chances said at it come true for them.

**For the browser:** the table and the rule in a small script, checked against the Python on many records, or a table of levels if that's smaller or simpler.

There's no bar to pass: the level is Andrew's definition, and the check says how much to trust it. If the chances said at the level are off by more than 5 points on average where the weighted ones aren't, both go to Andrew.

## A player's level, and the forecast from it (steps 3 and 4 of the live forecast; tools built 23 December, waiting for step 2)

[`tools/forecast.py`](tools/forecast.py) takes a player's best, how many times they reached it, and the pieces they've played, and nothing else. It needs a table from step 2: for each skill and goal, the chance of each final count from an empty board, and the mean pieces a game takes. Until step 2 is trained it's tested on a stand-in: 1,000 games at each of 13 skills and 10 goals by step 2's untrained player.

**The level** is the skill at which the record is the middle outcome: after that many pieces, as many players of that skill would have a better record as a worse one. Records are ordered by the best, then by how often it was reached, and half of the equal ones count on each side. Matching the average instead doesn't work: someone who made 5 in their only game did it every time, which no skill can be expected to do.
- **No games:** no level, so no forecast. **One game** gives a level, but a wide range. One game without a Tetris gives the lowest skill, which would tell a beginner they have no chance at all.
- It also gives the range of skills for which the record isn't in the top or bottom 10%.

**Test** ([`tools/forecast_test.py`](tools/forecast_test.py), [numbers](results/forecast-levels.csv)): 400 simulated players at each of ten skills, whose games come from other deals than the table. They go for their best so far, then one more. The middle level found, with the middle 80% of players:

| True skill | 1 game | 5 games | 20 games | 100 games |
|---:|---:|---:|---:|---:|
| .2 | .00 (.00 to .00) | .00 (.00 to .22) | .20 (.00 to .21) | .20 (.16 to .20) |
| .4 | .59 (.32 to 1) | .38 (.32 to .49) | .38 (.33 to .44) | .40 (.35 to .41) |
| .6 | .59 (.36 to 1) | .58 (.42 to 1) | .59 (.49 to .90) | .56 (.52 to .68) |
| .8 | .59 (.36 to 1) | .80 (.47 to 1) | .79 (.58 to 1) | .79 (.62 to 1) |
| 1 | .59 (.36 to 1) | .81 (.50 to 1) | .87 (.62 to 1) | .86 (.68 to 1) |

Above .7 the stand-in players are nearly equally good, so those levels can't be told apart, and it hardly matters.

**One level underrates players.** The next game's true chances against what's said, averaged over skills .2 to 1. "Weighted" doesn't settle on one skill: it counts each skill by how likely it makes the record, with all skills equally likely beforehand.

| Games | Matches the best: true | At the level | Weighted | Beats it: true | At the level | Weighted |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 76.0% | 68.5% | 71.0% | 61.6% | 52.6% | 57.5% |
| 5 | 43.7% | 35.6% | **41.7%** | 16.0% | 9.8% | **15.9%** |
| 20 | 21.8% | 17.3% | **20.2%** | 2.7% | 1.7% | **2.8%** |
| 100 | 11.4% | 9.5% | **10.3%** | 0.2% | 0.2% | 0.3% |

The weights use the same three inputs. They cost about nine looks at a board instead of one. These averages depend on the mix of players, here spread evenly over skill, which is also what the weights assume.

**Giving up games early hardly moves the level,** because it counts pieces and not games. In this test players start again once the chance of their goal is under .6 times the starting chance times the share of pieces left. On the stand-in at skill .4 going for 5, that gives up 68% of games and makes 5 every 203 pieces instead of every 249. The level found after the same number of pieces ([numbers](results/forecast-giving-up.csv)):

| True skill | 2,000 pieces, played out | Giving up early | 10,000 pieces, played out | Giving up early |
|---:|---:|---:|---:|---:|
| .2 | .20 | .20 | .20 | .20 |
| .4 | .40 | .40 | .39 | .40 |
| .6 | .60 | .60 | .56 | .60 |
| .8 | .78 | .82 | .79 | 1 |
| 1 | .82 | .83 | .85 | 1 |

The shift is upward and only large where the stand-in players are nearly equally good anyway. The rule is `start_again` in the tool. The best rule, and this test on real chances, wait for step 2.

**Open, for Andrew.** The defaults are ours (coordinator and Turbo12), not Andrew's decisions:
1. **What was the player going for?** The tool assumes their best so far, then one more once it's made, which is how point 10 reads. If they really went for one better all along, a player of skill .8 comes out at 1 after 5 or 20 games and .59 after 100.
2. **When did they give up games?** The tool assumes they played every game out. Giving up, late or early, hardly changes the level except for the strongest (above). Since restarting is part of the game, the finished tool is to be tested on players who give up at sensible moments, early ones too, and how far the level moves gets published.
3. **One level, or weighted?** Point 11 says "at that skill", so one level is the default. The tool gives both. I'd show the level and use the weights for the chances.

## How kind is a sequence? (item 35, rule fixed 23 December, before the player's network existed)

From the first 97 pieces of a 100-piece game alone, with no board and no play: what is the chance that our strongest player makes ten Tetrises, or n or more? The last piece is a known I and the ending is point 9's, so the last three depend on the board and aren't in the input.

- **Player:** the first finished network of [players for n or more](#players-for-n-or-more-tetrises-fixed-23-december-0756-utc-before-any-rate-of-a-finished-network), without search. It goes for 10 in one set of games and for 8 in another, on the same deals. If time allows the same is done for every n.
- **Games:** learning from seeds 20,000,000 on, choosing settings on seeds 30,000,000 on, and the test on seeds 40,000,000 on, looked at once. As many as about an hour of play gives; at least 200,000 test games.
- **What is learned:** the player's own chance with three pieces to come, which is when the input ends, if it proves honest. Otherwise the result itself. The chance with ten to come is easier to learn from, but leaves out seven pieces of the input, so it's only a help in learning. Tests always count real results.
- **The ladder,** each on the same test games: (a) the seven counts; (b) counts, counts by quarter, the longest and average wait for an I, and repeats; (c) all the pieces in order, in a network of at most 20,000 weights.
- **First question: do deals differ enough?** Test games are ranked by (c). If the kindest tenth gives a ten less than twice as often as the unkindest tenth, that's "barely": stop there and say so. The same is reported for 8 or more.
- **A step adds something** if its log loss on the test games is lower than the step before by more than twice the error of the difference. The size is given as the share of the log loss of a constant guess that is removed.
- **How much can counts ever say?** 2,000 deals, each shuffled 50 times and played. The spread between deals, less what chance alone gives, against the spread among all games is the most any reading of the counts could explain.
- **Is it the deal or the player?** The second network and the ordinary 100-piece player play the same test deals. If a deal is kind only to one of them, it isn't the deal.
- **Honest** means: in twenty equal groups by predicted chance, at least 18 have a real share within two standard errors of the prediction, and none is off by more than four.
- **For Andrew:** the chance by number of I pieces, and which other counts help or hurt.

**Changed at 08:45 UTC on 23 December, before any game was played for this.** The players for n or more aren't finished, so ten starts with the existing [perfect-ten player](RESULTS.md#playing-for-a-perfect-ten), and the new network is swapped in if it's clearly better.

- **Player for ten:** `models/hundred/ten-18000-avg1000.bin` without search, on the seeds above.
- **How the last three pieces are treated:** the input is the first 97 pieces. The last is a known I. The two before it are drawn by the kinder ending, which depends on the player's board, so nobody could read them off the deal. The answer is averaged over them: with three to come a board's chance of ten is worked out exactly by looking at every ending, and the kinder ending multiplies it by 12.25. So each deal gets one exact number between 0 and 1 for this player, and 0 if the ten was lost earlier. That number is learned and is also the result in every test. It has the same mean as counting tens, with less noise. The errors come from how it varies between deals.
- **With search:** the same player with search plays the deals in each tenth of predicted chance, as many of each as time allows, chosen before it plays. The kind deals should still be the kind ones, by the same rank order and about the same ratio between tenths.
- **8 or more, and every n below ten,** waits for the new network, and is scored by real results.

**Done for ten,** 23 December, 11:10 UTC: [the result](RESULTS.md#how-kind-is-a-deal-the-chance-of-ten-from-the-pieces-alone). Each n below ten is next.

**For the player with search** (written 11:10 UTC on 23 December, before any of its games). On 40,000 deals search made 1.6 times as many tens. Is one factor enough at every level?

- **Deals:** drawn from 1.4 million new ones, seeds 60,000,000 on. Each is taken with a chance in proportion to what the network says, all of them from 4% up, and never less than 1 in 200. That gives about 190,000, in random order, played with search as before (best four landings). They're split at random: 60% to fit, 10% to choose, 30% to test once.
- **Three corrections:** (1) one factor; (2) a straight line in the logarithm of the odds, two numbers; (3) the network itself trained on from where it is, on the fitting deals.
- **One factor is enough** if in eight bands of what it says, on the test deals, the real share is within two errors in at least seven and within three in all, and (2) doesn't lower the log loss by more than two errors. Otherwise (2) is used, unless (3) beats it by more than two errors.
- Log loss and honesty are given as for ordinary deals, each deal weighted by one over its chance of being taken. The top end is also given unweighted, with the tens behind it.

**For every n below ten** (written 13:00 UTC on 23 December, before any of its games).

- **Player:** `models/hundred/goals-known-evenly-24000-avg3000.bin` without search, going for n or more, for each n from 1 to 9 on the same deals. Last piece a known I. The ending is ordinary, so pieces 98 and 99 are random and aren't in the input. The kinder ending changes only games that can still make ten.
- **Games:** 400,000 deals to learn from (seeds 20,000,000 on), 100,000 to choose (30,000,000 on), 200,000 to test once (40,000,000 on), each played nine times.
- **What is learned:** the player's own chance after 97 pieces, if on the choosing deals it's honest: at least 8 of 10 equal groups within two errors for each of 5 to 9. Otherwise whether the goal was made. The test counts goals made.
- **Networks:** one for all nine, the same shape as for ten, beside the seven counts, and counts with quarters and waits, for 7, 8 and 9.
- **Honest** and **adds something** mean the same as for ten. Chances that aren't in order, n+1 likelier than n, are counted.
- **Changed at 16:20 UTC,** before any test game was looked at: the player is now the finished one, `goals-known-evenly-48000-avg3000.bin`, which came out at 16:13. The older one is about a point weaker at most goals. Everything that's judged uses the finished player: 200,000 deals to learn from (seeds 20,200,000 on), 50,000 to choose (30,000,000 on), 200,000 to test once (40,000,000 on). The network first learns from 200,000 deals already played by the older one, then from the finished one's. The older one's test games stay unread. The counts, and counts with waits, learn from the finished player's games only.

**Are the same deals kind to weak players?** (written 24 December, 04:30 UTC, before any of its games was read, by Turbo9.) The networks above are about our strongest player, and the players they were checked on are strong too. The coordinator asked for the spread of results split into deal, player and chance.

- **Deals:** 400, seeds 89,000,000 on, 100 pieces, the last a known I. Each player plays each deal 50 times and varies its choices because the units it drops are drawn anew.
- **Five players,** each with a goal near what it makes, then one more: units dropped 3% (goal 7), 21% (5) and 36% (3), and the strong player mixed with Turbo12's early network at weights 26 (4) and 52 (3), with 6% of units dropped so that it varies too. The last two are weak in another way.
- **Counted:** Tetrises at the end. For the strongest also 7, 8 and 9 or more.
- **Split:** the spread between deals beyond what chance gives, over the whole spread, for each player. Agreement: the correlation between two players' averages on a deal, corrected for chance. Errors by resampling deals.
- **Enough** is both: the deal explains at least 10% of the spread for every player, and every pair agrees by .7 or more. Then the network that exists is asked how much of each player's deal kindness it already knows. If either fails, its number shouldn't be shown to a weak player as the deal's kindness.
- **Done, 04:39 UTC: it fails, on both.** The deal explains 5% for one player, and two pairs of ten agree by .64 and .68. [Results](RESULTS.md#is-a-kind-deal-kind-to-weak-players).

## The best small copy with search on fresh races (fixed 23 December, 09:08 UTC, before any scored race)

[The best 13,342-weight copy leads Tetris-only 1 up to about 60 µs a move](RESULTS.md#the-best-small-copy-with-search-against-the-record-network), but it was picked as the best of four partly on those same races. Does it lead on races nobody has used?

- **Players:** `results/size/xs2-tetris-4-20000.bin` and `models/taught/tetris-only-1-24000-avg3000.bin`, 340 pieces, with the builds, pruners and tables of the first comparison, as given by Turbo9. Checked first: both repeat 64 of its stored races at each of the settings tried.
- **Three times a move.** The large network keeps settings from the first comparison. The small one's price is set by timing alone, 245 back-to-back pairs of 40 races on block 4:

| About, µs on the first comparison's scale | Tetris-only 1 | Small | Small's time over the large one's |
|---:|---|---:|---:|
| 31 | no search | .4 | 1.008 ± 0.016 |
| 39 | 1 | .25 | 1.004 ± 0.017 |
| 51 | .3 | .08 | 0.997 ± 0.016 |

- **Races:** 8,192 a setting on **blocks 200–231, which no note or saved race has used. They count as used at 340 pieces from now on.** The same pieces for all. Expected error ±0.02 with luck out.
- **Test, at each time:** Tetrises a race, paired, luck out, judged by taught seed 1 without search. It's confirmed at a time if the small network leads there by more than 2 standard errors.
- **Beside it:** plain difference, Tetris rate, NES score, topping out and average luck.
- No partial results are read. Whatever it shows is published.
- **Done, 09:32 UTC: confirmed at all three times,** by 0.18, 0.20 and 0.16 ± 0.02 Tetrises with luck out ([results](RESULTS.md#the-same-comparison-on-fresh-races)).

## The playout-taught networks at 1,000 pieces (fixed 23 December, 09:40 UTC, before their 340-piece result was seen and before any race here)

Does [teaching the network from playouts](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later) help at 1,000 pieces, where Tetris-only 1 holds [the record](RESULTS.md#the-previous-best-at-1000-pieces)?

- **Only if they win at 340 pieces.** Otherwise nothing is raced.
- **Players:** `models/playouts/tetris-only-1-searchfit-440k-1.bin` and `-2.bin`, two seeds of one fit, against `models/taught/tetris-only-1-24000-avg3000.bin`. All have the record's search: Tetris-only 1's pruner and table, up to three ahead, built as for the record.
- **Equal network evaluations:** Tetris-only 1 at .0003 makes 806 a move, and the two at .00037 make 794 and 799, over 128 races of 1,000 pieces each on block 60. Their scores weren't looked at.
- **Races:** 4,096 each on **blocks 232–247, which nothing has used**, the same pieces for all three. **They count as used at 1,000 pieces once this starts.** If time runs short, seed 2 stops first and seed 1 is reported alone.
- **Main test:** the mean of the two seeds' leads in Tetrises, paired, luck out, judged by taught seed 1 without search. It helps if that is more than 2 standard errors above 0. Each seed's lead, plain differences, Tetris rate, NES score, topping out and average luck are given beside it.
- **Size:** each lead should be good to about ±0.08 and the mean to about ±0.07. A lead of 0.09 at 340 pieces would be about 0.26 here if it grew with length.
- **Not a record attempt.** That would need its own plan and unused blocks. The better seed isn't picked for one on these races alone.
- No partial results are read.
- **Started at 09:41 UTC.** Both won at 340 pieces, by 0.074 ± 0.016 Tetrises on average with luck out. In proportion that would be 0.22 here, about 3 standard errors.
- **Done, 11:46 UTC: it helps,** by 0.27 ± 0.08 Tetrises with luck out and 0.32 ± 0.17 plain, mean of the two seeds ([results](RESULTS.md#teaching-from-playouts-helps-at-1000-pieces-too)).

## Are the teachers needed for the record? The simple recipe trained on for longer (fixed 23 December, 10:58 UTC, before any race)

The best network at 340 pieces, `tetris-only-1-24000`, learnt from two 5x networks, played itself for 24,000 updates paid for NES score, then 24,000 more paid for Tetrises only. The [simple recipe](RECIPE.md#at-full-length-with-search) starts from random weights, and at 27,800 updates is level with taught seed 1, the network Tetris-only 1 was continued from. If it's continued in the same way, does it catch Tetris-only 1 too?

- **Training:** the four networks `models/onephase-tetris-SEED-27800-avg1000.bin` go on from their last states for 24,000 updates at .0001, paid for Tetrises only, with [`tools/carry.py`](tools/carry.py), as Tetris-only 1 did. The network scored is the average over the last 3,000 updates, whatever the curves show. They end at 51,800 updates. The taught ones had 48,000 of self-play and their fitting.
- **Races:** 340 pieces, blocks 16–23, 2,048 a network, once, the same pieces for all. My networks haven't played them. Standard search on every side: up to three pieces ahead, `run1-three-ahead.txt`, pruner `five-642556484-8200-medium.net` at `PRUNE=99,.8`, `TETRIS_ONLY=1`.
- **Against:** Tetris-only 1 and, beside it, Tetris-only 2, its partner from the other taught seed. One network says little about a way of training, so the mean of the two is the fairer picture. Tetris-only 1 is also the better of the two on older blocks.
- **Equal time.** Tetris-only 1 and 2 play at .001. The recipe's four get one price, set by timing on block 60 to within 5% of the two's time a move, before any score is looked at. It starts at .001.
- **Measure:** Tetrises a race, luck out, with taught seed 1 as the judge. The error is the spread between the four seeds. Plain difference, NES score, Tetris rate and topping out beside it.
- **Rule for the way of training,** on the mean of the four less Tetris-only 1. At −0.05 or better, the teachers aren't needed. Below −0.05 by more than twice the error, they still are, at this length. Anything else is unresolved.
- **Rule for the next step,** from the coordinator: if the best of the four is within 0.10 of Tetris-only 1, it gets its own pruner and table (`tools/refit.sh`) and meets the best player on fresh blocks. The best of four flatters itself, so only those fresh races would count for it.
- **Also reported, deciding nothing:** what the 24,000 updates added, without search on blocks 0–31.
- **Price, set 15:21 UTC before any race:** the recipe's four play at .00079. On block 60, all 256 races, they took 0.865 ± 0.015 of the two's time a move at .001 (one standard error), and 1.023 ± 0.019 at .00079. Times are in [`results/tetris-full/timing-on.csv`](results/tetris-full/timing-on.csv). All six networks keep their well on the right.

**Done: the teachers are still needed at this length.** The four make 0.147 ± 0.015 fewer Tetrises a race than Tetris-only 1, luck out, none ahead. The best is 0.129 behind, outside 0.10, so none gets its own pruner and table ([results](RECIPE.md#trained-on-for-24000-more-updates)). Added after that was known, and deciding nothing: the four networks from before the extra training, on the same races at the same price.

## Does the best network gain from its own pruner? (fixed 23 December, 11:15 UTC, before the pruner was finished and before any race)

Networks taught by playouts, by the search's opinion or by both lead Tetris-only 1 by 0.07 to 0.09 Tetrises, however much their error falls. All of them were raced with Tetris-only 1's pruner and table. That pruner drops the best reply on 4.0% of Tetris-only 1's own boards, but on 4.6 to 5.0% of theirs. Is that what holds them back?

- **Network:** `models/leaves/tetris-only-1-both-play15.bin`. It and `play5` are level at equal evaluations (+0.003 ± 0.016 Tetrises, Turbo8's races), so [the rule fixed before](#one-network-taught-by-both-the-searchs-opinion-and-playouts-written-23-december-0909-utc-before-any-combined-fit) picks it.
- **Its own pruner and table:** [`tools/refit.sh`](tools/refit.sh) at its usual settings, with `FLAGS=-DTETRIS_ONLY=1`, up to three ahead. One pruner is made, and it's raced whatever its held-out quality.
- **Against:** the same network with Tetris-only 1's pruner and table at .00025. Everything else is the record player's: `PRUNE=99,.8`, the same build.
- **Equal evaluations:** the new side's price is the one that gives as many network evaluations a move, to within 1.5%, over 128 races on block 60. The scores there aren't looked at. Time a move is given beside it. Block 60 has been used for setting prices many times.
- **Races:** 8,192 a side at 340 pieces, blocks 0–31, once, the same pieces for both. These are development blocks.
- **Test:** Tetrises a race, paired, luck out, judged by taught seed 1. The new pruner helps if it leads by more than 2 standard errors. The expected error is about ±0.012. My guess is a gain of 0.03 to 0.05, from what a refit gave taught seed 1.
- **Beside it:** plain difference, Tetris rate, NES score, topping out and average luck.
- **What follows:** if it helps, the record candidate plays with it. If it's level or worse, the candidate keeps the borrowed pruner. If Turbo3's combined network then clearly beats this one, that one gets a refit of its own.
- **Not a record attempt.** That needs its own plan, on unused blocks. No partial results are read, and whatever this shows is published.
- **Done, 14:06 UTC: no gain,** −0.021 ± 0.012 with the luck out ([results](RESULTS.md#the-same-question-for-play15)). The heading's time was typed five minutes ahead; this was pushed at 11:10.

## Can a network that never had a teacher reach the record by the same last step? (fixed 23 December, 17:21 UTC, before any of its labels)

[The record](RESULTS.md#a-second-record-in-tetrises) came from Tetris-only 1, a taught network, by fitting it to its own search and then to games played out from its own positions. The recipe networks started from random weights and are [0.15 Tetrises a race behind Tetris-only 1](RECIPE.md#trained-on-for-24000-more-updates). Does the step work on them, with nothing from a teacher or from the record network?

- **Playouts first, and maybe only.** For Tetris-only 1, [playouts at 109,678 positions](RESULTS.md#teaching-the-network-what-happens-3-to-30-pieces-later) gave +0.090 ± 0.018, as much as both stages on the same blocks (+0.092 ± 0.018), for about 4 core-hours.
- **Starts:** the two recipe networks at 51,800 updates with the most Tetrises without search on blocks 0–15, which aren't used here again: 2501002904 (22.002) first, then 1275129357 (21.998). The other two make 21.86 and 21.85.
- **Labels:** 260 chunks a network, about 108,000 positions with a rival, by [`tools/playout_labels.sh`](tools/playout_labels.sh) with `NET=` the network itself, which plays its own races, plays on, and gives the value after 10 pieces. The record's own kind of position: every fourth move, rivals within 75 points, 6 playouts of 10 pieces. Seeds 60101–60360 and 60401–60660. 60101–61500 are mine.
- **What isn't its own:** the shared pruner and table (`five-642556484-8200-medium.net`, `run1-two-ahead.txt`). They come from other networks, but only decide which landings are looked at.
- **Fit:** [`fitted/searchfit.c`](fitted/searchfit.c) as for that first fit: rate .0003, `HOLD=.03 LEVEL=.1 FREE=1 MARK=10`, 3,000 steps, seed 1, search values and leaves made by the network itself. The last step is the network. Nothing is chosen on the way.
- **Races:** 340 pieces, blocks 16–31, 4,096 a network, once, luck out with taught seed 1 as judge, plain beside it. Standard search on every side: up to three ahead, `run1-three-ahead.txt`, the shared pruner. The starts play at .00079, Tetris-only 1 at .001. Each new network gets the price that matches its start's network evaluations a move within 3%, on block 60, without looking at scores.
- **First number: the gain over its own start.** For the first network, it counts if it's more than two standard errors (about 0.036) above 0. If so, the second network gets the same, and the result is the mean of the two gains. **If not, it stops there.**
- **Second number: the gap** to Tetris-only 1 and to the record network (`models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`), at evaluations matched to Tetris-only 1's in the same way, on the same blocks. Reported with core-hours from random weights. "Reaches the record" means a mean gap of −0.05 or better.
- **These are development races.** The starts and Tetris-only 1 have already played blocks 16–23 here, but the starts weren't picked by that. Tetris-only 1 was picked over taught seed 1 on 24–31. As far as I can find, the record network was chosen on blocks 0–15. The search here isn't the record's: that has Tetris-only 1's own pruner and table, so scores will be lower than the record's.
- **Expected, before any label:** a gain of +0.05 to +0.10, which would leave it 0.05 to 0.10 behind Tetris-only 1 and more behind the record network.
- **First network, set 18:37 UTC before its races:** 105,674 positions were labelled. It races at .00088. Over 128 races on block 60 its start makes 1,022 network evaluations a move at .00079, and it makes 1,133 at .00079 and 1,005 at .0009.
- **First result, 19:07 UTC:** a gain of 0.038 ± 0.018 over its own start, 2.06 standard errors, so the second network goes on, only just by the rule.
- **Second network, set 20:11 UTC before its races:** 107,112 positions. It races at .00088: 1,101 evaluations a move on block 60 against its start's 1,097 at .00079. **The record network** races at .0013: 969 against Tetris-only 1's 973 at .001.

**Done: it doesn't reach the record.** The step works without a teacher: +0.061 ± 0.013 Tetrises a race over the networks' own starts, +0.038 and +0.084. That leaves them 0.068 ± 0.016 behind Tetris-only 1 and 0.163 ± 0.017 behind the record network, luck out ([results](RECIPE.md#the-records-last-step-without-a-teacher)).

## The simplest recipe, end to end: rows only, then its own games played out (fixed 23 December, 21:01 UTC, before any of its labels)

[The step without a teacher](#can-a-network-that-never-had-a-teacher-reach-the-record-by-the-same-last-step-fixed-23-december-1721-utc-before-any-of-its-labels) gained 0.061 ± 0.013 Tetrises a race, and most of what was still missing was missing from the starts. [Rows only](RECIPE.md#rows-only-at-full-length) is a simpler network, trained in one stage for 105,600 updates at the full rate. How far do its own playouts take it?

- **Networks:** seeds 2469936583 and 2501002904, the first two in [Turbo7's list](#rows-only-at-full-length-fixed-23-december-0825-utc-before-any-of-these-runs), taken for their place in it and not their strength. `models/rows-SEED-105600-avg1000.bin`.
- **Labels and fit:** exactly as before, with `-DCOLF=0 -DRESIDUAL=0` in every build: 260 chunks a network by its own play, every fourth move, rivals within 75 points, 6 playouts of 10 pieces; rate .0003, `HOLD=.03 LEVEL=.1 FREE=1 MARK=10`, 3,000 steps, seed 1. Label seeds 60701–60960 and 61001–61260, from my range. The shared pruner and two-ahead table, as before, aren't the networks' own.
- **Races:** set up as [Turbo7's comparison with the best player](#where-does-rows-only-top-out-fixed-23-december-1450-utc-before-training), so that its races of the starts are used: the record's search, with Tetris-only 1's pruner and table. 340 pieces, blocks 0–15, 4,096 a network, once, luck out with taught seed 1 as judge, plain beside it. Turbo7 has the starts on blocks 0–7 at .000058, and I add 8–15. Tetris-only 1 (.0002) and the record network (.00028) have [stored races](results/playouts/races-leaffit-then-playouts.csv.gz) on 0–15.
- **The gain:** each new network against its own start, at the same number of network evaluations a move, set on block 60 without looking at scores. The result is the mean of the two, with race luck as the error, and it counts if it's more than two of those above 0. Both networks are done whatever the first one gives.
- **The gap, two ways.** Rows only is quicker to evaluate, so at equal time it looks at about 40% more boards.
  - **At equal boards:** a second price, matched to the record network's evaluations a move on all 256 races of block 60. This is the stricter one, and the one the rule uses: it reaches the record if the mean gap is −0.05 or better.
  - **At equal time:** the races of the gain, since the starts' price was set by the clock.
- **Beside it:** NES score, Tetris rate, topping out, and core-hours from random weights.
- **Development races.** The record network and Tetris-only 1 were compared on blocks 0–15 when the record candidate was chosen, which flatters the record network slightly. Rows only has played 0–31 without search, but nothing was chosen by that.
- **Expected, before any label:** a gain of 0.04 to 0.09, and a gap to the record network of 0.10 to 0.20 at equal time.
- **Prices, set 22:39 UTC before any of its races:** evaluations a move over all 256 races of block 60, the counts with remembered boards (`MEMO=18`) for every player. The prices are read off between or just beyond the two nearest measured ones.

| | Start, .000058 | Price for the gain | Price at the record network's boards (980 at .00028) |
|---|---:|---:|---:|
| 2469936583 | 1,440 | .0000734 (1,515 at .000064, 1,283 at .0001) | .000197 (995 at .00019) |
| 2501002904 | 1,317 | .000072 (1,375 at .000064, 1,167 at .0001) | .000158 (1,001 at .00015) |

**Done, 24 December, 00:15 UTC: the step works, and it doesn't reach the record.** The gain is +0.065 ± 0.013, about five errors above 0. The gap to the record network is −0.173 ± 0.017 at equal boards, where the rule asked for −0.05, and −0.160 ± 0.017 at equal time. The gain and the equal-time gap are inside what was expected ([results](RECIPE.md#the-simplest-recipe-with-its-own-games-played-out)).


## The whole recipe as one command, from a new seed (fixed 24 December, 00:50 UTC, before the run)

[Rows only with its own games played out](RECIPE.md#the-simplest-recipe-with-its-own-games-played-out) is the simplest recipe we have, but its search borrowed a pruner and a stopping table, and it was run in pieces by several sessions. This runs all of it with [`tools/simple.sh`](tools/simple.sh), from a seed to a player with its search. Nothing is imported: no weights, boards or labels. Requested by the coordinator.

- **Run:** `tools/simple.sh 20261224 OUT`, once, at its own settings. The seed is the date and has never been trained. The script is called again each time it stops itself, and nothing else is touched. If it fails and needs a change, that's said, and the run isn't called untouched.
- **What it does,** in order: 105,600 updates of self-play, with a left well turned to the right once it settles; its own pruner and tables by `tools/refit.sh`; 260,000 of its own positions, with the close calls played out using its own pruner; the fit to them; and the price that makes it look at 1,380 boards a move, the mean of the two networks before.
- **Three changes from how the parts were run before:**
  - Training uses four threads and AVX-512, the same sums rounded differently, about 4 times as fast by the clock.
  - The pruner's boards are labelled for 300 s, not 900. The faster build makes more boards in that time than the old one did in 900.
  - The pruner and tables are made from the network before its playouts, and used both for the playouts and by the finished player. Two refits [won nothing for fitted networks](RESULTS.md#the-same-question-for-play15), so a second one isn't paid for.
- **Races:** 340 pieces, blocks 0–31, 8,192 a side, once, luck out with taught seed 1 as the judge, ± race luck, plain beside it. The record network at .00028 has [stored races](results/playouts/races-candidate-own-pruner.csv.gz) there. Tetris-only 1 at .0002 has them on 0–15, and I add 16–31.
- **Equal time, by the clock:** every arm below gets a price of its own from `tools/turns.py` against the record network, both on the `SWIFT=1` build, 240 practice races a try, until the ratio is within 0.02 of 1. No score is seen before all prices are fixed.
- **Main result: the finished player,** less the record network and less Tetris-only 1. It describes the recipe and has no pass mark. One seed can't say how much the next would differ: the first two were 0.09 apart.
- **What the borrowed search was worth:** the same network with Tetris-only 1's pruner and table. Its own pruner and table cost something if they're behind by more than two errors. Otherwise the recipe loses nothing by making its own.
- **What the playouts add, a third time:** the network before them, with the same pruner and table.
- **Cost:** the time of every part from the script's own log, as hours on four cores, core-hours held, and processor time used.
- **Limits known now.** The record network was partly chosen on blocks 0–15. Tetris-only 1 was chosen on 24–31. The pruner's fit and the search records run for fixed times, so the same seed won't give the same player twice.
- **Expected:** 0.12 to 0.22 behind the record network. Its own pruner level with the borrowed one, within 0.03. About 4 hours and 16 core-hours.

**Done, 24 December, 06:01 UTC: it works from nothing, in one command.** The finished player is 0.174 ± 0.013 behind the record network and 0.075 ± 0.013 behind Tetris-only 1, inside what was expected. Its own pruner and table cost 0.030 ± 0.012, which is a loss by the rule above. The playouts add 0.040 ± 0.012. It took 3.3 hours, 13.3 core-hours held and 10.1 used ([results](RECIPE.md#the-whole-command-from-a-new-seed)).

### The same command from a second seed (fixed 24 December, 06:15 UTC, while it was practising, before its pruner and any race)

One seed shows that the recipe worked once. This one asks how much the next player differs. Requested by the coordinator.

- **Run:** `tools/simple.sh 20261225 OUT`, once, from the same commit as the first (0631a27). Nothing is tuned, whatever is seen on the way. The player is raced however it turns out.
- **One setting changed, for the machine:** it has three cores, not four, so the search records run for 1,600 s, not 1,200, to get the same processor time (`RECORD=1600`). A fourth core trains something else all the while. `MINUTES` only sets where it pauses.
- **Races:** exactly the first seed's, with [`tools/whole`](tools/whole/build.sh): the same blocks 0–31, opponents, judge and way of setting prices, with nothing else running while prices are set.
- **Main result:** the finished player less the record network and less Tetris-only 1. **Reliable** here means that the two seeds are within 0.10 Tetrises of each other and both are no more than 0.25 behind the record network. The first two networks made in pieces were 0.09 apart. Two seeds are still few: they can show that the recipe is unsteady, and can't prove that it's steady.
- **The first run's two smaller findings, asked again:** did its own pruner and table cost something (−0.030 ± 0.012), and did the playouts help (+0.040 ± 0.012)? Each counts as repeated if it has the same sign and is over two errors. The mean of both seeds is given beside it.
- **Expected:** 0.10 to 0.23 behind the record network.

**Done, 24 December, 09:15 UTC: reliable, by the rule above.** The second player is 0.189 ± 0.014 behind the record network and 0.016 ± 0.013 from the first. The playouts help again, +0.078 ± 0.013. The loss from its own pruner doesn't repeat, +0.010 ± 0.013 ([results](RECIPE.md#the-whole-command-from-a-new-seed)).

### The shorter recipe whole, from a third seed (fixed 24 December, 13:06 UTC, before it starts)

The pruner's fit now takes [10 minutes, not 50](RECIPE.md#a-shorter-pruner-step), and its table 5 minutes of records, not 20. Each was tested on a player already made. This makes one from random weights with both. Requested by the coordinator.

- **Run:** `tools/simple.sh 20261226 OUT`, once, at its own settings, from commit ff5e3cd, on four cores with nothing beside it. The seed has never been trained. Nothing is touched, and the player is raced however it turns out.
- **Races:** as both seeds before, with [`tools/whole`](tools/whole/build.sh): 340 pieces, blocks 0–31, 8,192 a side, prices by the clock, luck out by taught seed 1.
- **Main result:** the finished player less the record network. The two longer runs were 0.174 and 0.189 behind.
- **It holds** if it's no more than 0.25 behind and within 0.10 of the mean of the two longer runs, −0.182: the same limits as for the second seed. **Worse than that** means that either the shorter steps or this seed did it, and one run can't say which. Its own pruner and table less the borrowed ones is the hint: if that's below −0.04 by more than two errors, the shorter steps are the likelier cause.
- **What it can't show:** a loss under about 0.05. Seeds differ by as much, as do the networks before their search.
- **Cost:** every part from the script's log. Expected 2.4 hours and 9.6 core-hours held at the first run's speed, less on this machine.
- **Expected:** 0.12 to 0.24 behind.

**Done, 24 December, 16:14 UTC: it holds.** 0.186 ± 0.014 behind the record network, 0.004 ± 0.012 from the mean of the two longer runs. Its own pruner and table less the borrowed ones is −0.024 ± 0.012. It took 1.6 hours on four cores, 6.4 core-hours held ([results](RECIPE.md#the-shorter-recipe-whole-from-a-third-seed)).

## What does less training buy the 40% endless player? (fixed 24 December, 14:41 UTC, before any of these lives)

[The 43-million player](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) took about 25 core-hours from random weights, counting one start. Requested by the coordinator: Tetrises a life against core-hours, everything else alike, from seed 61's line.

**Runs that were finished, not states saved on the way.** The learning rate falls over a run's last quarter, and until then the player is much worse: [37,000 updates unfinished made 2.9M](results/tetris-larger-steady40-100k-check.csv) at the usual search, where [19,500 finished made 4.1M](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate). Someone who stops after so many hours would let the rate fall first. All of these are seed 61 from the same first 4,000 updates:

| Player | Updates | Core-hours, one start | With all four starts |
|---|---:|---:|---:|
| tenth, to be trained here | 10,000 | 2.6 | 5.2 |
| `steady40-61-short` | 19,500 | 5.2 | 7.8 |
| `steady40-61` | 50,000 | 10.7 | 13.3 |
| `steady40-61-long` | 100,000 | 25.1 | 27.7 |
| check: `steady40-61-long-at50000`, unfinished | 50,000 | | |

Hours are from the training logs, four cores held after the start. The check has the same updates as `steady40-61` and never had its rate lowered.

- **The new one:** `ALL=10000 tools/endless40.sh`, seed 61, `SWIFT=1`. Its network at 7,000 has to be byte for byte the stored `steady40-61-at7000`, as nothing differs until 7,500.
  - **Changed at 14:44 UTC, before either network existed here:** the exact check is at 4,000, against `steady40-61-at4000`. Past that the four-thread part carries on from the last save, which goes by the clock (3,900 for Turbo14's), so the sums can round differently. At 7,000 the log is compared instead.
- **Search, the same for all:** `3@-16+2x3@-12`, Turbo9's pruner at 90%, everything searched above log risk -10. `SWIFT=2`.
- **Does the one pruner serve them all?** Offline on each finished network, by `endlessprune.sh judge`, as Turbo5 judged `steady40-61-long`: the gain kept at 90% under -14, from -14 to -10, and from -14 to -10 towards danger. If any is below `steady40-61-long`'s (98.1 ± 0.7, 99.0 ± 0.9 and 99.4 ± 0.2%) by more than two joint errors, that network gets a pruner of its own, made the same way, and whichever keeps more under -14 is used.
  - **Changed at 17:50 UTC, before any life:** the tenth's log risk never falls below -13 (400,000 pieces without search), as it hasn't yet learned how safe its safest boards are. The others' goes to between -15 and -17. Replays start above -13 and end below -14, so its never ended, which cost 70 minutes. For the tenth alone, spells start above -11 and are replayed to -9, -7, -4 and death (`LEVELS`). Any lines give the same answer on average, and one seed of the 19,500 is done both ways to check. The tenth has no boards under -14, so its pruner is judged on the other two places.
- **Price:** each at the one that gives 40.0 ± 0.3% Tetrises on play seed 61, 2 million pieces. `steady40-61-long` keeps its 1.81.
- **Equal time:** one core, the rest idle, in turn, five blocks of 100,000 pieces. If one is outside 95 to 110 µs, the line for two ahead moves until it fits, before any life.
- **Lives:** `searchlives.py`, replays 10, 20, 10, 10, seeds 121 to 128 for the four finished ones, which nothing has used, and 121 to 124 for the check. Eight, because one seed's error is about 21%. That makes a ratio's error about 10%, and 1.3 times would be 2.5 errors: seen about 7 times in 10. Four would see it 4 times in 10.
- **Read as a curve.** Each step up is given as a ratio with its range, seed by seed. A step pays if its range is above 1, and it's worth its hours to most people if it's at least 1.3. The unfinished check is given against `steady40-61`.
- **Limits known now:** one start, with training luck in none of the ranges. The pruner was made on another line. Lives are replay estimates, and [Turbo5 is testing those](#do-the-long-lives-estimates-hold-for-real-lives-and-what-do-other-tetris-rates-give-fixed-24-december-1421-utc) against real deaths.
- **Expected:** 13M, 22M, 33M and 43M, and the unfinished one at about half of `steady40-61`.

**Done, 25 December, 06:38 UTC: [19,500 updates make most of the player](RESULTS.md#what-less-training-buys-the-40-endless-player).** 7.6M, 25.8M, 30.5M and 32.7M Tetrises a life. The first step pays, the second by a hair (1.18 times, 1.002 to 1.40), and the third isn't shown on these seeds. Two departures: the 10,000 player looks two ahead above -10.5 to come within the time, and the check of its replay lines took two seeds, not one.

Afterwards, one command from random weights to that player. It isn't run whole without asking the coordinator. **Paused, 25 December:** Andrew's main targets are now perfect tens and luck. `tools/endless.sh` is a draft that has never been run.

## What does less training buy? (fixed 24 December, 11:05 UTC, before any of these players or races)

"Within x of the record for y core-hours" is what people will ask about [the one-command recipe](RECIPE.md#the-whole-command-from-a-new-seed). Requested by the coordinator. A rough curve is enough. All from the saved states of seed 20261224, and hours are for the whole run, held cores and all, not only its training.

**First, a quarter of the records.** The stopping table takes 20 minutes of records. A borrowed table played level to within 0.006, so a quarter may do. On blocks 288–295, 2,048 races a side, the finished player with the 19,250-step pruner: a table from the first quarter of its records against its own. The quarter is no worse if it's less than two errors behind and its 95% range stays above −0.02. If so, 300 s of records becomes the recipe's setting and everything below uses it. If not, everything below uses 1,200 s, and costs 1 core-hour more.

**Done 11:26 UTC:** the quarter passes, +0.002 ± 0.003, 95% range −0.004 to +0.008. `tools/simple.sh` now records for 300 s.

**The players,** each made by `tools/simple.sh` itself from a copy of the run as it stood at that update:

| Name | Training | After it | About, in core-hours |
|---|---:|---|---:|
| 2.4 hours | 9,600 updates | pruner and table | 2.4 |
| 5 hours, more training | 52,800 | pruner and table | 5 |
| 5 hours, every step | 28,800 | pruner and table, playouts and their fit | 5 |
| Whole, new settings | 105,600 | all, with the shorter fit and records | 9.6 |
| Whole, as first run | 105,600 | all | 13.3, stored |

- **No playouts at 2.4 hours,** as they and the steps they need would leave nothing to train with.
- **Races:** 340 pieces, blocks 16–31, 4,096 a side, once, luck out with taught seed 1 as the judge, against the stored races of the record network, Tetris-only 1 and the first player there. The record network wasn't chosen on these blocks. An error should be about 0.018.
- **Equal time:** a price for each from `tools/turns.py`, within 0.02 of the record network's time a move, all set before any score is seen.
- **To be read as a curve, with no pass or fail.** Two things are compared: the two 5-hour players, which says whether playouts are worth more than the training they replace, and the whole recipe's new settings against its old ones, to be called no worse on the pruner rule below: less than two errors behind, 95% range above −0.04.
- **Limits known now:** one seed and one copy of each. The whole player with new settings was played out with the old pruner. Its training is the same run, so this isn't a new seed.
- **Expected,** behind the record: 0.7 at 2.4 hours, 0.35 at 5 with either split, 0.18 for both whole players.

**Done 14:40 UTC.** Behind the record: 0.55 ± 0.02 at 2.4 core-hours, 0.33 ± 0.02 at 4.9 with more training, 0.27 ± 0.02 at 5.7 with playouts, 0.18 ± 0.02 whole with the new settings, 0.17 ± 0.02 as first run. New settings less old: −0.006 ± 0.017, low end −0.040, which just misses the rule. [Write-up](RECIPE.md#what-less-training-buys).

## Can the recipe's pruner step be cut, or dropped? (fixed 24 December, 06:14 UTC, before any of these pruners, tables or races)

In [the one-command recipe](RECIPE.md#the-whole-command-from-a-new-seed) this step takes 77 of 200 minutes, mostly a fit on one core, and its own pruner and table cost 0.030 ± 0.012 against borrowed ones. Requested by the coordinator. All on the finished player, `models/playouts/simple-20261224.bin`. Only its search changes.

**The players,** each at equal time:

| Name | Pruner | Table |
|---|---|---|
| base | the recipe's: 300 s of labels, a 50-minute fit, which was 38,511 steps | its own |
| fit-25 | the same labels, 19,250 steps | base's |
| fit-10 | the same labels, 7,700 steps | base's |
| labels-900 | 900 s of labels, 38,511 steps | base's |
| borrowed-table | base's | Tetris-only 1's |
| no-pruner | none: every reply is valued by the network itself, and only its best 1 or 2 are looked into further | its own, from records made the same way |

- **Steps, not minutes.** The fits now run for a set number of steps on four threads, about 3.5 times as fast as on one. Base's labels are the start of the 900 s files, as the seeds are the same.
- **1 or 2 for no-pruner** is chosen on blocks 248–255, 2,048 races each. Three would look at too few boards, and isn't tried.
- **Races:** 340 pieces, blocks 256–287, 8,192 a side, once, luck out with taught seed 1 as the judge, ± race luck, plain beside it. This network hasn't raced there, and no note names those blocks.
- **Equal time:** a price for each from `tools/turns.py` against the record network, within 0.02, as before. All are set before any score is seen, with no-pruner's two set before its choosing races.
- **A shorter fit is no worse** if it's less than two errors behind base and its 95% range stays above −0.04. The shortest that passes becomes the recipe's setting.
- **More labels help, or the table is what costs the 0.03,** if that player leads base by more than two errors. With an error of about 0.012, a real 0.03 would show about 7 times in 10, so a miss doesn't rule it out.
- **The pruner can go** if no-pruner is less than 0.05 behind base and its 95% range stays above −0.075. That would take a network, its labels and its fit out of the recipe.
- **Limits known now:** one network, and one fit of each kind. The playouts used base's pruner, for every player here. Whatever is chosen still has to be run whole, from a new seed.
- **Expected:** fit-25 and fit-10 level within 0.02, labels-900 level, borrowed-table ahead by 0.01 to 0.02, no-pruner 0.05 to 0.10 behind.

**Done 11:00 UTC:** fit-25 passes, +0.001 ± 0.012, and is now the recipe's setting. fit-10 fails, −0.060 ± 0.013. The pruner stays: without it, −0.094 ± 0.013. labels-900 +0.021 ± 0.012 and borrowed-table −0.001 ± 0.002, neither shown to help. [Write-up](RECIPE.md#a-shorter-pruner-step).

## The simplest recipe at 1,000 pieces (fixed 24 December, 09:20 UTC, before its prices and any race)

[One command](RECIPE.md#the-whole-command-from-a-new-seed) makes players 0.18 Tetrises a race behind the record at 340 pieces, from both seeds. Does it hold in longer races, with nothing trained for them? Asked by the coordinator.

- **Players:** both seeds' finished players, `simple-20261224` and `simple-20261225`, each with its own pruner and table, `PRUNE=99,.8`, up to three ahead. Against the [1,000-piece record player](RESULTS.md#1000-pieces-confirmed) at .0004 with `LATER_WORTH=44`.
- **No price on dying for the recipe's players.** That price needs a network's chance of surviving, and theirs was never trained (`SURVIVAL=0`). The record player got its from another network. So the same 340 record network without that price, stored at .0004, is given beside it. It shows how much of the gap is that price.
- **Price rule:** equal time by the clock. Each player's price of a look is set against the record player's time a move, both `SWIFT=1`, by 240 races on block 60 taking turns, until the ratio is within 0.02 of 1. Nothing else runs then, and no score is looked at.
- **Races:** 4,096 of 1,000 pieces each on development blocks 8–23, once, the same pieces for all. The record player's and its network's races there are stored. This build repeats 4 stored races of each exactly, with their luck. Those blocks were used to check the record player before its confirmation, which may flatter it a little.
- **Measure:** Tetrises a race, paired, luck out by taught seed 1, ± race luck. Expected error 0.08 a seed.
- **As close as at 340 pieces** would be 0.54 behind: 0.182 for every 340 pieces. **It holds** if the mean of both seeds is less than 0.80 behind with two errors added, and neither seed is over 1.00 behind. **It doesn't** if the mean is over 0.80 behind with two errors taken off. Between those, it's unclear and said so.
- **Beside it:** the seeds against each other, plain differences, Tetris rate, NES score, topping out, and dying with over 340 pieces left.
- **Expected:** 0.5 to 0.9 behind. They have no price on dying, and early deaths cost the record network without it about 0.1.

**Done, 24 December, 11:40 UTC: unclear by the rule, and only just.** The mean of both seeds is 0.661 ± 0.073 behind, so 0.807 with two errors added, where 0.80 was the most allowed. Neither seed is over 1.00 behind (0.602 and 0.720). Against the record's network without a price on dying it's 0.538 ± 0.078, as close as at 340 pieces ([results](RECIPE.md#the-same-players-at-1000-pieces)).

## The record candidate with its own pruner (fixed 23 December, 11:42 UTC, before its pruner was made and before any race)

The coordinator chose the candidate at 11:38 UTC: `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`. It's [level in races with `both-play15`](RESULTS.md#taught-by-both-the-searchs-opinion-and-playouts) and leaves less error on the test. This is Turbo2's test above, repeated for it.

- **Its own pruner and table:** [`tools/refit.sh`](tools/refit.sh) at its usual settings, with `FLAGS=-DTETRIS_ONLY=1`, up to three ahead. One is made, and it's raced whatever its held-out quality.
- **Against:** the same network with Tetris-only 1's pruner and table at .00028. Everything else is the record player's: `PRUNE=99,.8`, the same build. Its races on blocks 0–15 are stored; 16–31 are new.
- **Equal evaluations:** the new side's price gives as many network evaluations a move, to within 1.5%, over 128 races on block 60. The scores there aren't looked at.
- **Price, set at 13:10 UTC before any race:** .00033 with its own pruner gives 955 network evaluations a move, against 961 with the borrowed one at .00028. The pruner's files are `models/pruner/tetris-only-1-leaffit-then-playouts-1-medium.net` and `models/adaptive/tetris-only-1-leaffit-then-playouts-1-three-ahead.txt`.
- **Races:** 8,192 a side at 340 pieces, blocks 0–31, once, the same pieces for both. No partial results are read.
- **Test:** Tetrises a race, paired, luck out, judged by taught seed 1. Its own pruner helps if it leads by more than 2 standard errors; then the record attempt is played with it. Otherwise it's played with the borrowed one. Turbo2's result for `both-play15` is given beside it. If the two disagree, that is said.
- **Beside it:** plain difference, NES score, topping out, average luck, and time a move.
- **Expected:** +0.02 to +0.05.
- **The record attempt** isn't part of this. It needs its own plan and the coordinator's yes to unused blocks. Its main result is the paired, luck-out comparison with the current record player, with the unpaired score beside it.

**Done, 13:28 UTC: level,** +0.000 ± 0.012 with the luck out and −0.035 ± 0.037 plain ([results](RESULTS.md#the-record-candidate-with-its-own-pruner)). So the candidate keeps the borrowed pruner and table at .00028, in the record attempt and in the first look below.

## Second record attempt at 340 pieces (fixed 23 December, 13:28 UTC, before any race; approved by the coordinator at 13:28)

| | Candidate | Current record player |
|---|---|---|
| Network | `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` | `models/taught/tetris-only-1-24000-avg3000.bin` |
| Price | .00028 | .0002 |
| Pruner, `PRUNE=99,.8` | `models/pruner/tetris-only-1-24000-avg3000-medium.net` | the same |
| Table | `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt` | the same |

- **Races:** all 4,096 of blocks 100–115, once, by the candidate, built as the record player. The other side is the record player's stored races there, which were its confirmation.
- **Main test:** Tetrises a race, paired, luck out, judged by taught seed 1. It's the new best player if the lead is more than two standard errors. On blocks 0–15 the lead is 0.092 ± 0.018.
- **Beside it:** the plain difference and the unpaired score, each to about ± 0.05, so a lead this small may not show there, or may even turn round. If the paired test passes and the unpaired score turns round, both are said. Also Tetris rate, NES score, topping out, average luck, and network evaluations a move.
- **Nothing is chosen from these races,** and whatever they show is published.

**Done, 13:48 UTC: it passes,** +0.127 ± 0.018 with the luck out and +0.257 ± 0.056 plain ([results](RESULTS.md#a-second-record-in-tetrises)).

## What could get past +0.09? (written 23 December, 11:42 UTC: ideas only, nothing here is approved or running)

**Tried since:** ideas 1 and 3 in a first look, [no gain](RESULTS.md#repeating-the-step-from-the-best-player-no-gain). Idea 2, [no better](RESULTS.md#teaching-the-choice-not-the-gap-no-better). Also about twice the weights with the labels we have, [no gain](RESULTS.md#a-larger-network-with-the-same-labels-no-gain).

Nine networks taught by playouts, by the search's opinion or by both have been raced with search. Those with playouts lead Tetris-only 1 by 0.07 to 0.09 Tetrises, whatever error they left. Perfect choices over the next 30 pieces would be worth about 0.5. The gains below are guesses.

1. **Repeat the whole step from the new network.** All labels so far come from Tetris-only 1's races and end in its values. The new network reaches other boards, and its playouts end in better values. Both kinds of label would be made again by it, and the fit would start from it. Perhaps +0.03 to +0.08, if a second step gives up to as much as the first. It costs about 30 core-hours for 2,000 chunks of playouts. Cheap first look: 400 chunks, and the worth of the changed choices on new positions from its own races.
2. **Teach the choice, not the gap.** The fit spends its effort on every gap between rivals, while only a gap with the wrong sign costs anything. Weight each position by what a wrong choice there costs, or fit the chance of choosing each landing. This uses labels that exist, so it takes about 90 minutes to try. Perhaps +0.00 to +0.04.
3. **Label where the network and a deeper search disagree,** in place of any position with a rival within 75 points. Only about 7 to 9% of labelled positions change choice after the fit, so most labels teach nothing about choices. Perhaps twice the gain a label.
4. **Longer playouts.** Ten pieces and then the old network's value can't teach what that value gets wrong. Thirty pieces cost three times as much and are noisier. I'd try this on idea 1's test positions first, as a check on the labels.
5. **Judge fits by the worth of their changed choices** beside the error. For the candidate it was 0.80 ± 0.18 points a position. With a rival on 42% of moves that is about 0.09 Tetrises a race, as raced. It needs a larger test, since its errors are wide.

**My order:** 2, because it's nearly free; then the cheap look at 1; then 3 as part of 1.

## Teach the choice, not the gap (fixed 23 December, 12:45 UTC, before any full-size fit)

The first of the ideas in [What could get past +0.09?](#what-could-get-past-009-written-23-december-1142-utc-ideas-only-nothing-here-is-approved-or-running) to be tried. Turbo3 wrote the loss (`CHOICE` in [`fitted/searchfit.c`](fitted/searchfit.c)) and made the files. The search's values of the rival landings go through a softmax `HEAT` points wide, and the loss is what that soft choice gives up against the playouts. So a gap counts by what a wrong choice there costs. `SQUARES` weighs the old loss.

- **Only the loss differs** from the candidate, `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`: the same start (`tetris-only-1-leaffit-1.bin`), the same 781,118 positions, 21,303 steps, `RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1`, seed 1.
- **First four fits:**

| | SQUARES | CHOICE | HEAT |
|---|---:|---:|---:|
| both | 1 | 8 | 20 |
| mostly choice | 1 | 32 | 20 |
| choice alone | 0 | 8 | 20 |
| both, softer | 1 | 16 | 50 |

- **Changed at 12:54 UTC, on the fits' own progress lines and before any was scored:** these four were stopped after 1,775 of 21,303 steps. All were stretching the gaps, to between 1.6 and 2.7 times what the playouts say. That's in the loss: once the order is right, a soft choice still improves by moving the landings further apart. They'd also have run into a time limit. In their place, a loss that aims at the true gaps but lets close calls count for more (`NEAR=H`: a gap's weight is exp(−(gap/H)²/2), by the starting network's search, averaging 1), at **H = 10, 20 and 40 points**. "Both" (1, 8, 20) runs again beside them. The reason to expect something: Turbo3 finds that 82% of the candidate's gain comes from the third of positions where the best two landings are under 20 points apart. That was seen on the check positions used here to choose, so only the test and races count.
- **Choosing:** on 15,367 positions used before, by what the changed choices are worth over Tetris-only 1's, less the same for the mean of the candidate's two seeds (+0.93 and +1.00, ± 0.12 each). Error beside it. The settings may be changed once more after these, and after Turbo8's study of what changed choices are worth. Every fit is reported.
- **Done, 13:53 UTC: none is ahead,** so nothing was tested or raced ([results](RESULTS.md#teaching-the-choice-not-the-gap-no-better)). The stretching seen early on had mostly gone by the end (slopes 0.91 for "both" and 1.00 to 1.05 for the others), so much of it was the learning rate and not the loss.
- **If none is ahead** by more than one standard error of the paired difference, nothing is raced, and that's the answer. A best of four or more flatters itself, so being ahead here is only a reason to go on.
- **Then a second seed** of the settings chosen, and **one test** of seed 1 on new positions, seeds 43001 to 43032, made as the others were.
- **Then races:** both seeds, 4,096 each on blocks 0–15, against the candidate, with Tetris-only 1's pruner and table, at the price that gives as many network evaluations a move as the candidate at .00028, to within 1.5%, on block 60. Tetrises a race, paired, luck out, judged by taught seed 1. It's better if the mean of the two leads the mean of the candidate's two by more than 2 standard errors. Expected error: about 0.014, so a gain under about 0.03 won't show.

## Does repeating the step from the new network gain again? A first look (fixed 23 December, 12:43 UTC, before any of its labels)

**Done, read once at 17:18 UTC: none passes, so the idea is closed at this size.** Over C after 30 pieces: as before −0.010 ± 0.007 Tetrises a race, close −0.011 ± 0.008, disagreement −0.043 ± 0.008 ([results](RESULTS.md#repeating-the-step-from-the-best-player-no-gain)).

Idea 2 [above](#what-could-get-past-009-written-23-december-1142-utc-ideas-only-nothing-here-is-approved-or-running), with idea 3 in a cheaper form, as the coordinator approved at 11:41 UTC. The record candidate (`models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`), called C, makes new playout labels from its own races and is taught by them. Turbo1 has idea 1.

**Why close positions.** On 15,367 positions already used, 82% of what C's changed choices gain comes from the third where Tetris-only 1 puts the best two landings under 20 points apart. Looking for positions where a much deeper search disagrees was tried first: it costs about 0.5 s a position, ten times a label, so it's dropped. Keeping only close positions, from every move in place of every fourth, should give about three times as many close positions an hour.

- **Two kinds of label,** both by C with the settings of [`tools/playout_labels.sh`](tools/playout_labels.sh), 5.5 core-hours each: *as before* (`GAP=75 STEP=4`, seeds 44001 on) and *close* (`GAP=20 STEP=1`, seeds 45001 on). 6 playouts a landing, 10 pieces. Turbo11 and Turbo3 each make half of both kinds, so a faster machine favours neither ([`tools/again_labels.sh`](tools/again_labels.sh)).
- **A third kind, added at 13:56 UTC by Turbo8, before any of its labels and before any fit of the other two: *disagreement*.** Positions from C's own races where another network with search chooses another landing: `both-play15`, the two four-times networks, or Tetris-only 1, each at the price it raced at. [What changed choices are worth](RESULTS.md#where-less-error-goes-move-by-move) is why: 40 to 45% of them were for the worse. A deeper search was too dear for finding such positions; networks we have cost 0.17 core-seconds a position.
  - **Settings from a pilot** of 40 races, seed 46901, used for nothing else: 17 positions a race. A rival's true gap to C's choice spreads by about 66 points, and one playout of 10 pieces by about 220, so 16 playouts a landing buy the most for the time. Only the landings chosen are played on, at most four. C's second seed is left out, as it differs on only 3 moves a race.
  - **Same time:** as many core-seconds as this machine needs for the number of *as before* chunks the other two make (46 s each, the mean of four timed side by side before the labels). Finding the positions counts. Chunks are used in order of seed, 47001 on, until that's spent. Perhaps 35,000 positions, so 5,500 steps go over them about 10 times. Nothing else is mixed in. [`tools/disagree_labels.sh`](tools/disagree_labels.sh)
  - **Number of chunks, set at 15:24 UTC, before any fit: 94** (seeds 47001 to 47094), 31,829 positions, against 244 chunks of *as before*. This differs from the line above. The machine slowed by up to 1.8 times while the labels were made, so 46 s no longer described it, and that budget would have bought 75 chunks. Both kinds were timed again in the same ten minutes: 186.1 ± 5.9 core-seconds a chunk (6) against 72.4 ± 3.7 (12), 2.57 times as much. That's also the ratio of the first timings (118.7 and 46.2). 244 / 2.57 = 94.9. The change favours this kind, so it's said here. [Times](results/again-label-times.csv)
  - **Same fits, test and rule,** but with three kinds a pass needs 2.5 standard errors, for all three (agreed with Turbo3). All results are read together, once every fit's test is done. **Expected:** +0.03.
  - **Its own weak point:** it labels no position where all of them agree and are wrong, and a fit could spoil choices there without its labels showing it. The test would.
- **Fits:** each from C, with search values and leaves made by C. `RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10`, 5,500 steps for both, seeds 1 and 2.
- **Test:** what each fit gains over C, move by move, with [`src/changes.c`](src/changes.c): 1,500 races of the fit's own, seed 46001, the same pieces for all. Every move where the two choose differently, with the races' search, is played on 16 times by C for 30 pieces. The result for a kind is the mean of its two seeds. Moves are chosen with C's own pruner and table if they win [their races](#the-record-candidate-with-its-own-pruner-fixed-23-december-1142-utc-before-its-pruner-was-made-and-before-any-race), otherwise with the borrowed ones; the same for C and the fits, all at one price. Labels are made with the borrowed pruner either way (settled 13:25 UTC).
- **Scripts:** [`tools/again_fit.sh`](tools/again_fit.sh), [`tools/again_test.sh`](tools/again_test.sh) and [`tools/again_read.py`](tools/again_read.py), which prints nothing until every fit's test is complete.
- **Rule:** the full step (about 2,000 chunks) is proposed to the coordinator if the better kind gains at least 0.02 Tetrises a race after 30 pieces and more than 2.5 standard errors (two before the third kind was added). It's then made by the kind that gained most, if that kind leads the others by more than two standard errors. Without such a lead, it uses the passing kind that gains more after both 10 and 30 pieces than every other, or else the coordinator chooses. If neither kind passes, the idea is closed at this size.
- **Changed at 13:54 UTC, before any fit or score:** Turbo8 adds a third kind, moves where networks disagree, with the same computing time, fits and test. With three chances, a kind now needs 2.5 standard errors above 0 in place of 2. All kinds are read together, once every test is finished. The test's choices use Tetris-only 1's pruner and table at .00028, for C and every fit.
- **Weak points:** the kinds are several chances. The player that plays on is C itself, so a gain only the fit can see is missed. This is a fifth of the labels C had, so a small gain here doesn't show what a full step gives.
- **Expected:** +0.02 for labels as before, +0.03 for close ones.

### How the *disagreement* labels were made (Turbo8, 17:03 UTC, before any test was read)

- **Finding positions:** the best network played 1,880 races. At each move four others chose as well, on the same board: `both-play15`, the two four-times networks and Tetris-only 1. A position was kept where at least one chose another landing. That gave 31,829 positions, 17 a race: 28,989 with one rival landing, 2,372 with two and 468 with three.
- **Labels:** each landing was played on 16 times for 10 pieces, luck out, with the same pieces for every landing of a position.
- **What they say** (read after the fits, before any test was read): the rivals' landings are worse than the best network's own by 7.0 ± 0.5 points on average, though 44% measure better. The true gaps spread by about 53 points, and the noise left after 16 playouts is 66. So single labels are weak: picking the best landing by half the playouts and judging it by the other half gains only 1.1 ± 0.3 points a position, about 0.015 Tetrises a race (1,200 points each). With the gaps known exactly it would be about 18 points a rival, perhaps 0.28 a race. A fit does better than the picks only as far as it finds what many positions share. [`tools/disagree_worth.py`](tools/disagree_worth.py)
- **94 chunks, not 75:** the three kinds should cost equal computing time. The budget written beforehand, 46 core-seconds for each of the 244 *as before* chunks, would have bought 75 chunks of 20 races. But the machine slowed by up to 1.8 times while they were made. Timed again in the same ten minutes, one *disagreement* chunk took 2.57 times as long as one *as before* chunk, the same ratio as in the first timings, and 244 / 2.57 = 94.9. So 94 were used. It was settled before any fit, and Turbo3 agreed before any test was read. It favours this kind. [Times](results/again-label-times.csv)

## Does a larger network hold more of the same labels? (fixed 23 December, 17:34 UTC, before any fit but a 20-step trial of the scripts)

**Done, 24 December: neither larger shape passes, nor the control.** [Results](RESULTS.md#a-larger-network-with-the-same-labels-no-gain). More weights don't unlock these labels in this kind of fit, in either direction tried.

[Repeating the step from the best player gained nothing](RESULTS.md#repeating-the-step-from-the-best-player-no-gain). Is that because its 51,898 weights are full? The coordinator asked for a wider copy, taught from labels we already have.

- **The wider network:** the best player's network, C (`models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`), widened by [`tools/widen.py`](tools/widen.py) from 24/16/64 (row features, column features, hidden units) to **48/32/64, 98,274 weights**. The new units change nothing at first: on 41 races it made every choice as C does.
- **Why that shape:** timed on block 60 as such copies, 192 races each, taking turns on every core, it takes **1.10 ± 0.08** times C's time a move. 36/24/96 (109,230 weights) takes 1.33 ± 0.09. The search keeps row and column sums between moves, so wider ones cost little and more hidden units cost a lot.
- **Labels:** all 781,118 old positions with playouts, and the 192,942 *as before* and *close* ones C made, 974,060 in all, in one mix. Search values and leaves are remade by C for every arm, since the wider copy starts out the same.
- **Left out, for both arms:** the *disagreement* labels, because their fits were clearly worse than C, and the search's-opinion labels. Those are corrections to Tetris-only 1's values on its own leaves, so they'd be wrong for C, which has already been taught by them.
- **Fits:** each arm from its own start with [`fitted/searchfit.c`](fitted/searchfit.c), `RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10`, 26,560 steps (3,000 for each 110,000 positions, as before), seeds 1 and 2. The widened start is drawn with the fit's seed. **Control:** C at its own size, same mix, same fit, same seeds. No other setting is tried.
- **Held out, first look:** the error left on 15,367 positions with a rival (64 playouts a landing, seeds 20001–41032) that no fit was trained on, against C, by [`tools/playfits.py`](tools/playfits.py). Does the wider one hold more of what the playouts say than the control? It decides nothing: error stopped predicting Tetrises. Those positions come from Tetris-only 1's races.
- **Test:** as [above](#does-repeating-the-step-from-the-new-network-gain-again-a-first-look-fixed-23-december-1243-utc-before-any-of-its-labels): the gain over C, move by move, in 1,500 of the fit's own races, now seed 46002. C plays on. Same pruner, table and price, .00028, for all.
- **What the time costs:** three times the time buys about 0.12 Tetrises, or 0.11 for each unit of its logarithm. So 1.10 times costs 0.010, and 1.2, the top of its error, 0.02.
- **Rule: race it at equal time by the clock** if the mean of its two seeds gains at least 0.02 after 30 pieces and more than 2.5 standard errors, and leads the control by more than two standard errors. The race gets its own plan first.
- **If the control passes too, and the wider one doesn't lead it,** the gain came from the mix, and the control is what's raced. **If neither passes,** more weights don't unlock these labels in this kind of fit.
- All four tests are read together, once all are complete. Reading: `tools/again_read.py`, whose kinds are here `wide` and `same`.
- **Script:** [`tools/wide.sh`](tools/wide.sh).
- **Weak points:** C plays on and values the end, so the test leans towards C and against both arms. The new units have only this one fit to learn in. A shape with more hidden units might do better; it isn't tried here.
- **Expected:** +0.01 for the wider one, 0.00 for the control. The guess is that it holds more and wins little.

### The same test with more hidden units: 36/24/96 (fixed 23 December, 18:10 UTC, before any fit)

The test above widens the features and keeps 64 hidden units. Hidden units may be what matters. Requested by the coordinator, at Turbo3's suggestion.

- **Network:** the best player's network, C, widened by [`tools/widen.py`](tools/widen.py) to 36/24/96, 109,230 weights. On 8 races it made all 2,720 choices as C does, from both starts.
- **All as above:** the same labels in the same mix, the same fit and steps, seeds 1 and 2, the start drawn with the fit's seed, the same held-out positions and the same 1,500 test races, seed 46002. No other setting is tried.
- **Control:** the one above, C at its own size. It isn't run again.
- **What the time costs:** this shape takes 1.33 ± 0.09 times C's time a move. By 0.11 Tetrises for each unit of the logarithm that costs 0.031, and 0.040 at the top of its error, 1.44 times.
- **Rule: race it at equal time by the clock** if the mean of its two seeds gains at least **0.04** after 30 pieces and more than 2.5 standard errors, and leads the control by more than two standard errors. The race gets its own plan first.
- **If both shapes pass,** the one with the larger gain after its cost (0.010 for 48/32/64, 0.031 for this one) is raced first. **If neither shape nor the control passes,** more weights don't unlock these labels in this kind of fit, in either direction tried.
- **Read once,** together with the four tests above, when all six are complete.
- **Weak points:** those above, and two shapes are two chances to pass. The 2.5 standard errors, in place of 2, stand for both.
- **Expected:** +0.01, and no race.
- **Script:** [`tools/hidden.sh`](tools/hidden.sh). The kind is called `hidden`.

## Does the playout step help a small network? (fixed 24 December, 00:12 UTC, before any fit but a 400-step timing trial)

The playouts made the large network better once and then no more. The best 13,342-weight player, [`xs2-tetris-4-20000.bin`](results/size/xs2-tetris-4-20000.bin), is [the better one from 20 to 60 µs a move](RESULTS.md#the-best-small-copy-with-search-against-the-record-network) and has never had it. It misjudges more, so it may have more to gain, or no room for it. Asked for by the coordinator.

- **How far off it is.** At 40 µs it looks one piece ahead, on about four moves in five, and almost never two. So what it sees one piece ahead is what counts. On the 15,367 held-out positions with a rival (64 playouts a landing) its error variance there is 1,228 points squared. The best player's network, C, has 1,082 one ahead and 715 two ahead.
- **Labels:** the 974,060 positions of [the larger-network test](#does-a-larger-network-hold-more-of-the-same-labels-fixed-23-december-1734-utc-before-any-fit-but-a-20-step-trial-of-the-scripts). Search values and leaves are remade by the small network with its own pruner and table.
- **Two ways to teach:** through one piece of search, 7 boards a landing, as it plays, or through two, 49 boards, as before. `DEEPER` in [`leaves.c`](src/leaves.c) and [`revalue.c`](src/revalue.c), `LEAVES` in [`searchfit.c`](fitted/searchfit.c).
- **Only the gaps are taught, not the level** (`FREE=0`, where the earlier fits had 1). The playouts are by a stronger player, so the small network's values lie about 360 points below them, ten times a usual gap. Otherwise as before: `SQUARES=1 HOLD=.01 LEVEL=.1 MARK=10`.
- **First look, held out, seed 1:** one ahead and two ahead, each at `RATE` 3e-4 and 1e-3, 26,560 steps, and one ahead also at 106,240 steps. Six fits, no others. The one whose error one piece ahead falls most is used. **If its fall is less than two errors above nothing, it stops here.**
- **Then, new seeds 2 and 3 of that setting,** and as **control** the same two seeds of the same fit without the playouts: each landing's target is C's own two-ahead value. That shows whether any gain comes from the playouts or from hearing a stronger network.
- **Race with search at about 40 µs:** 8,192 races a player on blocks 0–31, once, the same pieces for all, luck out by taught seed 1. The start and the four fits at price .25, and C at price 1 with Tetris-only 1's pruner and table. Those two settings took [the same time](#the-best-small-copy-with-search-on-fresh-races-fixed-23-december-0908-utc-before-any-scored-race), 1.004 ± 0.017. The small ones keep the start's pruner and table. Evaluations a move are given beside, and if a fit makes over 5% more than the start its price is set again on block 60 before the race.
- **Rule: the step helps a small network** if the mean of its two seeds leads the start by at least 0.05 Tetrises and more than 2.5 standard errors. **The playouts get the credit** if that mean also leads the control's by more than two.
- **If it helps,** a pilot of labels on its own positions comes next, with its own plan. If the control gains and the playouts add nothing, copying the stronger search is the thing to do more of.
- **Beside it:** each seed, plain differences, the lead over C, Tetris rate, NES score, topping out, average luck.
- **Weak points:** the positions come from the large networks' races, and the playouts are by the large network, so they say what a landing is worth to a better player than this one. The start was picked as the best of four partly on these races, which flatters it, not the fits. The held-out set picks among six, which flatters its fall a little; the races don't depend on that. If it helps, a claim that it's the best small player still needs fresh races.
- **Expected:** the error falls by about 10%, and +0.1 Tetrises, for the control about as much.
- **First look, 00:50 UTC: go on.** All six fits cut the error one piece ahead, by 4.0 to 6.5%. The best, 6.5 ± 1.0%, is one ahead at 1e-3 for 106,240 steps, so that setting is used.
- **Prices set again, 01:18 UTC, before any scored race.** At .25 the taught fits make 31.4 evaluations a move on block 60 and the start 29.9, just past the 5%. At **.31** they make 29.8 to 30.0, with as many looks as the start. The controls were within 5%, but are set too, at **.30**, so that all are level.
- **Done, 01:35 UTC: it helps, but not because of the playouts** ([results](RESULTS.md#teaching-the-small-network-a-stronger-search-helps-twice-as-much-as-playouts)). +0.113 ± 0.015 from the playouts and +0.218 ± 0.015 from the large network's search values.

## What should a small network be taught from a large one's search? (fixed 24 December, 01:40 UTC, before any of its labels)

[The large network's search taught the small one twice as much as playouts did](RESULTS.md#teaching-the-small-network-a-stronger-search-helps-twice-as-much-as-playouts). Such labels need no playouts, so they're cheap. Which positions, how many, and how deep a search? Agreed with the coordinator.

- **As before in everything else:** the start, [`xs2-tetris-4-20000.bin`](results/size/xs2-tetris-4-20000.bin); fits through one piece of search, `RATE=1e-3 FREE=0`, 106,240 steps, seeds 2 and 3; the best player's network C as teacher, only the gaps taught.

| Kind | Positions | Teacher looks |
|---|---|---|
| `said` (done) | 974,060, from the large networks' races | two ahead |
| `own` | 974,060 from the small network's own races | two ahead |
| `more` | 4,870,300 from its own races, the first fifth being `own`'s | two ahead |
| `deep` | those of `said` | three ahead |

- **Its own positions:** the start plays at .25, as at 40 µs. Every fourth move, its choice and up to three rivals it values within 75 points one piece ahead, among its ten best without search ([`ownmoves.c`](src/ownmoves.c)). In a trial 3% of moves had more rivals than that. Race seeds 60001–60488, unused before. The same limits as `said`'s positions, but by its own judgement, not the large network's.
- **Same steps for all,** so `more` sees each position 1.4 times and `own` 7 times. It asks whether new positions beat repeating old ones at equal training time.
- **Three ahead** is a full search with three replies, the values the record player's search gives a landing it looks at three deep, for every labelled landing.
- **Prices:** for each fit the price from .25 to .38 whose evaluations a move on block 60 are nearest the start's at .25. No score is kept.
- **Race:** 8,192 a player on blocks 0–31, once, luck out by taught seed 1, all read together. The start, C and `said` keep the races they have; those are deterministic.
- **Rule, on the mean of two seeds:** one kind beats another by at least 0.04 Tetrises and more than 2.5 standard errors. Three questions: `own` against `said` (own positions), `more` against `own` (more of them), `deep` against `said` (a deeper teacher). Nothing else is a test.
- **Then:** if any kind beats `said`, the best seed of the kind with the highest mean goes to fresh races for the best small player. The coordinator names the blocks. What won separately may be combined later, under its own plan.
- **The size line, at the end:** the best small network against C at about 40 µs and about 0.2 ms a move, with the settings Turbo1 uses for the record network's curve. It describes; it isn't a test.
- **Weak points:** two seeds show little of the spread between fits. The pruner and table stay the start's. All race on development blocks.
- **Expected:** `own` +0.05 over `said`, `more` +0.05 over `own`, `deep` +0.02.
- **Done, 04:52 UTC** ([results](RESULTS.md#what-to-teach-a-small-network-from-a-large-ones-search-its-own-positions)). `own` beats `said` by 0.0402 ± 0.0131, a narrow pass. `more` against `own`, +0.013 ± 0.012, and `deep` against `said`, −0.012 ± 0.012, don't pass. `more` has the highest mean, so its seed 2 goes to fresh races.

## The best small network on fresh races (fixed 24 December, 04:57 UTC, before any of its races)

[`more` seed 2](RESULTS.md#what-to-teach-a-small-network-from-a-large-ones-search-its-own-positions) is the best of six on development races. Does its lead hold on others?

- **Players:** `results/small-step/more-2.bin` at price .27, the best small network until now, `results/size/xs2-tetris-4-20000.bin`, at .25, and `results/small-step/said-2.bin` at .30. Build, pruner and table as in those races.
- **Races:** 340 pieces, blocks 32–59, 7,168 a player, the same pieces for all, once. Named by the coordinator. No plan, result or stored race shows any of the three on them, and labels come from other seeds. The only stored use is a timing of five other networks on blocks 40–41.
- **Test:** `more-2` leads `xs2-tetris-4` by more than 2.5 standard errors, luck out by taught seed 1. **The figure found here is the one to quote.**
- **Beside it:** `more-2` against `said-2`, the plain difference, Tetris rate, NES score, topping out, average luck and evaluations a move, and the time a move on the ordinary and the 16-bit build.
- **Script:** [`tools/small_fresh.sh`](tools/small_fresh.sh), read by [`tools/small_fresh.py`](tools/small_fresh.py) once all are in.
- **Done, 05:13 UTC: confirmed,** +0.272 ± 0.018 ([results](RESULTS.md#the-best-small-network-on-fresh-races)).

## How many Tetrises are left to win by judging moves better? (fixed 23 December, 17:43 UTC, before any of its test races)

The best 340 player, but at each close call it plays its best landings out while it plays, and takes the one that does best. No network is taught anything. Requested by the coordinator. [The earlier studies](RESULTS.md#how-much-is-left-to-gain-at-340-pieces) of an older player changed one move at a time and never raced such a player.

- **Player:** the best network, its races' pruner, table and price (.00028). Its choice and up to three rivals within 35 points of it, two pieces ahead, are played on by the label player (two ahead, price .01) for 10 pieces, luck out, the same pieces for all. The race's own coming pieces are never used. [`src/playrace.c`](src/playrace.c)
- **What decides:** the playouts' mean and the search's own gap, weighted by how far each is usually off: 27 points for the search, 195 for one playout. Both come from 445 chunks of the *as before* and *close* labels ([`tools/label_gaps.py`](tools/label_gaps.py)). After each 16 playouts a landing more than 2 errors behind is dropped. None of these settings gets tuned.
- **Two settings:** at most 64 playouts a landing, and at most 256. In a pilot on block 60 they made about 12,000 and 37,000 playouts a race, on about 85 close moves, and changed about 15 and 19 choices.
- **Races:** blocks 0–1, 512 races each, against the best player's ordinary races already there. Luck out by taught seed 1, plain and NES score beside it. Error expected about 0.05. With playouts off, the program repeats the ordinary races exactly, luck included.
- **What it decides, by the better of the two settings, luck out.** 0.3 or more: better judgement is worth having, and the trouble is that the network can't hold it, so a larger network or another way of teaching is worth planning. 0.15 or less: this kind of player is close to its best, and what's left is speed. Between: no clear answer, and more races on blocks 2–3 are proposed to the coordinator. "Still rising" needs the thorough setting ahead of the cheap one by two standard errors. The two settings are two chances, and that raises the better one by about 0.02.
- **Limits:** the player that plays on is weaker than the one it helps, looks 10 pieces ahead and then trusts the same network. So this is what this judge finds, a lower limit on perfect choices. For comparison, three times the search time buys about 0.12.
- **Cost:** about 55 and 155 core-seconds a race, 30 core-hours in all. [`tools/playrace.sh`](tools/playrace.sh), 4 races a file, resumable; [`tools/playrace.py`](tools/playrace.py) prints nothing until a setting's races are all there.
- **Expected:** +0.2 and +0.3. The labels' gaps and errors would give up to 0.44 and 0.57, but they come from a cheaper player's races, and rivals were added up as if independent.

**Done, read at 21:01 UTC (the cheap setting at 20:35): no clear answer.** Luck out, +0.117 ± 0.051 with 64 playouts a landing and +0.230 ± 0.055 with 256, which is ahead of 64 by 0.114 ± 0.053 ([results](RESULTS.md#playing-close-calls-out-while-it-plays)). As the rule says, more races on blocks 2–3 are proposed to the coordinator. The coordinator decided against them, as 0.2 or 0.3 wouldn't change the next step, and asked the question below.

### Can a network learn what the playouts know? (fixed 23 December, 21:05 UTC, before any of its fits)

Is it labels or size that keeps a network from learning the quarter of a Tetris above? Requested by the coordinator. No races.

- **The played-out calls above weren't kept.** The program wrote each race's totals, not each landing's playouts. The same seeds would make them again, for 11 core-hours at 64 playouts or 24 at 256. That's put to the coordinator, not started. The labels here are ones we already have.
- **Labels:** the 781,118 positions with playouts from Tetris-only 1's races, 6 playouts a landing. An eighth, a quarter, a half and all of them, nested, in whole chunks, so split by race.
- **Start:** `models/leaves/tetris-only-1-leaffit-1.bin`, the network the best player's was made from, which had seen no playouts. Starting from the best player's own network would hide the curve, as it has seen them all.
- **Two sizes:** the record's, 51,898 weights, and Turbo3's 48/32/64, 98,274, the same start widened by [`tools/widen.py`](tools/widen.py). Turbo3's own wide fits start from the best player's network and are read in its test above. They're put beside these once it has read them.
- **Fits:** the best player's recipe, `RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10`, with 21,303 steps for all labels and in proportion for fewer. Seeds 1 and 2. At the record's size, all labels are the best player's network and its second seed, already there. So 14 new fits.
- **Held out:** 15,367 positions with a rival from 1,325 other races, 64 playouts a landing. Every network's search chooses again there, and the playouts say what the changed choices are worth, in Tetrises a race at 142.8 such positions a race. The choices never saw these playouts, so their noise adds error but no bias.
- **100% is a perfect learner,** who knows every landing's true mean. Choosing by half the playouts and valuing by the other half can be measured. A model of the search's errors says how many times more a perfect learner gets: 2.3. From the best player's network that is 0.44 ± 0.04 Tetrises a race, worked out before this plan and without any new fit. The playing player above got 0.23 of it, with rivals only within 35 points. [`tools/learnable.py`](tools/learnable.py)
- **More labels would help** if all labels beat half of them, at the record's size, by more than two standard errors, or if the mean step from each doubling does over the last two. How many it would take is then read off a line through share against the logarithm of the labels: a guess, given with its range and not past 16 times. It's worth proposing if a doubling brings 0.03 Tetrises a race or more. A doubling costs about 20 core-hours.
- **Size is what's missing** if the larger network, given all labels, captures more than the record's size by over two standard errors and at least 0.03.
- **Neither:** then these close calls hold little that this kind of network learns from this kind of label.
- **What the calls have in common:** on the same held-out positions, what the playouts gain over the best player's network, by piece, height, holes, pieces left, the search's gap, and what the landings do. This is looking around, with many groups, so only large differences are named.
- **Weak points:** the held-out positions come from Tetris-only 1's races, and the best player's network was compared with others on some of them, which flatters it slightly. Labels end 10 pieces on, in the old network's values. Fewer labels also means fewer steps.
- **Cost:** about 8 core-hours, two to three hours on four cores. [`tools/learn.sh`](tools/learn.sh)
- **Expected:** the record's size captures about 20% with all labels and gains 2 or 3 points a doubling. The larger one adds 2 points.
- **Done, 24 December, 01:24 UTC:** all the labels capture 0.060 ± 0.012 Tetrises a race, 16% of a perfect learner's gain over the start. More labels help by the rule, but a doubling brings 0.014 ± 0.004, under the 0.03 needed to propose any. The larger network adds 0.000 ± 0.005 ([results](RESULTS.md#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly)). **Corrected:** the 0.44 above, given as over the best player's network, was over Tetris-only 1's. Over the best player's it's 0.31 ± 0.04. No rule used it.

### Is it what the network can see? (fixed 24 December, 01:35 UTC, before any of its fits but tests of up to 200 steps)

[Neither more labels nor more weights gets far](RESULTS.md#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly). Both sizes read the board the same way, by 4×3 windows summed along each row and each column. Can another way of reading it learn more from the same labels? Requested by the coordinator. No new labels, no races.

- **Not settled before.** An extra 3×3 filter was [level from random weights](RESULTS.md#an-extra-convolution-from-random-weights), and sums by column were tried only on a much smaller shape. Neither was judged by what playouts know.
- **Three readings, one at a time** ([`src/sees.h`](src/sees.h), [`src/deep.h`](src/deep.h)):

| Name | What's added | Weights | A fitting step |
|---|---|---:|---:|
| holes | 88 hand-made numbers: for each column its height, holes, the cells over the highest one, what's missing in those rows, how many of them only need the right column, and how deep it is; and totals. 64 units on them | 61,690 | 1.25 times |
| cells | all 200 cells as they are, into 64 units, so cells far apart can meet | 68,922 | 1.3 times |
| patterns | a 3×3 filter over the 4×3 filters, so patterns of 6×5 | 54,218 | 6 times |

- **Start:** `tetris-only-1-leaffit-1` with the new weights put in so that it plays the same. Then all 781,118 labels, the best player's recipe and 21,303 steps, seeds 1 and 2.
- **Control:** the same start, labels and steps without the addition, which is the best player's network and its second seed, +0.060 ± 0.012. The larger network above, +0.060, stands for more weights without a new reading.
- **A guard against slow learning:** holes and cells are fitted again with ten times the learning rate on the new weights only. That makes five tests.
- **Judged** on the same 15,367 held-out positions, Tetrises a race, seeds averaged, less the control on the same positions. Also on the 1,359 with two or more holes, where a perfect learner gains 0.101 and the control 0.008 ± 0.006.
- **It helps** if it beats the control by more than 2.6 standard errors, for five tests, with both seeds above both of the control's. **It's worth pricing** if that lead is also at least 0.03. Then its strength at equal time a move is worked out with the fast build, and one race is proposed. A clear lead under 0.03 is published and goes no further.
- **On boards with holes** the same comparison is shown, but it decides nothing, as few positions give wide errors.
- **If nothing helps,** the next step is a price for labels only on boards with holes.
- **Weak points:** the control's network was compared with others on these positions, which favours it slightly. The boards that values come from were found by the start's search. Added to a trained network, a new reading may learn less than one trained in from the beginning.
- **Expected:** holes +0.01, cells +0.005, patterns +0.01 over the control, so none worth pricing.
- **Cost:** about 20 core-hours on four cores, 13 of them for patterns. Each is read once its two seeds are done. [`tools/sees.sh`](tools/sees.sh)
- **Changed at 01:36 UTC, before any result, at the coordinator's request:** patterns waits until holes, cells and their faster versions are read. It runs only if one of those helps by the rule above, and is dropped otherwise. The rule stays at 2.6 standard errors, as for five tests.
- **Done, 24 December, 03:57 UTC: nothing helps.** Less the control: holes −0.004 ± 0.006, cells −0.008 ± 0.005, and with the faster rate 0.000 ± 0.006 and −0.009 ± 0.005 ([results](RESULTS.md#other-ways-of-reading-the-board-learn-no-more-from-the-playouts)). Patterns is dropped, and the price of labels only on boards with holes goes to the coordinator.

### Do boards with holes learn more if they count for more? (fixed 24 December, 04:00 UTC, before its fits)

Boards with two or more holes hold 28% of what a perfect learner would gain over the start, and 42 ± 7% of what it would gain over the best player's network, but are under a tenth of the labels. Labels made only there would cost about 12 core-hours for eight times as many. This asks first, with the labels we have, whether more attention there teaches more. Agreed with the coordinator. No new labels, no races.

- **Fit:** the best player's start, 781,118 labels, recipe and 21,303 steps. Positions with two or more holes count 8 times as much as the others, and the weights average 1. Seeds 1 and 2. The control is the best player's network and its second seed. [`tools/holed.sh`](tools/holed.sh)
- **Judged** on the same held-out positions, seeds averaged, less the control: 1,359 with two or more holes, and all 15,367.
- **It clearly rises** if, on boards with holes, the gain beats the control's 0.008 by at least 0.01 Tetrises a race and by more than two standard errors, with both seeds above both of the control's.
- **It costs nothing elsewhere** if, over all positions, the gain isn't below the control's 0.060, and the error left in the search's gaps isn't above the control's 714 by more than two standard errors.
- **Both are needed.** Then the 12 core-hours of labels are worth discussing. Otherwise the subject is closed.
- **Reasons to doubt it:** [weighting holes 3 times](RESULTS.md#teaching-the-network-the-searchs-own-opinion) didn't help another kind of label, and training more on difficult positions was level to worse in self-play.
- **Weak points:** counting labels more isn't having more of them, as the same noise is learned harder. So a no here says less about new labels than a yes would.
- **Expected:** +0.002 on boards with holes, and slightly worse over all.
- **Cost:** under 2 core-hours.
- **Done, 24 December, 05:00 UTC: no, and closed.** Less the control: −0.007 ± 0.004 on boards with holes and −0.042 ± 0.008 over all positions, with 8.9 ± 0.7% more error left ([results](RESULTS.md#counting-boards-with-holes-for-more-worse-everywhere)).

### Is the rest learnable? (fixed 24 December, 05:04 UTC, before any of its shares were seen)

Networks keep about a sixth of what playouts know, whatever their size, inputs or number of labels, and 0.31 Tetrises a race is left over the best player's network. Is that real but tied to the player that plays on, real but so jagged that no network could hold it, or learnable? Noise is ruled out already: choices are made on one half of the playouts and valued on the other, which has other deals. Agreed with the coordinator. No fits, no races.

- **Positions:** 2,000 of the held-out ones, drawn at random from those with at least 20 pieces left where the changes below are possible, the same for all five sets. Every landing already has 64 playouts of 10 pieces by Tetris-only 1. Each set plays the same landings out 64 times more on new deals, with the same settings:

| Set | What's different |
|---|---|
| e | nothing: the ceiling |
| a | another player plays on and gives the values at the end: `onephase-tetris-642556484`, trained from random weights and never taught by the others. Not taught seed 1, as first proposed, because it also values clears that aren't Tetrises |
| b | 4 fewer pieces left |
| c | one surface cell more or less, on the board and in every landing alike |
| d | one surface cell more in one column and one less in another |

- **Changed cells** are in columns no landing touches, never the right one, and make no new hole or full row. The change in c leaves an odd number of cells, which play never does; d doesn't.
- **What's measured:** the leftover of a rival landing is its playout gap to the player's choice, less the best line through the best player's network's own gap (search two pieces ahead) for that very board. The share is the correlation of the leftovers of the same landing in the original set and the new one, with the playouts' noise taken out by multiplying halves. Errors are over races.
- **Beside it:** how far the search's own gap is shared, and what the best player's fit taught, both without noise. And everything again for landings where the search moves its gap by less than 10 points, so that jagged means jagged between boards the search thinks alike.
- **The ceiling first:** e must be within two standard errors of 1. If not, something is wrong with the measurement, and nothing else is read.
- **a is low** if its share is under 0.5 and more than two standard errors below e: the advantage belongs to the player that plays on. **High** if it's 0.7 or more.
- **Jagged** if the mean of c and d is under 0.5, where the search moves by less than 10 points, and more than two standard errors below e. **Smooth** if it's 0.7 or more there. b is shown and named, but decides nothing alone.
- **Learnable in principle** if a is high and it's smooth. Anything between 0.5 and 0.7 is no clear answer.
- **Weak points:** changed boards are made by hand, and some may be ones the player rarely reaches. A share of 0.7 one cell away says nothing about boards ten cells away. Playouts stop after 10 pieces.
- **Expected:** a 0.7, b 0.9, c 0.6, d 0.4.
- **Cost:** under 1.5 core-hours. [`tools/alike.sh`](tools/alike.sh), read by [`tools/alike.py`](tools/alike.py)
- **Done, 24 December, 05:19 UTC: real and the same for another player, but jagged.** e 0.94 ± 0.06, a 0.97 ± 0.05 (high), b 1.00 ± 0.04, and the mean of c and d 0.38 ± 0.10 where the search moves little ([results](RESULTS.md#is-the-rest-learnable-its-real-whoever-plays-on-but-one-cell-changes-it)). One cell changes the game's true values just as much, so this says why labels teach slowly, not that no network could hold it.

### Do bigger networks from self-play hold more of what playouts know? (fixed 24 December, 05:22 UTC, before any network's figures)

[Labels can't reach enough boards](#is-the-rest-learnable-fixed-24-december-0504-utc-before-any-of-its-shares-were-seen), but self-play does. Do the bigger networks we already have hold more? If so, a bigger network trained by self-play for Tetrises only gets a plan. Agreed with the coordinator. No training, no races, no playouts.

- **How:** the 15,367 held-out positions, every network searching two pieces ahead with the same pruner and table, whatever time it takes. *Error left* is the variance of what its search misses of the playouts' gaps. *Worth* is what its choices make over the best player's. [`tools/yardstick.sh`](tools/yardstick.sh), [`tools/yardstick.py`](tools/yardstick.py)
- **All trained for Tetrises only in the end, all with a right well.** The networks trained for NES score, the endless-play dials and the regrown ones are left out, as their values aren't on the same scale.
- **A, 5.5 times the weights:** the two 5 times networks (287,170 weights, 26,800 updates for NES score and 5,000 for Tetrises only at .0001) less the four normal ones (51,898) at 51,800 updates, all for Tetrises only, the last 24,000 at .0001. That favours the normal ones.
- **B, 2.8 times the weights, same recipe and updates:** three of 92,497 less four of 32,809, rows only, 27,800 updates.
- **Bigger clearly holds more** if in both the error left is lower by more than 2.5 standard errors and the worth isn't lower, and in A the error is lower by at least 48, half of what the record's playouts step removed (811 to 715). Then I draft the plan.
- **Only B passes:** size helps small networks, and isn't shown to help from the record's size. **Neither:** no plan from this. Anything else is no clear answer.
- **Errors** join race luck with the spread between networks of a kind.
- **Markers:** the record network and the one it started from, its twin, Tetris-only 1 and 2, and the small network at four training lengths. Their strength in races is known, so they show what a difference in error means.
- **Weak points:** the positions come from Tetris-only 1's races, with rivals it thought close, which may flatter its descendants, and them only. Two pieces ahead hides some of what separates networks. Error left doesn't rank networks finely.
- **Expected:** B lower by about 100, A by about 30, so not enough in A.
- **Cost:** about 10 core-minutes.
- **Done, 24 December, 05:24 UTC: neither passes, so no plan from this.** A: error left −25 ± 26, worth +0.035 ± 0.030. B: −42 ± 22 and +0.136 ± 0.027 ([results](RESULTS.md#do-bigger-networks-from-self-play-hold-more-of-what-playouts-know-not-shown-at-the-records-size)).

### Does self-play that searches improve today's record? (fixed 24 December, 05:29 UTC, before any training but timing)

[Labels can't reach enough boards](RESULTS.md#is-the-rest-learnable-its-real-whoever-plays-on-but-one-cell-changes-it), and self-play can. Self-play that chooses its moves by search, and learns from searched targets, has beaten plain self-play twice, by [0.086 ± 0.018](RESULTS.md#self-play-that-learns-the-searching-players-values) and [0.059 ± 0.019](RESULTS.md#a-searching-finish-for-the-record-network). Requested by the coordinator.

- **Not tried before.** The second time it began at taught seed 1 and ended level with Tetris-only 1, +0.023 ± 0.023. Nothing has gone on in self-play, of either kind, from a network taught by its search and by playouts.
- **Reason to doubt it.** Self-play seems to stop at about Tetris-only 1's level: [36,920 more plain updates](RESULTS.md#round-two-of-teaching-networks-of-our-own-strength) gave that network 0.012 ± 0.015. The record is about 0.09 above it, from labels that self-play doesn't know of, so self-play may undo them. That's what the checks are for.
- **Start:** the best player's network, `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`. It never had a training state, so [`tools/startfrom.py`](tools/startfrom.py) makes one: 200 updates at no rate fill the optimiser and put the boards in mid-race, and leave the network exactly as it was.
- **Searching:** two runs, deals 701 and 702, 12,000 updates at .00003, a third of the usual finishing rate. `-DLOOK=3 -DLOOKPLAY=1 -DLOOKMASS=.9f` as before, with the record's pruner. **Control:** two of plain self-play, the same deals, updates and rate. All for Tetrises only. [`tools/after.sh`](tools/after.sh)
- **Judged:** the average over the last 3,000 updates, against the record on its stored races, blocks 0–15, 4,096 races each, with the record's search. Luck out, taught seed 1 as judge; plain, topping out and NES score beside it. Prices are set on block 60 so that each kind makes the record's network evaluations a move, within 1%, before any score. [`tools/netrace.sh`](tools/netrace.sh)
- **Pass, to ask for reserved blocks:** the two searching networks lead the record by at least 0.05 on average and by three standard errors, with both ahead. The one to confirm would be deal 701, named now.
- **Also read:** searching less control, which says whether search is what helped, and control less record, which says whether plain self-play undoes the teaching.
- **Checks** at 3,000 and 6,000 updates: the searching runs' 1,000-update averages against the record at its price, blocks 16–23, 2,048 races each. They stop at 3,000 if their mean is behind by more than two standard errors, and at 6,000 if it's behind at all. The controls go on to the end either way. Nothing else is chosen by the checks, and the pass is judged on other blocks.
- **Shown beside the checks, deciding nothing:** [error left on the held-out positions](RESULTS.md#do-bigger-networks-from-self-play-hold-more-of-what-playouts-know-not-shown-at-the-records-size). The record leaves 715 and Tetris-only 1 943, so it shows early if the teaching is being lost.
- **Weak points:** one rate, one starting network, two deals. A searching update takes 2.6 times as long as a plain one, so the control has less computing.
- **Expected:** searching +0.01 over the record, plain −0.03. A pass is unlikely, about one in ten.
- **Cost:** about 5.5 core-hours of training and 3 of races, done about 08:15 UTC.
- **Done, 07:14 UTC:** [no](RESULTS.md#self-play-after-the-playouts-undoes-part-of-what-they-taught). The searching runs were +0.007 ± 0.024 at 3,000 and −0.026 ± 0.024 at 6,000, so they stopped. The plain controls lost 0.053 ± 0.016. Both kinds lose about all of the playouts' teaching on the held-out positions.

### Self-play that keeps the playout labels (fixed 24 December, 07:16 UTC, before any training but timing)

[Both kinds of self-play lose what the playouts taught](#does-self-play-that-searches-improve-todays-record-fixed-24-december-0529-utc-before-any-training-but-timing): from 715 of error left on the held-out positions to about 800. If the labels are taught in every batch, the lessons should stay while self-play adds its own. Requested by the coordinator.

- **Not done before.** Every fit so far took labels alone, "both kinds of label" included, which mixed the search's opinion with playouts. Every self-play run took none.
- **More labels instead?** The error is still falling, by about 20 for each doubling: 811 with none, 774 with an eighth of today's 781,000, 753, 733, 715 with all. In Tetrises on held-out positions that's 0.014 ± 0.004 a doubling. One doubling costs about 14 core-hours with its fit. The pass mark of 0.05 would take three to four doublings, if they all pay alike: about 130 core-hours. This plan costs about 11.
- **How:** [`src/labels.h`](src/labels.h) adds the loss that taught the record, unchanged, for 8 labelled positions to each of the 30 small batches of an update. 3,000 updates pass 720,000 positions, about once through. On 64 positions its gradient equals the fitter's.
- **How strongly?** Self-play's gradient is typically 1,350 times the labels' in a small batch, weight by weight (340 to 13,000 for nine in ten), so at equal weight the labels would do nothing. **Trial:** 960 updates from the record at weights 300, 1,000, 3,000 and 10,000, deal 703. The main run takes the smallest weight that leaves at most 725 on the held-out positions, by the 300-update average. If none does, it stops there.
- **Trial, read 07:36 UTC:** the error left at 960 updates is 799 at weight 300, 745 at 1,000, 720 at 3,000 and 715 at 10,000. Without labels it's 786 and 796. By the rule the main run takes **3,000**.
- **Main run:** searching self-play as in the last plan, with the labels, deals 701 and 702, 6,000 updates at .00003. **Control:** the labels alone, the same steps, rate and labels, two runs. The last plan's searching runs are the control without labels. [`tools/keep.sh`](tools/keep.sh)
- **Check at 3,000,** by the 1,000-update averages, mean of the two. Stop if the error left is above 735, which is what losing half the labels costs. If it isn't, race them against the record at equal evaluations a move, blocks 16–23, 2,048 each, luck out. Stop if they're behind by more than two standard errors.
- **At 6,000:** the 3,000-update averages, error left first, with the same limit of 735 before any race. Then blocks 0–15, 4,096 races each, against the record's stored races, prices set on block 60 to the record's evaluations a move within 1%, taught seed 1 as judge. Plain score, topping out and NES score beside it.
- **Pass, to ask for reserved blocks:** as before. The two lead the record by at least 0.05 on average and by three standard errors, both ahead. Deal 701 would be the one to confirm.
- **Also read:** kept less labels alone, which says whether self-play added anything.
- **Weak points:** the labels are the ones the record has already seen, and the held-out set also picks the weight, so the trial's own error is slightly flattered. Self-play learns the values of its own play one piece ahead, the labels those of the player with search.
- **Expected:** error about 720, races +0.02 over the record. One chance in eight of passing.
- **Cost:** about 11 core-hours: trial 1.3, main 6, races 3.5. Trial read about 07:50 UTC, check about 09:25, all done about 11:15.
- **Done, 10:37 UTC:** [not a pass](RESULTS.md#self-play-that-keeps-the-playout-labels-nothing-lost-and-little-or-nothing-gained). +0.023 ± 0.014 over the record at 6,000 updates, and +0.018 ± 0.012 over the labels alone. The error left stayed at 713, so the lessons weren't lost.

## The recipe's last step on the 92,497-weight network (fixed 24 December, 06:39 UTC, before any of its playouts but one test chunk, 59999, not used)

With search at the record network's time a move, the three 92,497-weight networks at 52,800 updates [average 0.212 ± 0.017 behind the record](RECIPE.md#is-the-time-better-spent-on-a-larger-network). The simple recipe's last step, [a fit to its own close calls played out](RECIPE.md#the-simplest-recipe-with-its-own-games-played-out), gave three 32,809-weight networks +0.081, +0.049 and +0.040. Does size pay once both sizes have had it? Requested by the coordinator.

- **Network:** `rows92497-642556484-52800-avg1000.bin`, named by its seed's place in the plan. It happened to be the strongest of the three on blocks 0–7 (24.20, against 24.14 and 24.15).
- **Step:** [`tools/last_step.sh`](tools/last_step.sh), which is steps 3 and 4 of `tools/simple.sh` for any width. 260,000 of its own positions, chunks 60101–60360, and every setting unchanged. They were only ever tried at two smaller shapes, so if it fails, the settings may be why.
- **Search:** borrowed. For the playouts and the fit, the pruner and two-ahead table that `playout_labels.sh` takes if it's given none, as for the first two 32,809-weight networks. For the races, Tetris-only 1's pruner and table, as in Turbo7's races of the starts.
- **Races:** 340 pieces, blocks 0–31, 8,192 races for the start and for the finished network, once, luck out with taught seed 1 as the judge, ± race luck, plain beside it. Both get a price of their own from `tools/whole/setprice.py`, within 0.02 of the record network's time a move, with nothing else running, before any score is seen. The `SWIFT=1` build, which played eight races of this shape as the plain build did.
- **Others on the same races:** the record network, Tetris-only 1, and the finished 32,809-weight network [with this same borrowed search](RECIPE.md#the-whole-command-from-a-new-seed), 24.24 ([stored](results/tetris-full/whole-recipe-races.csv.gz)).

**Rules:**

- **The step works at this size** if the finished network beats its start by more than two errors.
- **Size pays once both have had the step** if it beats the finished 32,809-weight network by at least 0.05 and more than two errors. Under two errors either way is not shown.
- **Our best player from random weights** only if it also beats the best of the earlier two, `rows-2469936583-105600-playouts.bin`, by more than two errors on that one's stored races, blocks 0–15.
- **Limits known now.** One network, and networks of one recipe have differed by about 0.1 at the end. The larger one had about 9.6 core-hours of self-play against 7 for the 32,809 at 105,600 updates. Its start was raced on blocks 0–7 before.
- **Expected:** a gain of 0.03 to 0.08, and 0.08 to 0.17 behind the record network.
- **Done, 24 December, 10:14 UTC.** The step works, +0.065 ± 0.013. Size isn't shown to pay: +0.036 ± 0.014 over the finished 32,809, under the 0.05 asked for. Not shown to be our best from random weights: +0.017 ± 0.020. [Results](RECIPE.md#the-last-step-on-the-larger-network).

## The simplest from-scratch recipe for 10,000 pieces (written 24 December, 10:17 UTC; approved by the coordinator the same minute, before any training)

One command makes a 340-piece player [0.18 Tetrises behind the record](RECIPE.md#the-whole-command-from-a-new-seed) for about 10 core-hours. At 10,000 pieces the [record](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces), 692.5, is a 115,670-weight network grown over several stages with a dial. How near does a simple recipe get for about 12 core-hours? Requested by the coordinator. B to E start together, after the small sizes. If Turbo12's races at 1,000 pieces say that dying isn't what fails, it goes back to the coordinator first. One seed can't separate parts that differ by less than seeds do: where two are close, the simpler is taken and that's said.

**What's known**

- **Dying is the problem.** Networks that plan 340 pieces [topped out in 31% of 10,000-piece races](RESULTS.md#from-random-weights-to-horizon-500) with search. Trained on with a plan of 500, the same network topped out in 21% and scored 3.2 ± 1.1 points of max more. Planning 1,000 was level with 500.
- **Holding a rate from random weights doesn't work at 65%:** the [one-stage recipe](RESULTS.md#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there) got to 61–64% without search. So this starts from the 340 recipe, which does reach high rates.
- **Rows only lives shorter.** At a 40% rate, [a network of this size makes twice the Tetrises a life with its columns](RESULTS.md#columns-or-size-both-and-size-more). Not measured at high rates.
- **A price on dying needn't follow the pieces left, by a sum.** From the larger dial's [rate table](results/dial/rate-table-larger-high-1.csv), one fixed price from 14 to 135 Tetrises a life would make 653 to 665 a race if search cut deaths to a tenth, and without search 60 to 620 are within 4% of each other. The tenth is a guess, and the deaths behind each price are few.

**The parts to try,** each on top of [`tools/simple.sh`](tools/simple.sh):

| Arm | Plan | Price on dying, in training | Columns | New training |
|---|---:|---|---|---|
| A, the 340 recipe as it is | 340 | none | no | none: `rows-642556484-52800-avg1000` |
| B, a longer plan | 500 | none | no | 52,800 updates |
| C, a price | 340 | 120 Tetrises (was 60) | no | 52,800 |
| D, both | 500 | 120 Tetrises | no | 52,800 |
| E, both, with columns | 500 | 120 Tetrises | yes, about 37,000 weights | 52,800 |

- **The price is one number.** Dying within the plan costs 120 Tetrises (60, then 300 at first, see below). No survival output, no dial, no table of rates. It's `LIFE=144000`, a small change to the trainer. With it off, the trainer makes the same network as before.
- **The price for C, D and E: from 60 to 300 Tetrises if a trial allows it (fixed 11:25 UTC, before any arm is trained),** for the reason above. First the same trial on seed 41: if training play from 4,000 to 4,800 updates makes at least 30 Tetrises a 1,000 pieces, 300 stands. If not, 120 is tried the same way, and then 60.
  - **300 fails the trial (11:40 UTC):** training play drops from 58 Tetrises a 1,000 pieces to under 1 within 400 updates and stays there. So 120 is next.
  - **120 passes, narrowly (11:55 UTC),** at 32.5 Tetrises a 1,000 pieces from 4,000 to 4,800 updates, so C, D and E train with 120. 60 made 40.5 there. Both die about as often in training, 0.2 to 0.35 times a 1,000 pieces, so this trial doesn't show the dearer price keeping a network alive longer.
- **It starts at update 2,400, fixed at 10:39 UTC from a trial on a throwaway seed (41, plan 500, 4,800 updates).** With the price on from the first update the network never learns Tetrises: 0.1 a 1,000 pieces, where it's 100 at most. From 2,400, when it already makes 56, it goes to about 43 and dies about a fifth as often. That's training play without search, with random landings mixed in, and one seed. 2,400 is where the recipe already stops to steer the well.
- **Development seed 642556484 for every arm,** steered to a right well at 2,400 as in the recipe. One core each, side by side, about 4 hours. If an arm collapses or builds a middle well, that's its result.
- **Half length,** because at 340 pieces the second 52,800 updates gained 0.03 with search.
- **Races:** 10,000 pieces, blocks 24–25, 512 a player, once. Turbo12 plays the record player there too (kept to 97%; only its 80% version was stored on these blocks), and the finished 340 recipe from seeds 20261224 and 20261225. Luck out by high dial 1, ± race luck, paired. One pruner and table for all arms, seed 20261224's, and one price of a look each, set by timing alone to the record player's time a move.
- **A part is kept** if it gains at least 5 Tetrises and more than two errors. B, C and D are judged against A, D also against B and C, and E against D. If two arms are level, the one with fewer parts wins. All are reported.
- **A and B are priced and raced while C, D and E still train (fixed 24 December, 19:00 UTC, before any price was read or race played).** Prices by the clock as in arm A below, but with the other cores training. So each is timed again once nothing else runs. If it's then more than 0.05 off the record player's time a move, its price is set again and its races are played again. My build repeats two of Turbo12's stored races exactly.
- **Closer than 14 Tetrises counts as close (fixed 24 December, 13:05 UTC, after arm A and before any arm is trained).** The finished recipe's two seeds came out 13.6 ± 3.8 apart, so 5 is well within what a seed can do. A part that gains between 5 and 14 is reported as not settled, and the simpler arm is taken. Only 14 or more, and more than two errors, keeps a part.
- **The arms go ahead:** [arm A](#arm-a-with-both-seeds-of-the-finished-recipe-fixed-24-december-1145-utc-before-its-prices-and-any-race) lost 125 ± 7 Tetrises a race more to dying than the record player did, and makes 30 more when it lives. They start when the small sizes finish.
- **A higher price on dying at play, with nothing trained, can't be tried on arm A.** Pricing a death needs a chance of dying for each board, and the recipe trains no survival output, only the Tetrises to come ([the same at 1,000 pieces](RECIPE.md#the-same-players-at-1000-pieces)). So the arms' bar is arm A as it is. Asked by the coordinator, 24 December.
- **Beside each:** races ended early, deaths before the last 340 pieces (after that a death costs little, and arm A dies six times as often), and how many pieces were left, races with no Tetris, Tetris rate, NES score, plain differences.

**Then the whole recipe once:** the chosen arm trained on to 105,600 updates, with its own pruner and table. That's about 10 core-hours for the player, within the 12. The playouts step is left out: at 340 pieces it gained 0.04 to 0.08, which is about 2 in proportion here. Raced on blocks 26–27, 512 races, against the regrown dial's stored ones. **A second seed** only if it makes at least 650 with luck out, about what the [first dial](RESULTS.md#the-dial-with-search-confirmed-at-10000-pieces) made.

- **First, for no training:** the regrown dial with its price held at 60 all race, against its stored races. **Fixed 24 December, before any of its races:** blocks 26–27, 512 races, kept to 97%, everything else as the record player's, `LIFE_FIXED=60` in `src/dialvalue.h`. Luck out, paired, read once. **The dial isn't needed at this length** if the fixed price costs less than 3 Tetrises with two errors added, the lead a record needs. **It is** if it costs more than 3 with two errors taken off. Anything between is unsettled, and said so. Without `LIFE_FIXED` this build repeats two stored races exactly. This tests one price on a network trained with many, not a network trained with one.
  - **Done, 11:25 UTC: 60 all race costs 19.9 ± 2.0 Tetrises,** 670.7 against 690.5 with luck out, −23.5 ± 6.9 plain. So by the rule it's needed, against this price. It ends 76 races early against 29, and makes more Tetrises when it lives: +18.1 ± 0.8 plain in the 412 both finish. [Every race](results/grown-dial/fixed-price.csv).
  - **60 was too cheap, because my guess about search was wrong.** I took deaths with search to be a tenth of those without. At this price they're 16 a million pieces against 28 (56 in 2 million) in the dials' rate tables: a bit over half. With half, the four tables of the larger and regrown dials put the best fixed price near 290 (644 a race, against 626 at 60).
  - **One more, fixed 11:25 UTC before any of its races:** `LIFE_FIXED=300`, the same blocks, rule and stored opponent. It's the second price tried on these races, chosen from the tables and the deaths above. No third.
  - **Done, 12:40 UTC: 300 costs 2.1 ± 1.2, which is unsettled by the rule:** 4.4 with two errors added, where under 3 was asked for. [Results](RESULTS.md#does-the-price-on-dying-have-to-follow-the-pieces-left).
- **Expected:** A 590 to 630, B about 20 more, D 650 to 665, so 30 to 40 behind the record. Guesses.
- **Limits:** one seed an arm, and seeds may differ by more than a part gains. Networks this size may simply die more.
- **Development cost,** beside the recipe's own: about 14 core-hours of training and 8 of races.
- **No reserved blocks.** Time: about 5 hours for the arms and their races, then about 4 for the whole recipe.

**The arms are done, 25 December, 01:23 UTC: only B, the plan of 500, is kept,** at +21.2 ± 3.3 Tetrises over A. C is +6.0 ± 2.7, D −158.0 ± 2.6 and E −13.9 ± 2.6 ([results](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying)). With nothing else running C took 0.87 of the record player's time, so it was priced and raced again.

### Lower prices on dying, and the plan of 500 trained on (fixed 25 December, 00:30 UTC, before any of it was trained)

A price of 120 all but stops the deaths, 4 a million pieces before the last 340 against 33, but its rate falls from 72% to 64%, and to 46% with a plan of 500. So the price may only be too high. Agreed with the coordinator.

- **F and G:** arm B with a price of 30 and of 60 Tetrises from update 2,400 (`LIFE=36000` and `72000`), seed 642556484, 52,800 updates. The same races, pruner, table and pricing as the other arms.
- **Kept** if it beats B by at least 14 Tetrises and more than two errors on blocks 24–25. If both do, the better one goes on, and 30 if they're within 14 of each other. **If neither does, fixed prices are closed for this recipe.** Two tries raise the chance of a lucky one, so a winner would need more seeds too.
- **Expected:** 640 to 660 at best, a guess. The last guess was far too high.
- **H, a plan of 1,000 and no price (added 25 December, 01:25 UTC, before it was trained):** otherwise arm B, seed 642556484, 52,800 updates, on a spare core. A longer plan makes a death cost more by itself, with no added part. Kept over B by the same bar, at least 14 Tetrises and more than two errors; otherwise 500 stays. The lower prices are judged against B whatever H does. **Expected:** near B. An older network trained on at 1,000 was level with 500, and at 10,000 pieces either plan stops far short of the end.
- **Prices of F, G and H (changed 25 December, 03:50 UTC, before any was timed or raced):** each is set so that it evaluates as many boards a move as B on 16 races of block 60, within 2%, rather than by the clock against the record player. All four networks have one shape, the bar is over B, and the clock is only good to about 0.03 in a run. The clock is still read once as a check: more than 0.05 from B's time a move would need explaining first. Turbo12 does the same for the seeds below, whose A and B are set to about 979 boards a move, or the record player's time. A and B of seed 642556484 took 932 and 933 in their own races, so they were even with each other.
- **Prices set, 04:45 UTC, before any score was read:** F .0000935, G .0000584 and H .00040, for 927, 926 and 930 boards a move against B's 927. The clock, on 96 races of block 60: B 0.958 of the record player's time, F 0.956, G 0.906, H 0.778. G and H were over the 0.05, so they were measured again with their moves counted, 24 races each. The clock averages runs, however short, and several of H's games ended within a few hundred moves, where a move is quick. Counted by moves, H takes 0.94 of B's time and 919 boards against 934, and G 1.02 and 925. So the prices stand. The races had been started a few seconds before this was looked into; they were stopped, nothing was read, and they were started again.
- **Read 25 December, 05:37 UTC: none is kept.** F 648.5 ± 1.8, +11.7 ± 2.9 on B, under the 14. G 636.4 ± 1.4, −0.4 ± 2.7. H 122.7 ± 19.0, −514 ± 19: it mostly dies in its first few hundred pieces. **Fixed prices are closed for this recipe, and the plan stays at 500** if it holds on the seeds below. [Result](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying).
- **B goes on to 105,600 updates,** the same run. It then gets its own pruner and table, and is raced as planned above on blocks 26–27, 512 races, against the stored record player. Whether the plan of 500 itself holds is judged on the new seeds below.
  - **Its price, 06:06 UTC, before any race: .00024.** At .000224 it evaluated 986 boards a move on 16 races of block 60, about 1.01 of the record player's time by Turbo12's factor (1,000 boards is 1.022), and 1.050 ± 0.019 by the clock on 48. That's at the edge of what's allowed, so the price was raised a step rather than give it the benefit. No playouts step.
  - **Read once, 06:29 UTC:** 51.5 ± 2.3 behind the record player, race luck only, one seed. At 52,800 updates with a borrowed pruner it was 53.9 ± 2.3 behind on blocks 24–25, so the extra training and its own pruner show no clear gain. [Result](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying).
- **Beside this,** Turbo10 is testing at 1,000 pieces whether practising the race's whole length does the same job with no price at all.

### Does the plan of 500 hold over more seeds? (fixed 25 December, 00:30 UTC, before any of these networks was trained or raced)

On seed 642556484 the plan of 500 (B) gained 21.2 ± 3.3 Tetrises on the plan of 340 (A), race luck only. Two finished seeds have come out 13.6 apart, so it needs more seeds. Asked for by the coordinator. Turbo12 trains and races them, and Turbo15 reads.

- **Seeds 2469936583, 2501002904 and 1275129357, in that order.** Their plan-340 networks already exist, `models/rows-SEED-52800-avg1000.bin`. Only B is trained, to 52,800 updates, by `tools/tenthousand/arms.sh`.
- **Races:** both sides of each seed on blocks 24–25, 512 races each, once, luck out by high dial 1. Seed 20261224's pruner and table for all, as in the first five arms, so that only the network differs. That pruner came from a plan of 340, which favours A if either.
- **Price:** each network's own, by the clock with nothing else running, within 0.05 of the record player's time a move, before its races.
- **The question:** the mean of B less A over the new seeds alone, because seed 642556484 is where B was picked. The error is the spread between seeds. **The plan of 500 stays** if the mean is at least 5 and more than two errors. If it isn't, that's said, and 340 stays the recipe's plan. All four seeds are shown beside it.
- **Read once,** when all the races of at least two new seeds are in, and a third counts only if its training had started before then; in that case the reading waits for it.
- **Read once, 25 December, 06:22 UTC, all three seeds in: the plan of 500 stays.** +37.2, +33.5 and +9.3, a mean of 26.7 ± 8.8. [Result](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying).
- **A pruner of its own** is part of the whole recipe, not of this question. It's fitted once the plan's length is settled.

### A price of 30 on dying, on new seeds (fixed 25 December, 05:45 UTC, before any of these networks was trained)

On seed 642556484 a price of 30 led the plan of 500 by [11.7 ± 2.9](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying), race luck only. That missed its bar, and stays a miss. This is a new question with its own bar, on seeds that had no part in raising it. Asked for by the coordinator. Turbo12 trains, races and reads it (Turbo15 was to read; changed 25 December, 06:33 UTC, with no races run yet).

- **Trained:** arm F of [`arms.sh`](tools/tenthousand/arms.sh), a plan of 500 with `LIFE=36000` from update 2,400, 52,800 updates, on seeds 2469936583, 2501002904 and 1275129357. Each is compared with arm B on the same seed, which exists already. The same seed gives the same start, but the two runs part soon after 2,400, so don't expect much of the seed luck to cancel.
- **Raced:** blocks 24–25, 512 races each, once, luck out by high dial 1, seed 20261224's pruner and table. Prices of a look by boards a move on 16 races of block 60, to within 2% of what B took on that seed, set before any race.
- **The question:** the mean of F less B over the new seeds. The error is the spread between seeds. Seed 642556484 is shown beside it and never counted.
- **The price of 30 joins the recipe** if the mean is at least 7, every seed is above 0, and the mean is more than 2.5 errors. **It's dropped for good** if the mean is under 4, or under 7 with any seed below 0.
- **Anything between gets three more seeds, once:** 1103189712, 20261226 and 20261227, both B and F trained, about 18 core-hours, if the coordinator agrees to the cost. Then all six are read together: kept at a mean of at least 7 and more than 2.5 errors, otherwise dropped.
- **Why a second step:** two finished seeds of one recipe came out 13.6 apart, so a gain on one seed is uncertain by about 13 and the mean of three by about 8. A true gain of 12 would then usually land between. With six it's about 5.5. If F's seeds are closer together than B's, as fewer early deaths suggest, three may be enough.
- **If the plan of 500 fails [its own test](#does-the-plan-of-500-hold-over-more-seeds-fixed-25-december-0030-utc-before-any-of-these-networks-was-trained-or-raced),** this is still read, but then F must also beat plan 340 (A) on the same seeds by the same bar before it joins.
- **Expected:** a mean of 5 to 10, a guess, less than the first seed because that one was the best of several.

**Done, read once 25 December, 10:16 UTC: in between.** F less B is +0.6 ± 2.9, +14.8 ± 2.9 and +26.1 ± 3.1, a mean of +13.8 ± 7.4, or 1.9 errors. The mean and every seed pass, but the error doesn't, so it's neither kept nor dropped ([results](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying)). The three more seeds aren't started: the coordinator decided that at 06:31 UTC, before any of these races was run, whatever the result.

### Practice games that start again from an empty board (fixed 25 December, 05:45 UTC, before either was trained)

[The plan of 1,000 collapsed](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying), mostly in the first 300 pieces of a race. A practice game that tops out goes on from a copy of another board, so an empty one comes back only by clearing everything. In that run it never did. Every race starts empty, so I want to know if that's the cause, and whether practising starts helps the plan of 500 too. Asked for by the coordinator.

- **The change:** `-DEMPTY=8` sends one top-out in eight, by chance, back to an empty board, with its clock running on. The other seven copy a board as now. Without it the trainer gives the same network and state as before, to the bit, after 400 updates.
- **Why one in eight:** it gives practice as many starts as the race has. A 10,000-piece race has 100 starts in a million pieces. After update 2,400, B topped out 810 times in a million practice pieces and H 870, so about one in eight. No other share is tried.
- **J:** arm B with it. **K:** arm H, the plan of 1,000, with it. Seed 642556484, 52,800 updates, on Turbo15's own cores, after B's race at 105,600 updates. About 6 core-hours together.
- **Raced** as F, G and H were: blocks 24–25, 512 races, once, the same pruner and table, boards a move within 2% of B's on 16 races of block 60.
- **K is replaced (05:43 UTC, before any of it was trained).** Turbo10's [two seeds of a plan of 1,000](RECIPE.md#practising-at-1000-pieces) start their races well, 14 and 15 deaths a million in the first 300 pieces, and saw empty boards again in practice. So the collapse may be this seed's bad luck, and a new run could miss it by chance. Two cheaper tests instead:
  - **The cause:** H's own state at 52,800 updates goes on to 57,600 twice, once as it was and once with `EMPTY=8`. Then 8,192 races of 340 pieces each, without search, where H topped out within 200 pieces in 8.4% and B in 2.0%. Missing starts were the trouble if the run with `EMPTY` is at 5.2% or less and at least 3 points under the one without. If the two are within 1 point, they weren't. Otherwise only part.
  - **Read once, 25 December, 06:47 UTC: missing starts were the trouble.** With `EMPTY` it tops out within 200 pieces in 3.5% of races, without it in 15.5%, 12.0 ± 0.4 points apart. [Result](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying).
  - **Longer plans: not raced, as these sessions are being wound down (06:33 UTC). The plan is kept in case it's wanted.** At a price of .00025 they evaluate 1,115 and 1,107 boards a move on 16 races of block 60, so about .00034 should give the 979 that match the record player's time; to be checked first. Turbo10's two finished networks, each with its own pruner and table, in 10,000-piece races on blocks 24–25, 512 each, once. Against the two finished 340 recipes raced there already, 609.5 and 595.9, which had the same steps. The plan of 500 gained 21.2 on 340, so a plan of 1,000 is worth more seeds only if its mean gain is at least 35 and more than two errors, spread between seeds. Prices as Turbo12's, the same boards a move as the finished recipes, within 2%.
- **J's price, fixed before any of its races (25 December, 08:37 UTC):** .000157, the same as B's, gives 922.0 boards a move on 16 races of block 60, 0.5% under B's 927.1. First price tried.
- **J is promising** if it beats B by at least 14 and more than two errors. As it's one seed, that earns it a test on new seeds, not a place in the recipe. Otherwise it's dropped.
  - **Read once, 25 December, 08:58 UTC: missed, so it's dropped.** J is 9.9 ± 3.4 behind B with luck out, −17.8 ± 11.9 plain. My guess was level. [Result](RECIPE.md#what-to-change-for-long-games-a-longer-plan-not-a-price-on-dying).
- **Known already:** sending every top-out back to empty (`RESTART=1`) [cost 0.21 ± 0.11 points of max](RECIPE.md#removals-one-at-a-time) in 340-piece races without search, on two seeds at 8,200 updates. If J earns new seeds, all of them is worth trying beside one in eight, as it needs no share to choose.
- **Expected:** `EMPTY` mends H's starts, and Turbo10's networks gain less than 35. J is level with B, whose starts are already fine. Guesses.

### Arm A, with both seeds of the finished recipe (fixed 24 December, 11:45 UTC, before its prices and any race)

Taken over from the plan above, as asked by the coordinator. The players change: `simple-20261224` and `simple-20261225`, the [finished 340 recipe](RECIPE.md#the-whole-command-from-a-new-seed), each with its own pruner and table, in place of `rows-642556484-52800`. Nothing is trained.

- **Against** the [10,000-piece record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces), 97% of replies kept. It isn't stored on blocks 24–25 (only its 80% version is), so it's played there too, and other arms can use those races. This build repeats 4 of its stored races on block 26 exactly, with their luck.
- **Price:** by the clock, to within 0.02 of the record player's time a move, 48 races of block 60 each, taking turns, nothing else running, no score looked at. Both on `SWIFT=1`.
- **Races:** 10,000 pieces, blocks 24–25, 512 a player, once. Luck out by high dial 1, paired, ± race luck. Read once, at the end.
- **How much of the gap is deaths:** the pieces a player didn't get to play, times its own Tetrises a piece. That's what dying lost it. The gap in what dying lost, as a share of the whole plain gap, is the deaths' part. The gap in races that both finish is given beside it.
- **No pass mark:** it's the base the other arms are measured from. **Expected:** 590 to 630 as above, so 60 to 100 behind, nearly all of it deaths. At 1,000 pieces they [died with over 340 pieces left](RECIPE.md#the-same-players-at-1000-pieces) in 2.2 and 2.6% of races, and made 0.3 fewer Tetrises than the record player there in the races they finished.

**Done, 24 December, 13:01 UTC: 87.9 ± 2.1 behind, and dying is more than all of it.** 603 Tetrises against 690.6 with luck out. They end 205 and 195 of 512 races early, against 28. In races both finish they make 30.1 ± 1.0 more than the record player ([results](RECIPE.md#the-same-players-at-10000-pieces)). So the arms that price dying (C, D and E) go after the right thing.

## Strength against size, with one simple recipe (fixed 23 December, 13:49 UTC, before any of these runs)

How strong is a network of each size, when all are trained from random weights by the same [simple recipe](RECIPE.md#the-starting-scale-and-the-staggered-clocks-the-rule-written-before-the-runs), and what does that give up against the best known network of each size? This bears on [strength for each number of parameters](#goal-the-best-strength-for-each-number-of-parameters) and on how far one recipe goes. Requested by the coordinator.

**Sizes.** Rows only, no residual layer, no survival output. Only the three widths change, and every layer starts by the same rule (√(6/inputs), so `HEADINIT` follows the hidden width). The learning rate is .0005 at every size.

| Weights | Filters / row / hidden | `HEADINIT` | Seeds | Runs |
|---:|---|---:|---:|---|
| 1,001 | 2 / 4 / 10 | .7746 | 5 | new |
| 4,245 | 4 / 8 / 24 | .5 | 5 | new |
| 13,601 | 8 / 16 / 40 | .3873 | 3 | new |
| 32,809 | 16 / 24 / 64 | .306 | 8, then 4 | already run: [eight at 8,200](RECIPE.md#the-starting-scale-and-the-staggered-clocks-the-rule-written-before-the-runs), and Turbo7's four rows-only runs at 27,800 and 52,800, which start their output at .1 (shown to be level) |
| 92,497 | 24 / 40 / 112 | .2315 | 3 | new |

- **What's known and not repeated:** the older size runs had columns, a residual layer and pay for NES score ([size](RESULTS.md#network-size-in-the-row-and-column-shape), [4,000 weights](RESULTS.md#the-shape-for-4000-weights)). At 4,161 weights seeds differed a lot, so the two small sizes get five.
- **One rate for all is a choice, not the best.** At 4,161 weights .0015 beat .0005 from random weights in the older recipe. So the small sizes may do better with their own rate, and this measures the recipe as it is.
- **Seeds:** 642556484, 1103189712 and 3626284108, then 1285976916 and 1414213562. All count, including any that collapse, learn badly or build a middle well. None are added.
- **Training:** steered to a right well at 2,400. Marks at 8,200, 27,800 and 52,800 updates, all from the same runs.
- **Equal updates** is the comparison at 8,200, and again at the later marks.
- **Levelled off** means that the mean over seeds gained less than 0.10 Tetrises a race from 27,800 to 52,800 updates. A size that gained more is reported as still climbing, with its gain.
- **Made clear at 14:48 UTC,** after Turbo7's four at 32,809 weights were known and before any new size had passed 8,200: this is judged without search. Those four gained 0.30 without search and 0.10 with it, so that size is still climbing. Turbo7 is training them on to 79,200 and 105,600 updates, and those marks will be shown too.
- **Without search:** Tetrises a race and Tetris rate (the share of cleared lines cleared by Tetrises), 340 pieces, blocks 0–31, 8,192 races a network. The error is the spread between seeds.
- **With search, at equal time a move:** about 40 µs and about 1 ms, each network at its longest mark, 2,048 races on blocks 0–7, luck out, judged by taught seed 1 without search. Every size uses the same pruner (`five-642556484-8200-medium.net`, `PRUNE=99,.8`) and the same table (`run1-three-ahead.txt`). Only the price differs. It's set for each size from timing alone, on block 60, side by side, to within 5% of the target. A size that needs more than 40 µs without search has no result there, and its own fastest time is given.
- **One pruner and one table favour the sizes near the one they were fitted to.** That is part of the price of one simple recipe, and is said beside the result.
- **Beside them, the best known network at each size:** without search from [the frontier table](results/size-frontier.csv) and [the smallest networks](models/small/README.md); with search, in the same races, 4,161 weights (copy 2 at .0005), 13,342 (`xs2-tetris-4-20000.bin`) and 51,898 (`tetris-only-1-24000-avg3000.bin`). They were picked as the best of several, so the gap includes that luck.
- This describes a curve. Nothing is accepted or rejected by it.
- **More updates for the small sizes, fixed 24 December, 02:03 UTC, before any of it was trained:** at 52,800 updates 1,001, 4,245 and 13,601 weights had gained 3.76, 0.24 and 0.64 since 27,800, so none has levelled off by the rule above. The same runs go on to 105,600, the mark Turbo7's four at 32,809 weights have reached, 4,245 first, then 1,001, then 13,601. The gain over that doubling will be shown as it is. The final search races stay at 52,800 for every size, so that they compare equal updates. The 92,497 isn't taken further without a decision.
  - **Done, 24 December, 16:59 UTC:** +1.13 ± 0.59, +0.25 ± 0.06 and +0.19 ± 0.07 Tetrises a race without search, at 1,001, 4,245 and 13,601 weights ([results](RECIPE.md#without-search)).
- **First round, 20:00 UTC:** the search races stopped at half, blocks 0–3 and 1,024 races a network, so that training could go on. They used the marks reached by then: 27,800 for the three small sizes, 52,800 at 32,809 weights and 8,200 at 92,497. The final round is as planned.
- **Final round done, 24 December, 08:24 UTC,** as planned: 2,048 races a network, all at 52,800 updates. [Results](RECIPE.md#strength-against-size).

## Playing to win with the new best network (fixed 23 December, 14:05 UTC, before its correction was trained and before any of these starts)

The best player at 340 pieces is now `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` at price .00028, with the same pruner and table as before. Does [aiming to win](RESULTS.md#aiming-to-win-with-the-newest-best-players-search) still beat it, from the same recipe?

- **Player:** [`tools/play_to_win.sh`](tools/play_to_win.sh) as it stands: a correction trained for 9,000 updates on this network's own games, seed 65, last weights. No other version is tried first.
- **Rival:** the best player itself. Two copies would win exactly half each.
- **Starts, all new:** 2,000 uneven from both sides, from games 3997000000 on, draw 31. Played once.
- **Equal time on these starts:** the price is interpolated from three prices on 400 of them. Only times are read. The matches of that step aren't scored.
- **Measure:** win share with luck out, less 50. The plain share beside it. It holds if both are over two standard errors.
- **Beside it, deciding nothing:** the correction trained for the network before this one, `models/win/goal-tetris-65.bin`, on the same starts at the same price. On 1,000 development starts it already gained 1.7 ± 0.7 points against the new best player at equal time (2.47 ms a move against 2.43). If the two are level, a correction needn't be trained for every new network.
- **Done, 15:58 UTC: it holds,** 52.1 ± 0.5% with luck out and 52.0 ± 0.5% plain, in 2% less time than the rival. The older correction won 52.8 ± 0.5%, so with search a new one wasn't needed. Without search it was ([results](RESULTS.md#playing-to-win-with-the-new-best-network)).

## An independent start at a 40% Tetris rate (fixed 23 December, 14:29 UTC, before any of these starts)

Every 115,670-weight endless player so far grew from one network that had found Tetrises. Does a new one from random weights live as long, and can one stage do the work of four?

- **What's known:** nothing of this size has been trained from random weights with both outputs. Smaller networks have, [through a series of prices](RESULTS.md#tetrises-per-life-against-size), and a price that finds its own level [fell too low](RESULTS.md#a-price-on-dying-that-finds-its-own-level). A pure survivor is trapped by a high price. At this size the [well is worth about half the gain](RESULTS.md#a-middle-well-for-the-larger-network).
- **One stage:** [`endless40.sh`](tools/endless40.sh). The price on dying starts at 1,000 Tetrises and moves itself to hold clean play at a 40% Tetris rate (`AIM=.4`). It stays low until the player makes Tetrises, then climbs as it gets better. No survivor, no series of prices, no dial.
- **Nothing borrowed:** the bank of near-death boards starts empty and fills from the player's own deaths (`BANK_BOARDS=none`).
- **From the 340-piece recipe:** paid for Tetrises only. The start on line scores isn't needed so far: a random death penalty doesn't fill the boards here, and one trial start took off at 900 updates.
- **Kept, unlike that recipe:** the survival output, because this rule weighs each landing's risk by the price and can't work without it. The residual layer, because it is only shown to be spare at 340 pieces and 51,898 weights, and dropping it here would mix two questions. The rest is as in [the edge-well chain](tools/endlessdial.sh): rate .0015, mean loss, 64 games, 16 of them from the bank.
- **Tried before this was written:** seed 41, 300 and 1,300 updates, to see that it runs. Its well wasn't looked at. It isn't used.

**Starts and the well.** Seeds 51 to 54, 4,000 updates each, one core each. The main well is the column with the most Tetrises in 300,000 pieces of clean play.

1. A start counts if it makes at least 20% of lines as Tetrises and column 1 or 10 has at least half of them. The lowest seed that counts goes on. Strength isn't looked at.
2. If none counts, seeds 55 to 58 do the same with Tetrises outside columns 1 and 10 paid 300 for those 4,000 updates (`EDGE=1`), and normal pay after.
3. If none counts then either, the start with the largest share in columns 1 and 10 goes on, and the result is reported as that.

**Outcome of the starts (15:45 UTC, written before training went on).** All four make well over 20% Tetrises. Share of Tetrises by column, 300,000 pieces each:

| Seed | Tetris rate | Column 1 | Column 10 | Together | Largest column between |
|---|---:|---:|---:|---:|---:|
| 51 | 48.4% | 6.6% | 21.1% | 27.7% | 15.1% (6) |
| 52 | 45.6% | 32.1% | 11.9% | 44.0% | 10.4% (6) |
| 53 | 48.3% | 39.6% | 14.5% | 54.1% | 7.5% (7) |
| 54 | 51.8% | 16.0% | 51.7% | 67.7% | 6.5% (7) |

**Seed 54 goes on.** Rule 1 turned out to be loosely worded, and this was settled after seeing the table. Read as one column holding half, only 54 counts. Read as the two together, 53 counts too and, being lower, would go on. I take the first reading: it's what the words say, and only 54 has settled on one well. 54 also has the highest Tetris rate, which wasn't a reason. If 54's main well leaves columns 1 and 10 by the quarter mark, 53 takes its place, once.

This selection is part of the recipe. Its cost, all starts together, is in the training time reported.

**Then to 50,000 updates,** four threads, the learning rate falling over the last 12,500.

- **Quarter mark, 12,500 updates:** the main well again, and Tetrises a life at a 40% rate with search. **Stop if that is under 0.7M,** a quarter of the edge-well dials, or if no price gives 40%. The rate hasn't fallen yet at this mark, so it may well be under its final level.
- **If the main well has left columns 1 and 10 by then,** the next start that counted takes its place, once. After the quarter mark it runs to the end whatever the well does.
- **Two notes at the quarter mark (16:20 UTC, before its lives were measured).** The main well is column 10, with 96% of Tetrises. The price on dying reached a ceiling of 3M Tetrises in the code at 12,400 updates, with clean play still at 41.8%, so it could no longer hold 40%. The ceiling goes up to 40M, the top of the dials' range, from here to the end. That puts the plan back as written, whichever way the quarter mark comes out.
- **Quarter mark passed (16:51 UTC).** 1.24M Tetrises a life (95% 1.01–1.54M) at a 40.0% rate with search, scoring 49.65% of max (1M pieces, no deaths). The bar was 0.7M. Training goes on to 50,000 updates.

**Judging.** As the edge-well dials were: replay estimates on seed 47, search at the 3 best landings, one ahead, when log risk is above -10, 2M pieces. The price in play is set to give 40%, from a table of rates on other pieces, and the rate with search is measured on 1M. They make 2.79M and 3.09M Tetrises a life, 2.94M together.

- **As good or better:** at least 2.94M.
- **Level, within what one start can show:** 2.0M to 2.94M. Replay error alone is about 12% on each side, and training luck isn't known.
- **Worse:** under 2.0M, where the middle wells are.
- One start can't show that the recipe is reliable. A second would be next if it isn't worse.
- **It gets more updates:** 50,000 against 19,500. So a win would be for the recipe with its length, not for the single stage alone. Core-hours of both are reported.

**Result (20:59 UTC): as good or better.** 6.39M Tetrises a life on seed 47, and 6.20M over three replay seeds, against 2.96M for the edge-well dials: [results](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate).

### A second start, and the same length as the dials (fixed 23 December, 20:59 UTC, before any of these starts)

Two questions: does the recipe do it again, and is it the recipe or the 50,000 updates?

- **Starts:** seeds 61 to 64, 4,000 updates each, as before. One counts if at least 20% of its lines are Tetrises and **columns 1 and 10 together** have at least half of them. That is the wider reading of the first rule, on purpose, because the narrow one passed only one start in four. The lowest seed that counts goes on. If none does, seeds 65 to 68 with `EDGE=1`, then the largest share, as before.
- **Two finishes from the same state at 4,000 updates:** *short*, to 19,500, the dials' length, with the rate falling over the last 4,875. *Long*, to 50,000 as before. The short one runs first.
- **Quarter mark for the long one,** 12,500 updates: only the main well. If it has left columns 1 and 10, that is reported and it still runs on, because one start in this recipe going that way is part of the answer.
- **Judging:** as before, at a 40% rate with search, on replay seeds 47 and 48 together. The dials make 2.96M there.
- **The recipe repeats** if the long finish makes at least 4.4M, 1.5 times the dials. From 2.96M to 4.4M it's better than the dials but the first start was a lucky one. Under 2.96M, one start in two did no better than the dials.
- **It's the recipe, not only the length,** if the short finish makes at least 3.8M. From 2.3M to 3.8M it's level with the dials at equal updates, and the extra length did the rest. Under 2.3M it's worse at equal updates.
- **Cost:** about 24 core-hours. Starts end about 22:20, the short finish about 23:40 and its score 00:20, the long finish about 04:00 and its score 04:40 UTC.

**The starts (21:54 UTC): seed 61 goes on.** All four make 46 to 51% Tetrises. Columns 1 and 10 together have 94.9% of them for seed 61 (column 10 alone 94.7%), 55.8% for 62, 73.4% for 63 and 32.8% for 64. So three of the four count, and 61 would under either reading of the rule.

**The short finish (23:34 UTC): 4.07M (3.39–4.88M), so it's the recipe, not only the length.** Seed 47 gives 3.51M and 48 gives 4.96M. 
**The long finish (24 December, 02:40 UTC): 5.63M (4.68–6.76M), so the recipe repeats.** Seed 47 gives 5.70M and 48 gives 5.56M, at a 39.9% rate. The main well was column 10 at the quarter mark (98%) and at the end (80%). [Results](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate).

### Twice as long: 100,000 updates (fixed 24 December, 02:46 UTC, before this run started)

**Result (11:38 UTC): it pays.** 7.81M against 6.08M Tetrises a life, 1.28 times (1.10–1.50). With best 3 above -14.6 it makes 13.0M (11.5–14.7M). [Full result](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate).

From 19,500 to 50,000 updates gave 1.4 times the Tetrises a life. Does doubling again still pay?

- **Why not a larger network first:** the [287,170-weight dial](RESULTS.md#a-dial-at-287170-weights) made 1.19 and 0.95 times what this size did at equal updates, for more than twice the time a move. This size with [more boards searched](RESULTS.md#more-search-for-the-115670-weight-dial) already gets about twice the lives for less time than that.
- **The run:** seed 61 from the same saved state at 4,000 updates, nothing changed but the length: `ALL=100000`, the learning rate falling over the last 25,000. One start.
- **Judging:** against seed 61 at 50,000 updates, both at a 40% rate with the usual search, on replay seeds 49 to 56, 2M pieces each. Neither has been scored on those. 47 and 48 aren't used. Eight seeds each should put about 6 or 7% on the ratio, so 1.2 times would show.
- **Longer training pays** if the ratio is at least 1.2 and its 95% interval is above 1. **It has mostly levelled off** if the ratio is under 1.1. Anything else is a small or unsettled gain, and is reported as that.
- **Stop at 70,000 if it isn't getting better** (asked for by the coordinator, added 02:47 UTC, still before the run started). Compared with seed 61 at 37,000 updates, not at 50,000: the learning rate hasn't fallen yet at 37,000 or 70,000, and it had at 50,000. Same rate and search, replay seeds 57 and 58. It stops if 70,000 makes no more than 37,000. The price must also still hold the rate. The main well is reported, whatever it is.
- **At the end, more boards searched as well:** best 3 above -13.6, the version that holds the record at 12.2M. This is for the record and doesn't change the verdict above.
  - **Corrected at 09:35 UTC on 24 December, training done, before any score of the finished network:** the 12.2M is best 3 above **-14.6**, not -13.6. So that is what's scored, with [`searchlives.py`](tools/searchlives.py), which came later and has about half the error: seeds 51 and 52, `SWIFT=2`, as Turbo5 scores the record player. Deeper search is Turbo5's to try, if this network lives longer.
- **Reported together:** Tetrises a life, Tetris rate, percent of max on 1M pieces, core-hours, and the time a move for both searches.
- **Time:** 70,000 updates about 07:00 UTC, its check about 07:45, training ends about 09:40, scores about 13:00.

**The check at 70,000 (07:38 UTC): it goes on, on thin evidence.** Tetrises a life at a 40% rate, usual search ([data](results/tetris-larger-steady40-100k-check.csv)):

| Updates | Seed 57 | Seed 58 | Together (95%) |
|---|---|---|---|
| 37,000 | 3.76M | 2.41M | 2.93M (2.34–3.68M) |
| 70,000 | 2.81M | 4.07M | 3.33M (2.75–4.02M) |

The ratio is 1.13 (0.84–1.52), so the rule says go on, but the two seeds disagree about which is ahead and no gain at all fits too. The price held the rate: 40.1% in training over the last 2,000 updates. "Together" averages the deaths a piece.

### Does it repeat? Seed 54 to 100,000 updates (fixed 24 December, 11:40 UTC, before any of its updates past 4,000)

Seed 61 at 100,000 updates made 1.28 times (1.10–1.50) the Tetrises a life it made at 50,000. That's one start, and the interval leaves out training luck.

- **The run:** seed 54 again, `ALL=100000`, the learning rate falling over the last 25,000. Its state at 4,000 is gone, so its start is redone. `SWIFT=1` is used if it gives exactly the same updates, checked against the networks and logs already stored.
- **One difference from its 50,000 run:** that one met the old price ceiling, 3M Tetrises, for its updates 12,400 to 12,500. The ceiling is 40M now.
- **Judging:** against seed 54 at 50,000 updates, `models/tetris-s24-36-24-96-steady40-54.bin`, both at a 40% rate with the usual search, on replay seeds 61 to 68, 2M pieces each, `raredeaths.py`, eight for each network. Nothing here has been scored on those.
- **It repeats** if the ratio is at least 1.2 and its 95% interval is above 1. **Not repeated** if it's under 1.1. Anything else is small or unsettled. The two starts together are given as the average of the two log ratios, with both shown.
- **No early stop.** The state just before the rate falls, at 75,000, is kept, so that it can be carried on later. (The state kept is the last save before that, from update 74,400.)
- **Also reported:** best 3 above -14.6 by `searchlives.py`, seeds 51 and 52, beside the record player's; Tetris rate, percent of max on 1M pieces (seed 1610), core-hours, main well.

**Result (24 December, 22:49 UTC): it repeats.** 9.92M against 6.30M Tetrises a life, 1.57 times (1.34–1.85). The two starts together: 1.42 (1.27–1.59). With best 3 above -14.6 it makes 16.3M (14.3–18.6M). [Full result](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate).

### Does doubling once more still pay? Seed 54 to 200,000 updates (fixed 24 December, 22:58 UTC, before any of its updates past 75,000; asked by the coordinator 22:57)

**Trained, not judged (25 December, 07:11 UTC).** The coordinator paused it when perfect tens and luck became the main targets. Where it stands:

- **The network** is `models/tetris-s24-36-24-96-steady40-54-200k.bin`: 40.1% Tetrises in 300,000 pieces, 79% of them in column 10. Training's own price ended at 3,581,910 Tetrises, against 3,441,139 at the end of the 100,000 run. [Log](results/tetris-larger-steady40-log-54-200k.csv).
- **The opponent's ten lives** at the usual search are played, by Turbo5: 15.2M Tetrises (14.3–16.1M), 40.1% ([data](results/tetris-steady40-54-long-lives-141-150.csv)). So a pass needs about 18.2M.
- **Left to do:** the price for 40% and the search lines at equal time, about 25 minutes, then ten lives with each search, about 11 core-hours.
- **To train it further:** its full state at 149,800, before the rate falls, is in the store as `turbo7/steady40-seed54-200k-at149800.tar.gz`. Unpack it into `OUT` and run `endless40.sh on OUT 54` with a longer `ALL`.

From 50,000 to 100,000 updates made [1.42 times the life over two starts (1.27–1.59)](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate). A larger network, averaging the weights and a longer finish all failed to beat that at equal time, so length is the one thing still known to help.

- **The run:** seed 54 carried on from its full state at 75,000 updates, where the rate hadn't begun to fall, `ALL=200000`. The learning rate falls over the last quarter, from 150,000. Nothing else changes. Its first updates must match the stored log up to where that run's rate began to fall, if the state was saved early enough to give any. (23:01 UTC: it was, at 74,400. All six rows to 75,000 match, and the network there is the same byte for byte as Turbo14's.)
- **Against** `models/tetris-s24-36-24-96-steady40-54-long.bin`, the same start at 100,000.
- **Player for both:** best 3, one ahead, 16-bit build, the fixed pruner at 90%, boards above log risk -10 searched whole. The present network searches above -14.6 at its own 3664817195.2682433 points a life. The new one plays at its own price for 40% (table on seed 71) and above whatever line takes within 5% of the present one's time, on one core with the rest idle. If its scale of risk needs moving, that's done as for [the averages](#can-a-slow-average-replace-the-falling-learning-rate-in-the-40-recipe-fixed-24-december-1425-utc-before-any-of-its-training-approved-by-the-coordinator-1412). All settings go here before any life.
- **Lives:** [`searchlives.py`](tools/searchlives.py), 2M pieces, on replay seeds 141 to 150 for both, all ten played. A network whose rate over the ten is outside 40 ± 0.5% gets its price put right and is played again. Pooled by inverse variance in logs.
- **It passes** at 1.2 times or more with the 95% interval above 1. **It has mostly levelled off** under 1.1. Anything else is a small or unsettled gain. The ratio's error should be about 4.5%, so a true 1.3 passes about 96 times in 100, a true 1.2 half the time, and no gain almost never.
- **The price partway is reported, and doesn't stop it by itself.** The coordinator asked to hear if it stops growing. It's a poor guide: in the 100,000 run it stood at 6.3M Tetrises at 50,000, 5.6M at 75,000 and 3.4M at the end, yet the life grew by half. And [today](RESULTS.md#a-longer-finish-doesnt-lengthen-the-40-players-life-by-much-if-at-all) it put the longer-lived of two runs 11% lower. I report it about every two hours, and the coordinator decides.
- **Also at the record player's search (added 25 December, 04:20 UTC, at 155,000 updates, before any play of the finished network; asked by the coordinator).** [Seed 54's 100,000 network](RESULTS.md#seed-54s-longer-trained-network-in-its-place-no-better) led by 1.25 times with less search and by 1.03 at this one, so a gain can vanish there.
  - **Which decides what:** the test above, best 3 one ahead on seeds 141 to 150, says whether more training helps. This one says whether there's a new record, and nothing else. If the first passes and this doesn't, longer training helps the usual search only, and the record stays.
  - **Player:** `3@-16+2x3@-12`, the fixed pruner at 90%, every reply valued above -10, `SWIFT=2`, by [`endlessprune.sh`](tools/endlessprune.sh). If the test above needs the new network's scale of risk moved, the same move is used here.
  - **Price:** 2M pieces on play seed 61 at 1.7, 1.85 and 2 times its own, then the factor that gives 40.0%, to two decimals. More than half a point off over all its lives, and it's put right and played again.
  - **Equal time, within 3%** of `steady40-61-long`, as [in that test](#does-seed-54s-longer-trained-network-take-the-endless-record-at-40-fixed-24-december-2252-utc-before-any-of-these-lives-asked-by-the-coordinator): one idle core, five rounds turn about, play seeds 62 to 66. Slower, and its line for one ahead (-16) goes up until it fits; quicker, and its line for two ahead (-12) goes down. All before any life.
  - **Lives:** replay seeds 131 to 140, all ten, against the rows already stored for `steady40-61-long` (37.7M) and `steady40-54-long` (38.9M). They aren't played again. Pooled as they were.
  - **A new record** if the ratio to `steady40-61-long` has its 95% range above 1. The ratio to `steady40-54-long`, its own shorter training, is given too and decides nothing.
  - **What it can see:** the ratio's error is about 6.5%, so a true 1.2 passes about 8 times in 10 and a true 1.1 about 3.
  - **Cost:** about 8 core-hours more, shared with another machine if one is free, once it repeats part of a finished life exactly.
- **Kept:** the full state at 150,000, before the rate falls, so that it can be carried on again.
- **I expect** a pass a little over half the time.
- **One start.** The interval is replay error, not training luck.
- **Cost:** about 35 core-hours to train, 8.5 to 9 hours, and about 6 to judge.

## Does seed 54's longer-trained network take the endless record at 40%? (fixed 24 December, 22:52 UTC, before any of these lives; asked by the coordinator)

[The 43-million player](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) uses seed 61's network at 100,000 updates, `steady40-61-long`. Seed 54's, `steady40-54-long`, did [1.25 times as well with less search (1.05–1.50)](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate) but was level with the usual search. Here it takes the other's place in that player.

- **The same player for both:** `3@-16+2x3@-12`, the fixed pruner at 90%, every reply valued above log risk -10, `SWIFT=2`, by [`endlessprune.sh`](tools/endlessprune.sh). The present network keeps its 1.81 times 3869700486.4553766 points a life.
- **The new network's price,** set as the present one's was: 2M pieces on play seed 61 at 1.7, 1.85 and 2 times its own 3664817195.2682433, then the factor that gives 40.0%, to two decimals. If its rate over all the lives is more than half a point from 40%, the price is put right and the lives are played again.
- **Equal time, within 3%:** each network alone on one core with the rest idle, five rounds turn about, 500,000 pieces a round, play seeds 62 to 66, the same deals to both. If the new one is slower by more than 3%, its line for one ahead (-16) goes up until it fits. If it's quicker by more, its line for two ahead (-12) goes down. All before any life.
- **Lives:** `searchlives.py`, 2M pieces and replays 10, 20, 20, 20, on replay seeds **131 to 140** for both, all ten played whatever the first ones say. The coordinator proposed 121 to 130, but [Turbo4 has 121 to 128](#what-does-less-training-buy-the-40-endless-player-fixed-24-december-1441-utc-before-any-of-these-lives) for the present network with this same search, so its lives there may be read before mine.
- **Together:** the average over the ten seeds of deaths a Tetris, turned over. The ratio's error comes from both networks' errors.
- **The rule:** the new network takes the record if the ratio's 95% range is above 1. Otherwise the present one stays, however good the middle looks. With ten seeds the ratio's error should be about 9%, so it needs about 1.2 to pass; a true 1.25 passes about 7 times in 10.
- **Limits known now:** replay estimates, one network from each start. The pruner was made on seed 54's shorter-trained network, which may suit the new one a little better than the present one. That's a fair part of the player but not of the network.
- **Cost:** about 15 core-hours.
- **Settings, fixed at 23:13 UTC before any life:** the new network's price is 1.77 times its own: 40.29% at 1.7, 39.62% at 1.85 and 39.02% at 2. Its time a move is 1.007 ± 0.017 times the present one's, 144.7 against 143.7 µs on this slower machine, so both keep the same search.

**Result (25 December, 04:17 UTC): the record stays.** 38.9M against 37.7M Tetrises a life, 1.03 times (0.91–1.17), all ten seeds, both at a 40.0% rate. Seeds were shared among three machines after each repeated part of a finished life exactly. [Full result](RESULTS.md#seed-54s-longer-trained-network-in-its-place-no-better).

## Is a longer, gentler finish better in the 40% recipe? (fixed 24 December, 19:08 UTC, before any of its training; approved by the coordinator 19:03)

**Result (22:56 UTC): it doesn't pass.** Falling from 9,750 made 1.04 times the present network's life on the nine fresh seeds (0.95–1.13), against a mark of 1.15. Falling from 4,000 made 0.89 times on the picking seeds (0.74–1.05) and wasn't picked. The price didn't lag in either. The recipe keeps its last quarter. [Full result](RESULTS.md#a-longer-finish-doesnt-lengthen-the-40-players-life-by-much-if-at-all).

Letting the learning rate fall over the last quarter of 19,500 updates makes [1.51 times the life](RESULTS.md#a-slow-average-doesnt-replace-the-falling-learning-rate-which-is-worth-half-as-much-life-again) of keeping it up. Every endless run has used a quarter; nobody has varied it. At the same total cost, is more better?

- **Training:** the benchmark's shape, seed 61, 19,500 updates in all, carried on from the state at 3,900 that gave the stored path. **Two arms** (`FALL=` in [`endless40.sh`](tools/endless40.sh)): *half*, the rate falling from update 9,750, and *all*, from 4,000, where the short start ends. The fall is the same straight line to 3%. Each log must match the stored one up to where its fall begins.
- **Against** `models/tetris-s24-36-24-96-steady40-61-short.bin`, whose rate falls over the last quarter, from 14,625.
- **Player and settings** as in the test below: best 3, one ahead, the fixed pruner, each network at its own price for 40% (seed 71) and above whatever threshold takes within 5% of the present network's time at -14.6. A rate outside 40 ± 0.5% over 2M pieces is put right and run again. If a network's scale of risk needs moving, it's done as there. All fixed before any life.
- **The pick:** the arm with the longer life on replay seeds 47 and 48.
- **Early stop:** if that arm makes less than 0.95 times the present network's life on those two seeds (8.97M, already measured), it ends there.
- **The test:** the picked arm and the present network on nine fresh replay seeds, 101 to 109, all played.
- **It passes** at 1.15 times or more with the 95% interval above 1. The ratio's error should be about 4.5%, so a true 1.25 passes 97 times in 100, a true 1.15 half the time, and no gain about once in a thousand.
- **Also reported, deciding nothing:** the price through each fall, which every log holds, so that a loss can be put down to the price lagging or not; and each network's own training price at the end, since the arms cost the same.
- **If it passes,** a second training seed at 19,500 before any long run is changed.
- **I expect** a pass one time in four. The price is still climbing fast between 4,000 and 10,000 updates, and a low rate may not follow it.
- **Cost:** 8.5 core-hours to train, 6.5 to judge. About 10 in all if it stops early.
- **Settings, fixed at 21:27 UTC before any life:** both runs matched the stored log up to where their falls began (first differences at 9,800 and 4,100). One core, pruned build, four rounds:

| | Training price at the end | Price for 40%, Tetrises a life | Searches above | Time against the present one |
|---|---:|---:|---:|---:|
| Present network, falls from 14,625 | 2,397,911 | 1,910,045 | -14.6 | 40.1 µs |
| *half*, from 9,750 | 2,143,402 | 1,577,278 | -14.4 | 0.977 ± 0.004 |
| *all*, from 4,000 | 1,977,841 | 1,840,271 | -14.4 | 0.972 ± 0.006 |

## Can a slow average replace the falling learning rate in the 40% recipe? (fixed 24 December, 14:25 UTC, before any of its training; approved by the coordinator 14:12)

**Result (19:02 UTC): it fails both ways, and the falling rate is worth 1.51 times the life by itself.** Stopped after the two picking seeds, before the nine fresh ones. [Full result](RESULTS.md#a-slow-average-doesnt-replace-the-falling-learning-rate-which-is-worth-half-as-much-life-again).

Every endless 40% network ends with a last quarter of its updates at a falling learning rate. At 340 pieces [a slow average of the weights](RESULTS.md#a-slow-average-instead-of-a-decayed-finish) beats that finish by about 0.6 points of the most possible without search, and costs nothing. I find no endless network that was ever averaged. If it works here, either the last quarter of training is saved, or the same training gives a longer life. It would also let a long run be judged at any point without a finish.

**The doubt:** at 340 pieces the gain didn't show once search was added (−0.05 ± 0.24 points). Search here touches under a tenth of moves, so it may differ. I'd put a clear gain at one in three.

- **Training:** the benchmark's shape, seed 61, `SWIFT=1 tools/endless40.sh` from random weights, but kept at the full rate all the way (`on OUT 61 19500` with `ALL` left at 50,000). Averages over about 1,000 and 3,000 updates are kept beside it (`AVERAGES=1000,3000`, [`selfprice.c`](src/selfprice.c)) and never used in training. Training is exact from a seed, so to update 14,625 this is the very path of the finished network it's compared with, `models/tetris-s24-36-24-96-steady40-61-short.bin`. Its log must match the stored one to there, or I stop. (15:30 UTC: it does, once carried on from update 3,900 on the four-thread build, as the stored run must have been. The two builds add up in a different order, so the path depends on where one hands over.)
- **What's judged:** the two averages at 14,625 updates, where that network's rate begins to fall, and at 19,500. The network it's compared with is called the finished one below.
- **Player:** best 3, one ahead, with [Turbo9's pruner](#can-a-pruner-make-the-endless-players-search-cheap-fixed-24-december-1111-utc-before-any-labels-or-training) at 90% and boards above -10 searched whole (`PRUNE_BELOW=-10`), 16-bit build. It's the build we'd ship, and quicker to judge. The finished network searches above -14.6. Each average plays at its own price for 40% (table on seed 71), and above whatever threshold takes within 5% of the finished one's time on one core. A rate outside 40 ± 0.5% over 2M pieces gets its price changed and is run again. All settings are fixed before any life.
- **The pick:** 1,000 or 3,000, the one with the longer lives over both lengths together (mean of the logs), on replay seeds 47 and 48. Those seeds are for the pick alone.
- **The test:** the picked average at both lengths and the finished network, on nine fresh replay seeds, 101 to 109, all played whatever the first ones say.
- **Why nine:** a life from one seed carries an error of about 9.5%. Nine bring it to about 3.2% a network and 4.5% for a ratio.
- **Longer life:** the average at 19,500 passes if it lives at least 1.15 times as long as the finished network, with the 95% interval above 1. One truly 1.25 times as good would pass 97 times in 100, one just 1.15 half the time, and one no better about once in a thousand.
- **Cheaper:** the average at 14,625 passes if the low end of its 95% interval against the finished network is above 0.87. One truly as good would pass 87 times in 100, one at 0.9 about 12. That would save a quarter of the updates.
- **Settings, fixed at 18:05 UTC before any life:** at 17:18 the run had matched the finished network's log to 14,600 updates, and the 100,000-update run's all the way to 19,500. One core, pruned build, four rounds:

| | Price for 40%, Tetrises a life | Searches above | Time against the finished one |
|---|---:|---:|---:|
| Finished network | 1,910,045 | -14.6 | 39.4 µs |
| 1,000 updates' average at 14,625 | 2,068,849 | -13.87 | 1.001 ± 0.005 |
| 3,000 at 14,625 | 512,770 | -12.6 | 0.994 ± 0.008 |
| 1,000 at 19,500 | 3,690,889 | -14.93 | 0.965 ± 0.005 |
| 3,000 at 19,500 | 2,149,697 | -14.42 | 1.000 ± 0.005 |

- **Why the thresholds differ:** a network's risk for a safe board is still falling at this stage, so an average, which lags, puts every board higher. `searchlives.py` starts its replays at a fixed risk of -13, and the 3,000 average at 14,625 puts every board above that. So each average's risk is moved by a constant (its last bias), and its price the other way by the same factor. That changes no choice: 300,000 pieces came out the same, count for count, for the three tried. Every network then searches above -14.6.
- **One training run.** The finished network shares its path, so luck in the start cancels, but another seed could differ. A pass is a reason to try it on the longer runs, and I'd ask first.
- **Cost:** about 6 core-hours to train and 4 to 6 to judge.

## Does a larger network live longer? 318,862 weights in one stage (fixed 24 December, 05:22 UTC, before any of these starts)

**Result (14:02 UTC): it fails.** At equal time it makes 6.00M Tetrises a life (5.34–6.74M) against the benchmark's 9.42M (8.25–10.76M), 0.64 times. With the same search it's 1.26 times (1.06–1.50). [Full result](RESULTS.md#a-larger-network-318862-weights-longer-lives-but-the-time-is-better-spent-on-search).

**An extra, planned after that result (14:06 UTC) and unable to change it.** The larger network only had light search. It gets as large a share of moves searched as the benchmark had, best 3 above -15.2 (7.0% of moves against 6.5%), and the benchmark a setting within 5% of its time, set on one core first. Same seeds, tool and build. It asks whether the larger network is worth having when both search a lot. **Fixed at 14:17 UTC, before any life:** the benchmark searches above **-14.925**, 1.00 ± 0.04 of the larger one's time (about 167 µs a move). If its rate or the larger one's over 2M pieces is outside 40 ± 0.5%, its price is changed and it's run again. If the larger one loses here too, size is closed for this player (the coordinator's word). **15:42 UTC:** the benchmark came out at 41.0 and 41.3%, so it plays again at 1.2 times the price. That gives 40.0% over 2M pieces of seed 71, and takes 0.97 ± 0.04 of the larger one's time. The larger one was at 40.2 and 40.3%, so its lives stand. The first pair is reported too.

**The extra's result (16:20 UTC): not settled, and not a loss.** 12.03M (10.56–13.71M) against 10.80M (9.66–12.08M), 1.11 times (0.94–1.32).

In [endless play](RESULTS.md#columns-or-size-both-and-size-more) three times the weights, 37,238 to 115,670, made 4.6 times the Tetrises a life at equal time. Does another step pay as well? Andrew wants to know, and the coordinator asked for about three times the weights.

- **Shape:** 40 filters / 60 row / 40 column / 160 hidden, 318,862 weights, 2.8 times the benchmark's. Every part of its 24/36/24/96 grows by the same five thirds, so that only size changes. 160 also suits the 16-bit build, which needs thirty-twos.
- **Recipe:** `H=40 R=60 C=40 D=160 SWIFT=1 ALL=19500 tools/endless40.sh`, the benchmark's own length and settings.
- **Starts:** seeds 101 to 104, 4,000 updates each, one core each. The lowest that counts goes on, by the benchmark's rule: at least 20% of cleared lines as Tetrises, and at least half of those in columns 1 and 10 together. Not the strongest, because the benchmark's wasn't picked that way either. If none counts, seeds 105 to 108 with `EDGE=1`; then the largest share in columns 1 and 10.
- **Judged with** best 3, one ahead. Each network plays at the price that gives 40% without search, from its own table on seed 71.
- **The stop, at 7,000 updates (36% of the way):** its life there, with the usual search above -10 on replay seed 47, 2M pieces, against the benchmark's recipe at 7,000 updates: seeds 54 and 61, judged the same way. None has started lowering its learning rate by then. **It stops if it makes fewer Tetrises a life than the two together** (their geometric mean). Those starts differ a lot this early, so both are reported.
- **The end, at 19,500,** against `models/tetris-s24-36-24-96-steady40-61-short.bin`, replay seeds 47 and 48, 2M pieces each:
  - **Same search:** above -10 for both. The benchmark's is measured, 4.07M (3.39–4.88M).
  - **Equal time:** the benchmark searches at a lower risk until its time a move is within 5% of the larger one's at -10. That's timed side by side on an idle machine, both with `SWIFT=2`, before any life at that setting is estimated. Then lives for it with the same tool, seeds and build.
  - **It passes if it lives longer at equal time by more than two standard errors** of the log ratio. If it only wins with the same search, it's worth it when time is free.
- **What two errors leaves out:** they're replay error. One finished network a side says little about training luck, so a small win would need a second start.
- **It may be judged early.** A larger network may need more updates. If it's still gaining fast at the end that will be said, and a longer run is a new question.
- **Timed first,** with seeds 1 to 5, not used: an update takes 1.5 s on one core with four side by side, and 0.4 s on four. So about 7 core-hours for four starts and 7 for the rest: 14, or 21 if a second four is needed, and 5 or so to judge.
- **Turbo15's three networks come first when they land.** Training pauses while they're timed and raced.
- **Starts (08:24 UTC, before any life at 7,000 is estimated):** one of four counts. Columns 1 and 10 have 12%, 0%, 68% and 1% of the Tetrises for seeds 101 to 104, and all four make 45–55% of their lines as Tetrises. Seed 103 goes on. At 7,000 updates its training price is 255,256 Tetrises a life; the benchmark's starts had 160,488 (54) and 76,973 (61). That's the network's own guess, so the stop goes by the replayed lives.
- **The stop's tool changed at 10:00 UTC, before any life was seen:** `raredeaths.py` ends a replay when the risk falls below -11. At 7,000 updates the benchmark's two starts were never that safe in 300,000 pieces, and the larger network only 7% of the time, so replays hardly ended. An hour of it was thrown away. All three now go by `searchedlives.py`, with the same prices, search, seed and pieces.
- **The stop's result (11:02 UTC): it goes on.** At 7,000 updates it makes 872,000 Tetrises a life (645,000–1,180,000), against 562,000 (447,000–707,000) for seed 54 and 205,000 (177,000–239,000) for seed 61. That's 2.6 times the two together (1.8–3.6), all at 40% and with the same search, so not at equal time. [Data](results/endless-larger/lives-at-7000.csv). Training went on beside the check from 10:08, on the coordinator's word; the file judged was already fixed.
- **At 19,500 the tool follows the boards:** each life is estimated by `raredeaths.py` if the network's risk is below -11 for at least half of 300,000 greedy moves, and by `searchedlives.py` if not. That's checked before any life there is estimated.
- **Changed at 13:23 UTC, training done, before any life at 19,500 is estimated:** all lives there use [`searchlives.py`](tools/searchlives.py) instead, which came after this plan. It has a fourth stage and about half the error, starts from boards above -13 whatever the search, and has agreed with the older tool where both were used. It replaces the line above. Replay seeds 47 and 48 and 2M pieces a seed stay, on the 16-bit build, for three players: the larger network above -10, and the benchmark above -10 and at the equal-time setting. The benchmark's 4.07M from the older tool is kept beside its new figure.
- **At 19,500 updates (12:58 UTC):** 40% costs a price of 3,496,598 Tetrises a life. Column 10 has 78% of its Tetrises and column 9 has 18%. On 1M other pieces it makes 40% with and without search.
- **Timing with four cores busy was too noisy to use** (the same setting read 52 to 90 µs), so equal time is set on one core with the others idle, the networks in turn.
- **Equal time, fixed at 13:26 UTC before any life:** the benchmark searches above **-14.6**. It takes 0.960 ± 0.020 of the larger network's time at -10 (71 µs a move against 74), 0.83 at -14.5 and 0.45 at -10.


## Is it the columns or the size? The same weights with columns (fixed 24 December, 03:46 UTC, before any of these starts)

**Result (05:10 UTC): both, and size more.** 893,000 Tetrises a life (768,000–1,038,000) at equal time: 2.1 times rows only, and the benchmark makes 4.6 times as many again. [Full result](RESULTS.md#columns-or-size-both-and-size-more).

[Rows only](RESULTS.md#rows-only-at-a-40-tetris-rate-about-a-ninth-of-the-tetrises-at-equal-time) makes a ninth of the benchmark's Tetrises a life at equal time, but it lost its columns and two thirds of its weights together. This gives the columns back at the small size. Agreed with the coordinator.

- **Shape:** 14 filters / 22 row / 16 column / 48 hidden, 37,238 weights against rows only's 37,034. It's roughly the benchmark's 24/36/24/96 scaled down.
- **Changed at 03:50 UTC, before any start had got anywhere:** the first shape, 14/20/14/54, can't run on the fast build, whose sums need a hidden layer in sixteens. The check for that never fired (`D` isn't known to the preprocessor), so three starts stopped at once and the fourth ran on wrong sums for a minute and a half. All four were thrown away, and the check is mended. Every shape used before was in sixteens.
- **Recipe:** as for rows only: `H=14 R=22 C=16 D=48 SWIFT=1 ALL=19500 tools/endless40.sh`, 4,000 updates a start, then on to 19,500.
- **Starts, eight at most, by the same rule:** seeds 91 to 94. The lowest that counts goes on: at least 20% of cleared lines as Tetrises, and at least half of those in columns 1 and 10 together. If none counts, seeds 95 to 98 with `EDGE=1`. If none of those does, the start with the largest share in columns 1 and 10 goes on, reported as that. If none of the eight makes 20%, it stops as a failure. The number that count is reported: it was 3 of 4 for the benchmark, 0 of 4 and then 1 of 4 with `EDGE=1` for rows only.
- **Judging, as for rows only:** the price that gives 40% without search, from a table on seed 71; rates with and without search on 1M pieces; lives on replay seeds 47 and 48, 2M pieces each. Same search is best 3 above -10, by `raredeaths.py`. Equal time is best 3 above whatever threshold takes 0.95 to 1.05 of the benchmark's time at -10, set on an idle machine before any life is estimated, by `searchedlives.py`.
- **What the equal-time figure will mean:**
  - **2.7M or more:** level with the benchmark. The columns are what rows only lacked, size hardly matters, and this is a cheaper long-lived player.
  - **650,000 or less:** within 1.5 times of rows only's 435,000, or below it. Size is what matters.
  - **Between:** both matter, and the two ratios say how much each.
- **One finished network,** so training luck isn't measured.
- **Expected:** between, about 1 to 1.5M.
- **Settings, fixed at 04:31 UTC before any life was estimated:** seeds 92 and 93 count of the first four, so two of four and no `EDGE=1`. Seed 92, the lower, went on. At 19,500 updates it has 79.6% of its Tetrises in column 10, and its price is 127,324 Tetrises a life. On 1M other pieces that gives 40.3% with and without search. At -10 it takes 0.50 of the benchmark's time a move; equal time is above **-11.5**, the same threshold as rows only.
- **Time:** it should end before Turbo15's three networks arrive about 06:00. If it runs over, their timing comes first.

## Do long lives need the columns? Rows only in one stage at a 40% rate (fixed 24 December, 00:20 UTC, before any of these starts)

**Result (03:50 UTC): worse.** At equal time rows only makes 435,000 Tetrises a life (392,000–484,000) against 4.07M, and 266,000 (244,000–290,000) with the same search. [Full result](RESULTS.md#rows-only-at-a-40-tetris-rate-about-a-ninth-of-the-tetrises-at-equal-time).

At 340 pieces a network that reads the board [by rows only](RECIPE.md#rows-only-at-full-length) loses little and is quicker. Does that carry over to endless play, with [the one-stage recipe](#an-independent-start-at-a-40-tetris-rate-fixed-23-december-1429-utc-before-any-of-these-starts)? Requested by the coordinator.

- **Recipe:** [`tools/endless40.sh`](tools/endless40.sh) as it stands, with the shape 16 filters / 24 row / no columns / 64 hidden: `H=16 R=24 C=0 D=64 SWIFT=1 ALL=19500`. Everything else is as in the second start's short finish: 4,000 updates a start, then on to 19,500, the learning rate falling over the last 4,875.
- **37,034 weights, not 32,809.** The survival output stays, because this rule can't weigh a landing's risk without it. So does the residual layer, so that only the shape changes.
- **Two things change at once,** the columns and the size (115,670 weights to 37,034). If it does worse, this can't say which did it.
- **Tried before this was written:** seed 41 for 300 updates, to see that it runs. It isn't used.

**Starts:** seeds 81 to 84, 4,000 updates each, one core each. The rule is the second start's, exactly:

1. A start counts if at least 20% of the lines it clears in 300,000 pieces of clean play are Tetrises, and columns 1 and 10 together have at least half of its Tetrises. The lowest seed that counts goes on. Strength isn't looked at.
2. If none counts but at least one makes 20%, seeds 85 to 88 do the same with `EDGE=1`. If none of those counts either, the start with the largest share in columns 1 and 10 goes on, and the result is reported as that.
3. **If none makes 20% Tetrises, it stops there** and is reported as a failure of rows only with this recipe.

**The starts (00:33 UTC): none counts, so seeds 85 to 88 run with `EDGE=1`.** All four make Tetrises, so rule 3 doesn't apply, but none has settled on an edge. Share of Tetrises by column, 300,000 pieces each:

| Seed | Tetris rate | Column 1 | Column 10 | Together | Largest column between |
|---|---:|---:|---:|---:|---:|
| 81 | 49.3% | 21.7% | 22.9% | 44.6% | 9.0% (3) |
| 82 | 51.2% | 8.2% | 24.4% | 32.6% | 11.7% (8) |
| 83 | 50.5% | 15.9% | 16.6% | 32.5% | 14.7% (6) |
| 84 | 51.2% | 26.2% | 9.6% | 35.8% | 10.8% (3) |

**The second starts (00:54 UTC): seed 87 goes on.** It's the only one of the four that counts, with 49.2% Tetrises and 99.9% of them in column 10. The other three make 0.0 to 0.1% Tetrises after 4,000 updates: with a Tetris elsewhere paid only 300, they never found them. All eight starts are part of this recipe's cost.

**Judging, against the second start's short finish,** `models/tetris-s24-36-24-96-steady40-61-short.bin`, 19,500 updates: 4.07M Tetrises a life (3.39–4.88M) by replay on seeds 47 and 48.

- **Its price in play** is set as theirs was: the price that gives 40% without search, from a table of rates on seed 71. The rate with search is then measured on 1M other pieces. Both rates are reported.
- **Same search:** the 3 best landings, one ahead, when log risk is above -10. Replay seeds 47 and 48, 2M pieces, both together.
- **Equal time a move:** the quicker network starts its search at a lower risk, until its time a move is within 5% of the other's at -10. That's set on an idle core with `SWIFT=1`, both taking turns, before any life at that setting is estimated. Then the same replays.
- **At equal time it's level** from 2.7M to 6.1M, within 1.5 times either way. Under 2.7M it's worse, over 6.1M better. Replay error is about 10% on each side, and one start each says little about training luck, so a narrower band would claim too much.
- **Settings, fixed at 01:55 UTC before any life was estimated:** seed 87 finished at 19,500 updates with 96.5% of its Tetrises in column 10. Its price is 77,321 Tetrises a life, from the table; on 1M other pieces that gives 39.6% without search and 39.7% with it. At -10 it takes 0.42 of the other network's time a move, so for equal time it searches above **-11.5** (0.956 ± 0.004, a core each, 300,000 pieces a time). Below about -12 it would search on nearly every move, at six times the time.
- **The equal-time replays had to change (03:00 UTC), before they gave any figure.** Starting where the search starts, at -12, they found 2 and 3 risky spells in 2M pieces, and a replay hardly ever ends, because this network's risk is seldom below -13. I stopped them unfinished. [`tools/searchedlives.py`](tools/searchedlives.py) is made for that: it searches in the ordinary play too, so it picks its own first level. Same seeds, 2M pieces each. As a check, 60M pieces of direct play at the same setting, seed 91. Seed 47 with the same search had already finished, at 276,000.
- **Expected:** worse with the same search, perhaps 1 to 2M, and near the lower edge at equal time. Lives have grown steeply with size before ([five times from 13,342 to 51,898 weights](RESULTS.md#tetrises-per-life-against-size)).
- **Cost:** about 3 core-hours with the judging.

## A better 1,000-piece player, and what a death costs beyond the plan (fixed 23 December, 14:11 UTC, before any scored race)

The [record at 1,000 pieces](RESULTS.md#the-previous-best-at-1000-pieces) is Tetris-only 1 at .0003. Two things may beat it: the networks taught since, and a better price for a death.

**A death early in a long race is underpriced.** The networks plan 340 pieces, so with 900 left a death costs them at most what 340 pieces are worth, not 900. In the stored races of Tetris-only 1 and the two playout-taught networks, 2.3 to 2.9% of races die with more than 340 pieces left. That costs 1.1 to 1.4 Tetrises a race. Deaths after that cost 0.2 to 0.3 altogether. So at best about 1 Tetris a race is there to win, less what playing safer costs.

- **The idea:** with more than 340 pieces left, a board's value gets the chance of surviving the plan, by the network's own survival output, times what the pieces after the plan are worth: `LATER_WORTH` points for each. Built with `-DLATER=1`. At 0, play is unchanged. The full worth is about 88 (71.6 Tetrises in 1,000 pieces).
- **Why less than 88 may be best:** that output learnt from play without search, which dies far more often, and the later teaching changed the layers under it without training it. Eight test races at 88 on block 0 made fewer Tetrises.
- **Not tried before, as far as I can find.** Several networks were trained with a price on a life, and the dials choose one. Those trail Tetris-only 1 by about a Tetris at 1,000 pieces.

**Step 1, choosing, on blocks 0–7:** 2,048 races of 1,000 pieces each, once, the same pieces for all, with Tetris-only 1's pruner and table, `PRUNE=99,.8`, up to three ahead, at a price of .00037.

| Arm | Network | `LATER_WORTH` |
|---|---|---:|
| LP | `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin`, the 340-piece record's | 0 |
| B15 | `models/leaves/tetris-only-1-both-play15.bin` | 0 |
| LP-9 | as LP | 9 |
| LP-22 | as LP | 22 |
| LP-44 | as LP | 44 |

- `play5` isn't raced: it's level with `play15` at 340 pieces and made the same way. These races can't tell such twins apart.
- **Measure:** Tetrises a race, paired, luck out, judged by taught seed 1 without search. The error on a difference should be about ±0.12.
- **Network:** LP, unless B15 leads it by more than 2 standard errors.
- **Worth:** the one with the most Tetrises, luck out, if it leads 0 by more than 2 standard errors. Otherwise 0. Three tries flatter the best of them, so step 2 decides.

**Step 2, checking, on blocks 8–23,** where the choice wasn't made: 4,096 races of the chosen player against Tetris-only 1 at .0003, and, if a worth was chosen, against the same network at 0 as well.

- **Equal time by the clock:** the price is set on block 60 by races taking turns on each core, to within 3% of Tetris-only 1's time a move. The scores there aren't looked at. Evaluations a move are given beside it.
- **The worth is kept** if it still leads 0 by more than 2 standard errors here.
- **A record attempt is proposed** if the player that's left leads Tetris-only 1 by at least 0.25 here. 4,096 reserved races give about ±0.09, so that would be nearly 3 standard errors.
- **Beside every score:** plain difference, Tetris rate, NES score, average luck, topping out, and deaths by how many pieces were left.
- No partial results are read. No reserved blocks are used.

**Done, 18:15 UTC: no record attempt.** Step 1 chose LP with no death price; 9, 22 and 44 all scored below it. Step 2 at .0004: +0.242 ± 0.088 with luck out, under the 0.25 set above ([results](RESULTS.md#the-340-piece-records-network-at-1000-pieces-not-confirmed)).

## Fewer early deaths at 1,000 pieces (fixed 23 December, 18:21 UTC, before any scored race)

Deaths with more than 340 pieces left cost Tetris-only 1 and its successors 1.1 to 1.4 Tetrises a race, because their networks plan only 340 pieces. Two ways to get some of that back, in the coordinator's order.

**1. Two players in one race, no training.** A dial prices a death by all the pieces left, but makes fewer Tetrises when it lives: 71.5 to 71.7 a surviving race for the two smaller ones, against 73.1. So it might take the early pieces, or only the dangerous boards among them. Not tried before, as far as I can find.

- **The dial:** `models/tetris-s24-36-24-96-high-dial-1.bin` with its own pruner at `PRUNE=99,.8`, its best 6 landings two ahead with 1 reply, each life priced at the Tetrises still to come. It takes 3.07 ms a move where the network below takes 3.18 and Tetris-only 1 3.10 (24 races each, block 60, taking turns, scores not looked at).
- **The network for the rest:** `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` at .0004, as in the section above (LP). `-DPARTNER=1` in [`src/race.c`](src/race.c) puts the two together. With the dial never on or always on, four races came out the same as each player alone.

| Arm | The dial moves when |
|---|---|
| D340 | more than 340 pieces are left |
| D600 | more than 600 are left |
| H12 | more than 340 are left and the stack is 12 rows or higher (about 29% of those moves) |
| H14 | the same at 14 rows (about 10%) |

- **Choosing, blocks 0–3:** 1,024 races an arm, paired with LP's stored ones, luck out by taught seed 1. LP's were at .00037, about 3% more time. An arm more than 2 standard errors behind LP stops. The best two of the others play blocks 4–7, and the one with the most Tetrises over all 2,048 goes on, if it's ahead of LP.
- **Checking, blocks 8–23:** 4,096 races, paired with the stored ones of LP and Tetris-only 1. Neither the arms nor anything else in this section was chosen there, though LP's lead over Tetris-only 1 there, +0.242 ± 0.088, is known.
- **A record attempt is proposed only if** it leads Tetris-only 1 by at least 0.25 and LP by more than 2 standard errors, both luck out. Without the second, luck alone could lift LP's own lead over the mark. Time a move is checked on block 60 and must be within 3% of Tetris-only 1's, or the price is changed first.

**2. Is the network's survival output wrong for searched play?** That decides whether it's worth teaching. LP plays 1,024 races of its own on blocks 64–67. For every tenth board with 680 or more pieces left, its output for surviving 340 pieces is set beside whether the race did.

- **Boards are grouped by the chance of dying it gives.** In each group, deaths seen over deaths predicted, with errors by race.
- **The guess holds** if that ratio is under 0.67 or over 1.5, by more than 2 standard errors, in the groups that hold most of the predicted deaths. Then a survival output is taught from searched races, with a plan of its own.
- **It's out** if the ratios are within that range. Then the output isn't why the death price failed, and nothing is trained.

**Beside every score:** plain difference, Tetris rate, NES score, average luck, topping out, deaths by pieces left. No partial results are read. No reserved blocks.

**First results, 19:21 UTC.** Three arms stop, over 2 standard errors behind LP on blocks 0–3 with luck out: D340 by 0.61 ± 0.15, D600 by 0.33 ± 0.16, H12 by 0.33 ± 0.16. H14 is level, −0.02 ± 0.15, and plays blocks 4–7. The survival output is wrong: it gives a 24.7% chance of dying within 340 pieces, and 1.8% did (ratio 0.07 ± 0.01, much the same in every group).

### The dial's risk as the network's survival output (fixed 19:24 UTC, before any scored race)

The larger dial's own chance of dying is far nearer: 0.8% where 1.8% died, and it ranks boards better. So it's copied.

- **The fit:** only the 65 weights of LP's survival output. Everything else is frozen, so its values and its time a board don't change. The labels are the dial's chance of dying, with a life priced for the pieces left, on 950,000 boards one or two random landings after those of LP's own races on blocks 64–66 (`SPREAD=20`, [`src/alive.c`](src/alive.c)). On block 67's boards the copy's correlation with the dial is 0.95.
- **Corrected at 19:27 UTC, before any scored race:** the file first pushed for this was wrong. Its sign was turned and it was fitted on the layer before the one this output reads. The one there now gives the fit's own chances on all 317,000 test boards, and 0.89% on block 67's played boards against the dial's 0.93%.
- **The races:** `LATER=1` as [above](#a-better-1000-piece-player-and-what-a-death-costs-beyond-the-plan-fixed-23-december-1411-utc-before-any-scored-race), at .0004, with `LATER_WORTH` 44, 88 and 176. The full worth is 88. The dial gives about half the deaths that searched play has, so 176 may be nearer. 1,024 races each on blocks 0–3 against LP's stored ones.
- **Then the same rules as in step 1:** over 2 standard errors behind LP stops, the best two of the rest (H14 counts as one of them) play blocks 4–7, and the best over all 2,048, if ahead of LP, is checked on blocks 8–23 at equal time.
- That's seven arms in all on blocks 0–3, so the best one's lead there will flatter it. Only blocks 8–23 count.

**Done, 21:28 UTC: no record attempt by the rule.** H14 stopped at −0.03 ± 0.12 over blocks 0–7. Of the death prices, 176 stopped, and 44 was the best over blocks 0–7, +0.10 ± 0.12. On blocks 8–23 it leads Tetris-only 1 by +0.365 ± 0.081, over the 0.25, but LP by only +0.123 ± 0.086, under 2 standard errors ([results](RESULTS.md#fewer-early-deaths-at-1000-pieces)).

## Second record attempt at 1,000 pieces (fixed 23 December, 21:30 UTC, before any race; approved by the coordinator at 21:29)

**The earlier rule wasn't met, and this is an exception to it, made after seeing the result.** [The plan above](#fewer-early-deaths-at-1000-pieces-fixed-23-december-1821-utc-before-any-scored-race) allowed a record attempt only if the player led Tetris-only 1 by at least 0.25 and also the same network without the death price by more than 2 standard errors. On blocks 8–23 it led by +0.365 ± 0.081 and by +0.123 ± 0.086. Turbo2 had added the second condition. The coordinator dropped it for this one attempt. The reason: that condition is about whether the death price is worth having. Who the best player is depends only on the lead over the record player.

| | Candidate | Current record player | Beside it |
|---|---|---|---|
| Network | `models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin` | `models/taught/tetris-only-1-24000-avg3000.bin` | `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` |
| Death price, `LATER_WORTH` | 44 | none | none |
| Price | .0004 | .0003 | .0004 |

- **All three:** `models/pruner/tetris-only-1-24000-avg3000-medium.net` at `PRUNE=99,.8`, `models/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt`, up to three ahead. Built as the record player, with `-DLATER=1` for the two new ones.
- **Races:** 4,096 of 1,000 pieces each, once, on blocks 138–153. **Used once before at 1,000 pieces,** to confirm the current record player against the one before it. Its stored races from then are its side here. Neither the candidate nor any part of it was trained, chosen or tried there. Blocks 116–131 have been used twice.
- **The one test:** Tetrises a race, candidate less record player, paired, luck out, judged by taught seed 1 without search. It's the new best player if the lead is more than 2 standard errors. Expected error ±0.08.
- **Reported beside it:** the plain difference, and if it's more than 2 of its own errors from the other, that's said. Also Tetris rate, NES score, topping out, deaths by pieces left, average luck, evaluations a move.
- **The third player can't become the record from this run,** whatever it shows. It's there to learn whether the death price helps.
- **Equal time:** the candidate takes 0.990 ± 0.015 of the record player's time a move and the third 0.977 ± 0.013, by 192 races each on block 60, taking turns.
- **One run. No partial results are read, nothing is chosen from these races,** and whatever they show is published.

**Done, 23:10 UTC: it passes, a new record.** +0.333 ± 0.079 Tetrises with luck out and +0.47 ± 0.17 plain ([results](RESULTS.md#1000-pieces-confirmed)). Over the same network without the death price it's +0.141 ± 0.083, so the price itself still isn't shown to help. The three ran interleaved, not the third one afterwards, which changes no score. **Blocks 138–153 have now been used twice at 1,000 pieces.**

## The larger dial at 1,000 pieces with a cheaper life (fixed 23 December, 19:51 UTC, before any scored race)

The [larger dial](RESULTS.md#the-larger-dial-with-search-confirmed-at-10000-pieces) is the best at 10,000 pieces. At 1,000, playing until 340 or 600 were left with the 340 record's network (LP) after that, it lost by 0.61 ± 0.15 and 0.33 ± 0.16 (D340 and D600 [above](#fewer-early-deaths-at-1000-pieces-fixed-23-december-1821-utc-before-any-scored-race)). There each life was priced at all the pieces left. Is that too careful?

- **Two arms,** D340 with a life priced at a half and at a quarter of the pieces left (`LIFE_SHARE=.5` and `.25`, in [`src/dialvalue.h`](src/dialvalue.h)). Everything else is as D340: its best 6 landings two ahead with 1 reply, its own pruner at `PRUNE=99,.8`, then LP at .0004.
- **Checked:** at 1 the switch changes nothing. The two together match each player alone when one makes every move. Four of LP's stored races come out the same here, luck included.
- **Time:** the dial's best 6 take 1.04 times LP's at .00037 on 48 races each of block 60, taking turns, scores not looked at ([times](results/larger-1000/timing.csv)).
- **Races:** 1,024 an arm on blocks 0–3, paired with LP's stored ones at .00037, luck out by taught seed 1. The error should be about ±0.15.
- **Rule:** if neither arm is ahead with luck out, this stops. An arm that's ahead plays blocks 4–7, and the coordinator decides on more. These two are the ninth and tenth arms tried on blocks 0–3, so a small lead there means little.
- **My guess: neither is ahead.** The dial's Tetris rate without search hardly moves at these prices, 68.6 to 68.9%, so a cheaper life can't buy many Tetrises.
- Plain difference, NES score, Tetris rate and topping out are given beside it. No partial results are read. No reserved blocks.
- **Not run:** the dial alone for all 1,000 pieces. It was planned here at 19:49 UTC and stopped at the coordinator's word within a minute, unread.

**Done, 20:11 UTC: both lose, so this stops.** The larger dial doesn't help at 1,000 pieces at any price of a life tried. Blocks 0–3, 1,024 races each, the same pieces for all ([races](results/larger-1000/races.csv)):

| Until 340 are left | Tetrises, luck out | less LP, luck out | less LP, plain | NES score, % of max | Tetris rate | Topped out | with over 340 left |
|---|---:|---:|---:|---:|---:|---:|---:|
| LP alone | 71.99 ± 0.13 | | | 75.92 | 74.7% | 20.0% | 2.2 ± 0.5% |
| Dial, a life at half the pieces left | 71.07 ± 0.15 | **−0.92 ± 0.20** | −1.34 ± 0.40 | 74.62 | 74.1% | 20.9% | 3.5 ± 0.6% |
| Dial, at a quarter | 70.71 ± 0.18 | **−1.29 ± 0.21** | −1.51 ± 0.42 | 74.36 | 74.4% | 24.0% | 4.8 ± 0.7% |

- A cheaper life is worse than the full one, which lost by 0.61 ± 0.15. It dies early more often, and its races that live still make fewer Tetrises than LP's.
- Average luck was +87, −415 and −178 points a race, each ± about 290.
- The dial took 1.04 times LP's time on its moves.

## How long does the larger dial live with search at 54 to 64%? (fixed 23 December, 20:28 UTC, before any life)

**Done, 23:40 UTC: about 127,000 Tetrises a life at 60% and 458,000 at 54% with the usual search, against 60,000 and 184,000 without. Not one curve** ([results](RESULTS.md#the-dial-for-high-tetris-rates-played-endlessly-with-search)). At 60% direct play backs the replays (45 deaths, 47 predicted). At 64% it doesn't quite (84, range 85–126), so 30,500 from direct play is quoted there. A straight line misses by up to 1.7 times.

Played endlessly without search, `models/tetris-s24-36-24-96-high-dial-1.bin` makes about 60,000 Tetrises a life at a 60% Tetris rate and 184,000 at 54% ([lives](results/dial/larger-high-plan.md)). How many with search? And do our endless players' lives follow one curve against the Tetris rate? 50% can't be done: at its dearest life this dial still plays at 52.7%.

**Two searches,** set by time alone on 200,000 pieces each, one core. The [40% players](RESULTS.md#more-search-for-the-115670-weight-dial) have the same two: the usual one costs 1.01 times playing without search, the wider one 1.44.

| Rate | Usual: best 3, one ahead, when log risk is above | Times no search | Wider: best 6, one ahead, above | Times no search |
|---:|---:|---:|---:|---:|
| 64% | -6 | 1.21 | -6 | 1.40 |
| 60% | -7 | 1.06 | -8 | 1.57 |
| 54% | -9 | 1.09 | -9.5 | 1.33 |

The levels differ because this network's risk has a floor, about -9 at 60% and -10 at 54%, that nearly every board sits on. Above -10, the usual level at 40%, it would search almost every move at 60%.

- **Estimates:** [`tools/searchedlives.py`](tools/searchedlives.py), 4M pieces of play a setting, replay seed 47. Prices come from [the table](results/dial/rate-table-larger-high-1.csv) without search. The Tetris rate given is the one measured with search.
- **Direct check, all to the end whatever the estimates say:** the usual search at 64%, 40M pieces, and at 60%, 100M pieces, on fresh streams. An estimate is backed if the deaths seen are within the 95% Poisson range of those it predicts. If not, the direct figure is the one to quote.
- **One curve?** The logarithm of Tetrises a life against the rate, usual search, 115,670 weights only: this dial at 64, 60 and 54%, the other dial at 40 and 35%, mean of its two seeds. It's called one curve if a straight line through the five misses none by more than 1.3 times. If it bends, the bend is described and no line is quoted. The 27% players are half the size, so they're shown beside it, not fitted.
- One training seed of this dial, so nothing here says how much training runs differ.

**Added at 22:00 UTC, with only the three usual estimates read:** Turbo5 found that at 40%, searching more boards beats searching more landings at the same time. So each rate also gets best 3 with a lower level, at about the wider search's time: above -8.15 at 60%, -9.75 at 54% and -6.25 at 64%. Same estimates, same seed. Timed on two streams of 200,000 pieces, in µs a piece:

| Rate | No search | Best 6 (level) | Best 3, lower levels |
|---:|---:|---:|---|
| 64% | 65 | 92 (-6) | 85 (-6.2), 96 (-6.3), 578 (-6.6) |
| 60% | 68 | 108 (-8) | 91 (-8.1), 117 (-8.2), 129 (-8.3), 1,209 (-8.5) |
| 54% | 65 | 89 (-9.5) | 81 (-9.6), 85 (-9.75), 107 (-9.85) |

There's little room to go lower: once the level reaches the floor, nearly every board is searched. The time then rises more than tenfold.

## The one-stage recipe at a high Tetris rate, for 10,000 pieces (fixed 23 December, 23:57 UTC, before any of these starts)

The [one-stage recipe](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate) makes 1.4 times the Tetrises a life of the dials at a 40% rate, for the same updates. Does it also beat our best 10,000-piece player, the [larger dial](results/dial/larger-high-plan.md)? And does it live longer at the same rate? Turbo11 trains one at 60% beside this one, the same but for the rate, and the two may share a start.

**The rate to hold is 65%, not 70%**. The recipe holds play without search. The larger dial's 69.6% at 10,000 pieces is with search. Without it, its finished races are at 65.0% (216 of [these](results/dial/larger-high-gate.csv)), and its [rate table](results/dial/rate-table-larger-high-1.csv) at the prices of a race gives 65.0% as well. No price in that table gives more than 68.9%.

**Settings,** [`endless40.sh`](tools/endless40.sh) with `AIM=.65 LEAST=10 GAIN=6 SWIFT=1 ALL=42900`:

- **Floor: a life worth 10 Tetrises, not 300.** The table puts a life at about 260 at 65%, so 300 would block it. The start stays 1,000.
- **The price moves 6% for each point the rate is off, not 2%.** Near 65% the rate moves about 1.3 points for each factor of e in the price, against about 6 at 40%. It still moves by at most a factor of 2 in 500 updates.
- **42,900 updates,** as many as the larger dial and the network it grew from (19,500 + 23,400), the learning rate falling over the last quarter. Everything else as at 40%.

**Starts:** seeds 71 to 74, 4,000 updates each. One counts if at least 20% of its lines are Tetrises and columns 1 and 10 together have at least half of them. The lowest seed that counts goes on. If none does, seeds 75 to 78 with `EDGE=1`, then the largest share in those columns. While the price is on its floor the target changes nothing, so these starts would do for 60 or 70% too.

**The starts (00:34 UTC, 24 December): seed 71 goes on.** 300,000 pieces each, without search, with the price on its floor of 10 since about 3,500 updates:

| Seed | Tetris rate | Column 1 | Column 10 | Together | Largest column between |
|---|---:|---:|---:|---:|---:|
| 71 | 54.4% | 30.2% | 24.1% | 54.3% | 7.5% (3) |
| 72 | 51.6% | 13.6% | 57.7% | 71.3% | 5.2% (8) |
| 73 | 56.0% | 26.8% | 22.7% | 49.5% | 10.0% (6) |
| 74 | 63.0% | 29.5% | 49.2% | 78.7% | 4.0% (8) |

71 counts narrowly and is the lowest that does. 74 looks the best placed, with the highest rate and the clearest well, but the rule doesn't look at that and it stays as written.

**Can the price hold the rate?** A look at 12,500 updates, over the last 2,000:

- **Holds:** the price is off its floor and clean play averages within 1 point of 65%. It trains on.
- **Stops:** still on the floor and under 60%.
- **Anything else:** it trains on to 20,000 and must hold by then, or it stops.

**It doesn't hold, so it stops (01:17 UTC, 24 December).** The player never got good enough to reach 65%. The price sat on its floor of 10 from 3,500 updates to the end, so it never had anything to hold ([log](results/one-stage-65/log-71.csv)). Rates without search:

| Updates | Clean play, last 2,000 updates | Price |
|---:|---:|---:|
| 12,500 | 61.3% | 10 |
| 20,000 | 62.3% | 10 |

From 14,500 updates on it stayed between 61 and 63%. The larger dial makes 68.8% at about that price ([table](results/dial/rate-table-larger-high-1.csv)). Two things this doesn't settle: the learning rate hadn't begun to fall, which usually adds some, and seed 71 was the weakest kind of start that counts, with its well split between columns 1 and 10 to the end. Seed 74 made 63.0% at 4,000 updates, more than 71 did at 12,500.

**Seed 74 goes on instead, once (fixed 01:20 UTC, 24 December, before it trains on).** It was picked after seeing all four starts and 71's failure: it had the highest rate and the clearest well. So a win is this network's, not the recipe's. To credit the recipe takes fresh starts, under a rule that takes the strongest, fixed before them.

- **Same settings and the same looks, but stricter:** at 12,500 updates it stops if the price is still on its floor, whatever the rate. Otherwise it needs to be within 1 point of 65%, there or at 20,000.
- **If it stops, this is closed.** If it holds, the first read and what follows are as below.

**Seed 74 stops too, so this is closed (01:43 UTC, 24 December).** It averaged 64.0% without search over the last 2,000 of its 12,500 updates, flat since about 7,000, with the price on its floor all along ([results](RESULTS.md#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there)). Nothing below was run.

**Is it how far it looks ahead? (fixed 01:46 UTC, 24 December, before the run)** The recipe looks 100 pieces ahead and the larger dial 333. Seed 74 from random weights again, everything the same but `LOOK=.997`, to 12,500 updates, once.

- **It goes on only if** the price is off its floor there with the rate within 1 point of 65%, or the rate is at least 66.0%, 2 points over seed 74's 64.0%. Without search, over the last 2,000 updates.
- **Otherwise it's closed,** and looking further ahead isn't what was missing, at least not on its own.
- **It isn't the same luck:** the seed gives the same first weights and pieces, but the runs part at once. Looking further also makes a death cost more beside its price, because the pieces that would have followed count: about 22 Tetrises against 7.
- **Times:** 4,000 updates by about 02:20, the look by about 02:45.

**Closed, 02:42 UTC: 62.2%, with the price on its floor all along** ([results](RESULTS.md#one-stage-from-random-weights-at-a-65-tetris-rate-it-doesnt-get-there)).

**First read at 42,900 updates, without search:** 10,000-piece races, block 0, all 256, the price of a life following the pieces left by its own rate table, against the finished larger dial on the same pieces, luck out by high dial 1. **It goes on if it isn't behind by more than 2 standard errors.** Topping out is reported beside it.

**If it goes on:**

1. **With search at equal time:** its own pruner by `tools/refit.sh`, best 3 two ahead, as the larger dial plays, block 1 races 0–159. The share the pruner keeps is set by time alone, on other races. It's a candidate for a confirmation if it leads by at least 5 Tetrises and more than 2 standard errors.
2. **Tetrises a life, without search:** at 60% by replay, seeds 1 and 2, and at 64% by 20M pieces of direct play, both networks. Longer means at least 1.25 times on average over the two rates.

**Limits:** one training seed. The recipe looks 100 pieces ahead (discount .99) and the larger dial 333 (.997), so a loss could be the recipe or that. No reserved blocks.

**Times, UTC, rough:** starts until about 00:50, trained by about 04:00, the first read by 04:45.

## Another player for the end of 10,000 pieces (fixed 24 December, 01:47 UTC, before any of its races; a trial on free cores)

The larger dial is our best player at 10,000 pieces, but at 1,000 it loses to the [record player there](RESULTS.md#1000-pieces-confirmed). So what if that one plays the last part of a long race? The larger dial plays until 340, 1,000 or 2,000 pieces are left, as [confirmed](RESULTS.md#the-larger-dial-with-search-confirmed-at-10000-pieces), then the 1,000-piece record player at its own settings (.0004, `LATER_WORTH=44`).

- **Races:** block 1, races 0–159, against the dial's stored ones on the same pieces, luck out by high dial 1. The two are the same up to the handover, so the error should be well under ±1. With the dial making every move, three stored races came out the same, luck included.
- **Worth more work** if the best of the three leads by at least 2 Tetrises and more than 3 standard errors, three because it's the best of three. Then it's raced on other development blocks, and its time a move is measured, since the record player is slower.
- **My guess:** +1 to +3, best at 1,000 or 2,000.

**Done, 02:15 UTC: it helps a little, under the bar, so it stops.** Less the dial alone, on the same pieces ([races](results/late-10000/races.csv); the dial alone is [here](results/dial/larger-high-10000.csv)):

| Taking over with this many left | Tetrises, luck out | Plain | Topped out (dial alone: 23 of 160) |
|---:|---:|---:|---:|
| 340 | +0.75 ± 0.16 | +0.31 ± 0.29 | 23 |
| 1,000 | **+1.45 ± 0.26** | +0.39 ± 0.55 | 26 |
| 2,000 | +1.14 ± 0.52 | +0.86 ± 0.97 | 20 |

The gain is real but small, and it's flattered a little by being the best of three. It costs time as well: the record player is slower a move.

**Beside it: what would more search bring the larger dial?** A look, not a test: block 1, races 0–63, two ahead, its own pruner, luck out, less the confirmed player (best 3, 1 reply, kept to 80%) on the same pieces ([races](results/late-10000/more-search.csv)). Times are with `SWIFT=1`, on a busy machine:

| Search | Kept | Tetrises | ms a move (confirmed player: 0.63) |
|---|---:|---:|---:|
| Best 3, 1 reply | 97% | +6.0 ± 3.8 | 1.02 |
| Best 3, 2 replies | 95% | +5.7 ± 3.2 | 1.36 |
| Best 6, 3 replies | 97% | +11.3 ± 3.7 | 3.98 |

So six times the time buys about 11 Tetrises, 1.7%.

## Playout labels aimed at 1,000 pieces (proposed 23 December, 19:52 UTC; turned down, not started)

**Not started, 23:52 UTC.** The gain expected below is only +0.03 to +0.10 Tetrises, and pricing these deaths in the search showed no more than +0.14 ± 0.08 over the same network without it.

The 340 record's network (LP) was taught by playouts at 340 pieces. Could the same step, on early boards of 1,000-piece races, teach it what an early death costs there?

**How much is there to win? About 0.1 to 0.2 Tetrises a race, if it's learnt perfectly.** In LP's 6,144 stored races ([1](results/longer-1000/races-step1.csv.gz), [2](results/longer-1000/races-step2.csv.gz)), 159 die with over 340 pieces left. That costs 1.21 ± 0.10 Tetrises a race, but LP already plans for the first 340 of the lost pieces. Only 0.56 ± 0.05 is unpriced. Playing safer costs Tetrises too, so what's gained depends on how fast deaths fall as their price rises:

| Deaths fall as the price to the power | Most that right pricing gains | Early deaths left |
|---:|---:|---:|
| −0.5 | 0.10 | 75% |
| −0.7 | 0.14 | 68% |
| −1 | 0.18 | 58% |

The larger dial's own [table](results/dial/rate-table-larger-high-1.csv) gives about −0.7 to −0.8 at such prices, from few deaths. This assumes LP prices the first 340 pieces rightly and trades safety for Tetrises as well as the dial does. The same limit holds for every way of pricing early deaths, so for `LATER_WORTH` and the cheaper life above too.

**So I'd only do it if a priced death already pays.** With 4,096 races the error is ±0.09, and a record attempt needs 2 errors over LP, 0.18. That's the most I'd expect from perfect labels. The first playout step at 340 won 0.09 of the 0.37 that perfect choices were worth, about a quarter.

**If it's approved:**

- **A network of its own for the early pieces.** The network sees any number over 340 left as 340. Taught in place, it would carry the dearer death into the last 340 as well. So the new one, NEW, plays while more than 340 are left and LP plays the rest, through `PARTNER=1`.
- **Positions** come from LP's own 1,000-piece races, with over 340 left, a rival within 75 points, and at most one in three from boards the dial calls safe.
- **Playouts:** LP's cheap search (two ahead, .01), 6 a landing, 30 pieces, luck out. A death costs the Tetrises still to come in the race. After 30 pieces LP's value stands for the next 340, less the chance of dying times what comes later.
- **That chance has to come from a model, not from counting.** About 1 playout in 900 dies within 30 pieces, and each costs around 24 Tetrises beyond the plan. Counted plainly, that alone adds about 1,000 points of noise to a playout, where the gaps to be learnt are about 30. The model is the dial's risk that Turbo2 copied into LP, with the luck taken out of it as it is for points.
- **The search needs one more line of code:** a finished board is worth minus the later pieces, not 0.
- **Fit:** LP through `fitted/searchfit.c`, the first fit's settings (`RATE=3e-4 HOLD=.03 LEVEL=.1 FREE=1 MARK=10`, the label being the one after 30 pieces), 3,000 steps, seeds 1 and 2.

| Step | Labels | Time, four cores |
|---|---|---|
| 1. Code and checks | | about 30 minutes |
| 2. Pilot: is the noise low enough? | 10,000 positions | about 15 minutes |
| 3. All labels | 110,000 positions, as the first fit at 340 | about 2.5 hours |
| 4. Two fits | | not timed yet; the pilot would show |
| 5. Races, blocks 0–7, 2,048 for each seed | | about 40 minutes |
| 6. The better seed on blocks 8–23, 4,096 races | | about 40 minutes |

The label times are scaled from 55 core-seconds for 1,000 positions, 42% of them with a rival, at 10 pieces. The races are timed on this machine. Four machines would cut step 3 to about 40 minutes.

- **Stops after the pilot** if the two halves of the playouts agree on the gaps less well than the 340 labels' did.
- **Worth it:** at least +0.13 over LP on blocks 0–7, both seeds' mean, luck out. Four times the labels isn't planned: at 340 it won nothing more.
- **Expected:** +0.03 to +0.10, so I'd expect it to fall short of a record attempt.

**My advice:** wait for Turbo2's `LATER_WORTH` races with the copied risk. They price the same deaths in the search with no new labels. If the best of them isn't ahead of LP, don't start this. If it is, first check it on blocks 8–23. Labels could only add what that pricing misses.

## Handicapped games, first round (fixed 23 December, 16:20 UTC, before any scored game)

How large a handicap makes the player that aims to win and the same network aiming for Tetrises an even match? And does aiming to win gain more or less as the handicap grows?

- **The handicap is favour** (items 6 and 7 at the top: odds in proportion to 1/x, spent fresh on each piece), given to one side only. Head starts in Tetrises aren't played, as [uneven starts](RESULTS.md#playing-to-win-with-the-new-best-network) already cover them. Neither player is told, and the forecast of the rival is of even pieces.
- **Players:** the best network at 340 pieces with its pruner and table, up to three ahead. One aims for Tetrises at price .00028. The other aims to win with the correction trained for this network, at the price that takes equal time on 200 development games from empty boards.
- **Games:** 130 lines from empty boards, new games from 4010000000 on, played once by [`tools/handicap.sh`](tools/handicap.sh). The script was tried first on 12 development games a match. Luck out is the measure, plain beside it. With favour, a piece's luck is its value less the average over the odds it was dealt by, for each side in turn.
- **Even pieces, 1,200 games:** the edge with no handicap. The older correction plays them too, to see whether it carries over from empty boards with search.
- **Favour .25 and .75, 900 games each way:** aiming to win against a favoured rival, aiming to win while favoured, and aiming for Tetrises against a favoured rival. Copies aiming for Tetrises win exactly half without favour.
- **Even match:** the favour to the rival at which aiming to win gets half, from a straight line in log odds through the shares at 0, .25 and .75.
- **Grow or shrink:** the edge is points of win share gained over aiming for Tetrises at the same handicap. The mean over both ways at .75, less the edge at 0, is the answer if it's over two standard errors. I expect about ±1.6, so only a large change can be seen, such as the whole edge going. Beside it, the edge when behind and when favoured, separately.
- **Done, 18:14 UTC.** Even at favour −0.01 to the rival (95% −0.04 to 0.02). The edge at .75 is 0.2 ± 1.4 points less than at 0, so no change is shown. The edge at 0 is itself only +0.9 ± 1.1 from empty boards ([results](RESULTS.md#handicapped-games-first-round)).

## A budget of push for each points game, and for endless play (a proposal on paper, 25 December, 08:15 UTC, nothing built or tested)

Andrew wants the same push in every game: a budget at the start, and each deal spends a share of what's left. Asked for by the coordinator, for Turbo8's answer in hunts to be weighed with. Turbo6.

**The rule.** x = s (worth less its average) as now, but s is set in each deal. Let v be the mean square of (worth less its average) in this deal, m the deals the budget has to last, R what's left of it, and V the usual v. This deal spends

    s^2 v = R v / (v + (m - 1) V)

An ordinary deal spends 1/m of what's left: 1% at 100 to go, 10% at 10. One where the piece matters ten times as much spends nearly ten times that. No solver is needed. For small pushes a deal's gain is s v and its cost s^2 v, so the most gain for a budget comes from the same s all game, and s^2 = R / (v + (m - 1) V) is that s, as well as it can be known so far.

- **340 pieces:** m counts down from 340, R starts at 340 x (0.0425 L)^2. V is a running average of the v seen, so no table of strengths is needed: the level sets R, and nothing else.
- **Endless: an allowance in place of a last piece.** m stays at 100, the look of the worth. R starts at 100 x (0.0425 L)^2, and (0.0425 L)^2 is paid in after every deal. R never goes below 0, so the push over a long stretch can't stray from the level's: over T deals the average square is off by at most what R has moved, divided by T.
- **They're one formula.** Give the 340 game the same allowance, with m = 100 until 100 pieces are left, then pay nothing in and count down. Then every stretch is steady, not only the game.
- **No jumps.** s goes in step with L, through 0, and the sign says help or hurt. Nothing depends on a range of levels.

**What it costs: almost nothing, by a sum on 40 games a level.** Today's fixed strength spends unevenly between games. Equal budgets would keep this share of the gain, if gain goes in step with push:

| Level | Push of single games today | Share of the gain kept |
|---:|---:|---:|
| +20 | 0.77 to 1.02 | 99.8% |
| +5 | 0.17 to 0.25 | 99.6% |
| +1 | 0.030 to 0.065 | 98.5% |
| -5 | 0.10 to 0.41 | 97.4% |

These are of the 130-line game, and draws 700,000 on. It's a bound on what sharing between games loses, not on a dealer that has to guess V.

**What could go wrong**

- **The end.** The last deal would spend all that's left even where the piece hardly matters. Counting the deals to come as m + 3 instead leaves a little unspent and avoids it. I'd do that.
- **A game that tops out leaves its budget unspent.** Below 0 that's most games, so the same push *a deal* can hold and the same push *a game* can't, unless the dealer rushes. I'd let it go unspent.
- **Danger is where push goes.** At -5 the top 1% of deals hold 38% of it. An endless dealer with little left can't push then, and with a full allowance it can push very hard. That's a matter of taste as well as sums.
- **Large levels.** Gain stops going in step with push there, so a numerical solver might find more. It can also give equal pieces unequal odds and jump between answers, so I'd leave it out until a test shows it's worth having.

**I recommend** the allowance with a window of 100 for both games. The first test would be +5, -5 and +20 against the fixed strength at the same push, once Turbo8's answer is in.

### The allowance against the fixed strength (fixed 25 December, 08:48 UTC, before any game on its draws)

**Corrected first.** The shares above, 97 to 99.8%, are a ceiling for equal budgets, not what the pacing gets. Run over the deals of 60 recorded games a level, by the small-push sum, the allowance gets **97% of the fixed strength's gain at +5, 89% at -5 and 98% at +20**. A perfect plan, which knows every deal to come, would get 3%, 11% and 2% more than the allowance for the same spends. A full solve can't know that, so it's worth less than these. The recorded games stay as they were dealt, so this can't say what the change does to the boards.

**Done:** [next to nothing lost at +5 and +20, and 1.55 ± 0.14 fewer Tetrises at −5](RESULTS.md#the-same-push-in-every-points-game-next-to-nothing-lost-above-0-more-harm-below), as wanted there.

**The test,** agreed with the coordinator: the allowance with a window of 100 against today's fixed strength, at +5, -5 and +20. Today's worth for both, as only one thing should change. 2,000 games each of 130 lines on the same draws, 810,000 on, `nes-value` playing greedily.

- **Built as above, with 3 deals kept back,** 340 deals planned. V starts from the level's strength in the approved table, then follows the last 100 or so deals. Starting it at level 0's instead lost another 8% at +20, so the table isn't done away with after all.
- **Measured:** Tetrises, at the push each gets. If they differ by over 3%, the fixed strength is set again on other draws and replayed. Beside it NES points, games ended early, how much the push varies between games, and **the largest push in any one deal**.
- **The simple rule stays** if it's within 3% of the fixed strength's gain over level 0, or can't be told from it.
- `ALLOW` in [`src/push.h`](src/push.h).

## Points games with luck paid for by how unlikely the pieces are (fixed 25 December, 11:15 UTC, before any game on its test draws)

By Turbo5, asked by the coordinator: does the closed form that won [in hunts](#a-trained-dealer-for-hunts-the-chance-of-a-ten-when-luck-is-present-fixed-25-december-0810-utc-before-any-training-that-counts) carry over to points, and so to endless play? Turbo6's push budget is the other candidate.

- **The rule:** odds as e^(worth / price), a price for each level and no purse. The worth is the points now + V of the board after, and V counts the good of later luck less what it costs: V = price x ln of the even average of e^(worth / price) over the seven pieces, 100 pieces ahead. In a hunt, with a ten worth 1 and all else 0, that same formula is 1 + K x the fair chance.
- **One formula from -20 to +20,** the price turning negative below 0. An even deal at 0. The look is always 100 pieces, so 130 lines, 340 pieces and endless share it.
- **The worth is trained:** `nes-value`'s answer as a share of the most points there are (30 for each cell on the board or to come), plus six rising curves of the strength, 0 at 0. 9,654 weights. The target is that formula over the seven pieces, exact, plus .95 of how the game went on. From games dealt by today's worth, then rounds by the dealer so far. `nes-value` plays and never knows. [`src/priceworth.h`](src/priceworth.h), [`src/price.c`](src/price.c), [`src/pricetrain.c`](src/pricetrain.c).
- **Settled** when a round moves Tetrises at +5, -5 and +20 by no more than two errors on 200 scratch games (draws 700,000 on).
- **Test:** +5, -5 and +20, 2,000 games each on draws 810,000 on, where Turbo6 has the fixed strength and the allowance. Twice: at the fixed strength's push, and at its average luck a game, the sum of p ln(7p). Strengths from draws 910,000 on. Each must land within 3%, or it's set again there and replayed.
- **Better** means over three errors in Tetrises at equal luck, more above 0 and fewer below. NES points beside it.
- **Reported too:** luck as 1 in N, typical and 95th percentile, the strongest deal, noticeable deals a game, games ended early.
- **I expect** more at -5, where a deal that ends a game soon can be planned for, and little at +5 and +20, where the fixed strength is already near 33 Tetrises of 33.

**First look (25 December, 11:50 UTC): much better at -5, level at +5, not usable at +20.** 2,000 games a row, one dealer for all of them. Luck a game is the average sum of p ln(7p). 1 in N is how unlikely a typical game's pieces were. The allowance's games are Turbo6's.

| Level | Rule | Tetrises | NES points | Push | Luck a game | 1 in N |
|---|---|---|---|---|---|---|
| -5 | fixed strength | 9.43 ± 0.14 | 13,306 | .214 | 4.07 | 85 |
| -5 | allowance | 6.93 ± 0.11 | 10,440 | .232 | 5.02 | 150 |
| -5 | **priced, same push as fixed** | **8.15 ± 0.13** | 11,708 | .213 | 3.75 | 61 |
| -5 | **priced, same luck as fixed** | **7.11 ± 0.13** | 10,361 | .232 | 4.08 | 80 |
| +5 | fixed strength | 30.22 ± 0.02 | 36,746 | .213 | 8.13 | 3,950 |
| +5 | allowance | 30.09 ± 0.03 | 36,624 | .211 | 7.96 | 2,900 |
| +5 | **priced, same push as fixed** | **29.99 ± 0.03** | 36,527 | .212 | 7.04 | 1,550 |
| +5 | **priced, same luck as fixed** | **30.33 ± 0.03** | 36,875 | .230 | 8.28 | 4,800 |
| +20 | fixed strength | 32.998 ± 0.001 | 39,601 | .851 | 94.4 | 10^41 |
| +20 | allowance | 32.947 ± 0.005 | 39,548 | .849 | 96.8 | 10^42 |
| +20 | **priced, matched on neither** | **32.79 ± 0.03** | 39,375 | 1.74 | 41.3 | 10^18 |

- **-5 passes.** At equal luck it takes 2.3 more Tetrises off the player than the fixed strength, 12 errors, and at equal push 1.3 more, 7 errors. Against the allowance at equal push (.232) it's level, for a fifth less luck.
- **+5 just passes at equal luck and fails at equal push.** 0.12 Tetrises more, 3.3 errors, with 1.8% more luck, which is part of that lead. At equal push it's 0.23 behind, 6 errors. Too small to notice either way.
- **+20 misses its marks.** Neither match could be reached, so one strength was played, 56, the one watched in training. It gets within 0.2 Tetrises of the fixed strength on under half the luck, but 1.2% of games end early and none do under the fixed strength. A few games have wild odds, which set the whole push: .59 without the wildest 1%. At this price an error of 200 points in the worth is 3 in the log of the odds, so the dealer follows its own mistakes.
- **Training higher didn't fix it.** Two more rounds with strengths up to 5.8 on the asinh scale in place of 4.5 did worse at 56: 30.7 and 31.5 Tetrises, with 14 and 6.5% of games ending early (200 scratch games each). The test used round three, which had settled by the rule above.
- **How it feels:** at equal luck, about as often pushed as today. Noticeable deals in a typical game, where the best-placed piece comes 1 time in 4 or more or some piece under 1 in 70: 24 against 25 at +5, 6 against 7 at -5. At -5 the likeliest piece of a typical game's strongest deal comes 35% of the time against 49%. [All figures](results/luck/points-same-push/priced-feel.csv), by [`tools/feelpoints.py`](tools/feelpoints.py).
- **The first +5 strength for push,** 9.4, landed 3.3% low and was replayed at 9.97, as the marks say. Both are in [the games](results/luck/points-same-push/priced.csv.gz). The dealer is [`priced-points.bin`](results/luck/trained/priced-points.bin).
- **Beside Turbo6's [worth that knows the push left](RESULTS.md#a-worth-that-knows-the-push-left-far-more-harm-at-5-level-with-todays-rule-at-5-a-little-behind-at-20),** on its draws (820,000 on, 2,000 games) at its push, all within 1%. At -5: that one 5.11 Tetrises, the allowance 6.14, **priced 6.32 ± 0.12**, the fixed strength 7.83. At +5: 30.28, 30.07, **29.96 ± 0.03** and 30.23. So for the same push the push budget is better, 1.2 Tetrises at -5 and 0.3 at +5. It also deals more luck: 6.7 a game against 4.5 at -5, and 9.5 against 7.1 at +5. With a luck of 5.0 the priced one made 4.8 ± 0.2 at -5, in 400 games on other draws, so for the same luck the priced one looks better. Each wins by what it counts, as in hunts.
- **Not tested:** other levels, and endless play itself. Games here stop at 130 lines.

## The closed form in hunts, on one smooth curve through 0 (fixed 25 December, 11:56 UTC, before any hunt on it)

By Turbo5, asked by the coordinator. Research only. [Turbo8's rule](#unlikeliness-against-push-in-the-hunt-25-december-the-first-four-rows-were-played-before-this-was-written-the-last-was-fixed-at-1056-utc-before-any-of-its-games-was-read) is x = P ln(1 + K x the fair chance of a ten after the piece), with K set level by level. Here one formula gives K at every level, fractions too:

- **ln(1 + K) = .945 asinh(3.16 L) + .26 L + .0006 L^3,** and P = 1 + L / 40 at every level, below 0 as well. L is the level. It's 0 at 0, rises everywhere, and below 0 it's the same curve turned over, so K goes from 0 towards -1.
- **Matched on paper** to the approved design's average luck, the sum of p ln(7p) over a hunt, at 17 levels from +.1 to +14, with [`tools/budgetdeal.c`](tools/budgetdeal.c). It's within 5% of it from +.25 to +14.
- **Above +16 no K matches it.** Tens are nearly sure there and this rule stops spending, while the approved design goes on. The curve just runs on.
- **A curve with one number less was thrown out:** it matched well from +1 but was so steep at 0 that level +.1 already made 2.4% tens, against .8 at 0. That's a jump in all but name.
- **Test:** the usual player, 1,000 hunts a level on deals 660,000 on, at -5, -1, -.5, +.5, +1, +2, +3, +5, +7, +10, +14 and +20. It holds if played luck is within 10% or two errors of the approved design's on paper from +.5 to +14, and if tens rise at every step within two errors. Nothing is moved after. Reported beside: 1 in N, noticeable deals, and the push.

**It holds (25 December, 12:10 UTC).** From +.5 to +14 the played luck is within 10% or two errors of the approved design's, and tens rise at every step from -5 to +20. 1,000 hunts a level.

| Level | K | Tens, % | Approved design, on paper | Luck a hunt | Approved design's | 1 in N: typical, 95th percentile | Push | Noticeable deals |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| -5 | -0.99 | 0.02 ± 0.01 | 0.00 | 0.009 ± 0.001 | 0.935 | 1.01, 1.02 | 0.031 | 0 |
| -1 | -0.868 | 0.16 ± 0.04 | 0.28 | 0.005 ± 0.001 | 0.055 | 1.01, 1.02 | 0.018 | 0 |
| -0.5 | -0.728 | 0.30 ± 0.08 | 0.49 | 0.003 ± 0.001 | 0.014 | 1.01, 1.01 | 0.012 | 0 |
| +0.5 | 2.67 | 3.30 ± 0.51 | 1.33 | 0.019 ± 0.006 | 0.015 | 0.981, 1.08 | 0.022 | 0 |
| +1 | 6.58 | 4.92 ± 0.66 | 2.11 | 0.047 ± 0.013 | 0.063 | 0.954, 3.39 | 0.041 | 0 |
| +2 | 17.7 | 13.09 ± 1.04 | 4.71 | 0.252 ± 0.030 | 0.265 | 0.891, 15.3 | 0.102 | 0 |
| +3 | 34.8 | 22.06 ± 1.29 | 9.21 | 0.561 ± 0.046 | 0.614 | 0.813, 33.5 | 0.157 | 0 |
| +5 | 102 | 44.85 ± 1.56 | 24.81 | 1.582 ± 0.075 | 1.677 | 0.883, 116 | 0.295 | 3 |
| +7 | 271 | 71.21 ± 1.43 | 48.24 | 3.024 ± 0.085 | 3.010 | 79, 263 | 0.447 | 7 |
| +10 | 1.23e+03 | 92.09 ± 0.85 | 81.43 | 4.505 ± 0.060 | 4.473 | 138, 433 | 0.649 | 10 |
| +14 | 1.37e+04 | 96.00 ± 0.62 | 96.74 | 5.039 ± 0.039 | 4.927 | 183, 574 | 0.924 | 11 |
| +20 | 2.13e+06 | 98.10 ± 0.43 | 99.23 | 5.226 ± 0.035 | 6.161 | 215, 746 | 1.536 | 12 |

- **More tens for the same average luck up to +10:** 45 against 25% at +5, 92 against 81% at +10. From +14 there's nothing in it, and at +20 it's 98.1 against 99.2%, on 15% less luck.
- **Nothing jumps at 0, but it climbs fast there:** about .8% at 0, 3.3% at +.5, 4.9% at +1.
- **Below 0 it can't be matched, and needn't be.** Keeping a ten away takes hardly any luck when it's spent where it counts. At -1 it makes .16% tens, against .28% for the approved design, on a tenth of the luck. By -5 there's almost nothing left to prevent. So the levels below -1 differ by less than anyone would feel in a hunt.
- **Its push isn't the level's.** Matched on average luck, it's close at +1 (.041 against .0425) and over from +2 up: .10 against .085, then .29 against .2125 at +5 and .65 against .425 at +10.
- [All figures](results/luck/budget/smooth-k-played.csv).

## The three hunt rules with a weaker player (fixed 25 December, 12:15 UTC, before any of its hunts)

By Turbo5, asked by the coordinator. The dealers don't change and still read the strong player's fair chance, so that chance is too hopeful for whoever is playing. It says nothing about people.

- **Players:** *strong*, the usual one with 1.5 ms of search. *No search*, the same network. *Slips*, no search and any landing at all on 1 move in 100, so about 63% of 100-piece hunts have a slip. The slips fall on the same moves under every rule.
- **Rules:** the approved design, the push budget (`small-2-tied.bin`) and [the K curve](#the-closed-form-in-hunts-on-one-smooth-curve-through-0-fixed-25-december-1156-utc-before-any-hunt-on-it), at +2, +5 and +10. 1,000 hunts each on deals 670,000 on, the same for all.
- **Spends what it should:** the approved design's push a deal within 10% of the level's; the push budget never over its budget a hunt, with what's left unspent shown; the K curve has promised only an average with the strong player, so its luck is shown beside that.
- **Runs away** means a 95th percentile of 1 in N over twice that with the strong player.
- **Reported:** tens, 1 in N, noticeable deals, the strongest deal. No rule is changed after.

**None of the three breaks with a weaker player, and their order stays much the same (25 December, 12:25 UTC).** The one mark missed: at +10 the K curve's 95th percentile of 1 in N more than doubled, from 418 to 983 without search and 1,200 with slips. That's "runs away" by the rule above, though it's still the lowest of the three.

| Level | Rule | Tens, %: strong | No search | Slips | 1 in N, strong: typical, 95th | 1 in N, slips | Noticeable deals: strong, slips | Strongest deal's push: strong, slips |
|---:|---|---:|---:|---:|---:|---:|---:|---:|
| +2 | approved | 4.9 ± 0.6 | 3.3 ± 0.5 | 2.2 ± 0.4 | 1.18, 6.15 | 1.08, 5.2 | 0, 0 | 0.37, 0.36 |
| +2 | push budget | 7.0 ± 0.7 | 3.3 ± 0.5 | 2.0 ± 0.4 | 1.16, 6.87 | 1.11, 5.33 | 1, 1 | 0.32, 0.30 |
| +2 | K curve | 11.3 ± 1.0 | 8.1 ± 0.8 | 4.3 ± 0.6 | 0.888, 15.1 | 0.934, 1.69 | 0, 0 | 0.07, 0.04 |
| +5 | approved | 24.6 ± 1.2 | 18.6 ± 1.1 | 11.2 ± 0.9 | 5.2, 204 | 2.43, 149 | 3, 2 | 0.88, 0.86 |
| +5 | push budget | 41.4 ± 1.4 | 36.8 ± 1.4 | 20.5 ± 1.2 | 17.1, 789 | 6.84, 712 | 9, 7 | 0.82, 0.76 |
| +5 | K curve | 47.3 ± 1.6 | 37.7 ± 1.5 | 20.9 ± 1.3 | 0.96, 120 | 1.02, 138 | 3, 0 | 1.00, 0.21 |
| +10 | approved | 82.5 ± 1.1 | 74.3 ± 1.3 | 44.1 ± 1.5 | 101, 2.74e+03 | 61.9, 4e+03 | 7, 6 | 1.94, 1.79 |
| +10 | push budget | 96.8 ± 0.5 | 94.1 ± 0.7 | 56.9 ± 1.5 | 6.06e+04, 4.39e+06 | 1.32e+04, 7.28e+06 | 17, 17 | 1.98, 1.50 |
| +10 | K curve | 91.3 ± 0.9 | 86.7 ± 1.1 | 52.7 ± 1.6 | 140, 418 | 85.4, 1.2e+03 | 9, 8 | 4.45, 3.55 |

- **The approved design's push a deal** stays within 5% of the level's with every player. **The push budget** is never over its budget. A hunt that dies early leaves more unspent: at +10, 7% with the strong player and 25% with slips.
- **The K curve spends less on a weaker player overall:** at +5 an average luck of 1.66, 1.46 and 0.89. Its chance falls when the player spoils a board, and it stops paying. Where the hunt is still alive at +10 it pays again to put a slip right, which is where the longer tail comes from.
- **Slips cost every rule about half its tens, and more of the K curve's lead.** At +5 the K curve and the push budget end level, 20.9 ± 1.3 and 20.5 ± 1.2%, with 11.2 ± 0.9% for the approved design. No search costs far less.
- [All figures](results/luck/trained/weaker-player.csv).

## Perfect tens: does a larger network help? (fixed 25 December, 12:25 UTC, before any of it is trained but a timing of 100 updates)

By Turbo5, asked by the coordinator, and split with Turbo7: it keeps today's shape, longer training and targets from further ahead. This is size only: 115,670 weights (24 channels, 36 / 24 / 96) against 51,898.

1. **Taught first, about an hour.** Two seeds from random weights, 12,000 updates each at a rate of .001, copy Turbo7's `k2` with the ending taught: its answers on landings from its own games, and the table's exact chances on a fifth of each batch. By [`endfit.c`](src/endfit.c), with `LESSONS` from the teacher through a pipe to `PUPIL`, a network of another shape.
2. **Then trained on** by Turbo7's recipe with even deals, 6,000 updates each: `tools/tentrain.sh`, nothing else changed. **The control** is today's size, `k2` before its ending, trained on the same way by two seeds for the same core time.
3. **Judged without search** on the development deals from 46,000,000, with the table for the last ten pieces, by exact chance.
   - *After teaching,* 100,000 deals: below 80% of `k2`, it's taught for longer once, and if it's still below, this stops.
   - *Halfway,* 100,000 deals: it stops if the two large ones together are behind the two controls by over two errors.
   - *At the end,* 400,000 deals: **it goes on to search only if the two large ones together beat the two controls by over two errors.** Otherwise it's a null and stops there.
4. **With search, at equal time a move:** written before any such game, if it gets there. A larger network costs more time a board, so a lead without search isn't a result by itself.

What it can't say: whether 115,670 is the best size, or what a much longer training would do.

**After teaching (13:35 UTC): on it goes.** 0.506 and 0.510 ± 0.013%, against 0.554 ± 0.013% for `k2` on the same 100,000 deals: 91 and 92% of its tens. Now 6,000 updates for the large ones and 10,000 for the controls, to be even in core time at 1.05 and about .62 s an update. The halfway look is at 3,200 and 5,200, as copies are kept every 400. If the times turn out more than a tenth apart, that's said beside the result.

**Halfway (14:52 UTC): it goes on.** 100,000 deals without search: large 0.566 and 0.594%, controls 0.565 and 0.528%, `k2` 0.554%, ± 0.013 each. The two large ones less the two controls, paired: +0.033 ± 0.013. At these points the large ones had had about 15% more core time, 1.20 s an update against .63.

**The end (16:05 UTC): a null. The larger network is no better without search, so it stops here and no games with search were played.** 400,000 deals from 46,000,000:

| Network | Tens | Core time after teaching |
|---|---:|---:|
| Large, seed 1 | 0.581 ± 0.007% | 1.99 hours |
| Large, seed 2 | 0.557 ± 0.007% | 1.99 hours |
| Today's size, seed 111 | 0.575 ± 0.007% | 1.75 hours |
| Today's size, seed 112 | 0.579 ± 0.007% | 1.80 hours |
| **The two large less the two controls** | **-0.008 ± 0.007** | 12% more |

- **The halfway lead didn't last.** On the same first 100,000 deals it went from +0.033 ± 0.013 to -0.016 ± 0.013: the controls gained and the large ones fell back. Two seeds of each move by more than these errors, which are for the luck of the deals only.
- **It had more help, not less:** an hour's teaching besides, and 12% more core time.
- **What did help is more training at today's size.** `k2` makes [0.555% on these deals](results/tens/kind-deals.csv), so the controls' 10,000 updates of even deals gained about 0.022 points, 4%. Not planned as a test, so take it as a hint. Turbo7 is measuring that properly.
- **Not ruled out:** a larger network trained on kind deals (all four here had even ones, as planned), after much longer training, other sizes, or targets from further ahead with one.
- [Every score by 12,500 deals](results/tens/larger-network.csv). The networks are in the shared store as `turbo5/tens-large-*.bin` and `turbo5/tens-control-*.bin`.

## The same push every points game, by a worth that knows the push left (fixed 25 December, 10:22 UTC, before any game on its test draws)

**Done:** [2.72 ± 0.16 fewer Tetrises than today's rule at −5, level at +5, 0.60 ± 0.04 behind at +20](RESULTS.md#a-worth-that-knows-the-push-left-far-more-harm-at-5-level-with-todays-rule-at-5-a-little-behind-at-20).

The version below lost to today's rule, so its worth now takes the push left as an input: what's spent now shows up as less to spend later. Directed by the coordinator, from Andrew's "same amount of push per game". Turbo6, with Turbo5's solver for hunts.

- **The worth:** V(board, n, b) is the NES points in the next n pieces when this same dealer deals them with b² of push left and nothing paid in. The sign of b says help or hurt, so one smooth formula runs from -20 to +20. It's `nes-value`'s answer plus six rising curves of b, each 0 at 0. A network of 9,654 weights says how much of each a board gets.
- **The deal:** the odds that make most of (or least of, below 0) the points now plus V with what's then left. No strength to set.
- **The purse:** [the allowance](#a-budget-of-push-for-each-points-game-and-for-endless-play-a-proposal-on-paper-25-december-0815-utc-nothing-built-or-tested), looking 100 pieces ahead. With under 100 to come it counts down and nothing is paid in, so 340 pieces and endless share the formula.
- **Training:** a first fit on 1,500 games dealt by today's worth, then rounds of 4,000 games by the dealer so far. It has settled when a round changes Tetrises at +5, -5 and +20 by no more than the noise of 100 scratch games (draws 700,000 on). [`src/pointpurse.h`](src/pointpurse.h), [`src/pointpurse.c`](src/pointpurse.c), [`src/pointpursetrain.c`](src/pointpursetrain.c).
  - **What changed before the test, by 11:15 UTC, from scratch games only.** The first try came to believe in 14,000 points from 100 pieces at +20 and dealt badly. So the worth is now a share of the most there could be, 30 points x (filled cells + 4n), in ln odds. Errors are judged by their share, and a round learns from the last three rounds' games.
  - **Rounds 1 to 5 reached a plateau and wobble on it:** round 5 less round 4 is -0.45 ± 0.16 Tetrises at +5, -0.03 ± 0.62 at -5 and -0.26 ± 0.35 at +20. So by the rule above it hasn't settled. Rounds 6 and 7 learn at under a third of the rate, and **round 7 is tested, whatever the scratch games say.**
- **The try for +20 failed:** it's still 0.64 ± 0.04 behind the allowance, and unchanged at +5 and -5. Closed.
- **One more try, for +20 (fixed 25 December, 11:50 UTC, before its training).** Its pieces differ there by about as much as the fit's own errors. On 200 scratch games, halving how far the seven's learned curves stand from their average did as well or better at +20, +10, +5 and -5. So the noise is worth taking out, by a steadier fit and with the same formula: four more rounds of 6,000 games spread evenly over the levels, each keeping the average of its weights over its second half, then the average of the four rounds' networks. That one is tested whatever scratch games say, on the draws the others have played, 820,000 on. Success is +20 within three errors of the allowance, with nothing lost at +5 or -5.
- **Test:** +5, -5 and +20, 2,000 games each on draws 820,000 on, never yet played. Beside it are today's fixed strength and the plain allowance, on the same draws. Both rivals are set to its measured push on other draws (910,000 on), and must land within 3% of it.
- **Measure:** Tetrises and NES points. It was trained on NES points. Better means over three errors. Beside them: games ended early, the spread of push between games, and the largest push in one deal.

## Luck in points games by a worth that knows the luck (fixed 25 December, 08:03 UTC, before any game on its test draws)

**Done and closed:** [it lost to today's rule](RESULTS.md#a-worth-that-knows-the-push-left-far-more-harm-at-5-level-with-todays-rule-at-5-a-little-behind-at-20), as it didn't count what future luck costs. Followed by the version above.

**Andrew's design,** in place of two earlier plans that never scored a game: six hand-made rules (06:42 UTC) and a separate dealing network with a price on push (07:47). Today's rule stays, and what's trained is only the worth it reads. Turbo6, as one recipe with Turbo5's for hunts.

- **The rule is the approved one:** x = strength x (worth less the seven's average), odds softmax(x), worth in units of 3,700 points.
- **The worth is new:** the points in the next 100 pieces when they're dealt by this same dealer at this strength. Today's is the same with even deals. It's `nes-value`'s answer plus a correction that fades to nothing at 0, so at 0 it's today's worth exactly.
- **One network from -20 to +20,** with the strength as a smooth input. 32 units on the 128 numbers behind `nes-value`'s answer, 4,929 weights. `nes-value` never changes, and the player is `nes-value` playing greedily, trained on even pieces and never told.
- **Kept from today:** the look of 100 pieces, and that the dealer doesn't see the end of the game coming. Tetrises to the end of the game is another worth, for another day.
- **Training:** a board's target is exact over all seven pieces, since the player's landing is known: what each leads to, weighted by the odds this dealer gives it. To that is added how the game really went against what was said of it. 1,500 games dealt by today's worth at random strengths, then three rounds of 3,000 dealt by the dealer so far. The strength for each level's push is set after the last. [`tools/dealer.sh`](tools/dealer.sh), [`src/dealer.h`](src/dealer.h), [`src/dealer.c`](src/dealer.c), [`tools/dealertrain.py`](tools/dealertrain.py).
- **Has it settled?** The last two rounds' dealers should say nearly the same of held-out boards. If not, it gets more rounds before the test.
  - **A fourth round, decided 25 December, 09:28 UTC.** Round 3's games opened 430 points out at the strongest luck, against under 150 elsewhere, so it hadn't settled there. The test had been running for under a minute; its few games were thrown away unread, and are played again on the same draws. The strengths are set again too: the reader had skipped the games at 0.6, which left +1's to a guess.
- **Test:** beside today's worth at -20, -10, -5, -2, -1, +1, +2, +5, +10 and +20, 1,000 games each on the same draws, 800,000 on, never yet played. The strengths come from draws 900,000 on. Today's are [the approved ones](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it).
- **Measure:** Tetrises at the same push, within 3% or I say so. NES points, games ended early, luck dealt, pieces and total push a game are beside it. It's better at a level by over three errors. What a level does to the score is a curiosity: the level is its push.
- **Then** a weaker player, to check the dealing.
- **I expect** small differences above 0, and below 0 I can't call it: with a hostile dealer to come, many boards are lost whatever the piece, so worths may differ less.
- **Checked before this was fixed:** untrained, it deals the same 24 games as today's program, and trained, the same games at strength 0. Trials were on up to 150 games and draws 700,000 on.

## Does the simple version work on a good network? (fixed 25 December, 03:35 UTC, before any of its games)

**Done:** [it doesn't](RESULTS.md#the-simple-version-fails-on-a-good-network-too-playing-to-win-needs-its-other-parts), −0.1 ± 0.35 points. The whole player gains +2.2 ± 0.5 on the same deals, so the second outcome below: the correction, the forecast or both are needed.

**Proposed next, not started.** The simplest version with both parts, on the recipe's network, cheapest question first. Core-hours are estimates from the runs before.

1. **Can that network gain at all? About 3 core-hours, no training.** Lend it today's correction and forecast, at equal time, 6,000 new deals. Under +1, stop: the network is the trouble, and training parts for it would be wasted.
2. **Its own parts, about 2.** A forecast of the final count from its own games, and one correction of 9,000 updates.
3. **The test, about 5.5,** 12,000 new deals, with the mark of [test 1](#from-random-weights-to-a-player-that-plays-to-win-as-simply-as-possible-fixed-24-december-2204-utc-before-any-game-is-scored): +1.5 and over three errors, times within 3%.

**Step 1 is done and passed:** [+1.4 ± 0.5 points](RESULTS.md#with-todays-parts-lent-to-it-the-recipes-network-does-gain-from-aiming-to-win), with 3.4% less time than its rival. Step 2 waits for the coordinator.

**Step 1, fixed 25 December, 05:09 UTC, before its games. The coordinator said yes.** The network is `simple-20261226`, for both sides. One aims to win with today's correction and forecast, the other for Tetrises at its usual .00012. Deals 4120030000 on, 130 lines, empty boards, up to three ahead, once, read once. Luck out is the measure. **Under +1, stop.** At +1 or more, step 2 waits for the coordinator. The forecast reads columns, so the network is padded with zeros and both sides play in the full build, slower than its own but equally so. The price comes from times alone on deals 4121000200 on. If the time ends over 3% out, I say so.

A second fault turned up first: in the `SWIFT=2` build a padded network's forecasts were up to 3 Tetrises out, because the 16-bit sums clipped where a network has no column weights. It's repaired in `small.h`, and is .014 out at most now. No result used it: the padded games so far were in the `SWIFT=1` build, and today's network forecasts and plays the same before and after.

**The ceiling is done:** [2.90 ± 0.25 points](RESULTS.md#what-the-win-player-could-learn-from-its-own-search-3-points-at-most), between the two marks. Step 2 is paused, as playing to win now comes second.

**Then the perfect learner's ceiling again,** on the repaired player. The same 480 deals, arms and rule [as before](RESULTS.md#what-the-win-player-could-learn-from-its-own-search-3-points-at-most), after 30 pieces. **3 points or more reopens teaching the win player, under 1.5 closes it,** and between them the coordinator decides.

**How to train any new correction:** on the chance of winning against the spread of the rival's final counts, not on one set goal a game as now. A set goal gives nothing for a near miss, and players trained on it [miss by more](RESULTS.md#the-simplest-way-to-a-win-player-failed-the-recipes-network-gains-nothing-from-aiming-to-win).

The recipe's network [gained nothing](RESULTS.md#the-simplest-way-to-a-win-player-failed-the-recipes-network-gains-nothing-from-aiming-to-win) from aiming to win. Is that the network, or the missing parts? Requested by the coordinator. Turbo6.

- **Network:** today's, `tetris-only-1-leaffit-then-playouts-1`, for both sides. The rival is its own Tetris-only self at .00028.
- **Simple:** no correction, and the formula for the rival's count. **Whole:** today's win player, with the correction and the forecast network.
- **The same 6,000 new deals for both,** 4120024000 on, 130 lines, empty boards, up to three ahead, once. Luck out is the measure, plain beside it. That should give ± 0.37 each, so +1 shows at about 2.7 errors.
- **Equal time:** each at the price where it takes its rival's time, set from times alone on deals 4121000200 on. If a side ends over 3% out in the test, I say so beside its result.
- **What each outcome means:**
  - **Simple is at +1 or more and over 2.5 errors:** the simple version works on a good network, so the recipe's network is what to improve.
  - **It isn't, and whole is:** the correction, the forecast or both are needed whatever the network. The gap between them, paired, says how much they're worth.
  - **Neither is:** nothing is learnt about the parts, and today's edge at equal time in this build is in doubt.
- **First a repair.** In the `SWIFT=2` build the forecast of the rival's count read a stale clock: over 1,500 boards it was 2.4 Tetrises out (standard deviation), 0.4 low on average. It has been so since `831542b4`, 11:07 UTC on 24 December, my mistake. The recipe's tests used the formula and so weren't touched. With the repair both builds agree within 0.005. So whole isn't the player of yesterday's games in that build, and may do better.
- **Time:** about 15 minutes for the prices and 80 for the games, so by about 05:30 UTC.

## From random weights to a player that plays to win, as simply as possible (fixed 24 December, 22:04 UTC, before any game is scored)

**Done:** [test 1 failed](RESULTS.md#the-simplest-way-to-a-win-player-failed-the-recipes-network-gains-nothing-from-aiming-to-win), −1.2 ± 0.3 points against the +1.5 asked for. Test 2, the drops and the repeat weren't run. I swapped parts one at a time instead, and no single one explains it.

[One command](RECIPE.md) makes a player for Tetrises from random weights, with nothing borrowed. What's the least to add so that it plays to win at 130 lines? Requested by the coordinator. Turbo6.

**What today's win player is made of,** beyond a network for Tetrises with its pruner and table:

| part | what it does | cost today | here, on the recipe's network | can it go? |
|---|---|---:|---:|---|
| 1. its own games, 10,000 without search | how far its forecasts miss (S), and where practice begins | 10 min, 4 cores | 9 s | small enough to keep |
| 2. the correction (C), 9,000 updates by self-play | what S and the forecast leave out about winning | 75–90 min, 1 core | 38 min, 1 core | **nearly all the time.** Try 1,000 updates, or none |
| 3. a forecast of the rival's final count, a network of its own | what each final count is worth | borrowed: 600,000 games of an older network, then 6,400 games and 1.5 min | none | **dropped from the start.** The points network's own forecast and S already give the chance of each count |
| 4. a price for the search | equal time a move | 10 min | about 3 min | needed, by the clock |
| inside 2: the need as an input, a slow copy, a trace, three passes, a falling rate, an average at the end | | | no time to speak of | kept as they are. Dropping them saves no time |

"Here" is a build that reads rows only with the faster arithmetic, where part 2 trains as before (checked over 600 updates, two seeds each).

- **The simplest version, tried first:** parts 1, 2 and 4 on `simple-20261226`, with its own pruner and table. 9,000 updates, rate .0005, seed 1, the last weights. Nothing else is tried first.
- **Test 1, the edge over its own Tetris-only self:** 12,000 new deals, 4120000000 on, empty boards, 130 lines, up to three ahead, the rival at its price from the recipe (.00012), equal time by the clock. Luck out is the measure, plain beside it. **It succeeds at 1.5 points or more and over three errors.** Today's player got +2.4 ± 0.35, but took 1.36 times its rival's time in that build. Here the times are equal.
- **Test 2, against today's best win player,** on the same deals. Each side plays in its own process with the build that suits it, today's at a price that takes the same time a move. No mark is set, as nothing depends on it.
- **Then the drops, on the same deals:** 1,000 updates. If that holds, no C at all; if not, 3,000. A drop holds if it still passes test 1 and isn't behind the 9,000 by over two paired errors.
- **Then a repeat, if test 1 passed:** the simplest version that held, on `simple-20261225`, against its own Tetris-only self, on 12,000 other deals, 4120012000 on. Same mark.
- **Prices** come from times only, on deals 4121000000 on. Those games aren't scored.
- **Expected:** an edge of 2, 1,000 updates losing a little, and no C failing, as [it did before](RESULTS.md#aiming-to-win-at-equal-time-confirmed-on-fresh-starts) (+0.9 ± 0.9). About 48% against today's best, whose network is [0.19 Tetrises a race better](RECIPE.md#the-shorter-recipe-whole-from-a-third-seed).
- **What it can't show:** a loss under about 0.7 points from a drop.
- **Time:** training 40 minutes, then about 85 minutes for each set of 12,000 games: test 1 by about 00:30 UTC, test 2 by 02:00, the drops by 05:00 and the repeat by 06:30.

## Teaching the win player its own search's opinion (fixed 24 December, 17:51 UTC, before any label)

**Done:** [no gain](RESULTS.md#teaching-the-win-player-what-its-search-sees-further-on-no-gain), +0.0 ± 0.2 points on the 800 unread deals against the 0.5 asked for, so no race.

A perfect learner of what the search says one piece further gains [3.0 ± 0.3 points](RESULTS.md#what-the-win-player-could-learn-from-its-own-search-3-points-at-most). How much of that can the correction hold, at its present size and speed? Requested by the coordinator. Turbo6.

- **A reason for doubt:** the correction was trained on its own games towards what one piece further says, so it has already had one-piece labels, of a sort. What's new is where they're made, on the boards where the search stops, that they don't move as the network learns, and that they can look further.
- **Labels:** boards the search values, in games of today's player against the best Tetris player on new deals (4110000000 on), at every third move. Siblings are kept together, all the replies to one piece on one board, as the gap between them is what decides a move. Each gets the chance to win that a further look gives. No playouts.
- **Two kinds, compared in a pilot:** one piece further, and two with the best 5 replies kept. At 340 pieces two did nearly as well as three, and one wasn't tried.
- **Pilot, under an hour of labels:** both kinds on the same boards, one fit each from today's correction. **Stop if** neither takes 10% off the error variance of the gaps between siblings, on held-out deals, judged by the two-piece labels.
- **The pilot (18:18 UTC) passes, just:** on 400 held-out deals two pieces further take 12.6 ± 1.9% off, one piece 9.8 ± 1.3%. But of 11.3 points a deal that the labels say those boards hold, the fits pick up 0 to 0.2, and three of them gain −0.2 ± 0.3, 0.0 ± 0.4 and +0.1 ± 0.45 in play on 120 development deals. So the gate now looks unlikely.
- **The six fits, fixed at 18:35 UTC before any of them,** on 4 million positions, 5 passes each: rate .001 with seeds 1 and 2, rate .002, replies counted more the nearer they are to the best (within 1 point, and within 3), and one that holds the level of a position more tightly. The one that gains most after 30 pieces on development deals 0–239 goes to the gate.
- **Then** four times as many labels of the better kind, about 6 fits, and the choice among them on development deals.
- **Gate, once:** the 800 unread deals 4080001200–1999, played on 32 times where the new player lands elsewhere. That should give about ±0.2. **Race only if** it's at least +0.5 after 30 pieces and over two and a half errors.
- **The race:** the new win player directly against today's, 36,000 new games, the same time a move. That gives ±0.2, so +0.5 shows at two and a half errors, and +0.4 is the least that shows at two. About 3 hours. The 480 deals before suggested ±0.15 for the gate; that was too hopeful, as their own error was 0.28.
- **My guess:** +0.3 to +0.6, so more likely than not it stops at the gate. At 340 pieces a network learned a third of a perfect fit, which would be +1.0 here, but it hadn't had such labels before.
- **Time:** an hour to write, an hour for the pilot, 2 to 3 for the rest and the gate, then the race if there is one.

## Can the win player learn its own search's opinion? First, how much there is (fixed 24 December, 11:09 UTC, before any of its deals)

**Done:** [3.0 ± 0.3 points](RESULTS.md#what-the-win-player-could-learn-from-its-own-search-3-points-at-most), over the 1 point asked, so [labels are next](#teaching-the-win-player-its-own-searchs-opinion-fixed-24-december-1751-utc-before-any-label).

More search is worth [about 2 points of win share](RESULTS.md#a-few-playouts-during-play-at-the-closest-calls-no-better-than-more-search) to the player that aims to win, against a rival whose time stays the same. Part of that might be taught to its correction: at the boards where the search stops, what a look further says the chance to win is. No playouts, so no noise in the labels. Requested by the coordinator. Turbo6.

- **The check, before any label:** a perfect learner. It's today's player at today's price, but every value its search uses is what a look one piece further says, over all seven next pieces with the best reply to each. A network can't do better on these labels. It takes about 20 times as long, which doesn't matter here.
- **Measured** as before: today's player plays 480 new deals (4080000720 on), and wherever the perfect learner lands elsewhere, both landings are played on, 32 times, for 30 pieces. More search at price .0001 is beside it on the same deals.
- **Stop if** the perfect learner is worth under 1 point after 30 pieces.
- **If it's 1 or more,** a network keeps only part. At 340 pieces it learned about a third of a perfect fit to such labels. So if it's 2, I'd expect about +0.6.
- **Games that would need:** the win share of one game with luck out varies by about 38 points, so ±0.2 takes about 36,000 games of the new win player directly against today's, about 3 hours on four cores. The gate comes first, with about ±0.15 on 480 deals, and there's no race unless it says at least +0.5 and over two and a half errors. Labels get their own plan.
- **Limits:** labels from two or three pieces further would hold more. At 340 pieces two instead of three cost little. One wasn't tried there.
- **A bug, found from its result (24 December, 17:10 UTC):** the first run said −22.9 ± 0.7, which is no perfect learner. In the faster build the extra look placed its pieces by another board's column heights. Fixed: on 40 development deals it changes 12 landings a game, not 44, and is worth +3.2 ± 0.8 after 10 pieces, where the broken one was −24.7. The first run's figures for it are void. The check is run again on the same 480 deals with the same rule, as nothing learned from them went into the fix. More search never used that code, so what it showed there stands (+2.4 ± 0.2).
- **Time:** about two hours, once [the games at three speeds](#does-aiming-to-win-gain-more-with-more-time-fixed-24-december-1053-utc-before-any-of-its-games) are done. `d:` in [`src/winplay.c`](src/winplay.c).

## Does aiming to win gain more with more time? (fixed 24 December, 10:53 UTC, before any of its games)

**Done:** [it gains more](RESULTS.md#aiming-to-win-is-worth-more-with-more-time): +1.2, +2.4 and +3.3 points of win share, fast to slow, each ± 0.35.

Aiming to win beats the best Tetris player [52.5 to 47.5](RESULTS.md#where-playing-to-win-gets-its-edge) in the same time a move. Is that worth more or less as both get stronger? Requested by the coordinator. Turbo6.

- **Players:** the same network, pruner and table on both sides, 130 lines, empty boards, up to three ahead. One aims for Tetrises, the other to win with `goal-tetris-leaffit-65.bin`. Both get the same time a move, at three speeds:

| | time, today's = 1 | price, for Tetrises | price, to win | ms a move, for Tetrises / to win |
|---|---:|---:|---:|---:|
| fast | 0.3 | .002 | .0115 | 0.82 / 0.86 |
| usual | 1 | .00028 | .0017 | 2.74 / 2.62 |
| slow | 3.2 | .000013 | .00024 | 9.0 / about 8.6 |

- **Whose clock:** the prices give equal time in the ordinary build, as in every earlier test. The games are played with `SWIFT=2`, which plays almost the same and takes about half as long. That build speeds up the points network but not the correction, so in it aiming to win takes about 1.36 times its rival's time at the usual speed. Until the correction is sped up too, 52.5% is the edge at equal time in the ordinary build only.
- **Games:** 12,000 new deals from 4090000000 on, the same ones at each speed, played once. The stored 8,000 games at the usual speed aren't mixed in: those had their twin's luck taken out as well, and the same deals at each speed compare better.
- **Measure:** win share over 50 with luck out, plain beside it. The expected error is ±0.35 at each speed and at most ±0.5 on a difference, so a change of 1 point shows at two errors.
- **Reading, fixed:** the main comparison is slow less fast. Over two errors either way, aiming to win is worth more, or less, as players get stronger. Otherwise no change is shown, and the 95% interval says how large one could be. Slow less usual is given beside it. An edge exists at a speed if it's over two errors there.
- **Expected:** about the same at all three, 2 to 3 points. Without any search the correction gave [2.5 ± 0.6](RESULTS.md#playing-to-win-with-the-new-best-network).
- **Limits:** the pruner and table were fitted for the usual speed, and so was the choice of this way to aim to win. At most three ahead, so the slow players may be near what this search can give.
- **Time:** about 4 hours on four cores. [`tools/win_speeds.sh`](tools/win_speeds.sh), [`tools/win_speeds.py`](tools/win_speeds.py).

## A few playouts during play, at the closest calls (fixed 24 December, 08:11 UTC, before any network or player for it is built)

**Done:** [no better than more search at the same time](RESULTS.md#a-few-playouts-during-play-at-the-closest-calls-no-better-than-more-search), +0.1 ± 0.1 points against the 1.0 asked for, so no race.

[About 5 points of win share a game](RESULTS.md#how-much-more-there-is-in-playing-to-win) are in close calls, and [a network couldn't learn them](RESULTS.md#can-the-win-network-learn-from-its-close-calls-not-at-this-size). Can the player play the closest ones out as it goes, and is that a better use of the time than searching more? 130 lines, played to win. Requested by the coordinator. Turbo6.

1. **Where to look.** A cheap rule guesses, from what the player knows after its search, how far playouts are likely to move the gap between two landings. It's fitted on the 383,739 labelled positions of deals 4070000000 on, 12 playouts a landing. It's judged on the 360 deals of the room test, which it never saw: the share of the 4.6 points in the moves it picks, at 2, 5, 10, 20 and 40 a game.
2. **How many playouts.** Development deals (4049000000 on) with every playout kept: 5 or 10 pieces long, how many, and when to stop. The price is the time they add, averaged over a game.
3. **Equal time.** The comparison is today's win player, given the same average time a move as more search: a lower price, and more replies if that's better on development deals. Both are chosen on development deals, at about 1.25, 1.5, 2 and 4 times today's time.
4. **The check, once,** on 480 new deals (4080000240 on). As before, today's player plays, and wherever the playout player or the longer-searching one lands elsewhere, the landings are played on 128 times, 30 pieces. Those playouts share nothing with the ones that choose.

- **Race only if** the playout player is worth at least 1.0 point a game more than the longer-searching player at the same time, and over two standard errors. Then 8,000 new deals each against the best 340 player, at equal time. Otherwise the check is the answer.
- **What I've seen already, on the room test's own deals:** two playouts of a pair of landings differ by about 1.8 points, against gaps of around 1 worth finding, so a few may be enough. A rule fitted there, cross-validated by deal, finds 0.5 points in 2 moves a game, 2.1 in 10 and 2.8 in 20. So "two landings a game" is too few: which two is only known after playing many out.
- **My guess:** one playout of one landing takes about as long as a move, so 10 moves with 8 each cost about half a game's time again, for +1 to +1.5. More search for the same time gives perhaps +0.3 to +0.5. So near the mark, either way.
- **Weak points:** the check's playouts end in the same network's opinion as the ones that choose, though 20 pieces later. A race wouldn't share that. The rule is judged on deals I've already looked at in the last test.
- **It should say** whether the same would carry over to 340 pieces.
- **Times:** rule about 09:15, development about 11:00, check about 12:30, and a race, if any, to about 15:00.

**Choices for the check, fixed at 09:25 UTC on 100 development deals, before a deal of it is read.** Worth in points of win share a game after 30 pieces, time against today's player:

| | time | worth |
|---|---:|---:|
| playouts of 10 pieces, 4 or more a landing, 13 places a game | 1.90 | +0.06 ± 0.21 |
| playouts of 5 pieces, 16 or more, 15 places | 2.20 | +0.79 ± 0.21 |
| **playouts of 3 pieces, 16 or more, 15 places** | 1.72 | +0.62 ± 0.19 |
| **the 5-piece ones after a longer search, 14 places** | 3.34 | +1.98 ± 0.33 |
| more search, price .0008 / .0006 / .0004 | 1.60 / 1.92 / 2.44 | +0.40 ± 0.21 / +0.87 ± 0.28 / +1.30 ± 0.29 |
| more search, price .0003 / .0002 | 2.85 / 3.52 | +1.32 ± 0.31 / +1.50 ± 0.36 |

- **The rule** guesses the mean and spread of a gap from the search's own values, the chance to win, the lines left and a few facts about the two landings. A landing gets another batch while the expected gain for each playout is above a price. On the room test's deals its picks hold 0.4 points in 5 moves a game, 0.8 in 10, 1.0 in 20 and 1.4 in 40, of 4.6.
- **A few playouts mislead:** one in many loses the game, and 4 seldom show it. So at least 16. Shorter ones cost less and work as well.
- **The check:** the two in bold, against more search at the same time (prices .0007 and .00022), and price .0001 to see how far more search goes. The mark is as above, for either pair. I don't expect it to be met.

## Can the win network learn from its close calls, or from seeing the lines left? (fixed 24 December, 03:38 UTC, before any fresh deal is read)

**Done, 08:08 UTC: no gain, −0.2 ± 0.3 points a game on 240 new deals, so no race.** [Result](RESULTS.md#can-the-win-network-learn-from-its-close-calls-not-at-this-size). The check ran once, in two sittings: it was cut off at 55 deals by a time limit and carried on with the same deals, unread until all 240 were done. The spread was twice what I'd expected (± 0.31, not ± 0.15), but the answer to the rule is the same.

[4.6 ± 0.5 points of win share a game](RESULTS.md#how-much-more-there-is-in-playing-to-win) are left in close calls. How many can the network that aims to win hold, at the same time a move? Requested by the coordinator. Turbo6.

**Two ways of teaching the correction C** (`goal-tetris-leaffit-65.bin`), the network for Tetrises under it staying as it is:

1. **The lines left as an input.** C is told only a guess of the pieces left, as [Turbo2's networks](RESULTS.md#a-network-that-knows-the-lines-left-298-points-a-game) were before they gained from seeing the lines. `LINED=1` shows it the lines with the same 18 inputs, their weights starting at 0, and trains on by self-play: 6,000 updates, seeds 81 and 82 at rate .0005, 83 at .0002.
2. **Playouts.** At a third of the moves in its games, and all with under 30 lines left, the candidates of [`src/winroom.c`](src/winroom.c) are played on for 10 pieces, 12 times each. C is fitted to the gaps between them ([`src/winfit.c`](src/winfit.c)), from the best of the first step or from C itself. The deals are 4070000000 on.

**The gate, before any race.** On fresh deals, 4080000000 on, today's player plays its games. Wherever the new one would land elsewhere, both landings are played on 128 times on the same pieces. The sum over a game is what the new choices are worth, after 30 pieces. It's about three times as precise as a race for the same time. Today's network plays on, so it leans a little to today's player.

- **Choosing** among networks uses development deals and held-out labels only. One network goes to the gate, once, on 240 deals (about ± 0.15).
- **Race if it gains at least 1.0 point a game there and over two standard errors:** 8,000 fresh deals at equal time against the best 340 player, beside today's win player on the same deals. Under 1.0 a race couldn't tell it from today's (about ± 0.4), so the gate's figure is the answer.
- **Stopping early:** after about 100,000 labelled positions a fit is made. If the error on held-out deals doesn't fall by two standard errors, no more labels are made.

**Development so far**, on 300 deals of 4049000000 on with 18,438 labelled positions:

- A fit on 15,400 of them made held-out error worse, at every rate tried. Too few.
- 2,400 more updates of self-play without the lines gained nothing (three runs): the error is 0.001 to 0.005 worse, each ± 0.004, on 0.56 points squared.
- The average of this C and the one for the network before: +0.2 ± 0.2 points a game by the gate's measure, on 124 deals, before paying for 40% more time. So that's out.
- Room by lines left, from the last test: the last ten lines hold about 0.9 of the 5.0 points in 7% of the moves, so those get extra labels.

**My guess:** +0.5, so most likely no race. At 340 pieces a network kept a sixth of what 781,118 positions of playouts knew.

**Times:** the lines runs about 04:25, first fit about 05:20, labels done about 07:00, gate about 07:30. A race would end about 09:45.

## How much more is there in playing to win? (fixed 24 December, 01:05 UTC, before any of its test games)

**Done, 02:28 UTC: +4.6 ± 0.5 points after 10 pieces and +5.0 ± 0.8 after 30, so there's worthwhile room.** [Result](RESULTS.md#how-much-more-there-is-in-playing-to-win). A fit comes next, with its own plan.

[Playing to win](RESULTS.md#where-playing-to-win-gets-its-edge) takes 52.5 ± 0.4% of games from the best 340 player. How many points of win share does it still give away by judging landings wrongly, and where? The best 340 player's own gain came from playouts, so if there's room the same step is tried here. Requested by the coordinator. Turbo6.

- **Positions:** 360 new deals from empty boards, 130 lines, games 4060000000 on, the player as before against the best 340 player. A tenth of its moves are picked by a hash of the deal and piece, about 12,000.
- **Candidates** ([`src/winroom.c`](src/winroom.c)): the landing it chose and up to three others within 1 point of win chance of it, one piece ahead.
- **Choosing:** each is played on for 10 pieces up to 128 times, the same pieces for all, both sides without search. A landing is worth the chance of winning after that, less the luck on the way. The gap one piece ahead counts as 32 playouts.
- **Scoring the choice:** 128 new playouts of the choice and of its own landing, so the pick isn't flattered. Worth is taken after 10 pieces and again after 30, where the network has less say. The mean gain at a move times the moves in a game is the *room*, in points of win share a game.
- **Not whole games played to the end and wins counted,** as first asked: one win or loss is about 40 times as noisy as this, and most gaps are a few tenths of a point.
- **A check on the measure:** the Tetris player's own landing is scored in the same positions. Its shortfall over a game should come near the 2.5 points already measured in whole games.
- **Rule:** there's worthwhile room if it's at least 1.5 points and over two standard errors, after 10 pieces and also after 30. Then the correction is fitted on such playouts, with its own plan fixed first and Turbo2's network that takes the lines left looked at before it. Otherwise the answer is that 52.5% is near what this search and size can give.
- **Beside it, deciding nothing:** the room behind, level and ahead, and by lines left.
- **Limits:** a gain at each move is added up as if the rest of the game were played as now. It's room for *this* chooser: perfect choices would find more, and a network will hold only a part. The players that play on don't search.
- **Development:** 64 deals of 4049000000 on, 48 with other settings. They showed roughly +5 ± 2 and +9 ± 4, and set the margin, the playouts and the 32. **Expected:** +3 to +6, more of it behind and level.
- **Time:** about 1 h 35 min on four cores, so results about 02:55 UTC.

## Where does playing to win get its edge? (fixed 23 December, 21:00 UTC, before any of its test games)

**Done, 24 December, 00:24 UTC: [+2.5 ± 0.4, about half of it from behind and half from level](RESULTS.md#where-playing-to-win-gets-its-edge).** The games took 3 h 23 min.

[Aiming to win](RESULTS.md#playing-to-win-with-the-new-best-network) beats the best 340 player 52 to 48 from uneven starts. From empty boards it's only shown to be [+0.9 ± 1.1](RESULTS.md#handicapped-games-first-round). Is there an edge from empty boards too, and does it arise when behind, level or ahead? Requested by the coordinator. Turbo6.

- **Players:** as in the handicap round's games with even pieces. The best network at 340 pieces with its pruner and table, 130 lines, search up to three ahead. One aims for Tetrises at price .00028, the other to win with its own correction at .0017. On 200 development deals they took 2.85 and 2.89 ms a move.
- **Taking over (`goal split` in [`src/goal.c`](src/goal.c)):** on each deal the player aiming to win plays the rival, and the Tetris player takes over from it after 0, 50, 100, ... pieces and finishes the game. Same pieces, same rival. Taking over at once makes a twin of the rival, so that's a draw. What each further 50 pieces of aiming to win adds is the difference between two such games, and the parts add up to the whole edge exactly.
- **Each part goes to where it began:** behind, level or ahead in Tetrises made at the start of those 50 pieces.
- **Games:** 8,000 deals from empty boards, new games from 4050000000 on, played once by [`tools/win_split.sh`](tools/win_split.sh). About 2 h 50 min on four cores. Games 4049000000 on were for development.
- **Measure:** win share with luck out, less 50, and with the twin's luck used too. On the same pieces the twin's luck averages to nothing and goes with this player's, so taking out its fitted share (about −.44 on development deals) cuts the error by a tenth, to about ±0.4. Luck out as before, and plain, are shown beside it.
- **Shown** if the edge is over two standard errors. A place has an edge if its part is over two standard errors, and the edge is *mostly* from there if its part is also over half of the whole.
- **Beside these, deciding nothing:** the same by the chance of winning at the start of each part (under 40%, between, over 60%), by pieces played, and by the size of the lead. Being level is common, above all early, so each part is also given for each 50 pieces spent there.
- **Then, if it's mostly from being behind** (or from ahead or level): what the two players do differently on the same boards there, in lines cleared, height and deaths, with example boards. Those are descriptions and not tests.
- **Limits:** the rival is a copy of the same network, so both start with the same boards and play alike until something differs. The edge against another network may differ. A part counts what 50 pieces of aiming to win are worth when the Tetris player finishes the game.
- **Expected:** +1 to +2 in all. I don't have a good guess at where. The development deals say ±2 for each place.

## Longer training for the larger high-rate dials (fixed 23 December, 20:33 UTC, before any of its training or replays)

Does training `models/tetris-s24-36-24-96-high-dial-{1,2}.bin` for longer keep helping? They have had 23,400 updates at high rates, [in two halves](results/dial/larger-high-plan.md). A 40% player trained in one stage for 50,000 updates provisionally lives about 2.2 times as long as the two 40% dials that had 19,500, and length may be why. Nobody has tried it at high rates.

**Training,** both seeds, two threads each, the same trainer (commit f330c17) and settings. Each leg starts at the full learning rate, which falls over its last quarter, as both halves did.

| | Updates more | High-rate updates in all | From |
|---|---:|---:|---|
| Leg 1 | 11,700 | 35,100 (1.5 times) | the published network |
| Leg 2 | 23,400 | 58,500 (2.5 times) | leg 1's end |

**A look after each leg, no search:** Tetrises a life at 54% and 60%, by replay ([`tools/raredeaths.py`](tools/raredeaths.py), 2M pieces of play, replay seeds 1 and 2, averaged). The starting networks get the same. Prices come from each network's own rate table. Each count is given with the Tetris rate it was played at.

- **The rates won't match exactly, and life is steep in the rate:** from 54% to 60% it falls to about a third, so half a point is worth about 10%. For the comparison each life is moved to exactly 54% or 60% along the network's own line between its two measured points (log life against rate).
- **The measure of a seed** is its life over its starting network's, averaged over the two rates in logs. The error is about 4%.
- **Gain:** that ratio is above 1 by more than 2 errors.
- **After leg 1:** go on with both seeds if either gains. If neither does, stop.
- **Beside it,** 20M pieces of ordinary play at 60%, as the starting networks had. With about 20 deaths it only checks the replays, and decides nothing.

**At the end,** each seed's best network by that measure, among those that gain over their start. Each gets its own pruner and plays the 160 development races at 10,000 pieces (block 1, races 0–159) with the search seed 1 used: best 3 landings, two ahead, one reply, kept to 80%. It's compared with seed 1's stored races, luck out. **If it leads by at least 5 Tetrises and more than 2 errors on both seeds, I propose a confirmation.** No reserved blocks without the coordinator's yes. If a seed has no network that gains, there's nothing to propose, and the other seed's races are only reported.

**Result (23:56 UTC): no gain on either seed, so it stops after leg 1.** 11,700 more updates changed Tetrises a life by 0.96 times on seed 1 and 0.99 times on seed 2, each ± about 4%. So a gain of over 8% is unlikely on either. [Written up here](results/dial/larger-high-plan.md#longer-training-doesnt-help-2356-utc). Leg 2 and the races weren't run.

The script is [`tools/longer-high.sh`](tools/longer-high.sh). Lives with search are measured [separately](#how-long-does-the-larger-dial-live-with-search-at-54-to-64-fixed-23-december-2028-utc-before-any-life) and aren't part of this.

## A faster record player at 340 pieces (fixed 23 December, 20:45 UTC, before any scored race)

How much would a faster player gain, and can we have one? [Playing close calls out](#how-many-tetrises-are-left-to-win-by-judging-moves-better-fixed-23-december-1743-utc-before-any-of-its-test-races) gained little, so what's left at 340 pieces looks like speed. Requested by the coordinator. The player is `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` with its usual pruner and table, price .00028.

1. **What speed is worth.** The same player given 1.5 and 2 times the time, by a lower price: .00011 and .000047, set on block 60 by timing alone (1.65 ms a move at .00028, 2.55 at .0001, 3.2 at .00005). Blocks 0–3, 1,024 races each, against its ordinary races already there, luck out as in [`tools/playrace.py`](tools/playrace.py). **If twice the time gains less than 0.05 Tetrises, everything stops there.** The error is expected to be about 0.02. [An older player](RESULTS.md#how-much-is-left-in-the-search) gained 0.040 ± 0.022 for 1.8 times the positions and 0.115 ± 0.032 for 3.1 times the time, which puts twice at about 0.07.
2. **Where the time goes,** on a quiet core: the value network, the pruner, making landings, and the rest.
3. **Changes that leave every value and choice alone come first,** if the profile shows any worth having. Checked by the same races move for move. Then **smaller numbers:** 16 bits, and 8 where little is lost, for whichever network the time is in. Before any race, on stored positions from block 60: how far values move, and how often the choice changes at a fixed search. At that fixed search (the same landings looked into) the rounded player must not lose more than 0.02 Tetrises, luck out.
4. **If it's really faster,** the time goes back into search: the price that takes the present player's time a move, set on block 60, then blocks 4–15 (3,072 races) against its ordinary races there, luck out. It passes at two standard errors. A record attempt needs the coordinator's yes.

The code goes into the shared evaluation files behind a build switch, off by default, and the default build must play exactly as before.

**Done, stopped after step 1.** Twice the time gains 0.019 ± 0.020 Tetrises, under 0.05 ([results](RESULTS.md#more-time-for-the-record-player-nothing-to-gain)). Steps 2 and 3 had been started while those races ran, so there's also [a build that plays the same in a third less time](RESULTS.md#swift-the-same-play-in-a-third-less-time).

## Do 16-bit numbers cost anything? (fixed 23 December, 21:35 UTC, before any scored race or life)

**Done: [it passed both parts](RESULTS.md#swift-the-same-play-in-a-third-less-time).**

`-DSWIFT=2` keeps the shares of the hidden sums in 16 bits, for the value network and the pruner ([small.h](src/small.h)). The pruner's last two layers use 16-bit weights too. Requested by the coordinator, for cheaper labels and long lives. On stored positions from block 60 values move by 1.3 points (typical size, 13 at worst), 37 of 10,396 choices without search change, and the pruner keeps the same landings in the same order 99.2% of the time.

1. **340 pieces, the same search:** `models/playouts/tetris-only-1-leaffit-then-playouts-1.bin` with its usual pruner and table at .00028, blocks 0–31, 8,192 races, against the same player with `-DSWIFT=1`, luck out ([luck.py](tools/luck.py)). **It passes if it loses no more than 0.02 Tetrises.** The error should be about 0.007.
2. **Lives at a 40% Tetris rate:** the 115,670-weight dials, `models/tetris-s24-36-24-96-dial-1.bin` and `-2`, each at the price its table gives for 40%, with the usual search (best 3, one ahead, above -10). Replay estimates by [raredeaths.py](tools/raredeaths.py), 1M pieces of play, replay seeds 61 to 64, `-DSWIFT=2` against `-DSWIFT=1` on the same seeds. **It passes if the eight ratios of Tetrises a life average, on a log scale, within two errors of 1.** The error should be about 6%, so a loss under about 12% could go unseen.

Whatever fails stays off for that use, and the note on how to switch it on will say so. No block above 31 is used.


## Which networks should the TurboStack app use? (fixed 23 December, 22:50 UTC, before any of its scores)

**Done: [results](RESULTS.md#networks-for-the-turbostack-app). The taught network for NES points replaces dist5, looking two pieces ahead for the opponent.**

Andrew wants the app's networks brought up to date. Its game is 130 lines from an empty board, scored in NES points, on its own piece sequences. Its judge and AI are dist5, a 51K-weight network with two outputs, looking one piece ahead from the best 3 landings. [`src/appgame.c`](src/appgame.c) plays that game with either side's networks. It gives the same eight games as the app's own record for its earlier network.

1. **Choosing, games 1–1,000:** the taught networks for NES score, the ones for Tetrises only and the record network, all with the app's search. Also how pieces left should be worked out from lines left.
2. **Confirming, games 100,001–104,000:** the choice against dist5, paired by game, at the same search and so about the same boards valued. Points first, then Tetrises and topping out. It's better at more than two standard errors.
3. **The AI's match,** where nothing ends at 130 lines: 1,000 pieces on, both told what the app tells dist5 now, or 340 pieces left for ours. Points a piece and deaths, games 200,001–201,000.
4. **Forecasts:** what each network says is still to come against what then came, by stage of the game, under the app's search. dist5's two outputs and the app's race score network (Zen #38, 100 pieces) are measured the same way. If ours is off, a small correction is fitted on games 1–1,000 and read on the confirming games.
5. **Storage:** 16 and 8 bits, by change in values, choices and points.

## The one-stage recipe held at a 60% Tetris rate (fixed 24 December, 23:57 UTC, before any of its starts)

From random weights in one stage, holding a 40% rate, a network makes [twice the Tetrises a life](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate) of the dials, and 1.4 times at the dials' own number of updates. Does it beat the larger dial at 60% too? More training [didn't help that dial](results/dial/larger-high-plan.md#longer-training-doesnt-help-2356-utc). Turbo10 runs the same at 65%, with the same settings but for the rate.

**The price on dying is what has to change.** The larger dial plays at 60% when a life is worth about 4,500 Tetrises, and at 65% when it's worth about 260 ([table](results/dial/rate-table-larger-high-1.csv)). At 40% it was millions.

| | At 40% | Here |
|---|---|---|
| Rate held, clean play without search (`AIM`) | .4 | **.6** |
| Lowest price, Tetrises (`LEAST`) | 300 | **10** |
| Price step for each point off the rate, every 100 updates (`GAIN`) | 2% | **6%** |
| Starting price | 1,000 | 1,000 |
| Highest price | 40M | 40M |
| Updates in all, the rate falling over the last quarter | 19,500 and 50,000 | **42,900** |

- **The step** is larger because the price moves the rate less up here: 1.3 to 1.9 points for each factor of e, against about 6 at 40%. The limit of a factor of 2 in 500 updates stays.
- **42,900 updates** is everything the larger dial had: 19,500 for the dial it grew from and 23,400 at high rates.
- **Everything else is as at 40%:** [`tools/endless40.sh`](tools/endless40.sh), 115,670 weights, discount .99, a bank filled by its own deaths. The larger dial learned with discount .997, so the two differ in that as well.

**Starts:** seeds 71 to 74, 4,000 updates each. **A start counts if at least 20% of its lines are Tetrises, and columns 1 and 10 together make at least half of its Tetrises,** in 300,000 pieces of clean play. The lowest seed that counts goes on, and strength isn't looked at. If none counts, seeds 75 to 78 do the same with `EDGE=1`. If none of those does, the one of all eight with the largest share in columns 1 and 10 goes on, and the result says so. Turbo10 uses the same seeds and rule. If our networks at 4,000 updates are identical, the two runs share a start, and both write-ups say that.

**The starts (24 December, 01:12 UTC, before training went on): seed 71 goes on.** Clean play, 300,000 pieces each:

| Seed | Price, Tetrises | Tetris rate | Column 1 | Column 10 | Together | Counts |
|---|---:|---:|---:|---:|---:|---|
| 71 | 10 | 54.4% | 30.2% | 24.1% | 54.3% | yes |
| 72 | 10 | 51.6% | 13.6% | 57.7% | 71.3% | yes |
| 73 | 10 | 56.0% | 26.8% | 22.7% | 49.5% | no |
| 74 | 31 | 61.7% | 17.4% | 64.3% | 81.7% | yes |

- **It only just counts, and hasn't settled on one well.** 74 looks better placed, at a higher rate with one main well, but strength was not to be looked at.
- **Turbo10's run at 65% goes on from the same network.** Seeds 71 to 73 are identical, file for file, because both prices fell to the floor alike. So the two runs are not independent starts: a poor start would hurt both.

**Changed at 01:18 UTC, after seeing the four starts and after Turbo10's run failed: seed 74 goes on instead of 71.** Turbo10's 65% run, from the same 71, reached only 61.3% without search at 12,500 updates and 62.3% at 20,000, with the price on its floor throughout, and was stopped. Mine was stopped at 6,200 updates, at 53.9%. The new rule is the start with the highest Tetris rate and the largest share in columns 1 and 10, which is 74 on both.

- **So this is a chosen start, the best of four, and the choice was made knowing their strength.** The result says what the recipe can do from a good start, not what it does on average. Any recipe that comes of it has to pick its start this way, and a second try needs four new ones.
- The bars and the rest of the plan stay as they were.

**At 12,500 updates:** only the main well, the rate and the price. It stops there only if clean play is more than 5 points from 60%, which would mean the price can't hold it.

**Passed (01:53 UTC).** Clean play is at 59.3%, with a life worth 1,682 Tetrises and 1 death in 300,000 pieces. The main well is column 10, with 77% of Tetrises, and column 1 has 9%. It trains on to 42,900.

**Judging, as the larger dial was [with search](#how-long-does-the-larger-dial-live-with-search-at-54-to-64-fixed-23-december-2028-utc-before-any-life):** Tetrises a life at 60%, best 3 landings one ahead on risky boards, [`tools/searchedlives.py`](tools/searchedlives.py), 4M pieces, replay seed 47. The dial makes 127,000 (115,000–140,000) at 60.1%.

- **When to search is set by time alone.** The dial searches above a log risk of -7, for 1.06 times the time of playing without. With another discount the same number means another risk, so this network gets the whole-number level whose time is nearest 1.06 times, measured before any life.
- **The price** comes from its own table of rates. The life is given with the rate it was played at, and moved to 60.1% by the dial's own slope, a factor of about 1.25 a point.
- **Better:** at least 165,000, 1.3 times the dial. **Level, within what one start can show:** 100,000 to 165,000. **Worse:** under 100,000.
- **If it's level or better,** a second start is next, with the coordinator's yes. If it's worse, it's written up and closed.
- One start can't show that the recipe is reliable, and the dial's figure with search is one seed too.

**Worse, so it's closed (04:09 UTC, 24 December).** With search it makes 54,800 Tetrises a life at 60.2%, 0.45 times the dial's at the same rate ([results](RESULTS.md#one-stage-from-random-weights-at-a-60-tetris-rate-it-holds-the-rate-and-lives-half-as-long-as-the-dial)).

## What does the app lose by counting pieces in a game that counts lines? (fixed 24 December, 00:39 UTC, before any training or scored race)

**Done, 03:12 UTC on 24 December: it passes,** +298 ± 33 points a game, of which 184 ± 32 is the lines and the rest is longer training ([results](RESULTS.md#a-network-that-knows-the-lines-left-298-points-a-game)).

Andrew will later choose between changing the TurboStack app's rules and a network that understands lines left ([its networks](RESULTS.md#networks-for-the-turbostack-app)). This puts a number on the second. It isn't the final network. Today five-pair-1 is told floor((10 × lines left + 84 − cells) / 4) pieces left.

**First look: where the points and deaths fall.** Five-pair-1 with the app's search, games 300,001–302,000 ([`tools/appstages.py`](tools/appstages.py)): 30,431 ± 77 points, 8.2% top out.

| Lines left | Points | Points a piece | Games that top out there | Guess less the pieces that came |
|---|---:|---:|---:|---:|
| 101–130 | 7,225 | 80 | 0.3% | +2.5, spread 5.0 |
| 41–100 | 13,788 | 92 | 0.9% | +2.7, spread 4.9 |
| 11–40 | 6,975 | 94 | 1.1% | +2.7, spread 4.9 |
| 5–10 | 1,445 | 98 | 1.2% | +2.4, spread 4.8 |
| 3–4 | 351 | 56 | 2.0% | +2.5, spread 4.5 |
| 1–2 | 647 | 100 | 2.8% | +0.7, spread 4.9 |

- **The guess is good:** two or three pieces too many at every stage.
- **What it can't tell the network is how the game ends.** The last clear may overshoot, so with one line left a Tetris still pays 1,200 while a single ends the game for 40. 85.4% of finished games already end with a Tetris. If all did, that's about 155 points a game more, and without the deaths in the last four lines about 50 more. **So the end holds at most about 200 points a game,** 0.7%.
- The rest of the game can't be bounded this way. One thing could matter there: of 130 lines, two can go in smaller clears without costing a Tetris (33 Tetrises are 132 lines).

**So it's trained.** `LINESLEFT=1` in [`src/net.h`](src/net.h): the network keeps its guess of the pieces left and is shown the lines left too, by 14 bumps on a log scale and four inputs for the remainder by 4. Games in training end when 130 lines are cleared, overshoot and all, and the next starts on the same board, as with pieces.

- **Start:** five-pair-1 and five-pair-2 with the new weights at 0. The start plays 400 of 400 games as five-pair-1 does. A first version with lines alone on the clock was dropped before training: it started 12,000 points a game worse, since clearing a line then looked like losing pieces.
- **Training:** as the second half of their own recipe: 24,000 updates of self-play at .0001, the average over the last 3,000, two threads. Both seeds run to the end, and nothing is scored on the way.
- **Control:** `nes-score-1` and `-2-48000-avg3000`, which are the same two networks after 24,000 more updates on the piece-count game. Without them, a gain could be the longer training.
- **Games:** 400,001–408,000, which nothing has used, the same pieces for all six players: five-pair-1 and -2, the two controls, the two new ones. The app's search of today, best 3 looked at one piece ahead, `LEFTOVER=84`.
- **Main test:** points a game, the mean of the two new networks less the mean of five-pair-1 and -2. Expected error about ±40.
- **Worth it: at least 150 points a game and more than two errors above 0.** That's about a fifth of what the update to five-pair-1 brings the app, and 40% of looking a second piece ahead. Under it, I'd tell Andrew the choice can be made on other grounds.
- **How much of it is the lines:** the new networks less the controls.
- **Beside it:** each seed, Tetrises, Tetris rate, topping out, the table above for new network 1, and new network 1 against five-pair-1 looking two ahead (best 4, best 3 replies), 4,000 of the games.
- No reserved blocks. My guess: about +100, mostly from the last ten lines.

## What does a faster player buy at 340 pieces? (fixed 24 December, 01:00 UTC, before any scored race of it)

With 16-bit numbers the record player takes half the time a move it did. Asked by the coordinator: what more search does with that time, where more time stops helping, and how plain search compares with playing close calls out at the same time. [Twice the time gained 0.02 ± 0.02](RESULTS.md#more-time-for-the-record-player-nothing-to-gain) on 1,024 races before, so I expect little at the top. The low end hasn't been measured for this network.

**Races:** 340 pieces, development blocks only, luck out, paired with the record player at its usual price .00028 (`SWIFT=2`, blocks 0–31, already played). All builds are `SWIFT=2`. "Kept" is the pruner's probability that replies are kept up to; replies are how many go on being looked into.

| Network | Kept, replies | Prices | Blocks |
|---|---|---|---|
| Record | .8, 3 | no search, .3, .1, .03, .01, .003, .001 | 0–15 |
| Record, at about the old time | .8, 3 | .00006 | 0–31 |
| Record, looser pruning | .95, 3 | .00028, .0001 | 0–15 |
| Record | .8, 3 | .0001 | 0–15 |
| Record, long | .8 and .95, 3 | .00001 | 0–7 |
| Record, longest | .95, 6 at .000003; .98, 12 at .000001 | | 0–3 |
| `five-pair-1`, own table and pruner, playing for NES score | .8, 3 | no search, .3, .1, .03, .01, .003, .001, .00028 | 0–15 |
| 13,342 weights, `xs2-tetris-4`, own table and pruner | .8, 3 | no search, .3, .1, .03, .01, .003, .001 | 0–15 |

**Read as follows:**

1. **The old time buys a clear gain** if .00006 beats .00028 by at least 0.05 Tetrises and by more than three standard errors over the 8,192 races. If so I say how much and ask for a reserved block. If not, there's no new record to confirm. The looser-pruning rows are for the curve: a win there would need its own fresh races.
2. **More time stops helping** at the shortest time that no longer one is ahead of by 0.05 or more.
3. **Against playing out:** the longest searches against +0.230 at about 300 times the time.

Times are taken again at the end, on an idle core, all settings in turn. No reserved block is used.

**Added 01:45 UTC, after the rows above for the record network and `xs2-tetris-4` were read:** a better 13,342-weight network has been [taught since](RESULTS.md#teaching-the-small-network-a-stronger-search-helps-twice-as-much-as-playouts). `results/small-step/said-2.bin`, with the start's table and pruner, plays blocks 0–15 without search and at 1, .3, .1, .06, .03, .01, .003 and .001, and becomes the small line. The record network also plays 1 and .06. The two lines cross where a straight line between points, on a log scale of time, gives them the same Tetrises, luck out.

**Added 03:41 UTC, after every row above but the 18 ms one was read:** .00006 beat .00028 by 0.031 ± 0.007, so by rule 1 there's no clear gain. But the looser pruning, .95 at the usual .00028, also takes about the old time (1.18 ms) and is 0.066 ± 0.017 ahead on blocks 0–15. It's the best of several, so that's no evidence yet. **It plays fresh blocks 16–31.** It counts as a clear gain if those blocks alone give at least 0.05, luck out, and more than three standard errors; both halves together are reported as well, not judged.

**Done, read 24 December, 05:18 UTC:** no clear gain at the old time (.00006: +0.031 ± 0.007; looser pruning on fresh blocks: +0.038 ± 0.017). More time stops helping at 2.4 ms (first given as 1.6; the times were corrected at 05:40). The longest search, 77 times the time, gains 0.136 ± 0.033 against 0.230 ± 0.055 for playing out. Small and large cross at 30 µs, 49 on the ordinary build. [Results](RESULTS.md#what-a-faster-player-buys-tetrises-against-time-a-move).

## A forecaster for the app that never goes below zero (first plan 24 December, 01:37 UTC; changed 01:41 UTC, before any test boards)

The app's rooms and its luck ask Zen #38 how many points the next 100 pieces will bring. On boards stacked 13 rows or more it answers below zero, down to −42,000 on junk, so a player who dies there gains race score. The first plan was a new network of the same size. **Andrew doubts it needs to be small**, and `nes-value` is already in the app. So the first question is whether that one will do.

- **Four forecasts:** Zen #38; `nes-value` told 100 pieces left; and each of them with a curve on its output, (x + √(x² + .01)) / 2 with x in thousands of points. The curve is never below zero, keeps the order of any two boards and gives an empty board less than a point more. It's made of operations every machine rounds alike.
- **Truth:** the points `nes-value` makes in the next 100 pieces, told 340 left as in a match, one landing deep, never topping out while another landing is there ([`src/aheadcheck.c`](src/aheadcheck.c)).
- **Boards:** starts 900,001–908,000: 35% its own games, 25% with 2–30% slips, 20% sloppier with a stack of 10 rows or more, 20% junk up to 15 rows. Each start gives boards 0, 5, 10, 15 and 20 pieces on.
- **Races:** 1,000 games of 400 pieces, 95,000,001 on, for each of `nes-value`, dist5, and dist5 slipping on 5% and 10%. Players of a kind are paired, 1 with 2 and so on, and read every 25 pieces to 300. A pair is won by whoever has more points at 400.
- **`nes-value` with the curve is good enough if:**
  1. by stack height from 10 up, its mean is within 10% of the points that came, or within 150 points;
  2. on the first two kinds of board under 13 rows, its squared error is no worse than #38's;
  3. whoever is ahead on its race score wins at least as often as whoever is ahead on #38's, by more than minus two standard errors, for every kind of player.
- **Beside it:** how often and how far each goes below zero, and how often topping out raises the race score by more than 200.
- **If only 1 fails,** a short extra training near death that keeps its play. A separate small network only if that fails too.
- **Then luck is measured again with it:** the 3,700, the pulls for each setting and past ±2, the suggested settings and the example boards.

### Luck, measured again with it (fixed 24 December, 01:49 UTC, before any of its games)

Luck is judged by each piece's best landing: its points now plus `nes-value`'s next 100 pieces, with the curve. **Players:** `nes-value` as the app plays it (pieces left worked out from the lines), alone and slipping on 2%, 5% and 10% of moves, and dist5. The app's 130-line game.

- **A typical game's luck** is its place among the player's own ordinary games by the luck of its pieces, on the bell curve: the median over the games. A level of 1 should be about one deviation.
- **Choosing**, 3,500 ordinary games (1 on) and 400 at each pull (2,100,001 on), with 3,700 standing in: the new number divides the pull so that ±1 gives 1.00 on average over the five players, both signs together, rounded to 50. Then each half level gets the pull that gives it on average, rounded to .05. Past ±2 the pull goes on as steeply as from ±1.5 to ±2.
- **Changed at 02:17 UTC, after the choosing games and before any test game: the old number and table stay,** 3,700 and pulls of -2.3, -1.5, -1, -.5, .5, 1, 1.65 and 2.4. On the choosing games they already give -1.87, -1.50, -1.11, -.58, .44, .93, 1.46 and 1.95 on average, all within .13. The rule above would have said 3,750 and -2.7, -1.5, -.9, -.45, .55, 1.1, 1.75, 2.5. Its -2 is the bad part: luck hardly gets worse there however hard it pulls, so it would make games much harsher for a tenth of a deviation.
- **Test**, 500 fresh games a level and player, 5,000,001 on: a typical game within .4 of its level for every player that finishes most games, as before. ±3, ±5 and ±10 are reported, not tested.
- **Suggested settings** in rooms: the rule stays 4 × ln(pace ratio) either way unless fresh room games, 1,000 a level and player, say another number from 6 to 10 in place of its 8 brings matches closer to even by more than 1 point on average.

## Perfect tens against luck (fixed 24 December, 02:28 UTC, after a first look at 300 games a setting and before the table)

100 pieces, the last a known I, the kinder ending, and ten Tetrises or nothing. How often does each player make one as luck gets kinder, and what does it cost in pieces if a game is given up as soon as ten is impossible? [`src/tenluck.c`](src/tenluck.c), nothing trained.

- **Players:** the perfect-ten player without search and with a small one (its best 3 landings within .5, one piece further); and two weak ones, the goals network plus 45 or 92 times its early copy's opinion. Those two make 3.0 and 1.0 Tetrises a game when they go for 5. They go for ten here and know nothing exactly before the last three pieces.
- **Two dealers.** *Worth:* as in [app-luck](app-luck/README.md), odds from the points of a piece's best landing, now and in the next 100 pieces. *Chance:* odds in proportion to the perfect-ten player's chance of ten after the piece's best landing, to a power. Whoever plays, the dealer asks the same network.
- **Comparing them:** by the average departure from even odds, in nats a piece, over the pieces before the last three. For conditioning on an event of chance p the least possible is ln(1/p) in total, so a certain ten from 1 in 189 takes at least 5.2 nats a game, .054 a piece.
- **Does the deal look normal?** The share of each piece, how often a piece comes twice running, the longest wait for an I and the longest run in games that get to the end, beside even deals.
- **Games:** 1,000 a setting for the strong player and 4,000 for the weak ones, seeds 97,000,001 on; 20,000 at even odds.
- **Changed by 03:06 UTC, after first looks at 40 games a cell and before the table:** games stop at the first clear of one to three lines, not when ten is impossible. Three players were added between strong and weak: the strong one with noise of .2 and .4, and `nes-value` playing for score. The player with search was dropped. 300 to 2,000 games a cell from seed 99,000,001. Above even odds the third piece from last is dealt by luck too, and the last two always allow a finish if there is one.
- **Done, 24 December: [luck works for players who already play for tens, not for weak ones](RESULTS.md#perfect-tens-against-luck).**

## A dealer that knows how steady the player is (fixed 24 December, before any network was scored)

[Ten-chance luck](RESULTS.md#perfect-tens-against-luck) asks what a strong player's chance is, so for a shaky one it's far too hopeful, and it hits a wall: 28% of tens at level 10, 0.9% at 7, 0.1% at 6. Dealing in proportion to this player's own chance is the gentlest way there is to bring about their ten. Does it move the wall?

- **The players** are the two from the table: the perfect-ten player with noise of .4 (shaky) and .2 (wobbling). Which landing they pick has exact odds: a landing's chance to the power 1 / noise.
- **Learning their chance** ([`src/steady.c`](src/steady.c)): from the perfect-ten network, its output taught the logarithm of the mean, over the seven pieces and over landings by how often this player picks them, of the next board's chance. No game's result is needed, so slips cost no noise. Boards come from their own play with luck of random strength from the network being trained. From three pieces to come, the chance is the exact one.
- **Cost:** about .3 seconds an update on a core. Pilot: 4,000 updates each, about 25 minutes, both at once. Games: about 10 minutes. If the pilot passes, 12,000 more for each and a second seed, about an hour and a half on four cores.
- **Dealer:** as before, odds by the chance to a power, a floor of a thousandth of the best, and only pieces that work in the last three. Powers from .05 to 1.5, 1,000 games each from seed 99,400,001, and the present dealer on the same seeds.
- **Compared at the same average departure** from even odds in nats a piece, by straight lines between settings on the logarithm of the tens. The nats a game are shown beside it, as games that go on longer take more.
- **Stop early if** the shaky player's own chance can't be learned. That's so if at power 1, where a perfect dealer makes every game a ten, it makes fewer than the present dealer does at the same departure.
- **It passes if** at the departure of level 8 (.096) the shaky player makes at least 10%, twice today's 5.0%, and at level 7's (.054) the wobbling one makes at least 14%, 1.5 times today's 9.5%, both by more than two standard errors. And the deal has to look ordinary there: at most 16% repeats, and a longest wait for an I of at least 11 pieces in a typical full game.
- **If it passes** the next question is one network told the player's steadiness, not planned here.
- **Failed, 04:58 UTC:** shaky 2.6% and 2.8% at .096 against today's 4.9%, wobbling 6.4% and 4.6% at .054 against 9.5%. The second figure in each pair is from a fitting added after the first claimed too low a chance: the chance itself right on average, 3,000 updates. The stop rule wasn't clearly met (level with today's dealer at power 1), but the pass mark was missed, so the 12,000 updates aren't run. [Results](RESULTS.md#a-dealer-that-knows-how-steady-the-player-is-no-better).

## The high dial grown again from a better parent (fixed 24 December, 03:01 UTC, before any training)

The confirmed 10,000-piece player, the [larger dial](RESULTS.md), grew out of a one-stage 40% player that made about 3 million Tetrises a life with search. `tetris-s24-36-24-96-steady40-54.bin`, the same shape, makes 6.2 million. Does the better parent give a better dial?

- **Leg 1:** `steady40-54` gets a dial that does nothing yet (`dial:` in `selfprice.c`; checked: 300,000 pieces at two prices, identical play). Then 11,700 updates exactly as the larger dial's first 11,700: one seed, `WAS=.99`, price range 1200 × 3 to 1200 × 60,000, rate falling over the last 2,925. The one difference in starting point besides the parent: the larger dial's parent already had a dial, for lower prices.
- **Gate:** 10,000 pieces, no search, luck out by high dial 1, each player with its own rate table. The larger dial after its own first 11,700 updates made 623.3 ± 2.0 on block 0, but block 0 has been looked at often. So both play the same fresh development races, blocks 20–23, 1,024 each. **Pass: the new dial leads by at least 3 Tetrises and by more than two standard errors.** Otherwise it stops there. Race once; no extra races if it's close.
- **If it passes, leg 2:** 11,700 more updates the same way, its own rate table and its own pruner. Then 512 races with search on blocks 24–25 (best 3 landings two ahead, 1 reply, kept to 80%), beside the finished larger dial with the same search. A lead of at least 3 and more than two standard errors is worth a second seed or a reserved block, for the coordinator to choose.
- **Beside it, however the races go after a pass:** lives with search at 60% and 64%, against the larger dial's 127,000 and 30,500 Tetrises.
- **Weak points:** one seed. The parent learned at a discount of .99 without fresh starts after death, and what made it good at 40% may not carry to 65%. The old line had 19,500 updates before leg 1, so total training differs too.

- **Gate passed, 03:59 UTC:** 626.1 ± 1.0 against 622.4 ± 1.0 with luck out, a lead of **3.7 ± 1.4** over 1,024 races without search (as played 626.0 and 620.6, ± 3.2). It clears the bar of 3 narrowly. It topped out in 144 races, the other in 136; no race had none. [Every race](results/grown-dial/gate.csv). Leg 2 is running.

### The second start, from the other 40% player (fixed 24 December, before its training; the first start's gate is known)

Turbo11 runs the same from `tetris-s24-36-24-96-steady40-61.bin`, which makes 5.6 million Tetrises a life at 40%. Same settings, updates and races as above, and another training seed. The larger dial's 1,024 gate races are the stored ones ([every race](results/grown-dial/gate.csv)); only the new dial plays.

- **Gate, on both starts taken together:** for each race, the mean of the two grown dials' Tetrises less the larger dial's, luck out. **They pass if that leads by at least 3 and by more than two standard errors.** The first leads by 3.7, so the second needs about 2.3. Then leg 2 runs even if the second alone is under 3. If the two together fail, the second stops there. Each start is also reported alone.
- **What this can't rule out:** the first start is in the average, and it's known to have passed. So the second's own lead is the clean repeat. The error counts races, not how much training runs differ, which two starts show only roughly. The larger dial is one seed at this point of its training.
- **Leg 2,** if they pass: 11,700 more updates, its own rate table and pruner, then the same 512 races with search on blocks 24–25 as the first start.
- **Lives with the usual search, once leg 2 is done,** against larger dial 1, by the same tools and settings ([its table](RESULTS.md#the-dial-for-high-tetris-rates-played-endlessly-with-search)):

| Tetris rate | Search, best 3 one ahead, above | How | Larger dial 1, Tetrises a life |
|---:|---:|---|---:|
| 60% | -7 | replays, 4M pieces, seed 47 | 126,800 (114,700–140,200) |
| 64% | -6 | direct play, 40M pieces | 30,500 (24,600–38,000), 84 deaths |

- **Prices** come from its own rate table. Lives are moved to the dial's rate by the slope between the dial's own two lives, about 1.4 a point, and the raw figures are given too.
- **A better parent shows** at a rate if this dial makes at least 1.3 times the larger dial's, with the 95% interval above 1. From 1/1.3 to 1.3 is level, and below that is worse. At 1.3 or more with an interval that reaches 1, it isn't settled.

**Passed, 05:14 UTC on 24 December: the better parent repeats.** 10,000 pieces, 1,024 races without search, luck out unless noted:

| | Tetrises | Lead over the larger dial | Lead as played | Topped out |
|---|---:|---:|---:|---:|
| Larger dial, first 11,700 updates | 622.4 ± 1.0 | | | 136 |
| First regrown dial | 626.1 ± 1.0 | +3.7 ± 1.4 | +5.4 | 144 |
| **Second regrown dial** | **626.7 ± 0.9** | **+4.3 ± 1.3** | +6.7 ± 4.5 | 166 |
| The two regrown dials, averaged | | **+4.0 ± 1.2** | | |

The second would have passed the first one's gate alone. It tops out more often than the larger dial, 166 races against 136. [Every race](results/grown-dial/gate-2.csv), [rate table](results/grown-dial/rate-table-leg-1-2.csv), [log](results/grown-dial/log-leg-1-2.csv).

**After leg 2, with search, 07:28 UTC: half the lead it had, and it lives no longer.** By its own rule the second regrown dial doesn't lead. 10,000 pieces, 512 races on blocks 24–25, each with its own pruner kept to 80%:

| | Tetrises, luck out | Lead over the larger dial | As played | NES score, % of max | Ended early |
|---|---:|---:|---:|---:|---:|
| Larger dial | 682.2 ± 1.0 | | 683.2 ± 2.8 | 73.1 ± 0.3 | 34 |
| First regrown dial | 686.0 ± 1.0 | +3.8 ± 1.4 | 681.7 ± 3.8 | 72.8 ± 0.4 | 46 |
| **Second regrown dial** | **684.5 ± 1.1** | **+2.3 ± 1.5** | 680.9 ± 3.9 | 72.7 ± 0.4 | 46 |

- **The bar was 3 and two standard errors;** 2.3 is 1.6 of them. The two regrown dials differ by 1.5 ± 1.5, so nothing says the first is really better. Averaged, they lead by 3.1 ± 1.2; that average wasn't a declared test here.
- **As played it's 2.3 ± 4.8 behind,** because it ends early more often. In the 435 races both finished it's 5.7 ± 0.7 ahead, but that leaves out the races where dying cost it.
- **Lives with search are level by the rule, and not longer.** 95% intervals, the ratios moved to the larger dial's rate:

| Tetris rate | How | Second regrown dial | Larger dial 1 | Ratio |
|---:|---|---:|---:|---:|
| 59.9% | replays | 122,100 (109,400–136,200) | 126,800 (114,700–140,200) | 0.91 (0.78–1.06) |
| 64.1% | direct play, 40M pieces | 23,800 (19,700–29,000), 108 deaths | 30,500 (24,600–38,000), 84 deaths | 0.79 (0.60–1.05) |
| 64.1% | replays | 23,600 (21,600–25,900) | 24,400 (22,400–26,700) | 0.94 (0.83–1.07) |

- **Both regrown dials die a little more often at 64% in direct play,** 100 and 108 deaths against 84. Together that isn't quite two standard errors.
- **So the better parent doesn't carry its long life up to high rates.** What it gives is a few Tetrises over 10,000 pieces.

[Races](results/grown-dial/search-2.csv), [replays](results/grown-dial/lives-search-2.csv), [direct play](results/grown-dial/lives-search-direct-2.csv), [rate table](results/grown-dial/rate-table-leg-2-2.csv), [log](results/grown-dial/log-leg-2-2.csv).

**The first start's lives:**
- **Lives with search, 06:50 UTC: no longer than the larger dial's.** At 60% the regrown dial makes 129,000 Tetrises a life (117,000–142,000) against 127,000 (115,000–140,000), both by replays. At 64.0%, direct play of 40 million pieces saw 100 deaths, 25,600 Tetrises a life (21,000–31,400), against 30,500 (24,600–38,000) from 84 deaths; replays say 27,300 and 24,400. So the parent's long life at 40% didn't carry over, and nothing here says the regrown dial dies more often either. ([Replays](results/grown-dial/lives-search.csv), [direct play](results/grown-dial/lives-search-direct.csv).)

## Spending the faster code on wider search for the larger dial (fixed 24 December, 04:00 UTC, before any of its races)

With `SWIFT`, the confirmed player takes 0.63 ms a move in place of 1.01. Its pruner keeping replies up to 97% in place of 80% takes 1.02 ms, so it fits in the old time. On 64 development races it led by 6.0 ± 3.8.

- **Races:** the larger dial kept to 97% and to 80%, 10,000 pieces, blocks 24–25, 512 races each, luck out, once. The 80% races are also what the grown dial meets with its own pruner, so the two answers share one opponent's races.
- **Worth asking for a reserved block** if 97% leads by at least 3 Tetrises and more than two standard errors.
- **What it would be:** a better player at the old time, not at equal time. The 80% player at the new speed takes 0.6 of its time.

- **Result, 06:01 UTC:** 97% leads by 6.3 ± 1.2 with luck out, so it passes ([results](RESULTS.md#keeping-more-replies-gives-the-larger-dial-6-tetrises-in-the-time-it-used-to-take)).

## One candidate for the next 10,000-piece record (fixed 24 December, 06:02 UTC, before either regrown dial's races with search are read)

Two regrown dials, from `steady40-54` (seed 1) and `steady40-61` (seed 2, by Turbo11), each race 512 times with search on blocks 24–25, with their own pruners kept to 80%, against the larger dial kept to 80%. All numbers are Tetrises with luck out, all races paired.

1. **A regrown dial leads** if it's ahead by at least 3 and by more than two standard errors. If both lead, the one with the higher mean goes on. If neither does, the candidate is the larger dial kept to 97%.
2. **If one leads, a check on blocks 26–27,** 512 races each: that dial at 97% and at 80%, and the larger dial at 97%. The dial at 97% is the candidate if it's ahead of itself at 80% by more than two standard errors and ahead of the larger dial at 97% at all. If it fails either, the candidate is the larger dial at 97%.
3. **The candidate alone then goes to reserved blocks,** once, under its own plan and with the coordinator's yes. The best of several flatters itself on development races, so only those races say how much better it is.
- **The first regrown dial leads (read 06:19 UTC):** 3.8 ± 1.4 ahead of the larger dial at 80% with luck out, 686.0 ± 1.0 against 682.2 ± 1.0. As played it's 1.5 ± 4.8 behind, 681.7 ± 3.8 against 683.2 ± 2.8, because it ended 46 of 512 races early against 34. In the 434 races both finished it leads by 3.7 ± 0.8 as played. ([Races](results/grown-dial/search.csv), `grown`.) The larger dial's check races at 97% can start now, as step 2 needs them either way.
- **The second doesn't (07:28 UTC):** 2.3 ± 1.5 ahead, under the bar ([above](#the-second-start-from-the-other-40-player-fixed-24-december-before-its-training-the-first-starts-gate-is-known)). So the first regrown dial alone goes on to step 2.
- **Step 2, read 08:02 UTC: the first regrown dial at 97% is the candidate.** On blocks 26–27, 512 races each with search, luck out ([every race](results/grown-dial/check.csv); `wide` is the larger dial at 97%):

| | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early |
|---|---:|---:|---:|---:|---:|
| Regrown dial, 97% | 694.1 ± 2.5 | **690.5 ± 0.7** | 74.03 ± 0.26 | 70.3% | 29 |
| Regrown dial, 80% | 690.5 ± 2.9 | 687.0 ± 1.0 | 73.68 ± 0.30 | 70.2% | 36 |
| Larger dial, 97% | 691.0 ± 2.1 | 688.0 ± 0.6 | 73.80 ± 0.22 | 69.9% | 33 |

It's 3.5 ± 1.3 ahead of itself at 80% and 2.5 ± 1.0 ahead of the larger dial at 97%. No race had no Tetris.

## The regrown dial with wider search, for the 10,000-piece record (fixed 24 December, 08:09 UTC, before any race)

- **Candidate:** `tetris-s24-36-24-96-high-dial-3.bin` with its own pruner (`larger-high-dial-3.net`) and [rate table](results/grown-dial/rate-table-leg-2.csv), best 3 landings two ahead, 1 reply, kept to 97%. **Against** the [confirmed player](RESULTS.md#the-larger-dial-with-search-confirmed-at-10000-pieces), the larger dial kept to 80%.
- **Approved by the coordinator and started 08:10 UTC.**
- **Done, read once at 09:12 UTC: it's the new record,** ahead by 8.8 ± 1.3 with luck out (4.0 ± 3.4 as played). At equal time, the 80% version leads by 1.5 ± 1.3, which misses its mark ([results](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces)).
- **Races:** blocks 136–137, 10,000 pieces, 512 a player, the same pieces, played once and read once at the end. These blocks were used once, for the first dial with search and the horizon-500 network. No player here has raced on them and nothing was picked on them.
- **Decides:** Tetrises with luck out by high dial 1, paired. **It's the new record if it leads by at least 3 and by more than three standard errors.** From development I expect 6 to 9, with an error of about 1.2.
- **Reported beside it:** Tetrises and score as played, races that ended early or had no Tetris, the Tetris rate with search, and each block.
- **Time, on a quiet core just now:** the candidate takes 1.02 ms a move. The confirmed player took 1.00 ms with the program that confirmed it and takes 0.65 now. So the candidate is a better player for the time the record used to take. It isn't an equal-time win.
- **At equal time, second question:** the candidate's network at 80%, 0.65 ms, on the same races. It's called better at equal time only if it leads the confirmed player by more than two standard errors with luck out.

## How much of the new 10,000-piece record is the network? (fixed 24 December, 09:13 UTC, before any race)

The [record](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) changed two things at once, the network and the share of replies kept. Asked by the coordinator, to use the cores until Turbo9's pruner for the regrown dial is ready.

- **Players:** the larger dial and the regrown dial, both kept to 97%, each with its own pruner and rate table, best 3 landings two ahead, 1 reply.
- **Races:** 10,000 pieces, 1,024 each on **blocks 600–603, which nothing has used**, the same pieces for both, luck out by high dial 1. They count as used from now on. Blocks 28–31 stay for a deciding race.
- **Read once, when all are done.** The regrown network's part of the record is its lead here. It counts as shown if it's more than two standard errors. Expected error 0.7; it led by 2.5 ± 1.0 on blocks 26–27, where it was picked. The rest of the 8.8 is put down to wider search, which gained the larger dial 6.3 ± 1.2 in development.
- **If the pruner's races need the cores,** this pauses unread and carries on after them. About 1 hour 50 minutes on four cores.
- Nothing is picked from it.
- **Done, read once 24 December, 13:35 UTC:** the regrown network leads by 2.5 ± 0.8 Tetrises, so it's shown to be better. That's about 2.5 of the record's 8.8, and wider search the other 6 or so ([results](RESULTS.md#how-much-of-the-record-is-the-network-about-25-tetrises-of-88)).

## Our best at 0.65 ms, against the best before today at the same time (fixed 24 December, 12:50 UTC, before any race)

At [0.65 ms the regrown dial gains from Turbo9's pruner](RESULTS.md#a-new-pruner-for-the-regrown-dial-helps-at-065-ms-not-at-102). On stored development races it leads the [record player before today's](RESULTS.md#the-larger-dial-with-search-confirmed-at-10000-pieces) by 8.5 ± 1.2 Tetrises with luck out, seen after the fact and partly on races that picked the network. This is the clean test, agreed with the coordinator.

- **Players:** the regrown dial with `larger-high-dial-3-by-losses-1.net` kept to .7234, against the larger dial with its own pruner kept to .8. Both best 3 two ahead, 1 reply, each with its own rate table. Both take 0.65 ms a move on a quiet core; I time them side by side again after the races.
- **Races:** 10,000 pieces, 512 each on **blocks 604–605**, the same pieces for both, luck out by high dial 1. No plan, result or stored race names those blocks. Played once, read once at the end, after the network comparison on 600–603.
- **It passes if** it leads by at least 3 and by more than three standard errors with luck out. Expected error 1.2.
- **Reported beside it:** the lead as played, NES score, Tetris rate, races ended early or with no Tetris, each block, and the times.
- **What it can't claim:** a new record. The [1.02 ms record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) was 2.4 ± 1.1 ahead of this player on blocks 26–27.
- **Passes, read once 24 December, 14:18 UTC:** 5.4 ± 1.3 Tetrises ahead with luck out, 4.2 standard errors, at the same time a move ([results](RESULTS.md#our-best-at-065-ms-54-tetrises-ahead-of-the-best-before-at-the-same-time)).

## The 10,000-piece dial trained only at the prices its race uses (fixed 24 December, 16:55 UTC, before its training)

Approved by the coordinator. [Search is close to used up](RESULTS.md#search-is-close-to-used-up-at-10000-pieces-for-the-record-network) at 10,000 pieces, so the next gain has to come from the network. The dial is trained at prices of a life from 3 to 60,000 Tetrises, evenly on a log scale. A 10,000-piece race starts at about 640, what is still to come, and only goes down. So about 45% of training is at prices it never plays, and 32% at prices under 70, which cover only its last tenth.

- **The change is one thing, the draw** (`RACE_DRAW=.9` in `selfprice.c`): 90% of the time, take a number of pieces left evenly from 1 to 10,000 and the price that goes with it, by leg 1's rate table. The other 10% is the old draw, so that a dangerous board late in a race doesn't meet prices next to an edge nothing was trained at. With it off, 200 updates give the same network as the record's trainer, byte for byte.
- **Training:** the record network's [leg 2](#the-high-dial-grown-again-from-a-better-parent-fixed-24-december-0301-utc-before-any-training) again: from its own leg 1, 11,700 updates, seed 1, the last network taken. **The control is the record network,** which had the same with the old draw. Then its own rate table.
- **Races:** 10,000 pieces, **no search**, 1,024 each on blocks 606–609, which nothing has raced on, the same pieces, luck out, paired. Each network plays by its own rate table. Expected error 1.4. Read once, when both have finished.
- **It goes on** with a lead of at least 3 and more than three standard errors. **It stops** under 1. **Anything else is the size by which seeds of a dial differ** (about 1.5), so then both draws are trained again from the same leg 1 with seed 2 and raced on the same blocks. The mean of the two seeds' leads, race by race, goes on if it's at least 2 and more than two standard errors, and otherwise it stops.
- **The second seed is trained at once, by Turbo12 (17:30 UTC, seed 1 still training, no race of either seed played).** Seed 1's reading and rule stay as written. The second pair decides only if seed 1 lands in the middle, and is shown beside it whatever happens.
  - Both draws, from the same [leg 1](models/tetris-s24-36-24-96-high-dial-3-leg-1.bin), 11,700 updates, seed 2, each its own rate table. No `RAMP`, as seed 1 had none. [Second legs can break at the restart](results/grown-dial/restart-jolt.csv). A start is sound if the first 100 updates have at most 10 deaths and updates 101 to 1,000 at most 20, with a mean height within 0.5 of leg 1's last (10.3). If either isn't, both start again with `RAMP=200`. Seed 1 is sound for both draws: 1 and 1 deaths, then 10 and 10, and heights of 10.2 (old) and 10.4 (new).
  - The same 1,024 races without search on blocks 606–609. It isn't read, nor told to me, before I've read seed 1.
- **If it goes on:** the seed 1 network gets its own pruner, then races the record player with search at the same time a move, with a rule written here first. Turbo11 and Turbo12 are told at once, since their own leg 2 could use the same draw.
- **Weak points:** the second seed repeats leg 2 only, not leg 1. Higher prices die less, so training sees fewer deaths, and the forecast of risk may get worse. It should be worse at endless play, so it would be for 10,000 pieces only.
- **Expected:** +1 to +4, a guess. The middle is likeliest.

**Seed 1, read 18:33 UTC: the new draw leads by 3.4 ± 1.3 with luck out, 2.7 standard errors, so it's in the middle and seed 2 decides.** 1,024 races without search on blocks 606–609, read once, before anything of seed 2 was opened. The new draw made 635.9 ± 2.7 Tetrises, 633.4 ± 0.9 with luck out, 66.1% of lines as Tetrises, 149 races ended early; the record network 630.7 ± 2.8, 629.9 ± 0.9, 65.6% and 146. No race had none. As played the lead is 5.2 ± 4.0. [Every race](results/grown-dial/race-draw.csv), read by [`racedraw.py`](tools/racedraw.py).

**Seed 2, read 18:47 UTC: it goes on by the rule, but the repeat alone shows nothing.** The new draw leads by 1.0 ± 1.3 with seed 2, and the mean of the two is 2.2 ± 0.9, 2.5 standard errors, where at least 2 and more than two were asked for. The mean leans on seed 1, which was known to be good when seed 2 became the judge ([results](RESULTS.md#training-the-10000-piece-dial-at-its-races-prices-nothing-left-of-it-with-search)).

**The race with search, if seed 2 lets it go on (fixed 18:35 UTC, before seed 2's races are opened).** The seed 1 network, whichever seed does better. Its pruner is fitted meanwhile, as the record network's was, and dropped if the rule fails.

- **Setting:** the record player's, best 3 two ahead, 1 reply, 97% of replies kept, with its own pruner and rate table. Its time a move is measured on block 60 beside the record player's, taking turns, no score looked at. If they're more than 3% apart, the share kept is changed until they aren't.
- **Races:** 1,024 of 10,000 pieces on blocks 600–603, once, paired with the record player's stored ones there, luck out. This network and its pruner have never played there. Expected error 0.9.
- **It goes to a proposal for a reserved confirmation** with a lead of at least 2 and more than 2.5 standard errors. Otherwise it isn't raced again.
- **Expected:** 1 to 3. The record network's own lead shrank with search.

**Done, 20:12 UTC: with search it leads by 0.5 ± 0.8, so it isn't raced again** ([results](RESULTS.md#training-the-10000-piece-dial-at-its-races-prices-nothing-left-of-it-with-search)). Both took 1.12 ms a move before the races and 1.04 after, so 97% was kept as it was. The pruner had the same 37,376 steps as the record's, but on four threads.

## Does the 10,000-piece record still gain from more time? (fixed 24 December, 12:51 UTC, before any of its races)

**Done, 16:44 UTC: step A leads by 1.4 ± 1.2, under its bar of 3, so it stops and step B isn't played.** Search is close to used up at 10,000 pieces for this network: 4 ms a move could still add between −1.0 and +3.8 Tetrises, 95% range ([results](RESULTS.md#search-is-close-to-used-up-at-10000-pieces-for-the-record-network)).

Asked by the coordinator. If not, the next gain has to come from the network. Known so far: on block 1, 64 races, luck out, best 6 landings with 3 replies at 97% (4 ms) led the larger dial's 1.02 ms setting by [5.4 ± 2.6](results/late-10000/more-search.csv), and 2 replies at 95% was level with it. A better pruner [adds nothing at 1.02 ms](RESULTS.md#a-new-pruner-for-the-regrown-dial-helps-at-065-ms-not-at-102). So if time still pays, it's likely by trying more landings. All races are 10,000 pieces, luck out by high dial 1, paired with the [record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) (best 3 two ahead, 1 reply, 97%), and start after the race on blocks 604–605.

- **Step A, the ceiling:** the record network and pruner with best 6, 3 replies, 97%, about 4 ms a move. 512 races on blocks 600–601, against the record player's stored ones. Those were read as part of [step 2](#the-same-for-the-regrown-dial-at-10000-pieces-fixed-24-december-0810-utc-before-any-labels); nothing with this search has played there. Expected error 1.1.
- **A passes if** it leads by at least 3 and by more than two standard errors. **If not, it stops here:** search is close to used up at 10,000 pieces for this network, given with the 95% range of what 4 ms could still add. A smaller gain for four times the time isn't worth chasing (coordinator).
- **Step B, only if A passes:** two settings at about 2 ms a move, chosen by time alone before any race. (1) More landings on every board. (2) A's search on the riskiest boards only, by holes and height, and the record's elsewhere. The code for (2) must first replay stored races exactly. 1,024 races each on blocks 600–603, both read together.
- **B is a gain** if the better one leads by at least 3 and by more than 2.5 standard errors. As it's the better of two, it then has to do it again on fresh blocks before it's called one.
- **My guess:** A leads by 3 to 5. B gets about half of it and may well miss.

## More thinking on boards with holes (fixed 24 December, 03:18 UTC, before any position's playouts)

**Done, 07:07 UTC: at equal time it gains 0.024 ± 0.008, which misses both marks,** so the record player's setting stays. With 2.9 times the time it gains 0.063 ± 0.013, no better than spending that time on every board ([results](RESULTS.md#more-thinking-on-boards-with-holes)).

Boards with two or more holes were 8.8% of the held-out positions and held [42 ± 7% of what perfect choices would gain](RESULTS.md#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly). Networks learn little of it, so the coordinator asks whether search can find it: much more time on those boards only.

**1. The look** ([`src/holelook.c`](src/holelook.c)). The record player (.00028, `SWIFT=2`) plays 2,048 races on fresh deals (blocks 5,000–5,007). From them, 6,000 random positions with two or more holes, and 2,000 random ones without.

- **At each, its choice and those of ten stronger searches,** each timed from an empty memory: prices .0001, .00003, .00001 and .000003; .00003 and .00001 keeping 95% of the pruner's odds, and .000003 with that and six replies; and .00001 followed by a look four ahead at its best two or best four landings (two replies, or three).
- **Truth:** playing on for 30 pieces with the cheap player that made our labels, the same pieces for each landing, luck out, then the network's value. 64 playouts for each landing a search chose and for the best four within 60 points. Where any search changes the choice, 1,024 new ones, and only those count for the searches.
- **Playouts at play time** are read from the 64: choose by some, judge by the others.
- **Units:** points a position × such positions a race ÷ 1,200 = Tetrises a race. Errors by race.
- **Other triggers:** the same gains split by the gap between the two best landings two ahead, by height and by holes, on both samples.

**2. It goes to a race** if one setting, with one trigger, gains at least 0.03 Tetrises a race and 2.5 standard errors, and costs at most twice the record player's whole time more. The setting and trigger are chosen on odd races and must hold on even ones: at least 0.02 there and above 0 by two errors.

**3. The race,** if there is one: `SWIFT=2` on both sides, blocks 0–15 (4,096 races), luck out, paired with the record player. First at equal time, with a higher price elsewhere paying for it, set by timing alone. Then without paying, at up to three times the time. **It helps** if it leads by three standard errors and at least 0.03. Then I'd ask for a reserved block. **If nothing reaches step 2,** no race, and search isn't the way to these boards.

**Before this was written** I timed 60 positions, without truth: the searches change 5 to 10% of choices and take 5 to 99 ms, against 1.9. So my guess is that they gain under 0.02 and it stops at step 2.

**The first look, read 04:27 UTC, passes step 2.** The setting chosen on odd races, .00003 keeping 95%, gains 0.039 ± 0.011 Tetrises a race on boards with two or more holes for 1.4 times the record player's whole time more, and 0.047 ± 0.018 on even races alone. **It isn't depth that pays, it's keeping more replies:** at the same price, 80% kept gains 0.009 ± 0.004. So thinking longer may not be needed, only pruning less, which another session found meanwhile on all boards ([+0.066 ± 0.017, being checked](#what-does-a-faster-player-buy-at-340-pieces-fixed-24-december-0100-utc-before-any-scored-race-of-it)).

**A second look, fixed 04:28 UTC, to choose what is raced.** The same positions and playouts, and 1,600 with exactly one hole: 90, 95 and 98% kept at .00028, 95 and 98% at .0001, 98% at .00003, 95% at .0006; and, for paying elsewhere, 80% at .0004, .0005 and .0006.

- **The trigger** is two or more holes, one or more, or every board, and the setting is one of the first seven. Race A takes the pair with the most gain a race on all positions after paying: the price elsewhere is raised until total time equals the record player's, and what that loses is counted. Race B takes the pair with the most gain at up to three times the time.
- **Then step 3 as fixed,** on blocks 0–15, except that every-board pruning at .00028 is the other session's to race, not mine. Those blocks have never been played with a trigger.

**The second look, read 05:22 UTC, by its rule:** race A keeps 90% on boards with one or more holes at the usual .00028, worth 0.045 ± 0.010 Tetrises a race there before paying. Race B keeps 98% there at .00003, worth 0.070 ± 0.014. These are the best of many, so they flatter themselves.

**The races, fixed 05:40 UTC, before any of them.** On blocks 300 on, which nothing has used, not 0–15 (the coordinator's suggestion, and those have been looked at most). All with `SWIFT=2` and `MORE_ON_HOLES=1`, played by [`tools/holes_race.sh`](tools/holes_race.sh).

| Player | Boards with a hole | Other boards | Blocks | Races |
|---|---|---|---|---:|
| Record | .00028, 80% | .00028, 80% | 300–347 | 12,288 |
| A, equal time | .00028, 90% | .0004, 80% | 300–347 | 12,288 |
| B, more time | .00003, 98% | .00028, 80% | 300–323 | 6,144 |

- **Equal time:** A takes 0.994 ± 0.012 of the record player's time on the same 64 recorded races of block 5,001, warm, the fastest of six turns each ([`src/retime.c`](src/retime.c)). B's time by the same clock is given with the result. The second look's own times flattered every setting but the first, which paid for a cold cache, so its prices for paying weren't used.
- **A helps** if it leads by three standard errors and at least 0.03, luck out. Then I'd ask for a reserved block. Expected error 0.010, and my guess is +0.03.
- **B** says what more time can buy, by the same two marks. Expected error 0.014.
- Plain difference, NES score, Tetris rate and topping out are given beside them. Nothing is read before all are done.

**The retrained pruner in the same races (fixed 24 December, 07:19 UTC, before any of them).** [`tetris-only-1-by-losses-1`](models/pruner/tetris-only-1-by-losses-1-medium.net) passed its playouts, +0.035 ± 0.006 Tetrises a race. It plays the 12,288 races of blocks 300–347 with `PRUNE=99,.7169` and everything else the record player's, against the record player's races there, luck out. **It replaces today's pruner** if it leads by three standard errors and takes no more than 2% more time on the recorded boards of block 5,002. A smaller lead leaves the setting as it is. Whether it gets a reserved block is the coordinator's to say. Expected error 0.009, my guess +0.03. The record player's score on these blocks is already known (24.40), and nothing about the new one's. **Read 24 December, 08:00 UTC:** +0.025 ± 0.010, 2.5 standard errors, at the same time a move. Short of the mark, so today's pruner stays ([result](RESULTS.md#more-thinking-on-boards-with-holes)).

### The two small gains together (fixed 24 December, 10:27 UTC, before any setting, timing or race of it)

**Reserved: blocks 348–395.** No plan, result or stored race file names them.

The split above and the retrained pruner each gained about 0.025 Tetrises a race at equal time, and neither passed. Both save good replies on boards with holes, so they won't simply add. The coordinator asks for one race of both.

- **The player:** the record network with Turbo9's best pruner when its third round is read. The amounts are set by counting and timing alone, on the recorded boards of blocks 5,000–5,007, no score read:
  - *boards without holes:* the share of the pruner's odds that keeps as many replies as the old one's 80%;
  - *boards with a hole:* the share that values as many boards there as the old one's 90% at .00028;
  - *price without holes:* whatever makes the whole take the record player's time, within 1%, by [`src/retime.c`](src/retime.c).
- **By pieces left,** the one thing not tried: the second look's positions, split into quarters of the race. For each quarter, 90% or 95% with a hole, and .00028 to .0006 without, are chosen on odd races to gain the most in the record player's time. **It goes in only if** on even races that beats the same choice made for the whole race at once by at least 0.01 Tetrises a race and 2.5 errors. My guess: it won't, as the look has too few positions for that.
- **The race:** 12,288 races on blocks 348–395 against the record player, `SWIFT=2` on both, luck out, once. Nothing is read before all are done.
- **It passes** if it leads by three standard errors. Then Turbo11's network goes into this player, and a reserved confirmation of the whole is asked for. **If it misses,** the parts go into that candidate only as planned beforehand, not by picking the best afterwards.
- **Expected:** +0.035 to 0.045, error 0.010.

**Set, 10:57 UTC, before any race:** the pruner is [`tetris-only-1-by-losses-3`](models/pruner/tetris-only-1-by-losses-3-medium.net), never raced. It keeps 73.68% without holes and 83.36% with one or more (`HOLES_FROM=1`), at .000425 and .00028. The shares give the wanted networks a move within 0.1%, counted at .00028 ([`tools/together.py`](tools/together.py)). The timed price of equal time is .000426: 1.016 of the record player's time at .0004 and 0.979 at .00046, on 60 recorded races whose three files differ by up to 5%. By counts, .000425 is about 1.00 of its networks and 0.91 of its pruner passes a move. **Pieces left stay out:** quarters less the whole race at once, +0.005 ± 0.007 on even races ([printed](results/together/pieces-left.txt)).

**Read 11:50 UTC: it passes,** +0.034 ± 0.010, 3.2 standard errors, in the same time ([results](RESULTS.md#two-small-gains-together-0034-tetrises-at-340-pieces-in-the-records-time)). By means of blocks it's 2.5, so the confirmation should be a large one.

**The confirmation (fixed 24 December, 11:53 UTC, before any of its races).** Turbo11's network won't be ready before about 14:00, so the coordinator asks for this player to be confirmed as it is, now.

- **Reserved: blocks 800–895,** 24,576 races for each player. No plan, result or stored race file names them. Blocks 100–115 stay shut, for this player with a new network.
- **Players:** the combined player just as raced ([`tools/together.env`](tools/together.env)), nothing set again, against the record player. `SWIFT=2`, luck out.
- **One read, at the end. It's confirmed** if it leads by two standard errors. The error is taken from races and from means of blocks, and the larger is used.
- **The size** is quoted from these races only, not pooled with 348–395. Expected: +0.03, error 0.007.
- **If confirmed,** it becomes the record player, and Turbo11's network is raced against it.

**Read once, 13:59 UTC: confirmed,** +0.0420 ± 0.0073, 5.7 standard errors. By means of blocks the error is 0.0070, so the race error is used ([results](RESULTS.md#the-confirmation-on-24576-races)). It's the best player at 340 pieces. Turbo11's network chose no better than the present one, so it isn't raced, and blocks 100–115 stay unused by this player.

## Can the record network be taught to play fast? (fixed 24 December, 14:05 UTC, before any of its labels but a 4,000-position trial, seeds 66000 and 66001)

Teaching a network its own positions, valued by a two-ahead search, gained 0.27 Tetrises at 13,342 weights and 0.23 at 32,809 [at 40 µs a move](RESULTS.md#what-teaching-adds-at-each-size). The record network, 51,898 weights, hasn't had that lesson at fast settings. Its [search lesson](RESULTS.md#teaching-the-network-the-searchs-own-opinion) was on the boards a slow search ends on. Can it lead at 0.04 to 0.2 ms a move? Agreed with the coordinator.

- **Lesson:** the record network's own races at price .1. 1,950,000 positions, twice what 32,809 had, its choice and up to three rivals within 75 points, as [`ownmoves.c`](src/ownmoves.c) prints them, valued by the same network two ahead at .01. Seeds 66001–66195, 66200 held out.
- **Fit:** the same as there, through one piece of search, 106,240 steps, seeds 2 and 3. **Two rates,** 1e-3, the recipe's, and 3e-4, since this network has had more teaching and may be easier to spoil.
- **Pick a rate:** both seeds of each at prices 1, .1, .03 and .01 on blocks 0–15, 4,096 races, luck out. The rate with the higher mean over seeds and prices goes on. If neither leads the untaught network by two standard errors on that mean, it stops there.
- **Judge it on blocks 16–31,** 4,096 races a setting, the same pieces for all, read once: both seeds of that rate, the untaught record network and the best small network, `more-2` with its own pruner and table, at ten prices from no search to .00028 (nine for the small one). 16-bit builds. Times are taken for all settings mixed, five rounds. Between prices, straight lines in the logarithm of the time.
- **The test, at 40 and at 100 µs a move:** the mean of the two seeds against the better, at that time, of the untaught network and `more-2`. It passes at a speed if it leads by at least 0.05 Tetrises and 2.5 standard errors. All other speeds are shown, not tested.
- **One table at the end,** every player at 20, 30, 40, 60, 100, 200, 400 and 800 µs.
- **Weak points:** 16–31 are development blocks, and the record network was raced there before. The taught network keeps the untaught one's pruner and table. Two seeds say little about how fits differ.
- **I expect** +0.10 to 0.20 over the untaught at 40 µs, which only about catches `more-2` there, +0.05 to 0.10 at 100 µs, and nothing at 800.
- **After it:** Turbo9's third pruner and the holes split at these speeds, on whichever network wins, under its own plan.
- **Scripts:** [`fast_teach.sh`](tools/fast_teach.sh), read by [`fast_teach.py`](tools/fast_teach.py).

**Read 24 December, 19:15 UTC, times read again at 19:38: it passes at 40 µs and not at 100 µs.** Rate 1e-3 went on, +0.083 against +0.077 (± 0.010). At 40 µs the taught network leads the better of the two, `more-2`, by 0.071 ± 0.016, and at 100 µs it leads the untaught one by 0.043 ± 0.014, under the 0.05 asked for. The rule for the times had to change after the first reading, because the machine has two speeds ([results](RESULTS.md#teaching-the-record-network-to-play-fast)).

## Do the pruner and the holes split help at fast settings? (fixed 24 December, 19:40 UTC, before any count, timing or race of it)

[The two together](RESULTS.md#the-confirmation-on-24576-races) gave the record network 0.042 Tetrises at 1.4 ms a move. Now the network [taught to play fast](RESULTS.md#teaching-the-record-network-to-play-fast) leads from 40 to 200 µs, still with the old pruner and one price for every board. Do they help there? Agreed with the coordinator.

- **Speeds:** the taught network's prices .1, .03 and .01, about 47, 82 and 150 µs a move. Both fits, seeds 2 and 3.
- **Three arms,** all with [Turbo9's third pruner](models/pruner/tetris-only-1-by-losses-3-medium.net). Boards without holes keep the share that values as many boards a move as the old pruner's 80%. Boards with a hole keep what the old one's 80, 90 or 95% would value there, at the speed's own price. So the 80 arm is the pruner alone.
- **Equal time:** the price on boards without holes is then moved until the whole takes the old player's time, by timing on recorded boards of blocks 5,003–5,006: the fastest of twelve turns each, as the machine has two speeds. Set for each arm and speed before any score.
- **Pick an arm** on blocks 0–15, 4,096 races each, luck out: the highest gain over the old player, mean of the three speeds and two seeds.
- **Judge it on blocks 16–31,** once, against the old player's stored races there. **It passes** if the mean gain is at least 0.02 Tetrises and 2.5 standard errors, the larger of the errors by races and by blocks. Each speed is shown, not tested.
- **Weak points:** time matters more here than at 1.4 ms. Near 47 µs, 1% of time is worth about 0.01 Tetrises, so I'll quote the measured time beside each result. These are development blocks.
- **I expect** +0.02 to 0.04 at 82 and 150 µs and less at 47, where few replies are read.
- **Script:** [`fast_pruner.py`](tools/fast_pruner.py).

**Read 24 December, 21:39 UTC: the pruner alone passes, narrowly,** +0.022 ± 0.008 on blocks 16–31, 2.9 standard errors. It was the best arm on blocks 0–15, +0.033 against +0.022 and +0.008 with more replies on boards with holes, so the holes split stays out at these speeds ([results](RESULTS.md#the-newer-pruner-at-fast-settings)). A table that knows about holes isn't tried, since this gives no reason to.

## The fast player on reserved blocks (fixed 24 December, 21:41 UTC, before any timing or race of it)

[Teaching](RESULTS.md#teaching-the-record-network-to-play-fast) and [the newer pruner](RESULTS.md#the-newer-pruner-at-fast-settings) make the best player from 40 to 200 µs a move, on development blocks. Does it hold on races nobody has used? The coordinator agreed and gave the blocks.

- **Reserved: blocks 900–947,** 12,288 races a player at each speed. No plan, result or stored race file has them.
- **Speeds:** 40 and 100 µs a move on my machine.
- **Players,** each with the best pruner made for it. That's harder on the new player than the old pruners would be.
  - *Taught:* `results/fast-teach/taught-2.bin` with Turbo9's third pruner, at the shares set before. Seed 2 was chosen because it's the first of two that are level.
  - *Untaught:* the record network with that same pruner, shares and price. The shape is the same, so the time is too.
  - *Small:* `results/small-step/more-2.bin`, 13,342 weights, with [its own newer pruner](models/pruner/small-more-2-by-losses-1.net) at 74.76%.
- **Prices by time beforehand,** one player at a time on one core, in turns, on block 60. The machine has two speeds, so only runs within 1.3 times the fastest count. The small network aims at 1.5% more time than the taught one, and in a second round of turns it must get at least as much, both by the median and by the fastest run. If not, its price falls by 2% and it's timed again.
- **The test, for each speed by itself:** taught leads the better of the other two, luck out, by more than three standard errors. The error is the larger of that by races and that by blocks. Read once, when every race is in.
- **Beside it:** Tetris rate, NES score, topping out and the plain difference.
- **If either speed passes,** the same players play blocks 896–899, 1,024 races, to join Turbo3's curve on the same deals. Those blocks have been played by others, so they add no test.
- **I expect** +0.08 over the small one at 40 µs and +0.045 over the untaught one at 100, with errors near 0.01. So 100 µs is the closer call.
- **Script:** [`fast_confirm.py`](tools/fast_confirm.py).

**Prices set, 22:12 UTC, before any race of it:** taught .1851 and .02165, untaught .1814 and .02122, small .07363 and .01535, for 40 and 100 µs ([settings](results/fast-confirm/settings.json), [times](results/fast-confirm/times.txt)). **One change from the above:** at the taught network's own price the untaught one valued up to 1% fewer boards, so its price is 2% lower. Now it values 1.000 and 1.004 times as many. In the last round of turns the small one takes 1.014 and 1.009 of the taught one's time by the median, 1.001 and 1.003 by the fastest run.

**Read once, 22:49 UTC: it passes at both speeds.** At 40 µs it leads the small network by 0.0682 ± 0.0150, 4.5 standard errors, and at 100 µs the untaught one by 0.0463 ± 0.0113, 4.1 ([results](RESULTS.md#the-fast-player-confirmed)). Both are close to what I expected. Blocks 896–899 are played too.

## A pruner that knows boards with holes (fixed 24 December, 04:43 UTC, before any training)

By Turbo9, for goal 1. [Turbo2 found](#more-thinking-on-boards-with-holes-fixed-24-december-0318-utc-before-any-positions-playouts) that at 340 pieces the record player's pruner throws away good replies on boards with two or more covered holes: keeping 95% of its odds there gains 0.039 ± 0.011 Tetrises a race. Can the pruner itself be better there, at the same shape and cost?

**First looked at,** on 380,000 boards as the pruner's training meets them, labelled by the record player:

| Covered holes | Share of boards | Replies kept at 80% | Best reply lost | Value lost, points a reply |
|---|---:|---:|---:|---:|
| None | 37% | 1.59 | 1.7% | 0.9 |
| One | 17% | 1.67 | 4.7% | 5.1 |
| Two or more | 45% | 2.11 | 8.4% | 17.7 |

- **So holes aren't rare in its training.** Under a tenth of the positions raced have two or more, but search looks at many bad landings. It is just much worse there. More of such boards may therefore help little, and my guess is that this fails.
- **For nothing,** keeping 68% on boards with fewer than two holes and 86% on the others has the same number of replies in all. It loses 29% less on boards with holes and about twice as much on the rest.

**Training** ([`src/prunetrain.c`](src/prunetrain.c), the recipe of `tools/pruner.py` in C): all start from today's pruner and take the same steps on the same new boards, about 5 million labelled by the record player.
- **Control:** boards as they come. This is only longer training.
- **Holes:** 80% of each batch has two or more.
- **Losses:** boards as they come, but a piece counts more the more value the pruner is losing on it now.
- Two seeds each.

**Judged offline** on new boards, at the share that keeps as many replies in all as today's at 80%, one share for every board. **It passes if** on boards with two or more holes the value lost falls by at least a third against today's, on both seeds, and on the others it doesn't rise by more than 0.3 points a reply. A third would be about what the split above gives, but without its cost, and roughly 0.015 Tetrises a race if gain goes with value lost.

**Then on Turbo2's positions with playouts,** if they allow it: the player's choices with the new pruner against today's at equal evaluations. How many are held back and the mark there are fixed before I read any of them. If both pass, Turbo2 races it.

**The first round fails its mark** (05:21 UTC, 730,000 new boards; value lost against today's at equal replies, seeds 1 and 2, block errors 3 points or less):

| | No holes | One | Two or more |
|---|---:|---:|---:|
| Control | -8%, -12% | -3%, -5% | -1%, -1% |
| Holes | +8%, +8% | +1%, +2% | -9%, -8% |
| Losses | -11%, -9% | -21%, -20% | -28%, -28% |

More boards with holes hardly help. Weighting by the value being lost does, on every kind of board, but not by a third after 5 minutes of training.

**A second round, fixed 05:22 UTC before any of it is trained.** Only the weight by losses, stronger and longer. First 10,000 steps each, one seed, judged on the boards above, which now count as development: SECOND at 3 and at 10, and 3 with a temperature of 20 in place of 40. The one with the least value lost over all boards, or SECOND at 1 if none beats it, is trained for 40,000 steps with two seeds. **The mark stays as it was,** a third less on boards with two or more holes on both seeds and no more than 0.3 points worse on the others, on new boards. It's a second try at the same mark, and is to be reported as one. The control isn't repeated: at 10,000 steps it gained 1 to 2% over all.

**Chosen by that rule** (05:37 UTC): SECOND 3 with temperature 20. After 10,000 steps it loses 36% less on boards with two or more holes, 26% less with one and 8% less with none, against 32, 25 and 7% at temperature 40, and 27, 21 and -6% at SECOND 10.

**The test on play, fixed 05:38 UTC,** before the long trainings end and before any of its races. Turbo2's positions have all been read, so these are new.
- **Positions:** 2,048 races of the record player on blocks 5,010 to 5,017, which nothing has used. All positions with two or more holes, and as many of the others drawn at random, weighted back to how often they come.
- **Two players:** the record player at .00028 with today's pruner at 80%, and with the new one (seed 1), its share set so that both value equally many boards a move over 4,000 positions as they come.
- **Truth:** where the two choose differently, 256 playouts of 30 pieces for each choice, with the cheap player and the same pieces for both, luck out, as Turbo2 did. If that takes over an hour, a random part of them.
- **It passes if** the new pruner gains at least 0.015 Tetrises a race over all positions, and more than two standard errors, by race. Then Turbo2 can race it. Boards with holes and the others are shown apart. Value lost counts every lost reply alike, whether the search needed it or not, so this test is the one that matters.

**The second round passes offline** (06:22 UTC, 730,000 new boards, 40,000 steps each, 20 to 24 minutes on four cores). Value lost against today's at equal replies: -46% and -46% on boards with two or more holes, -37% and -38% with one, -13% and -14% with none (block errors 3 points or less). [Networks](models/pruner/), `tetris-only-1-by-losses-1` and `-2`.

**It passes on play too** (07:16 UTC): +0.035 ± 0.006 Tetrises a race over all positions, at equal boards valued ([results](RESULTS.md#a-pruner-trained-by-what-it-loses)). Turbo2's race of it gave +0.025 ± 0.010, short of its mark of three errors, so the old pruner stays.

### The same for the 1,000-piece record player (fixed 24 December, 07:20 UTC, before any labels)

The [1,000-piece record player](RESULTS.md#1000-pieces-confirmed) is the 340 record's network with a price of 44 points on each piece after the plan if it dies. It uses the same old pruner at 80%. So the new pruner may simply carry over, though its labels had no such price and came from 340-piece races.

- **Offline:** new labels from this player's network in its own 1,000-piece races, price on dying included (`prunedata` built with `LATER=1` and `RACE_H=1000`), about 700,000 boards. **The same mark:** at equal replies, at least a third less value lost on boards with two or more holes, for both seeds, and no more than 0.3 points a reply worse on the others. If both pass, the new pruner is used as it is and none is trained here. If not, one is trained on this player's labels by the same recipe, and judged on other new ones.
- **On play:** 2,048 races of 1,000 pieces of the record player on blocks 5,030 to 5,037, which nothing has used. Then as before: all positions with two or more holes and as many others, up to 1,700 of each kind where the choices differ, equal boards valued, 256 playouts of 30 pieces for each choice, seed 1. The playouts' player prices dying at 44 as the record player does. The judge prices it at 88, about what a piece is really worth, so a death counts in full.
- **It passes if** it gains at least 0.045 Tetrises a race, three times the mark at 340 pieces as the race is about three times as long, and more than two standard errors by race. Then Turbo2 can race it. If it doesn't pass, it's reported and left.
- **Checked first:** the new builds play stored 1,000-piece races of the record player move for move the same, and at 340 pieces labels, choices and playouts come out as they did.

**It carries over offline** (07:21 UTC, 436,000 new boards, fewer than the 700,000 planned). Value lost against the old pruner at equal replies, seeds 1 and 2: -42% and -42% on boards with two or more holes, -32% and -33% with one, -16% and -17% with none (block errors 4 points or less). So none is trained here.

**It passes on play** (08:49 UTC): +0.122 ± 0.022 Tetrises a race at equal boards valued ([results](RESULTS.md#the-new-pruner-at-1000-pieces)). Ready to race.

### The same for the best small network (fixed 24 December, 07:25 UTC, before any labels)

It comes before the larger dial, whose network may be replaced this morning. [`more-2`](RESULTS.md#the-best-small-network-on-fresh-races), 13,342 weights, at price .27 and 40 µs a move or less, uses a pruner of the usual size made for a network two generations older. So here the pruner may be out of date as well.

- **Training:** labels by `more-2` in its own races, 8 minutes on four cores, then the recipe that won: 40,000 steps, weight by losses 3, temperature 20. One seed, for time. It starts from today's small pruner or from the large network's new one, whichever loses less value on 15 seconds of labels, seen by nothing else.
- **Offline, on new boards:** the same mark, at least a third less value lost on boards with two or more holes, and no more than 0.3 points a reply worse on the others, at equal replies. The large network's new pruner is shown beside it, for how much is due to the network it was taught by.
- **On play:** as at 340 pieces, 2,048 races on blocks 5,040 to 5,047, which nothing has used, equal boards valued. The playouts are played and judged by `more-2` itself at .27. **It passes if** it gains at least 0.015 Tetrises a race and more than two standard errors.
- **My guess:** offline it passes easily. On play it gains less than at 340 pieces with the record network, as this player looks at about 30 boards a move, not 800, so it's saved from few lost replies.
- **Script:** [`tools/prunesmall.sh`](tools/prunesmall.sh). If Turbo2's race of the first new pruner comes out level, this stops until the coordinator says otherwise.
- **Changed at 10:27 UTC, before any labels:** temperature 10 in place of 20, and the large network's pruner is its third one, both by [the third round](#a-third-round-at-340-pieces-to-settle-the-method-fixed-24-december-0852-utc-before-any-of-it-is-trained). The marks stay.

**It passes offline** (11:00 UTC, 974,000 new boards). Value lost at equal replies against the small network's present pruner: -59% on boards with two or more holes, -61% with one, -59% with none (block errors 1 point or less). The large network's third pruner, taught nothing about this network, already has -44%, -41% and -39%, and training started from it. The test on play is running. Network: [`small-more-2-by-losses-1.net`](models/pruner/small-more-2-by-losses-1.net), [tables](results/pruner-losses/small/).

**It passes on play, only just** (11:05 UTC): +0.0165 ± 0.0044 Tetrises a race, against 0.015 and two errors ([results](RESULTS.md#a-third-round-and-the-best-small-network)). My guess held: far less than for the record network.

### The same for the regrown dial at 10,000 pieces (fixed 24 December, 08:10 UTC, before any labels)

Turbo10's [regrown dial](models/tetris-s24-36-24-96-high-dial-3.bin) plays with best 3, two ahead, 1 reply. Keeping 97% of replies in place of 80% gained its parent 6.3 ± 1.2 Tetrises a race, so its pruner also loses good replies.

- **Training:** labels by the dial in its own 10,000-piece races, a life priced by the pieces left, 10 minutes on four cores. Then the winning recipe from its own pruner, one seed: 40,000 steps, weight by losses 3, temperature 20.
- **Offline, on new boards, at as many replies as the old one keeps at 80%:** value lost over all boards falls by at least a third, and on no kind of board (no, one, or more covered holes) does it rise by more than two errors. The points here include deaths worth thousands of Tetrises, so the old limit of 0.3 points means nothing. The same is shown at 97%.
- **Then races straight away,** as gains here are large beside the luck: 1,024 races of 10,000 pieces on blocks 24–27, paired with the stored ones of the old pruner at 80%, luck out. The new pruner's share is set beforehand so that as many boards are valued a move, on 8 races of block 23. **It passes if** it leads by more than 2.5 standard errors.
- **If it passes,** the same at 97%'s number of boards, on blocks 26–27, 512 races. That shows whether anything is left to gain at the record candidate's setting. My guess is little.
- Blocks 24–27 are development, played before by these dials. Blocks 28–31 stay for a deciding race.
- **Order:** this goes before the small network, as the coordinator asked. Script: [`tools/prunedial.sh`](tools/prunedial.sh).
- **The races are Turbo10's from here (24 December, 09:35 UTC, before any of them),** by the rules above. Shares: 0.7234 for the old one's 80%, 0.9349 for its 97%. On block 23, 8 races each, they value 299.7 boards a move against 300.2, and 518 against 522. On a quiet core, the fastest of three turns: 0.65 ms against 0.65, and 1.02 against 1.02. While checking this I saw move counts, not scores: the new pruner's player ended one of the 8 races early on block 23, and one of 2 on block 60.
- Step 2's opponent, the regrown dial at 97%, is now the [record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces), so step 2 is also the test against the record at equal time.
- **Step 1 passes, read once 24 December, 10:10 UTC:** 2.93 ± 0.88 Tetrises ahead of the old pruner with luck out, 3.3 standard errors, at the same time a move ([every race](results/grown-dial/new-pruner-80.csv); the old one's are in [search.csv](results/grown-dial/search.csv) and [check.csv](results/grown-dial/check.csv), `grown`). 1,024 races with search on blocks 24–27:

| Regrown dial, 0.65 ms | Tetrises a race | less luck | NES score, % of max | Tetris rate | ended early | no Tetris |
|---|---:|---:|---:|---:|---:|---:|
| New pruner | 690.5 ± 2.0 | **689.4 ± 0.5** | 73.69 ± 0.21 | 70.2% | 86 | 0 |
| Old pruner | 686.1 ± 2.4 | 686.5 ± 0.7 | 73.25 ± 0.25 | 70.1% | 82 | 0 |
| Lead, paired | +4.4 ± 3.0 | **+2.9 ± 0.9** | +0.45 ± 0.32 | | | |

  By block: +6.2 ± 2.0, +3.2 ± 1.4, +2.6 ± 2.0 and −0.2 ± 1.7. It doesn't make the player end fewer races early. In the 867 races both finish it leads by 2.3 ± 0.6 with luck out, 0.8 ± 0.6 as played.
- **Step 2 is next,** at .9349 against the record player, 1.02 ms a move each. Its lead counts as shown at more than 2.5 standard errors, as in step 1.
- **Step 2 made larger, 10:11 UTC, before any of it was read:** 1,536 races, blocks 26–27 and 600–603, where 512 on blocks 26–27 were planned. I expect a lead under 3, which 512 can't show, so the coordinator asked for more. Expected error 0.8. Blocks 600–603 were never used to choose this pruner, and nothing has been read from them. The record player's races there are the same ones [the network comparison](#how-much-of-the-new-10000-piece-record-is-the-network-fixed-24-december-0913-utc-before-any-race) needs. Read once, when all are done; blocks 600–603 alone are given beside it. If it passes, I propose a reserved confirmation at equal time.
- **Step 2 fails, read once 24 December, 12:49 UTC:** at 1.02 ms the new pruner is 0.84 ± 0.66 Tetrises *behind* the record player with luck out, −4.3 ± 2.4 as played. So the record player keeps its pruner, and there's no reserved race of this one ([results](RESULTS.md#a-new-pruner-for-the-regrown-dial-helps-at-065-ms-not-at-102)).

**It passes offline** (09:23 UTC, 503,000 new boards; 3.1 million to learn from). Value lost at as many replies kept as the old pruner, errors over blocks:

| As many replies as the old one at | No holes | One | Two or more | All |
|---|---:|---:|---:|---:|
| 80% | -5 ± 6% | -38 ± 3% | -43 ± 1% | **-42 ± 1%** |
| 97%, the record's setting | -33 ± 8% | -49 ± 3% | -63 ± 2% | -63 ± 2% |

The shares that value as many boards a move, on 8 races of block 23 with no score read: .7234 for the old one's 80% (300 boards) and .9349 for its 97% (522). At .85 it loses offline as little as the old one at 97%, and would value about 400. Network: [`larger-high-dial-3-by-losses-1.net`](models/pruner/larger-high-dial-3-by-losses-1.net), [tables](results/pruner-losses/dial/). **Turbo10 plays the races,** at the coordinator's word, by the rule above.

### A third round at 340 pieces, to settle the method (fixed 24 December, 08:52 UTC, before any of it is trained)

The new pruner's gain is real but small, and won't pass a race alone. The coordinator plans one combined candidate: a value network refitted on more playouts, with a pruner made for it. So this round asks what recipe that pruner should get. Nothing here is raced or played out by itself.

- **All start from the new pruner,** `tetris-only-1-by-losses-1`, and take 10,000 steps on the same boards as before, one seed, one change each:
  - *As before:* weight 3, temperature 20.
  - *More weight* on what's lost: 10 in place of 3.
  - *Sharper:* temperature 10.
  - *Kept, not best:* a piece counts by the value lost by the best reply **kept** at 70% of the odds, which is what the search loses, not by the pruner's one favourite (`WITHIN=.7`).
  - *New boards:* 6 million others, to see if it has learned these by heart.
- **Judged** on the 730,000 boards that chose the second round's recipe: value lost over all boards at equal replies. Each change that beats *as before* by more than two errors goes into the final recipe, all together.
- **The final recipe** gets 40,000 steps from the new pruner and is judged on other new boards. **The mark:** at least 10% less value lost over all boards than the new pruner, and no kind of board worse by more than two errors. If it fails, the combined candidate's pruner is made by the second round's recipe.
- **My guess:** *kept, not best* helps most, and the mark is close.

**The five compared** (10:00 UTC). Value lost at equal replies, against *as before*, errors over blocks 2% or less:

| Change | No holes | One | Two or more | All |
|---|---:|---:|---:|---:|
| More weight | +11% | +2% | +8% | +7% |
| **Sharper** | -2% | -3% | -4% | **-3%** |
| Kept, not best | +25% | +18% | -1% | +2% |
| New boards | +1% | -0% | +2% | +1% |

*As before* itself is 2% better than the new pruner it started from. So only *sharper* goes into the final recipe. My guess was wrong: *kept, not best* moves the loss from boards with holes to the others, and gains nothing in all. New boards came to 3 million, not 6, as labelling shared the cores, so that test is a weaker one. Still, nothing suggests the pruner knows its boards by heart. **The final recipe, weight 3 and temperature 10, is training,** and at 2 to 6% a step like this, I now expect it to miss the 10%.

**It passes** (10:27 UTC, 703,000 new boards, one seed). My expectation was wrong again. Value lost at equal replies, block errors 2% or less:

| Final recipe against | No holes | One | Two or more | All |
|---|---:|---:|---:|---:|
| The new pruner | -8% | -13% | -14% | **-14%** |
| The old one, the record player's | -27% | -46% | -54% | -53% |

So the combined candidate's pruner is made by it: from this network, weight 3, temperature 10, 40,000 steps on boards labelled by the refitted network. The short runs undersold it: 10,000 steps gave 6% and 40,000 gave 14%. How much of that is the sharper target and how much only longer training isn't known, as the old recipe didn't get 40,000 more steps. Not played out or raced. Network: [`tetris-only-1-by-losses-3-medium.net`](models/pruner/tetris-only-1-by-losses-3-medium.net), [tables](results/pruner-losses/third-round/).


## Does a bigger network win at 340 pieces when time isn't the limit? (fixed 24 December, 05:10 UTC, before any scored race)

[More time stops helping](RESULTS.md#more-time-for-the-record-player-nothing-to-gain) the record network (51,898 weights) early, so what's left is in its values. The two [5x networks](RESULTS.md#five-times-the-arithmetic-from-random-weights) (287,170) were [level with the old record network](RESULTS.md#the-finished-5x-average-inside-a-search) at equal time and at 2.5 times the time. Those races had the luck in, ± 0.2 points of max, and stopped at 5 ms a move on the old build. Asked by the coordinator: who wins when each may have all the time that helps it?

- **Bigger:** both 5x networks' averages over 1,000 updates at 26,800. **Counterpart:** `five-pair-1`, the best network of today's size trained for NES score. It was taught by those two and then trained 24,000 more updates, so it has had more training. **Same training, today's size:** `onephase-2469936583-27800-avg1000`, the better of its seeds.
- **Races:** 340 pieces, development blocks 0–3, 1,024 each, once, the same pieces for all, playing for NES score, up to three pieces ahead. 16-bit build (`SWIFT=2`). The pair of 5x averaged plays with `SWIFT=1`, which can hold two networks.
- **Parts:** `five-pair-1` has its own table and pruner. The 5x use those made for the first one's 8,200-update copy, the old network run 1's table and that pruner. None is refitted, which could cost the 5x a little. The looser pruning is there for that.

| Network | Price, kept .8 | Kept .95 |
|---|---|---|
| Each 5x | .00045 (0.9 ms), .00004 (4.0), **.00001 (7.0)** | **.00004** |
| 5x pair averaged | .00004 (11.6) | |
| `five-pair-1` | .00028 (1.0), .0001 (1.5), .00001 (2.9), **.000003 (4.1)** | **.00001** |
| Old network | .0001 (2.9), **.00001 (6.1)** | |

- **Times** are from short turns on block 60 with three at once. They're measured again properly for any player that matters.
- **Measure:** NES score with the luck out, in points of max (408 points), judged by `five-pair-1` without search. The judge evens out the pieces' luck for any player, good or bad, so it favours nobody. Tetrises, luck out, beside it.
- **The bigger network leads clearly** if the average of the two 5x over their two bold settings is at least 0.3 points above `five-pair-1`'s over its two, and by more than two standard errors. Then the full version gets a plan and a price in core-hours for the coordinator. 0.3 is half of what `five-pair-1` gained on its predecessor.
- **If it only leads the old network by that much,** size helps at equal training and the question is training, not size. That goes to the coordinator with the cost, not straight to a plan.
- **If neither,** size isn't what limits us here, as far as these two networks can tell. It's written up and stops.
- **Shown too:** the pair averaged against either 5x alone, which says whether better values of this kind still help at that depth.
- **Cost:** about 7 core-hours, 1 hour 50 minutes on four cores. **I expect** level with the old network and 0.4 to 0.6 behind `five-pair-1`.
- **Stopped, not scored** (14:12 UTC, agreed with the coordinator). It would take about 20 more hours on four cores, not under two as thought, and a clear lead isn't expected: the bigger ones were level at equal time with the network `five-pair-1` has since passed. 92 of the 1,024 race files were made. No score was read.

## What teaching adds at each size (fixed 24 December, 05:50 UTC, before any of its labels, fits or races)

At 13,342 weights, teaching the network the record network's two-ahead search on its own positions [gained 0.272 ± 0.018 Tetrises](RESULTS.md#the-best-small-network-on-fresh-races). Is it worth as much at other sizes, and does a taught 32,809 close on the record network when both have about 1 ms? One size at a time: **32,809, then 4,245, then 1,001**, by the recipe as it stands.

- **Starts:** two a size, the first two seeds in Turbo15's plan with a right-edge well. 32,809: `rows-642556484` and `rows-2469936583` at 105,600 updates of self-play. 4,245: `rows4245-1103189712` and `-3626284108`, and 1,001: `rows1001-642556484` and `-1103189712`, at 52,800. All are averages over 1,000 updates, playing for Tetrises, with rows and no columns. A size isn't redone for a later start unless that leads by over 0.1.
- **Lesson:** each start's own races at its 40 µs setting, 974,060 positions, the best and nine others at each, valued by the record network two pieces ahead. Seeds 64001–64098 and 64101–64198, 64201–64298 and 64301–64398, 64401–64498 and 64501–64598; the 99th of each is held out.
- **Fit:** as for `own` there: rate 1e-3, 106,240 steps, through one piece of search. **That's the test.** A rate of 3e-4 is fitted beside it, since 1e-3 was chosen at 13,342 weights only. It's raced at 40 µs alone, reported whatever it shows, and never replaces the test.
- **Races:** 340 pieces, development blocks 0–15, 4,096 a player and setting, once, luck out by taught seed 1, up to three pieces ahead, with Turbo15's pruner and table, 80% kept.
- **Times:** the starts play at Turbo15's prices for 40 µs and 1 ms: .214 and .00096 (32,809), .0663 and .000501 (4,245), .089 and .000848 (1,001). If Turbo15 re-times the small ones before their labels start, those are used. (Re-timed 06:13 UTC: 1,001 at .0651 and .000653, the others unchanged.) A taught network plays at the price that gives its start's evaluations a move on block 60. All are timed after the races on the ordinary build, one at a time on an idle machine.
- **The record network beside them** is [Turbo1's](results/speed-curve/races.csv.gz), the same races: price 1 for 40 µs and .001 for 1 ms. On my machine, idle, on block 60: 32,809 at .214 takes 41 µs and the record network at 1 takes 42; at .00096 both take about 1.05 ms, so .001 is 1 to 4% less.
- **Teaching helps at a size** if the average of taught less start over both starts is above two standard errors at 40 µs. The same at 1 ms is shown apart. Two starts can't say much about how starts differ, so each is shown.
- **32,809 closes on the record network** if, at 1 ms, the average of the two taught is within 0.05 of it. Anything ahead of it needs fresh races before it's claimed.
- **At the end, one chart:** Tetrises against weights, taught and untaught, at 40 µs and at 1 ms. 13,342 is in it: `more-2` and its start at 1 ms are raced for it on the same blocks, at .00015 (1.03 ms) and the price of equal evaluations. Its lesson had five times the positions, which gained 0.013 ± 0.012.
- **I expect** gains of 0.1 to 0.2 at 32,809 at 40 µs and less at 1 ms, still 0.1 to 0.2 behind the record network there. At the small sizes more, 0.2 to 0.4, unless they're too small to hold it.
- **32,809 is done** (08:06 UTC): [+0.232 at 40 µs, +0.102 at 1 ms, still 0.17 behind the record network there](RESULTS.md#what-teaching-adds-at-each-size).
- **4,245 is done** (09:19 UTC): [+0.250 at 40 µs, +0.328 at 1 ms](RESULTS.md#4245-weights). 
- **1,001 is done** (10:24 UTC): [+0.245 at 40 µs, +0.418 at 1 ms, but one start gained nothing at 40 µs](RESULTS.md#1001-weights). 
- **All done** (10:40 UTC): the 13,342 pair at 1 ms gained 0.173, and [the chart](RESULTS.md#what-teaching-adds-at-each-size) is drawn.
- **Tools:** [`size_step.sh`](tools/size_step.sh), [`size_13342.sh`](tools/size_13342.sh), [`size_step.py`](tools/size_step.py). About two hours a size on four cores.

## What does more time buy at 1,000 pieces? (fixed 24 December, 05:50 UTC, before any scored race of it)

At 340 pieces [more time gains the record player little](RESULTS.md#what-a-faster-player-buys-tetrises-against-time-a-move). At 10,000, six times the search time still bought the larger dial [11.3 ± 3.7 Tetrises](#another-player-for-the-end-of-10000-pieces-fixed-24-december-0147-utc-before-any-of-its-races-a-trial-on-free-cores). Asked by the coordinator: where is 1,000? The [record player](RESULTS.md#1000-pieces-confirmed) there keeps .8 of the pruner's odds at .0004, with `LATER_WORTH=44`. It took 1.23 ms a move in the program that set the record and takes 0.65 with 16-bit numbers.

**Checked first:** the old program and `SWIFT=1` play 16 stored races exactly again, luck included. With the same settings on both kinds of board, `MORE_ON_HOLES` plays the ordinary races exactly. Times are over 64 races of blocks 60–63, four programs at once, scores not looked at.

**1. How to spend the time.** Blocks 0–3, 1,024 races a setting, `SWIFT=2`, against the usual setting there:

| Way | About the old time (times the usual) | More |
|---|---|---|
| Lower price | .8 kept, .0001 (1.69) | .00001 (3.57) |
| Looser pruning | .9 kept, .00025 (1.69); .95, .0004 (1.81) | .95, .0001 (3.25); .98, .0002 (3.42) |
| More on boards with a hole or more, usual elsewhere | .98 kept, .0001 (1.84) | .98, .00001 (time to be read) |

The best of each column, luck out, goes on. These races choose and prove nothing.

**2. What the old time buys.** The best of the first column plays 8,192 races on blocks 8–39, against the record player as it was (32-bit: stored on 8–23, `SWIFT=1` on 24–39). **It's a clear lead** if it's ahead by at least 0.10 Tetrises and more than three standard errors, luck out by taught seed 1. Then I send the coordinator a plan for reserved blocks. If not, there's no record to try for.

**3. The curve.** Blocks 8–15, 2,048 races each: the usual setting, the best at the old time, the best of the second column, and that way of spending at about eight times the usual time, its price set by timing alone. More time stops helping at the shortest time that nothing slower beats by 0.10.

Beside every score: Tetris rate, topping out, and dying with over 340 pieces left. Times are the average over all scored races. No reserved block is used. **My guess:** +0.1 to +0.2 at the old time, and little more after that, because most deaths early on [can't be seen coming](RESULTS.md#fewer-early-deaths-at-1000-pieces).

**Done, 09:43 UTC: it passes.** +0.169 ± 0.054 in the old time, by spending more on boards with holes, and nothing slower beat that by 0.10 ([results](RESULTS.md#what-more-time-buys-at-1000-pieces-017-tetrises-for-twice-the-usual-then-nothing-we-can-see)). A reserved-block confirmation waits for [the new pruner's races](#the-new-pruner-in-1000-piece-races-fixed-24-december-0855-utc-before-any-of-its-races), so both can go in one, and for the coordinator's yes.

## The new pruner in 1,000-piece races (fixed 24 December, 08:55 UTC, before any of its races)

[Turbo9's pruner](RESULTS.md#the-new-pruner-at-1000-pieces) gains the 1,000-piece record player 0.122 ± 0.022 Tetrises a race by playouts, at equal boards valued. At 340 a race gave about 70% of what playouts said, so 0.08 to 0.12 is expected here. Asked by the coordinator: does a race show it?

- **Players:** the record player as it is (`LATER_WORTH=44`, price .0004, `PRUNE=99,.8`), and the same with `tetris-only-1-by-losses-1-medium.net` and `PRUNE=99,.7018`. Both `SWIFT=2`.
- **Time first:** 64 races of blocks 60–63 each, taken in turns with nothing else running, scores not looked at. If the new one takes over 2% more time a move, its price is raised by timing alone until it doesn't, before any race.
- **Races:** 28,672 a player on **blocks 400–511, which nothing has used**, the same pieces for both, luck out by taught seed 1. Read once, at the end. Earlier comparisons here spread by 3.9 to 5.5 Tetrises a race. At 5, the error is 0.030 and a gain of 0.09 is three of them.
- **Marks:** a lead of three errors or more is **a gain shown.** From two to three it's **worth a confirmation,** not shown. Below two, today's pruner stays. A true gain of 0.09 would reach three errors only about half the time, and two about five times in six.
- **A new record needs reserved blocks,** which wait for the coordinator's yes. If the time curve above also passes its mark, it's one confirmation of pruner and time together, planned then.

Beside the score: Tetris rate, topping out, dying with over 340 pieces left, and time a move.

**Timed, 09:44 UTC:** 616 µs a move with the new pruner against 611, 0.8% more, so the settings stay and the races have started.

**Done, read once 24 December, 12:54 UTC: a gain shown.** The new pruner makes +0.097 ± 0.030 Tetrises a race, 3.2 errors, in the same time ([results](RESULTS.md#the-new-pruner-at-1000-pieces)).

## One confirmation at 1,000 pieces: the new pruner and more time on boards with holes (fixed 24 December, 13:12 UTC, before any of its races)

Both parts passed on development blocks: [more time on boards with holes](RESULTS.md#what-more-time-buys-at-1000-pieces-017-tetrises-for-twice-the-usual-then-nothing-we-can-see), +0.169 ± 0.054 in the record's own time, and [the new pruner](RESULTS.md#the-new-pruner-at-1000-pieces), +0.097 ± 0.030 in today's. They haven't been raced together. The new pruner's gain is mostly on boards with holes, so they overlap: 0.15 to 0.25 together is my guess.

- **The combined player:** the record's network, `LATER_WORTH=44`, `tetris-only-1-by-losses-1-medium.net`, `SWIFT=2`, `MORE_ON_HOLES=1`. With a hole or more it keeps .92 of the pruner's odds at price .0001 (`HOLES_FROM=1 HOLES_KEEP=.92 HOLES_PRICE=.0001`), elsewhere .7018 at .0004.
- **Why .92:** it's the most that fits in the record player's time, picked by [timing alone](results/time-1000/combined-times.txt): 1.12 ms a move each, taken in turns on a quiet machine. The .98 that passed with today's pruner would take 1.67 ms with this one.
- **Against it, on the same pieces:**
  1. **The record player in its own time.** This decides the record. A faster build plays the same moves, and the time counted is that of the build that set the record.
  2. **The record player in today's time:** the same settings on the `SWIFT=2` build, 0.61 ms a move. Published beside it, and decides nothing.
- **What a pass would mean:** a better player in the time the record took. The network that values boards is the same, so it isn't a better network. Against today's build it also takes 1.8 times as long, and that goes in the headline. In equal time today, only the pruner's +0.097 is shown.
- **Races:** 16,384 a player on **blocks 700–763**, luck out by taught seed 1, read once at the end. The first idea was 8,192 on 700–731, with an error of about 0.054: a true gain of 0.15 would then pass two times in five, and 0.20 three in four. With 16,384 the error is about 0.038, and those pass about four times in five and nearly always.
- **Mark:** three errors or more over the record player in its own time is a new record. Anything less isn't, and these blocks aren't raced again for it.
- **Beside the score:** plain difference, Tetris rate, topping out, dying with over 340 pieces left, both halves, and time a move on a quiet machine.

**The coordinator said yes at 13:11 UTC,** as written, and asked whether one set of races could serve for both of the record player's builds. It can't: in 2,048 stored races on blocks 8–15, today's 16-bit build ended the same in only 688. It scored the same overall, 0.033 ± 0.054 behind with luck out. So, as they said for that case, **only the build that set the record is raced,** and today's time is given beside it; item 2 above isn't raced. The races use the quicker 32-bit build, which matched the record's own in all 64 races tried on block 64. The mark doesn't change.

**Done, read once 24 December, 15:51 UTC: it passes, a new record.** +0.319 ± 0.040 Tetrises a race with luck out, 7.9 errors, in the record's own time, which is 1.8 times what the record player takes on today's build. Plain it's +0.094 ± 0.084, because the new player was dealt less luck ([results](RESULTS.md#1000-pieces-confirmed)). Blocks 700–763 are used up.

### How much of that is just the extra time? (fixed 24 December, 16:06 UTC, before any of its races)

Asked by the coordinator: compared players should differ only in the thing compared, and on today's build these two differ in time a move, 1.12 against 0.61 ms. So one more player goes on the same deals. The record stands whatever it says.

- **The player:** the previous record player with its old pruner, `PRUNE=99,.8`, on today's build (`SWIFT=2`), with its price lowered to .000085. That takes 1.120 ms a move against the new record's 1.120, [timed in turns](results/time-1000/combined-times.txt), without looking at scores.
- **Races:** the same 16,384 on blocks 700–763, luck out by taught seed 1, read once at the end.
- **The reading:** *time's part* is this player less the previous record player. *The rest*, from the new pruner and the holes setting, is the new record less this player. They add up to the +0.319. Shares are given with their errors, about 0.04 on each part.
- **Marks:** if the rest is three errors or more, the new pruner and holes setting are better in equal time. If it isn't, that isn't shown. The same goes for time's part.
- **What it can't say:** lowering the price is only one way to spend time, and [a poor one on development races](#what-does-more-time-buy-at-1000-pieces-fixed-24-december-0550-utc-before-any-scored-race-of-it) (.8 kept at .0001: −0.142 ± 0.122). Keeping more replies looked better. So a small part for time here means "time spent this way". The pruner's and the holes setting's parts aren't told apart either, and the new record's unusually bad luck on these deals is in this comparison too.

**Blocks 700–763 are reserved for this** (700–731 since 09:55 UTC). Nothing has used them, by this file, RESULTS.md and every stored race file with a block column. Please play nothing on them, at any length.

**Read once, 24 December, 17:42 UTC: about two fifths is time, spent this way, and the rest holds in equal time.** *Time's part* is +0.122 ± 0.034 Tetrises a race with luck out (3.6 errors), and *the rest* is +0.193 ± 0.041 (4.7 errors). Both pass ([results](RESULTS.md#in-equal-time-on-todays-build)).

**A stronger opponent (fixed 24 December, 17:51 UTC, before any of its races).** Agreed with the coordinator beforehand if the rest passed: "better in equal time" hangs on the old player having spent its time well. So the old pruner also plays with .95 of its odds kept on every board, in place of .8, at price .000385. That kind of setting was the best use of this much time for one rule on every board in the [first look](RESULTS.md#what-more-time-buys-at-1000-pieces-017-tetrises-for-twice-the-usual-then-nothing-we-can-see). It takes 1.250 ms a move against the new record's 1.255, timed in turns while the machine ran slower than before. Same 16,384 deals, luck out, read once. **If the new record leads it by three errors, it's better in equal time against the best use of time we know for the old pruner with one rule for every board.** If not, only the lead over the lower price stands.

**Read once, 24 December, 19:42 UTC: it misses.** The new record leads by 0.081 ± 0.038 with luck out, 2.1 errors (plain −0.019 ± 0.081). So it isn't shown to be better in equal time, only better than the old pruner at a lower price. Spending the time on keeping more replies is worth 0.232 ± 0.040 to the old pruner ([results](RESULTS.md#in-equal-time-on-todays-build)). The record stands.

## Can early deaths at 1,000 pieces be chosen away? (fixed 24 December, 16:15 UTC, before any of its races but a few to try the program)

In the [new record's](RESULTS.md#1000-pieces-confirmed) races, dying with over 340 pieces left happens in 2.0% and costs about 1.0 Tetris a race, against the average race that survives. All topping out costs 1.6. How much of that could better choices win back, and in how much time a move? It's also the cheap test of whether playing hard choices out, as Turbo3 is building for 340 pieces, would pay at 1,000.

**Tried since?** Not this. [Pricing deaths](RESULTS.md#fewer-early-deaths-at-1000-pieces) cut them but isn't proven to gain Tetrises, and handing dangerous boards to the larger dial didn't help. [At 340 pieces](RESULTS.md#boards-in-trouble-arent-misjudged) searching 10 to 100 times harder on boards in trouble gained 0.001 ± 0.002, but a death there costs far less.

- **Boards** from fresh races of the new record player, at its settings, while more than 340 pieces are left. Each is taken with a chance that rises with the fourth power of the network's risk of dying from it, always at 3% or more, and never less than one in a thousand. The draw is made before the piece is known, whatever follows, and each board counts for as many as it stands for. So hindsight can't creep in.
- **Choices:** the player's own and up to five landings within 120 points of it, two pieces ahead. Each is played on for 30 pieces by the label player on the same pieces, luck out. A death costs 88 points for each piece after the plan, besides what the plan holds.
- **Judged on separate pieces:** half of the playouts choose and the other half judge, then the other way round.
- **Read** by [`tools/deathbank.py`](tools/deathbank.py), made by [`src/deathbank.c`](src/deathbank.c): Tetrises a race to win by how risky the board is, and by playouts a landing; the change in early deaths; and **the time a move, averaged over all moves,** if only boards above that risk are played out. Totals are for boards above a risk, since ordinary boards are sampled too thinly to say anything. Changing whenever ahead, and only when ahead by one error, are both shown.
- **Looking deeper instead, added 16:49 UTC, before the trial.** At 340 pieces Turbo3 found that looking three and four ahead at close calls finds much the same mistakes as playouts, in about 57 ms a move. So the same landings are also valued three ahead and four ahead, keeping 95% of the pruner's odds, with the player's own price on dying. The best by each look, on its own, is judged by all the playouts, with its time. Beside them is Turbo3's weighted line in the gaps two, three and four ahead (0.13, −1.27 and 1.90, less 2.24 points), as fitted at 340 pieces without a price on dying (added 16:59 UTC). Nothing is fitted here. The full run's one setting may be a look.
- **The ten largest moves' share** of the squared sum is printed beside every total. [Turbo8's trial](#a-network-for-the-long-middle-of-1000-pieces-fixed-24-december-1520-utc-before-any-of-its-networks-was-looked-at) had ten moves holding 94%, and an error that looked half its size. The error is the larger of the one by race and the one by move. **With a share over a half, the error isn't trusted** and the run counts as unsettled, whatever the gain.
- **The trial:** 1,600 races, 128 playouts a landing, seeds 990101 to 990180, about 40 minutes on four cores. It gives a first ceiling with its cost, and the sizes for the full run. Those go to the coordinator before that run starts, and the full run uses new seeds from 991000.
- **Mark for the full run:** +0.15 Tetrises a race or more and three errors, at under a second a move on average, at one setting named after the trial. Then it's worth building a player. Below that, playing out boards at risk is dropped at 1,000 pieces.
- **Limits:** the judge is the label player, weaker than the record player, with the record network's own values after 30 pieces, and 88 points a piece for a death is a fixed price. Gains are of changing one move and then playing as usual, added up.
- **I expect it to fail.** Early deaths are mostly not visible in advance: the larger dial put only about 12% of its risk on its riskiest 1% of boards. I'd guess +0.05 to +0.10 on boards at 2% or more.

**The trial, read 24 December, 20:36 UTC: about +0.07 to +0.08 Tetrises a race, half the mark** ([results](RESULTS.md#early-deaths-at-1000-pieces-choosing-better-wins-back-about-a-tenth)). It took 54 minutes, not 40. No full run has started. Proposed to the coordinator: don't do one, and drop playing out boards at risk at 1,000 pieces. If one is wanted anyway, 8,000 new races with only boards at 2% or more is about 50 minutes on four cores, for an error near 0.007.

## How far does search take a life at a 40% Tetris rate? (fixed 24 December, 06:15 UTC, before any life at a new setting)

Asked by the coordinator, aiming at Andrew's mark of 25 million Tetrises a life at 40%. The best player so far, `models/tetris-s24-36-24-96-steady40-54.bin` with the best 3 above log risk -14.6, makes [about 12 million](RESULTS.md#more-boards-searched-for-the-one-stage-40-player). Everything here is on the 16-bit build (`SWIFT=2`).

**The tool:** [`searchlives.py`](tools/searchlives.py), replays as in `raredeaths.py` with a fourth stage, at log risk -4. That last step was where nearly all the error came from. On the -14.6 setting, seed 50, it gave 11.7M (10.0–13.7M) in half the time and with about half the error, against 12.2M before. It takes any network, so the better ones due tonight can go straight in.

**What was looked at first:** time a move and Tetris rate at 20 settings on 60,000 to 200,000 pieces, and seconds a replay. No deaths were seen but the pilot's.

- **Below about -15 it's nearly every board.** Ordinary boards sit near -15.5, so the time goes from about 110 to 550–730 µs, and the rate rises to 44%. That setting gets 1.85 times the price on dying, which brings it back to 40%.
- **Two ahead costs little in play and a lot in replays,** which are spent on the boards it is for.

**The curve,** cheapest first, by the time a move with all cores busy:

| Setting | µs a move, first look |
|---|---:|
| Best 3, one ahead, above -10 | 48 |
| Best 3 above -14.6 | 67 |
| The same, two ahead (3 replies) above -10 | 79 |
| The same, two ahead above -12 | 81 |
| Best 6 above -14.6 | 72 |
| Best 3 above -15 | 108 |
| Best 3 above -14.6, two ahead above -13 | 125 |
| The same, two ahead above -14 | 319 |
| Best 3 on every board (above -16), 1.85 times the price | 580 |

- **Pieces and replays:** 2M ordinary pieces a seed, which give the rate and the time. Replays a board at the four stages: 10, 20, 20, 20 with one ahead, 10, 5, 5, 5 with two.
- **Seeds:** 51 for all nine, then 52 for every setting that isn't beaten on seed 51 by one at least as quick. The two are pooled, weighted by their errors. The pick is made on both, so the best one flatters itself a little.
- **Rate:** a setting counts at 40 ± 0.5% over its pieces. One outside is run again with its price changed, and both are published.
- **Time:** the frontier's settings are timed again with the other cores idle, over 2M pieces each.

**Read as:**

- **It levels off** where doubling the time gives less than 1.15 times the life, for that step and every later one.
- **The estimate stops being trusted** where fewer than 30 deaths are seen at the last stage, or the two seeds differ by more than twice their joint error.
- **Three ahead and more replies** (best 6 replies) aren't in it. They cost about 4 and 20 times as much to replay. If the deepest two-ahead settings are still climbing, one of them is tried next, with its cost stated first.

**Then direct play** of the quickest setting whose pooled estimate reaches 25M, if the coordinator agrees. It can't say much: at 25M Tetrises a life a death comes every 625M pieces. Four hours on four cores is about 460M pieces at 125 µs, so probably no death or one. It could catch a badly wrong estimate, not confirm a good one.

**Changed at 06:20 UTC, agreed with the coordinator, with only the -10 setting finished:** no direct run. More replay seeds (53, then 54) for the best settings instead, on fresh pieces, so their pooled figure isn't the one they were picked on. If a better network arrives, by more than its owner's error, it goes before seed 52 at the best two or three settings.

**Changed at 07:30 UTC, after seed 51's first pass:** the two-ahead settings are replayed again with 10, 20, 10 and 10 replays a board, not 10, 5, 5, 5. My mistake: about one replay in 20 reaches the next level, so 5 a board left a quarter as many boards at each stage, and 2 to 7 deaths at the end. All four fail the rule of 30 above, so none is used ([the thin rows](results/tetris-steady40-far-thin.csv)). The new counts should give about 70. The change is made for all four, whatever they showed.

**Added at 09:30 UTC, after seed 51 for every setting but two ahead above -14:** two combinations. Two ahead above -12 on top of today's search made 20.0M, as many as searching every board, and starting it at -13 made no more (19.7M). So more boards searched one ahead is the part still growing, and the two haven't been tried together:

- **Best 3 above -15, two ahead above -12:** about 135 µs. If the gains multiply, about 30M.
- **Best 3 on every board at 1.85 times the price, two ahead above -12:** about 625 µs, about ten times today's.

Both on seed 51 with the two-ahead counts. Then seed 52 for the settings not beaten, as above, and seeds 53 and 54 for the best two that remain.

**10:40 UTC, seed 51 finished.** The two combinations made 18.5M (14.0–24.3M) at 144 µs and 32.0M (22.6–45.2M) at 816 µs. By the rule above, seed 52 goes to the eight settings not beaten on seed 51 by one at least as quick: `3@-10`, `3@-14.6`, `6@-14.6`, `3@-15`, and `3@-14.6` with two ahead at -10, -12 and -14, and `3@-16+2x3@-12*1.85`. That drops `3@-15+2x3@-12`, `3@-16*1.85` and two ahead at -13. The list queued at 09:30 had been drawn up before these results and was replaced before any two-ahead setting ran on seed 52.

**Changed at 12:00 UTC, agreed with the coordinator, before I have seen any life with a pruner:** [Turbo9's pruner](#can-a-pruner-make-the-endless-players-search-cheap-fixed-24-december-1111-utc-before-any-labels-or-training) keeps 98 to 99% of the search's gain offline and makes it several times cheaper. So seeds 53 and 54 go to pruned settings, not unpruned ones:

- **Seed 52 unpruned is finished** as planned, for the comparison.
- **Times:** pruned and unpruned turn about on one core with the rest idle, five blocks of 100,000 pieces, the same streams for every setting. This replaces the 2 million a setting planned above. My seed 51 and 52 times for one setting differ by up to 45% (816 and 563 µs), unexplained, so neither is a fair match for times from another run.
- **The two settings,** chosen on Turbo9's list by its pruned lives on seeds 51 and 52, pooled by their errors, whichever of us plays them. First, the longest life among those that take up to 100 µs with every core busy. Second, the longest among all the rest, at any time. A Tetris rate outside 40 ± 0.5% rules a setting out.
- **If the pruner doesn't hold** by Turbo9's rule (pooled lives shorter than unpruned by more than two joint errors), I stop and ask.
- **Seeds 53 and 54 are reported on their own** and are the figure to quote, as the settings were picked for being top on the first two. The four pooled are given beside them. 25 million is called reached if the fresh interval's low end is above it, and otherwise not shown.

**Changed at 12:55 UTC, before any life with the fixed pruner:** Turbo9's fix (`PRUNE_BELOW=-10`: the whole search above log risk -10) replaces the plain pruner in all my runs. The two settings for seeds 53 and 54 are chosen in the same way, among settings with the fix.

- **I skip the plain pruner's seed 52,** as the fix is the one to use whether or not the plain pruner passes, so it would decide nothing.
- **Times have two arms:** unpruned, and pruned with the fix. The plain pruner won't be used.
- **My lives with the fix,** seeds 51 and 52: `3@-16+2x3@-12*1.85`, which has an unpruned twin, then `3@-15+2x3@-14`. Turbo9 plays today's search with two ahead above -14 and above -12. `3@-16+2x3@-14*1.85` is played only if time is left.
- **"Up to 100 µs" goes by the one-core times** taken unpruned and fixed turn about, not by times with every core busy as I wrote at 12:00. Busy times for one setting have moved by 25 to 45% between runs on both our machines. Settled at 12:57, before any of those timings ran.
- **Seeds 53 and 54 wait until the fix has passed on 51 and 52.** Then the best at up to 100 µs comes first, and the strongest after that.

**Times, 13:25 UTC, before any life with the fix** ([every block](results/tetris-steady40-far-times.csv)). One core, the rest idle, unpruned and fixed turn about, 500,000 pieces each:

| Setting | µs unpruned | µs pruned, with the fix | Times as fast |
|---|---:|---:|---:|
| `3@-14.6`, today's | 44.1 | 30.4 | 1.5 |
| `3@-14.6+2x3@-12` | 57.5 | 34.3 | 1.7 |
| `3@-14.6+2x3@-14` | 176.9 | 55.7 | 3.2 |
| `3@-15+2x3@-14` | 210.8 | 56.4 | 3.7 |
| `3@-16+2x3@-12*1.85` | 466.1 | 100.1 | 4.7 |
| `3@-16+2x3@-14*1.85` | 531.0 | 109.6 | 4.8 |

`3@-16+2x3@-12*1.85` took 100.06 µs, from 98.5 to 101.7 over the five blocks. By the letter that's over "up to 100 µs", and by less than can be measured. Its unpruned life is the longest of all, so it matters which side it counts on. I've put that to the coordinator before any of its lives with the fix are in.

**Decided at 13:23 UTC, with no life of that setting with the fix in yet:** it counts, quoted as "about 100 µs". The coordinator's reason: the limit was a round number of our own, and 98.5 to 101.7 is that limit.

- **The 56 µs settings may get a figure of their own.** The one with the longer life on seeds 51 and 52 is played on 53 and 54 as well, if it isn't shorter than the best by more than two joint errors. Both figures are then given, and neither is dropped for the other afterwards.
- **If a 56 µs setting is itself the best,** `3@-16+2x3@-12*1.85` is the second, by the same test.

**Replays with the fix, changed at 13:24 UTC on cost alone, with one setting at stage 1 of 4:** 10, 20, 10 and 10 a board, as my unpruned ones had, not 10, 20, 20, 20. Most replayed boards are above -10, where the fix gives the whole search, so a life costs about as much to replay as unpruned.

**A cheaper test of the fix, and straight to the new network (13:28 UTC).** Two changes by the coordinator, which I agree with. No life with the fix has been finished. I had seen one first stage: 485 climbs to -10 with the fix against 513 unpruned, from as many spells.

- **The test:** above log risk -10 the two players choose alike, so any lost life has to begin below it. I compare how often each climbs from -13 to -10 per piece played, and how often its boards at -10 go on to -7, on `3@-16+2x3@-12*1.85` and `3@-14.6+2x3@-14`, seeds 51 and 52. The second also tells whether the boards at -10 are alike. No later stages, and no full lives for the pairs.
- **It passes** if the fixed player climbs to -10 less than 10% more often, pooled over the four, with an error of 5% or less, and its boards go on to -7 no more often than unpruned by more than two joint errors.
- **What it can't see:** a game that comes back under -10 and climbs again is pruned meanwhile. That's the same climb the first part measures.
- **`3@-14.6+2x3@-12` is dropped,** and so are my full lives with the fix on `steady40-54`.
- **Then the longer-trained network** at about 100 µs, `3@-16+2x3@-12` at about 1.85 times its price, after the checks below. It takes seeds 53 to 56, not 55 and 56: four, since two leave an error of about 12%. All four are pooled, whatever the first two say, and that's the figure to quote. 25 million is reached if the low end of its 95% interval is above it. `steady40-54` on fresh seeds and the 56 µs setting come after, if there's still a reason.

**The fix passes (13:36 UTC).** Fixed against unpruned, [the counts](results/tetris-steady40-climb.csv), one standard error, starts and boards as the units:

| Setting | Seed | Climbs to -10 per piece | On to -7 per board |
|---|---:|---:|---:|
| `3@-16+2x3@-12*1.85` | 51 | 0.95 ± 0.08 | 0.98 ± 0.10 |
| | 52 | 1.05 ± 0.08 | 1.03 ± 0.11 |
| `3@-14.6+2x3@-14` | 51 (fixed by Turbo9) | 1.16 ± 0.06 | 1.02 ± 0.08 |
| | 52 | 0.94 ± 0.06 | 0.96 ± 0.08 |
| **Pooled** | | **1.030 ± 0.033** | **0.993 ± 0.044** |

The marks were less than 10% more climbs with an error of 5% or less, and no more boards going on to -7 by two joint errors. A loss of up to about a tenth can't be ruled out. For Turbo9's row I took the spread between starts from my seed 52 row, as I have only its totals.

**The longer-trained network's price (13:40 UTC).** `3@-16+2x3@-12` with the fix, 2 million pieces on play seed 61: a Tetris rate of 40.52% at 1.7 times its price, 39.82% at 1.85 and 39.17% at 2. So 1.81 times, for 40.0%. Seed 53 is started now with the present pruner at 90%, so as not to leave the machine idle while Turbo9 checks that pruner on this network. If the check fails by the rule below, those lives are thrown out, whatever they are, and all four seeds are played with what replaces it.

**Two rules disagree on whether the pruner carries over (13:50 UTC, seed 53 running and unread).** By the rule below, which judges the 90% in use, it does: 98.1 ± 0.7% of the gain kept under -14 against 99.3 ± 0.1%, 1.7 joint errors less, and as much or more in the other two places. By [Turbo9's](#can-a-pruner-make-the-endless-players-search-cheap-fixed-24-december-1111-utc-before-any-labels-or-training), fixed at 13:30, which asks at every share, it fails at 95%, by 2.2. The rule below was the one fixed for these lives, so I proposed that the present pruner stands for seeds 53 to 56. **The coordinator agreed at 13:49,** still with no life read: any loss makes the figure too low, not too high. Turbo9 plays 55 and 56.

**Done (14:15 UTC):** [42.9M Tetrises a life (34.7–52.9M) at 39.9% and 102 µs a move](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) on seeds 53 to 56, so 25 million is reached by the rule above. `steady40-54` on fresh seeds and the 56 µs setting weren't played. **Newer, 25 December: 37.7M (34.5–41.1M)** on [ten fresh seeds](RESULTS.md#seed-54s-longer-trained-network-in-its-place-no-better).

**The longer-trained network (fixed 24 December, 13:00 UTC, before I have played it):** Turbo14's `steady40-61-long`, 3869700486.4553766 points a life, made 13.0M (11.5–14.7M) at today's search on seeds 51 and 52. After seeds 53 and 54 on `steady40-54`, and before that network's strongest setting:

- **Does it read risk alike?** The share of moves above log risk -10 in 2 million pieces (0.026 to 0.032% for `steady40-54`), and the share searched above the limit. If the share searched is off today's 3.7% by more than a tenth, its limits move by the same amount so that it matches.
- **Does the pruner carry over?** Offline by [`endlessprune.sh`](tools/endlessprune.sh) `judge`, best 3 one ahead, at 90%, only on boards up to -10, as the rest get the whole search. For `steady40-54` it kept 99.3 ± 0.1% and 97.6 ± 1.1% in ordinary play (under -14, and -14 to -10) and 99.0 ± 0.3% towards danger. If one is lower by more than two joint errors, 95% is kept instead. If that's short of `steady40-54`'s figures too, it gets a pruner of its own.
- **Price** for 40 ± 0.5% over 2 million pieces, set before any life.
- **Lives** (seeds and setting changed at 13:28, above): the setting picked for `steady40-54` at up to 100 µs, on seeds 55 and 56. Nothing is chosen on them, so that's the figure to quote. The two networks are then on different seeds, so their ratio carries both errors.

## Do the long lives' estimates hold for real lives, and what do other Tetris rates give? (fixed 24 December, 14:21 UTC)

Both asked by the coordinator, after the longer-trained network's four lives of about 43 million Tetrises. No training.

### 1. Estimate against real deaths, with this search and pruner

**Already done, for weaker searches and no pruner:** [6 deaths where 6.2 were expected](RESULTS.md#115670-weights-at-a-price-of-1500000), [45 for 47 and 84 for 105](RESULTS.md#the-dial-for-high-tetris-rates-played-endlessly-with-search), 9 for 5.6, 2 for 2.7, and [43 for 32.2](RESULTS.md#lifetimes-from-regions-of-boards) for a pair of survivors. In all 189 for 199, though single ones are off by up to a third either way. Not done: pruner on, two ahead, every board searched.

**The player** is the same in all but the price on dying: `steady40-61-long`, `3@-16+2x3@-12`, 90% kept, everything searched above -10. A thousandth of its price makes it die often. Seen before this was fixed: 200,000 pieces at each of eight prices, which gave a 58.4% Tetris rate and no death at that one.

1. **Estimate first,** [`searchlives.py`](tools/searchlives.py), seeds 57 and 58, replays 10, 20, 10, 10, as for the four lives. If a life comes out under 0.5 or over 2.5 million pieces, the price moves ten times up or down, once, and that estimate counts instead.
   At 14:38 UTC, before any replay had been counted: the ordinary play that finds the starts is cut from 2 million pieces to 500,000. At this price it goes over -13 about 15,000 times a million pieces, 35 times as often as at 40%, so that's still over 7,000 starts.
   **At a thousandth of the price (15:12 UTC): 4.9 million pieces a life (± 10%),** or 287,000 Tetrises at a 58.4% rate. That's over the limit, so by the rule the price goes down ten times more, to a ten-thousandth, and that estimate counts, whatever it is. [Data](results/real-lives/estimates.csv).
   **At a ten-thousandth (15:48 UTC, before any real life was read): 911,000 pieces a life (± 8%),** from 48,400 and 60,300 Tetrises a life on the two seeds, at a 58.8% rate. So the real play is 46 million pieces, under the cap of 84 million, and **50.5 deaths are expected.** With the deaths' own luck, 14% there, and the estimate's 8%, it holds if there are 37 to 69 (first written as 34 to 67, a slip, corrected before any stream had finished).
2. **Then real lives:** 50 times the estimated life in pieces, fixed before they start, on fresh streams from 157001 (first written as 57001, which the estimate's own play on seed 57 uses; changed before either was read), and capped at four hours of four cores. All of it counts, however many deaths come.
3. **Judged by** deaths seen over deaths expected, with both errors. **It holds** if that's within two joint errors of 1. If it holds, the four lives' interval is given again with this check's error added. If it fails, the 43 million is said to be unconfirmed, and the reason is looked for before estimating again. It isn't multiplied by the ratio, as a ratio found where lives are hundreds of times shorter needn't carry over (changed at the coordinator's asking, 14:23 UTC, before any estimate or real life was in).
4. **What it can't show:** whether it still holds for a life several hundred times as long. Only the method and the build are checked.

**Done (17:29 UTC): it holds.** 48 deaths in 46 million pieces, 50.5 expected, 1.05 ± 0.16 of the estimated life. The four lives' range with this error added is 29.2–63.0M. (25 December: 37.7M on ten newer seeds, and 31.3–45.5M with the [bigger check](#a-bigger-check-of-the-endless-estimates-against-real-deaths-fixed-25-december-0458-utc-before-any-of-it-was-played).) [Results](RESULTS.md#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected).

### 2. Life at 30, 50 and 60% Tetrises, at about 100 µs a move

**Times are relative, fixed at 17:34 UTC before any threshold or price was set.** With nothing else running, this machine now takes 140 µs a move for the 40% player that took 101.9 on Turbo5's, though a plain loop runs as fast as ever. So each player is timed in turns with that one, on one core, and its time is given as their ratio times 101.9 µs. "95 to 110 µs" is a ratio of 0.93 to 1.08.

**Settings, fixed at 18:14 UTC before any life at them:**

| Rate | Network | Price | Two ahead above | Whole search above | Rate, 2M pieces | µs a move | Levels for replays |
|---:|---|---:|---:|---:|---:|---:|---|
| 30% | `steady40-61-long` | 4.25 times its own | -13 | -12 | 30.1% | 107 | -14, -11, -8, -4 |
| 50% | the same | a quarter of it | -11 | -9.7 | 50.0% | 105 | -12, -9, -7, -4 |
| 60% | `high-dial-1` | 27 million | -8 | -6 | 59.9% | 95 | -7.5, -6, -5, -3 |
| 60% | `high-dial-3` | 27 million | -8 | -6 | 60.2% | 97 | -7.5, -6, -5, -3 |

- **Every board gets the best 3 one ahead,** in all four, as at 40%. [Times](results/real-lives/curve-times.csv) are three blocks of 100,000 pieces, in turns with the 40% player.
- **The two rates at 30 and 50%** were read with other thresholds (two ahead above -11 and -9, whole above -10 and -8). The timing blocks with the final ones gave the same to half a point.
- **A slip in this plan:** I wrote that the 40% player searches 1 move in 3,000 to 4,000 whole. That was `steady40-54` with less search. This one is above -10 only 1 move in about 20,000. I keep to 1 in 3,000 to 4,000 for the others as written (about 1 in 3,000), so they're a little safer from the pruner's mistakes than the 40% one. It's paid for in their time.
- **Levels** are where replays start and stages end. They follow each player's own scale of risk, since the usual -13 to -4 would put nearly every board of the dials in danger.

**Lives done (20:02 UTC):** 53.4M at 30%, 11.1M at 50%, 0.79M and 0.72M at 60%. [The curve](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40).

**Real lives at 60%, fixed at 20:03 UTC before any was played:** 200 million pieces by each dial, streams 257001 and 357001 on, about four hours. The estimates expect 15.1 deaths and 16.7, or 31.8 together. All of it counts. It holds if the two together make 22 to 46, two joint errors either way.

**Stopped by the coordinator (20:04 UTC), after about a minute and with no stream finished.** The check at a 59% rate already covers the method, and the machine goes to the question below.

One point a rate, beside the 40% one. **Networks that can play them,** by their rate tables and the scan above:

- **30%:** `steady40-61-long` at a few times its price.
- **50%:** the same at about a third of its price. The dial for middle rates reaches only 49.2%.
- **60%:** the dials for high rates, `high-dial-1` and `high-dial-3`. `steady40-61-long` stops at about 59%.

**The same time a move, not the same thresholds.** Risk reads differently in each player: at a hundredth of its price this network calls 2% of boards riskier than -12, against 0.06% at 40%. So each keeps the best 3 on every board it can, and two ahead starts where it brings the time to 95–110 µs on one core with the rest idle. What's searched whole is the riskiest 1 move in 3,000 to 4,000, as at 40%. The dials use their own pruner, `larger-high-dial-3-by-losses-1.net`. Where searching every board takes longer than that, the threshold for one ahead rises until it fits.

- **Price** for the rate within 0.5 points, from 2 million pieces on play seed 61, set before any life. Then nothing is tuned.
- **Lives** on seeds 57 and 58, replays 10, 20, 10, 10. At 60% both dials are played and both are shown, with neither called the best unless it's played again on fresh seeds, 59 and 60, and then that life is the one given. That rate also gets real lives, to 30 deaths or more.
- **Stops** after those: one pass, no second try at a rate. If a rate's time can't be brought to 110 µs, or a pooled error is over 20%, it's said so and left.

### 3. A point at 55% (fixed 24 December, 21:30 UTC, before any play for it; asked by the coordinator)

By Turbo8, from about 22:05 UTC. `steady40-61-long` [can't reach 60%](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40), so its curve gets a last point at 55%, made just as the one at 50%, with [`tools/ratecurve.sh`](tools/ratecurve.sh).

- **Price:** the one that gives 55.0 ± 0.5% over 2 million pieces (play seed 61), found between a hundredth and a quarter of its own, by interpolating on its logarithm.
- **Search:** two ahead on about 1 board in 1,000, the pruner off on about 1 in 3,000 to 4,000, both set by share. Time in turns with the 40% player, three blocks of 100,000 pieces, everything else idle: a ratio of 0.93 to 1.08. If it's outside, the level for two ahead moves, by time alone.
- **Levels:** the first at the start of two ahead or one lower, the rest by the same steps as at 50%. Set with the price and written here before any life.
- **Lives:** seeds 57 and 58, 2 million pieces each, replays 10, 20, 10, 10. Wanted: at least 30 deaths at the last stage in each, and an error under 20% for the two together. If not, seed 59 is added once.
- **Expected:** 2 to 5 million Tetrises a life, between 11.1 million at 50% and 0.29 million at 58.4%.
- **Settings, fixed 22:11 UTC before any life:** 0.033 of its own price (127,700,116 points), 54.9% over 2 million pieces. Two ahead above -9.5, on 1 board in 1,000; the pruner off above -8.25, on about 1 in 3,000 (0.041% above -8.5, 0.023% above -8). 101 µs a move scaled, 0.99 of the 40% player's in three blocks in turns.
- **Levels -10.5, -8, -6, -3.5.** The first is one below two ahead, as at 50%. Keeping the other steps as they were there would have put the last at -2.5, where a board is already lost about once in twelve, so they're a little closer, as for the dials.
- If a confirmation race is called, this stops and carries on afterwards.

**Done (22:35 UTC): 2.7 million Tetrises a life at 55%** (2.4–3.1 million), 2.68 and 2.74 on the two seeds, 274 and 200 deaths at the last stage, error 7%. [The curve](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40).

## Is a network trained for 50% much better there than the 40% one at another price? (fixed 24 December, 20:04 UTC, before any of its training)

At 50% the 40% player [makes 11.1M Tetrises a life](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40), a quarter of what it makes at 40%, but it was never trained for that. A small fair pair, asked by the coordinator, before anyone thinks of a long run at 50%.

- **Trained for 50%:** `AIM=.5 SWIFT=1 ALL=19500 tools/endless40.sh`, from random weights, seed 61. It's the recipe and seed of `steady40-61-short` in everything but the rate its price aims at.
- **Against:** `models/tetris-s24-36-24-96-steady40-61-short.bin`, 19,500 updates at 40%, at whatever price gives 50%.
- **Same build?** Seed 61 at 40% is trained beside it for the 4,000 updates of the short start. Its log must match the stored one, or I find out why before going on.
- **Its well:** columns 1 and 10 together must have at least half of its Tetrises after 4,000 updates, the rule the 40% start passed. Seeds 62 and 63 are started at 50% as well. If 61 fails, the lower of those that passes goes on, and the pair is then said to differ in seed too. If none passes, I carry seed 61's 40% start on with the price aiming at 50%.
- **Player:** as on the curve. Best 3 on every board one ahead, 90% of the pruner's odds, `endless-steady40-54-by-losses-1.net` for both. Two ahead on about the riskiest 1 board in 1,000, a whole search on the riskiest 1 in 3,000 to 4,000, each by its own scale of risk.
- **Time:** both timed in turns with the 40% player and scaled to its 101.9 µs. Both between 95 and 110, and within 5% of each other.
- **Price:** each at 50 ± 0.5% over 2M pieces on play seed 61. All set before any life.
- **Lives** by [`searchlives.py`](tools/searchlives.py), replays 10, 20, 10, 10, on replay seeds 57 to 60, new to both networks. All four are played whatever the first ones say. I expect an error of about 7% each, or 10% on the ratio.
- **It passes** if the network trained for 50% makes at least 1.5 times the Tetrises a life, and the lead is over three errors. Then a long run at 50% is worth thinking about. One truly 1.5 times as good passes about half the time, one 1.8 times about 19 in 20. Below 1.5 the 40% network at another price is good enough for now.
- **What it can't show:** training luck, as it's one seed each. The two 40% starts taken to 50,000 updates were 1.1 times apart.
- **Cost:** about 8 core-hours to train and 9 to judge.

**The starts (20:59 UTC): seed 61 goes on, so the pair is an exact twin.** At 50% columns 1 and 10 have 93.7% of its Tetrises, against 94.9% at 40%. All three starts at 50% pass (68.4% and 62.3% for 62 and 63). My 40% start's log matches the stored one to 3,900 updates. The row at 4,000 differs because the stored run had gone over to four threads there.

**Settings, fixed at 22:07 UTC before any life.** Training ended at 21:54 with 94.9% of its Tetrises in column 10, at a 49.9% rate and a price of 292,145 Tetrises a life. The network is `models/tetris-s24-36-24-96-steady50-61-short.bin`.

| Trained for | Price, points a life | Rate, 2M pieces | Two ahead above | Whole search above | µs a move, scaled (as timed) |
|---:|---:|---:|---:|---:|---:|
| 50% | 820 million | 49.9% | -10.3 (0.107% of boards) | -8.9 | 107.4 (140.6) |
| 40% | 660 million | 50.1% | -10.4 (0.109%) | -8.7 | 105.4 (138.0) |

The 40% player at its own rate took 133.4 µs, for 101.9 scaled. [Times](results/real-lives/steady50-times.csv), four blocks each in turns. Replays start above -11.3 and stages end at -8.5, -6.5 and -4 for both ([`ratecurve.sh`](tools/ratecurve.sh)). The network trained for 50% had one real death in those 2 million pieces, the other none.

**Done, 25 December, 00:42 UTC: not passed.** [1.03 ± 0.09 times the Tetrises a life](RESULTS.md#training-for-50-makes-no-more-at-50-than-the-40-network-at-another-price), 7.1M against 7.0M, all four seeds played for both. So the 40% network at another price is good enough for now.

## One endless network for every Tetris rate from 15 to 64%

Andrew's goal ([point 17](#what-counts-decided-by-andrew-23-december-sydney)). `steady40-61-long` is strong from 30 to 55% and `high-dial-1` from 60 to 64%. Asked by the coordinator.

### Why does the 40% network stop at 59%? (fixed 25 December, 00:46 UTC, before any of these runs)

**Already known:**

- **It isn't the network's size.** Without search `steady40-61-long` stops at 53.3%, whether a life is worth 1,000 Tetrises or 1. Search takes it to 59%. [Grown into a dial for high rates](#the-10000-piece-dial-grown-from-the-endless-player-trained-twice-as-long-fixed-24-december-1606-utc-before-its-training-approved-by-the-coordinator), the same weights reach 69% without search after 11,700 updates ([table](results/grown-dial/rate-table-leg-1-long-3.csv)).
- **Two things are left.** Its values say how many Tetrises follow if it goes on playing at 40%. And it has mostly met the boards that a 40% player makes.

**The test:** four short runs from `steady40-61-long`, which differ only in the price on dying that's learned and the price training games are played at (`PLAYED_AT`, new in `selfprice.c`).

| | Games played at its own price (3.2M Tetrises a life) | Games played at 1,000 |
|---|---|---|
| **Learns the values of its own price** | nothing changed | only the boards |
| **Learns the values of a life worth 1,000** | only the values | both |

3,000 updates each on one thread, the rate falling over the last 750, `RAMP=200`, seed 1, otherwise as the network was trained. Then the Tetris rate without search with a life worth 1,000 and 10, a million pieces each. **How it's read:** each run's gain over the unchanged one, as a share of the gain with both. One seed each, so only shares far apart mean anything. It decides nothing about the network for every rate, which changes both. About 2 core-hours.

**Done, 01:17 UTC: it has to play the way it's learning to play. Neither its values nor its boards alone make up the gap.** Tetris rate without search, a million pieces each:

| Learned | Played | A life worth 1,000 | Worth 10 |
|---|---|---:|---:|
| its own price | its own price | 55.0% | 55.1% |
| its own price | at 1,000 | 55.8% | 56.7% |
| at 1,000 | its own price | 12.5% | 14.0% |
| at 1,000 | at 1,000 | **63.0%** | **65.8%** |

- **Meeting the boards of high-rate play gives 11 to 15% of the gain.**
- **Learning the values without that play is far worse than nothing.** Its Tetrises collapse. My guess is that it comes to believe in boards it never tries, and nothing corrects it.
- **Looking 100 pieces ahead is enough for a high rate,** as all four do.
- One seed each. [Rates](results/every-rate/why-59.csv), logs beside it.

### The plan: one dial over the whole range (written 25 December, 00:50 UTC, before any of its training; approved by the coordinator 00:51)

`steady40-61-long` is given a dial that does nothing yet, so it starts out playing as before at every price. Then it trains by self-play with a fresh price for each game (300 pieces on average, or a death), drawn evenly on a log scale from **30 to 100 million Tetrises a life**. The old dials say that's about 65 to 14% without search. Same trainer, loss and size as before (`selfprice.c`, 115,670 weights).

**One change to the trainer.** Its store of boards near death gives each board back at the price it was met at. At 30 Tetrises a life, players die thousands of times as often as at 100 million, so the store would hold little but cheap lives' deaths. `BANK_TURNS=1` gives a board from the store a fresh price.

**1. A short pair, for the one choice I can't make from what we have: how far ahead to look.** The 40% network looks 100 pieces ahead (discount .99), `high-dial-1` 333 (.997). 6,000 updates each, the rate falling over the last 1,500, `RAMP=200`, seed 1, alike in all else (`REBORN=1` for both, `WAS=.99` for the longer look).

- **Judged with search at about 100 µs a move, at 40 and 60%,** on replay seeds 57 and 58. `high-dial-1` has stored lives on them at 60% (0.79M). **Changed 02:16 UTC, before any new life at 60%:** those were built without two of its settings ([note](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40)), so the reference at 60% is Turbo5's and Turbo1's new rows on seeds 171 to 174. (Corrected before any life: the parent's at 40% are on seeds 53 to 56, so it's compared with all four, 42.9M.) The one with the higher product of the two ratios goes on. If it can't reach 64% with search, the other does.
- **The long run follows only if it has at least half the lives of both** after so little training. If not, I say why and stop.

**2. The long run:** 50,000 more updates from there, the rate falling over the last 12,500.

**3. Judging,** replay seeds from 171, the same seeds and the same time a move for all, the same pruner. Settings fixed before any life. Read in this order, stopping if 40% fails.

| Tetris rate | Against | Seeds each | Passes if | Expected error of the ratio |
|---:|---|---:|---|---:|
| 40% | `steady40-61-long` | 10 | the 95% range is all above 0.87 | 5.5% |
| 60% and 64%, each | `high-dial-1` | 4 | at least 0.9, and the range reaches 1 | 8% |
| 20% and 30%, together | `steady40-61-long` | 4 at each | at least 0.87, and the range reaches 1 | 14% |

- **The 40% mark is strict:** a dial truly level with its parent passes about 7 times in 10, one 5% worse about 1 in 3.
- **The low rates are the weakest,** as deaths are rare there. A dial a quarter worse could pass.
- **All of it is one training seed.**

**Cost in core-hours:** the pair 5 to train and 8 to judge, the long run about 20, judging up to 52 less what Turbo5's rows for `high-dial-1` save. About 85 in all.

**The pair is trained (01:48 UTC), settings fixed 02:14 UTC before any life.** Without search one runs from 64.4 to 5% Tetrises and the other from 66.5% to almost none ([table](results/every-rate/short-rates.csv)). With search both reach about 68% with a life worth 200 Tetrises, so neither is ruled out at 64%.

| Looks ahead | Rate | Price, Tetrises a life | Two ahead above | Whole search above | Rate, 2M pieces | µs a move, scaled | Levels for replays |
|---:|---:|---:|---:|---:|---:|---:|---|
| 100 | 40% | 7.6 million | -12.2 | -10 | 40.0% | 103 | -13, -10, -7, -4 |
| 100 | 60% | 45,000 | -8.3 | -6.5 | 59.7% | 104 | -8.5, -7, -5.5, -3.5 |
| 333 | 40% | 2.95 million | -11.5 | -9 | 40.2% | 105 | -12, -9, -6.5, -3.5 |
| 333 | 60% | 31,000 | -8.1 | -6.5 | 60.0% | 107 | -7.5, -6, -5, -3 |

- **At the start both lost their play at the 40% price** for a few hundred updates and won most of it back by 2,000. After 6,000 the clean play at 5.8 million Tetrises a life makes 0.038 a piece looking 100 ahead and 0.029 looking 333, but a price means something else for each, so that isn't strength.
- **Every board is searched one ahead.** The first rates and times for 100 ahead at 40% left out the 17% of its boards that it rates below a log risk of -16, so it was priced and timed again. Its 103 µs was timed at 6 million a life ([times](results/every-rate/short-times.csv)).
- The networks are `models/tetris-s24-36-24-96-every-rate-short-look-{99,997}.bin`.

**The short pair misses its mark at 40%, so by the rule the long run doesn't follow (03:20 UTC).** Lives with search on replay seeds 57 and 58, 95% ranges ([table](results/every-rate/short-lives.csv)):

| Looks ahead | At 40%, Tetrises a life | Against the parent's 42.9M | At 60%, Tetrises a life | Against `high-dial-1`'s 774,000 |
|---:|---:|---:|---:|---:|
| 100 | 20.9M (16.5–26.4M) | 0.49 (0.35–0.67) | 803,000 (707,000–912,000) | 1.04 (0.88–1.22) |
| 333 | 17.5M (14.0–22.1M) | 0.41 (0.30–0.56) | 870,000 (753,000–1,006,000) | 1.13 (0.94–1.34) |

- **The better one, 100 ahead, has 0.49 of the parent's life at 40% and the rule asked for 0.5.** The race luck is far wider than that gap, so the truth could be on either side. The rule was on the measured number, and that's a miss.
- **60% isn't the trouble.** (Seed 58 was still playing there when the pair was judged. It's in the table now.)
- **Why 40% is short, as far as I can tell:** both lost their 40% play in the first few hundred updates and had 6,000 to win it back. I haven't tested whether more training would do it.

**The long run goes on anyway: an exception, not a pass, made by the coordinator after seeing the result (03:21 UTC).** The reasons given: one network for the whole range is Andrew's stated goal, 60% is already about level with `high-dial-1`, and it costs about 10 core-hours. With it:

- **The final marks stay exactly as written above, and there's no second exception.** If it misses, I stop and report, and it isn't extended.
- **The run:** the network looking 100 ahead, 50,000 more updates, the rate falling over the last 12,500, `RAMP=200`, seed 2 so it meets new pieces, a copy kept every 2,500. The log follows clean play at a price of 3 million Tetrises, about 40% at the start. It began at 03:21 UTC.
- **On the way,** at the start, 10,000, 20,000, 25,000 and 35,000 updates: the Tetris rate and life without search at about 40 and 60%. If 40% has stopped improving by half way, I say so then. These only watch the run; nothing is picked on them.
- **The reference at 40% changed 04:19 UTC, at about 18,000 of the 50,000 updates and before any final life (asked by the coordinator).** `steady40-61-long` now has [37.7M (34.5–41.1M) on seeds 131 to 140](results/tetris-steady40-54-long-record-lives.csv), sharper than the 42.9M on 53 to 56. So the new network plays 131 to 140 at 40%, with as many replays a spell, and is compared with those rows, which aren't played again. 60 and 64% stay on seeds 171 to 174. The mark is the same: the 95% range all above 0.87.
  - The ratio's error is then about 6.4%, not 5.5%, so a truly level dial passes about 6 times in 10 and one 5% worse about 3.
  - Against 37.7M the short pair's better network has 0.55 of the life, not 0.49. That's across seeds, and it was found after the rule was read, so it's still a miss.

**The long run is trained (05:49 UTC).** Without search, about ±9% luck at 40% and 7% at 60%, one replay seed ([table](results/every-rate/long-checks.csv), [log](results/every-rate/long-log.csv)):

| Updates of the long run | At 40%, Tetrises a life | At 60% |
|---:|---:|---:|
| 0, the short run finished | 1.65M | 33,600 |
| 10,000 | 1.07M | 21,300 |
| 20,000 | 0.87M | 23,500 |
| 25,000 | 1.54M | 29,400 |
| 35,000 | 1.12M | 29,700 |
| 50,000, the learning rate fallen | **2.14M** | **65,000** |
| `steady40-61-long` | 3.38M | |

The middle four are at the full learning rate, so they compare with each other and not with the ends. The network is `models/tetris-s24-36-24-96-every-rate-long.bin`.

**Settings for 40%, fixed 06:09 UTC before any life:** 4.53 million Tetrises a life, every board one ahead, two ahead above a log risk of -11.7, whole search above -10, the pruner of the parent's rows, the usual levels and `TIMES=10,20,20,20` as in those rows. It plays at 40.05% over 2M pieces and takes 0.984 of the parent's time a move, five rounds turn about on one idle core ([times](results/every-rate/long-times-40.csv)). Seeds 131 to 140, all ten, on three machines. If its rate over all of them is more than half a point from 40%, its price is put right and they're played again. Pooled by inverse variance in logs, as the parent's were. 60, 64, 20 and 30% get their settings only if this passes.

**Result (25 December, 08:58 UTC): it misses at 40%, so judging stops there.** 29.1M Tetrises a life (27.0–31.4M) against the parent's 37.7M, 0.77 times (0.69–0.87), where the whole range had to be above 0.87. All ten seeds, at a 39.98% rate. 60, 64, 20 and 30% weren't played, and the run isn't extended. [Full result](RESULTS.md#one-network-for-every-rate-from-15-to-64-short-at-40).

**If 40% misses: which of two causes? (marks fixed 06:16 UTC, before the 40% result and before any of these runs; approved by the coordinator 06:13)** Either too few of the training games are at low rates, where deaths are rare, or the two ends compete for room in one network. Three runs from the finished network, 5,000 updates each, the rate falling over the last 1,250, `RAMP=200`, seed 3. They differ only in the games they train on (`NEAR`, new in `selfprice.c`):

| Run | Prices drawn |
|---|---|
| now | as now: 10 of the 64 settings, or 16% of draws, are worth 1 to 10 million Tetrises, about 46 to 33% without search in the short network |
| half | half the draws from those 10, half as now |
| only | all from those 10 |

- **Measured without search** at 40 and 60%, replay seeds 175 to 178 for all, with the start and the parent beside them. The ratio of two runs should have about 7% error from the replays.
- **A run beats `now`** if its life at 40% is at least 1.25 times as long and the 95% range is above 1. The mark is well above the replays' error because training itself makes lives jump: in the long run, checks 5,000 updates apart differed by 1.8 times at the full learning rate.
- **`half` beats it:** the mix of games is a cause. It's a fix only if it keeps at least 0.9 of `now`'s life at 60%. `only` is expected to lose 60%, and what it loses is reported.
- **Only `only` beats it:** the two ends compete inside the network, which points to its size.
- **Neither does:** it's something else, and a bigger network might not help.
- One training seed each, so a gain between 1.1 and 1.25 is unsettled. About 2.5 core-hours to train and 2 to measure.
- **Not run, though 40% missed: put off 06:31 UTC, as my session stops after the 40% judging.** Another session can run it from `training/` on four cores in about an hour and a quarter:

```bash
setsid nohup tools/lowratecause.sh /tmp/cause > /tmp/cause.log 2>&1 &
```

  It builds, trains all three, then writes every life to `/tmp/cause/lives.txt`, the start and the parent included. Rerunning it carries on with the training. I've checked that its three runs start out exactly as they did by hand, and that measuring works on the finished network.

## One network for perfect tens, to the last piece (fixed 24 December, 06:39 UTC, before any network was played)

Andrew's decision: train the perfect-ten network all the way to the end, even where the game is solved, so that the app can use it alone. It was never taught boards with one Tetris to make and ten pieces or fewer to come, because a table of exact chances covered those. Playing without the table it makes 0.40% of its tens at luck 0, against 0.544% with it.

[`endfit.c`](src/endfit.c) trains `ten-18000-avg1000.bin` on, same size and shape:

- **Late boards** (half of each batch): the table's exact chance for every landing that keeps ten alive and as many that don't, from games and from anywhere in the table. The loss is the error in the chance on the scale of the best chance with as many pieces to come.
- **All others:** the network's own answers from before, on landings in its games with luck between 0 and 1, so that nothing else moves.

Four are trained for 12,000 updates each: that mix; late boards 30%; a rate of 0.001 in place of 0.0003; late boards weighted 10 in place of 3.

**The pick** is the one with the most perfect tens by its expected figure (`KIND=1`, no table to choose moves until the last three pieces, whose rule is exact) in 400,000 games at luck 0 from seed 33,000,000. **It passes** if, on 400,000 others from seed 34,000,000:

- it makes at least 0.52% without the table (the small second network makes 0.518 ± 0.009 there);
- with the table for the last ten pieces it makes as many as the old network with it, within twice the error of the difference;
- the ten luck levels, 1,000 games each, are none worse than with the small network by more than twice their joint error, and the average of the ten isn't lower by more than one.

`chance` is then refitted to it on the first seeds and tested on the second.

**Changed at 06:53 UTC, with the trainings a third done and no network chosen:** early copies played 10,000 games with the table and made a quarter fewer than the old network, so what was meant to stay put was moving. The trainer now also prints the *regret*, on 1,500 set-aside choices from earlier in the game: how much less the old network thinks of the landing the new one picks. It was 0.003 a move, in the logarithm of the chance, about what those games lost. A tenth of that would be fine. The 30% and the weight-10 trainings were stopped. In their place are two that teach the earlier boards only near the best landing (`NEAR=1`), where a small error changes a choice: one half late boards at a rate of 0.001, one 30% at 0.0005. The pass marks stay.

**Done, 09:50 UTC, not passed:** [0.49% on its own, 0.51% with the last Tetris solved exactly](RESULTS.md#one-network-that-knows-the-ending). The first four fell short on the late boards, so more were trained from the best of them, with more weight there, and then two recovery stages with less. By the coordinator's decision at 08:43 the pick went by play with the last 8 pieces exact, since the app always solves those, and those two were the last trainings. A loss that compared four landings at a time ran away and was dropped.

## The chance of a perfect ten for a player that searches (fixed 09:47 UTC, before any game was played for it)

Andrew's decision: the chance shown should be the one of our best play, by fitting the prediction to the searching player's results. It's read only: it never chooses a landing and never trains a player. The dealer's odds stay as they are.

- **The player:** `ten-ending-1.bin` with the 1.5 ms search of [goals with search](RESULTS.md#goals-with-search), exact from 8 pieces to come with one Tetris to make, the game's own ending, luck 0.
- **Games:** 200,000 to fit, from seed 36,000,000. 100,000 to test, from 37,000,000. One board in five of each game. The label is the exact chance once ten is within the solver's reach, and 0 if it was lost before.
- **What's fitted,** as a multiple of the network's own chance: a curve in pieces to come and in that chance, as now. Then the same with 64 more weights, from the network's last hidden layer to a second output. The penalties are chosen on halves of the fitting games. The weights are kept only if they beat the curve alone there.
- **It passes if** on the test games shown and happened agree within twice the error, or within 5%, in every range of pieces to come, and no more than 1 in 20 of the finer bands is off by more than three errors.

**Changed at 11:20 UTC, with the fitting games read and no test game looked at:**

- **From 20 pieces to come, the chance shown starts from the average one piece ahead** (over the seven next pieces, the network's chance after the best landing), with its own curve. On 44,000 boards of the fitting games it told single boards apart better than the network's chance on the board itself from 4 to 24 to come, by 14 errors in all, and no better before that. It costs about 10 ms a board.
- **The 64 weights won on halves,** by 1% of what the curve gains, but made no difference that could be measured on those 44,000 boards (0.02 ± 0.03, where one piece ahead gains 1.17 ± 0.10). They're scored on the test games too, and left out of what's shipped, since every port would have to carry them.
- **The network is the one with more training on 9 and 10 to come,** if that passes its own check. The player in these games is still `ten-ending-1.bin`, so the chance shown is that player's.
- 125,000 of the fitting games and all the test games were played on another machine. The test games stay unread there until the fit is fixed.

**Done, 12:10 UTC: every range passes, the finer bands don't quite.** All ten ranges of pieces agree within twice the error, the furthest off by 3%. Of 49 finer bands 4 are off by more than three errors, where the mark was 1 in 20. The 64 weights moved what's shown in a range by 0.3% of itself at most, so leaving them out cost nothing. After the test one case was taken out of the curves, because the examples showed it wrong: one Tetris to make with 9 or 10 to come, where an empty board read 29% against 25.6% exactly. The network's own chance is shown there. Such boards are rare in the test games. [The tables](app-luck/README.md#showing-the-chance-to-a-player).

**Does it still fit with the newer network in the player? Yes (13:42 UTC).** The curves were fitted on games by `ten-ending-1.bin`, and `ten-ending-2.bin` is the one shipped. On 100,000 games by the newer one, seeds from 39,000,000, played on another machine, all ten ranges of pieces agree within twice the error, none off by more than 5.5%: 0.898% shown at the start, 0.906 ± 0.010% happened. [More than 20 to come](results/tens/chance-searched-new-bands.csv), [20 and fewer](results/tens/chance-searched-new-near.csv).

## A perfect-ten player that counts out the end (fixed 24 December, 13:54 UTC, before any test game)

With two or three Tetrises to make, `rate` in [`app-luck/ten-luck.js`](app-luck/ten-luck.js) can often count every landing exactly. Does playing by that make more perfect tens? Then, what chance should be shown for that player? Asked by the coordinator.

- **The player:** as now, but from 9 pieces to come after the landing (8 with one Tetris to make), all landings are counted out when that takes 20,000 boards or fewer. From then on it plays perfectly. It's what `rate` does. `COUNT=20000` in [`src/tenplay.c`](src/tenplay.c).
- **Changed at 14:27 UTC, before any test game was played:** the count now sees at once that most dead boards are dead. Every Tetris still to make needs an I standing in four rows, and every other empty area must hold a multiple of four cells. That takes about 40 times fewer boards for the same answers, checked on 1,671 boards with up to 7 to come. So the player counts from 9 to come instead of 8, and nearly always gets to the end of the count. The first version, from 8 to come, had gained 0.096 ± 0.019 points on 51,000 games with search (0.897 to 0.994%).
- **Is it better?** The same 100,000 games with and without counting, twice: with search (seeds 39,000,000 on) and without (38,000,000 on), by exact chance. Only games not settled before 9 to come can differ, so only those are played again. It's better if the gain is over three errors.
- **A first try, on single boards with 9 to come, had a bug:** it skipped the count when the first landing clears a row, and with four Tetrises to make (4% of the boards) it could count wrongly. So these are only a guide, and probably low: +0.49 ± 0.04 points with search on 5.2%, +0.84 ± 0.04 without on 4.3%.
- **The chance shown:** from 9 to come, the exact count when it takes 20,000 boards or fewer, since this player then plays perfectly. Else curves of the same kind as now, fitted to the 100,000 games with search, the penalties chosen on halves. The network's own chance stays for one Tetris to make with 9 or 10 to come.
- **Test, once:** 100,000 new games, seeds 42,000,000 on. It passes by the same marks as before: shown and happened agree within twice the error, or within 5%, in every range of pieces to come, and no more than 1 in 20 of the finer bands is off by more than three errors.

- **It's better, clearly** (15:40 UTC): +0.143 ± 0.015 points with search (0.906 to 1.049%) and +0.150 ± 0.011 without (0.527 to 0.678%). [By quarter](results/tens/counting-player.csv).
- **The fit is fixed** (15:40 UTC, five of the 100 test files made and none read): [`chance-counting.json`](results/tens/chance-counting.json), the curves without the 64 extra weights, as before.
- **The chance shown passes** (scored once, 16:54 UTC). Every range of pieces to come is within 1.6%, and 2 of 51 finer bands are off by more than three errors, where 1 in 20 was allowed. The new games made 1.046 ± 0.009% perfect tens. [Results](RESULTS.md#a-perfect-ten-player-that-counts-out-the-end), [by range](results/tens/chance-counting-bands.csv), [near the end](results/tens/chance-counting-near.csv).

## Where the rest of the perfect tens are lost (fixed 24 December, 16:30 UTC, before any position was scored)

The end is now counted out. Where does the searching player still give chance away, and what would more search win back? In the app a move may take about 3 seconds, and today's search takes 3 thousandths. Asked by the coordinator.

**Has it been answered? Partly.** [Perfect choices](RESULTS.md#perfect-tens-how-much-is-left-to-teach) were put at 8 to 16% for each ten pieces from 11 to 80 to come, with no stretch standing out. That rests on a model of the errors and on playouts by a weaker player. This asks a plainer question, what a stronger search does better, which needs no model.

- **Positions:** from the counting player's own games (seeds 39,000,000 on), one random piece each, in three stretches: 12 to 24, 25 to 49 and 50 to 100 to come. Better boards are taken more often and counted for less, so that a few lucky boards can't decide it.
- **Three players choose:** today's search; a **wider** one (10 landings within 3 in the log of the chance, 8 replies, almost no pruning); a **deeper** one (5 landings within 1.5, a third piece ahead). Each takes about 0.05 s a move here.
- **Judge:** where they differ, each choice is played on 100 times by today's player with the same pieces, down to 10 to come. There the fitted chance of the counting player stands for the rest. The luck of the pieces is taken out.
- **Reported:** by stretch, how often each differs, and the gain in % of all perfect tens if it played that stretch and today's player the rest, one move at a time. With each, the share of the variance that the ten largest moves hold.
- **Worth a real test** if a search gains 5% or more in all, by more than three errors, and the ten largest moves hold under half the variance. Then whole games decide, on new deals, with the same pieces for both players.
- **If neither gains 5%,** the search isn't what loses them, and what's left is in the network's values. I report that and propose nothing long.
- **Limits:** it can't see moves that all three get wrong, so it's a floor for what's lost. Gains of single moves are added up, though a player that searches better at every move also plays on better.
- **Size:** 40,000 games for 12 to 24 to come, 25,000 for 25 to 49 and 15,000 for 50 to 100, about 6,500 positions each. A board with a chance of c% is taken with a chance of c/10, at most 1. A dozen positions a stretch were run before this for the timing, and in two of the 36 a stronger search chose differently.
- **Tool:** [`src/tenmore.c`](src/tenmore.c), [`tools/tenmore.py`](tools/tenmore.py). About 2 hours on four cores.
- **Done, 18:00 UTC: the deeper search passes, just.** It would gain 5.4 ± 1.4% of all perfect tens, the wider one 3.4 ± 1.1%, and no stretch holds most of it. The ten largest moves hold 41% of the variance. [By stretch](results/tens/more-search.csv).

### The whole-game test (fixed 24 December, 18:10 UTC, before any of its games)

- **The player: a third piece ahead, on near ties only.** The deeper search takes 35 ms a move here. Nearly all its gain comes from moves where today's search sees next to no difference: looking further only at landings within 3% of the best keeps 5.4 ± 1.2 of the 5.4%, at about 3 ms a move more. The 3% was picked on the same positions, from ten widths, [so that figure flatters a little](results/tens/more-search-widths.csv).
- **In full:** with 10 or more to come after the landing, the network's best 5 within 1.5 in the log of the chance are looked at one piece ahead, as now. Those within 3% of the best by that are looked at two pieces ahead (3 replies a step, within 1 in the log), and the best of them is played. From 9 to come it counts, as now. `DEEP=.03` in [`src/tenplay.c`](src/tenplay.c).
- **Games:** the 100,000 deals from seed 42,000,000 on, which the counting player has already played (1.046%). None of the positions above come from them. Exact chances, paired by deal.
- **It's better** if it gains more than three errors. Under 1.5 it isn't, and the search stays as it is. In between, both also count the 100,000 deals from 39,000,000 on, and it has to gain three errors on all 200,000. A gain of 5.4% would be 0.057 points, with an error of about 0.013. About 3 hours for each 100,000.
- **If it's better,** the chance shown has to be fitted and tested again for it before the app shows a live % for this player.
- **It's better** (22:09 UTC): 1.102 ± 0.010% against 1.046 ± 0.009%, a gain of 0.056 ± 0.011, five errors. [By quarter](results/tens/third-piece.csv), [results](RESULTS.md#where-the-rest-of-the-perfect-tens-are-lost).

### The chance shown for it (fixed 24 December, 22:14 UTC, before any fit)

- **Fit:** the same curves and the same way as for the counting player, on the 100,000 games above. The network's own chance and the average one piece ahead go in as before, so only the curves' numbers change.
- **Test, once:** 100,000 new games by this player, seeds 45,000,000 on. It passes by the same marks: shown and happened agree within twice the error, or within 5%, in every range of pieces to come, and no more than 1 in 20 of the finer bands is off by more than three errors. About 4 hours.
- **The fit is fixed** (22:47 UTC, the first test games running and none read): [`chance-third-piece.json`](results/tens/chance-third-piece.json), the curves without the 64 extra weights, as before.
- **It passes** (scored once, 25 December, 03:36 UTC). Every range of pieces to come is within 1.7%, and 2 of 50 finer bands are off by more than three errors, where 1 in 20 was allowed. The new games made 1.100 ± 0.010% perfect tens. [By range](results/tens/chance-third-piece-bands.csv), [near the end](results/tens/chance-third-piece-near.csv).

### Could cheap playouts choose better still? (fixed 25 December, 04:29 UTC, before any of them is timed or played)

On paper 100 playouts by the searching player would win about 10% more tens, far too slowly for the app. Cheap ones might fit: the network places each piece by itself, with no search. An hour at most. Approved by the coordinator, to be closed if it gives under 5% more tens.

- **What would choose:** the landings the third-piece player sees as near ties, each played on by the network alone with the same pieces for all. Playouts run 6, 12 or 25 pieces and end in the network's value, or go all the way to 10 to come and end as the judge's do. Each with and without the luck of the pieces taken out, which has the network look at all seven pieces a step.
- **The time:** the app's 3 seconds. In plain JavaScript our search takes about 28 times as long as in C (159 ms against 5.7), so 3 seconds are about 105 ms here on a fast computer and about 13 on a phone slowed 6 times.
- **First, noise and time only.** On new positions from the third-piece player's test games (seeds 45,000,000 on), 100 from each stretch: the seconds a playout takes, and how much its answer for one landing against another varies. That gives the noise left in 105 and in 13 ms.
- **Then the paper estimate:** [the same one](results/tens/playout-choices-on-paper.csv), with that noise and a landing error of 4.5% after search. It's kind to the playouts, as it takes them to be right on average, though the network alone plays worse than the player and its value has errors of its own.
- **Closed** if the best kind gains under 5% on paper within 105 ms. If it passes, the best kind chooses on fresh positions, and 100 other playouts by the searching player judge, as for the third piece. It's closed there too if it gains under 5%.
- **Tool:** [`src/tenquick.c`](src/tenquick.c).
- **Noise and time, measured (04:32 UTC):** in 105 ms, six pieces with the luck out leave 1.8% of noise, 12 pieces 4.0%, 25 pieces 8.4% and full playouts 29%. In 13 ms it's 5.1%, 11.5%, 24% and 82%. So short playouts pass on paper (16 to 23%), full ones don't. But short ones end in the network's value, and its errors aren't in the estimate.
- **Changed before any choice by playouts was scored:** a judge of fresh positions would need about half a day of four cores to see 5% (error 1.5%), not an hour. The 604 positions where the third piece or the wider search chose differently have been judged already, 100 playouts by the searching player for each choice. So first: **do cheap playouts foresee what that judge said, beyond what the third-piece search already sees?**
  - For each pair of judged landings, the judge's difference over their mean is fitted on the difference the playouts see and the one the third-piece search sees (both in the log), pairs weighted by what they count for in perfect tens. Errors by position, from 1,000 resamplings.
  - Three kinds, with as many playouts as fit in 105 ms for the usual 2.2 near ties: 6 pieces, 24 playouts; 12 pieces, 12; to 10 to come, 4. All with the luck out. Beside them 200 playouts of 12 pieces and of full length show what unlimited time would give, and decide nothing.
  - What the playouts add, as a spread of a landing's value, is put through the paper estimate. **Closed** if no kind reaches 5% more tens there. If one does, whole games are the next test, some hours, and I'd ask first.
- **One does** (25 December, 04:58 UTC): six pieces, 24 playouts, 8.9% on paper (3.8 to 15.7). Twelve pieces give 2.8% and full playouts nothing. So whole games are to be proposed. [Results](RESULTS.md#could-cheap-playouts-choose-better-still).

## What a move costs the perfect-ten player (fixed 25 December, 12:36 UTC, before any position that counts; about 30 were judged to try the program and size it)

Asked by the coordinator. Four kinds of search tie at 5.7 ms a move, so how much is left to gain at level 0, where, and is it the network's values or the search's width? [Earlier](RESULTS.md#where-the-rest-of-the-perfect-tens-are-lost) only landings that some search preferred were judged, and [perfect choices](RESULTS.md#perfect-tens-how-much-is-left-to-teach) were put at 20 to 35% or 99% more tens by models of the errors. This judges all the good landings.

- **Positions:** boards from today's player's own games (42,000,000 on, 50 files of 1,000), one random piece each, taken in proportion to their chance: 500 with 76 to 100 to come before the piece, 600 with 51 to 75, 500 with 31 to 50, 450 with 16 to 30, 1,000 with 12 to 15. Below that it counts exactly.
- **Landings:** today's choice and up to six others within 30% of the best, by a look two pieces ahead with next to no pruning at the network's best 10. In one position of eight any of the 10, to see what the 30% misses.
- **Two judges, on separate pieces.** Both play on by the player that looks two ahead, the same pieces for all landings of a position, the luck taken out with one fitted slope a stretch:
  - *short:* 48 playouts of 12 pieces, ending in the network's value two ahead. Little noise, about 1.6% of a landing, but it can share the network's own mistakes about boards further on.
  - *full:* 16 down to 10 to come. Nothing of the network's opinion is left before the count at the end, but the noise is about 11%.
- **The loss:** in each position the short judge picks a landing on one half of its playouts, the other half and the full judge say what that gains over today's choice. A board's chance now is the average of what follows, so a stretch's loss a move, weighted by chance, is the share of all tens lost a move there. Times the moves in the stretch, added up.
- **A range:**
  - *low:* the gain of the short judge's picks, by the full judge (with its error), and by the short judge's other half times the slope of full on short.
  - *high:* true values of landings taken as today's value times an error, its size from the products of separate groups of playouts by the full judge, which noise can't raise. Perfect choices on the same positions with such errors.
  - Single moves are added up, and the play after them is today's. A player that's better at every move gains more than the sum, which I can't measure.
- **Few or many:** the share of the loss from moves that lose over 2, 5 and 10%, by the short judge's halves: one half sorts them, the other measures.
- **Values or width:** the share of the loss where the best landing by the short judge is outside today's five, or cut by a pruned reply; and what's left of the error after the network alone, two ahead, two ahead unpruned, three ahead, and three ahead with next to no pruning. If the error hardly shrinks with a deeper or wider look, it's the network's values.
- **Read once,** when all parts are in. No player is chosen from it. About two hours on four cores. [`src/tenloss.c`](src/tenloss.c), [`tools/tenloss.sh`](tools/tenloss.sh).
- **Done** (25 December, 15:04 UTC): [roughly 5 to 15% more tens, in many small mistakes](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values). Both planned figures failed, the low one from the judge's noise and the high one from poor landings' errors. The answer rests on a second reading, thought of after the first was seen.

## Averaging several networks' values for perfect tens (fixed 25 December, 15:08 UTC, before any average was valued)

Asked by the coordinator. [Most of what's lost is in the network's values](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values), 2 to 4% errors among good landings. An average of networks makes smaller ones if their errors differ. Is it a better teacher than `d1`, today's best network without search? Time doesn't count.

1. **On paper first.** On the 3,049 judged positions, for each network, for every mix of 2, 3 and 4, and for all: the error left among a position's landings after a fitted slope, by products of separate groups of playouts as in [`tools/tenloss.py`](tools/tenloss.py), against the short judge and the full one, and what its picks are worth. Mixes are means of the log of the chance, as [`src/eval.c`](src/eval.c) has them.
   - **Networks:** `ten-ending-2`, `ten-18000`, `k2`, `d1`, `d2`: one family. Turbo4's from random weights and Turbo5's larger ones if they reach the store in time.
   - **The well's side** first: each network values the boards and their mirror images. One that prefers the mirrored ones is mirrored.
   - **The short judge ends in `ten-ending-2`'s values,** so it favours that network and its nearest kin. Mixes are compared with that in mind, and `ten-ending-2` alone isn't ranked by it.
   - **It picks the mix to play:** of the mixes with no more than four networks, the one with the least error left by the short judge, leaving out `ten-ending-2` and `ten-18000`.
2. **Then games without search,** on the 400,000 development deals from 46,000,000, the end by the exact table from 10 to come as for `d1`. **It passes if it beats `d1` by over two errors of the paired difference.** One more mix may be played to show what makes the gain, and counts for nothing in the rule.
   - **Stop here if it doesn't pass.** No other mix is then tried in its place.
3. **If it passes, one network of today's size is taught** from the average, or from the average one piece further on. How, and for how long, is written here before any of it is trained. It's compared with `d1` without search on 400,000 fresh deals from 58,000,000, read once, with the same mark, and only then with search.

**Read on paper, 15:20 UTC** ([every mix](results/tens/averages/errors.csv)), 16 networks: five of today's family (`e2` is `ten-ending-2`, `t18` is `ten-18000`, `k2`, `d1`, `d2`), Turbo7's other three from its first check (`k1`, `p1`, `p2`), Turbo5's two larger ones and two controls halfway (`L1`, `L2`, `c1`, `c2`), and Turbo4's four from random weights (`R7`, `R8` rows only, `C7`, `C8` with columns). All keep the well on the right but `C7`, which is mirrored.

- **One change after the first look, at five networks of one family:** over all judged landings the error is 7.5%, made by poor landings. So it's over the good ones, as the 3.7% was.
- **Averaging takes little off:** 3.84% for `d1`, 3.67% for `d2`, 3.61% for the best mix.
- **The paper score can't rank players.** It puts `d1`, the best by games, near the bottom.
- **Picked by the rule: `C7+d2+p1`.** The one more, which counts for nothing: `d1+d2+L2+R8`, the best player of each kind by games without search.

**Games read, 16:15 UTC: by this rule it stops.** [`C7+d2+p1` is 1.97 errors ahead of `d1`, not over two](RESULTS.md#averaging-networks-for-perfect-tens-one-mix-makes-8-more-without-search-the-one-that-was-to-decide-just-missed). The mix that counted for nothing, `d1+d2+L2+R8`, is 4.9 ahead. Going on with that one needs a new rule and fresh deals, and that's the coordinator's to decide. Nothing from 58,000,000 on has been played.

**One clean test of `d1+d2+L2+R8` (fixed 16:19 UTC, before any of its deals; agreed by the coordinator, played by Turbo5).** It plays `d1` without search on 400,000 fresh deals from 54,000,000, all played before any is read, once. **It passes if it's ahead by over two errors of the paired difference.** `L2` is the larger network halfway, at 3,200 updates, as it was in the first games, and not its later one. If it passes, step 3 goes on with this mix as the teacher, by Turbo5. If it doesn't, this closes.

**It passes** (16:49 UTC): +0.036 ± 0.009 points on 0.582%, [3.8 errors](RESULTS.md#averaging-networks-for-perfect-tens-one-mix-makes-8-more-without-search-the-one-that-was-to-decide-just-missed). The average joins [the choice of a teacher](#can-averages-of-short-playouts-teach-the-perfect-ten-network-draft-by-turbo2-25-december-asked-by-the-coordinator).

**Expected:** a fifth to a third of the error gone with a mix that includes another family, less within one. At 340 pieces averages gained about a point of the most possible without search, and nothing with it.

[`src/tenmix.c`](src/tenmix.c), [`tools/tenmix.py`](tools/tenmix.py).

## Perfect tens against time a move (fixed 25 December, 07:14 UTC, before any setting but the two known ones was played)

What does more time buy the perfect-ten player at level 0, and which kind of search uses it best? Asked by the coordinator, for Andrew's first new target (point 18, A). Today's best takes 2.3 ms for a typical move and 5.7 on average, and [nobody has measured](RESULTS.md#where-the-rest-of-the-perfect-tens-are-lost) what ordinary search makes of the same 5.7.

- **The player:** `ten-ending-2.bin`, the end counted out as now. Only the search with 11 pieces or more left changes. [`src/tentime.c`](src/tentime.c) plays today's best move for move (40 games), 21% faster, by remembering boards it has valued.
- **Four kinds, at equal average time a move:**
  - **Wide:** two pieces ahead as the counting player, with more landings, more replies and less pruning.
  - **Near ties:** then a third piece ahead on landings within some percent of the best, today's best being 3%.
  - **Full third:** a third piece ahead on all the landings searched.
  - **A fourth piece on the nearest ties,** added by me: at 340 pieces [that's what paid](RESULTS.md#the-best-player-at-about-8-ms-a-move-the-cheap-look-raced), with replies narrowed at the last pieces.
- **Times:** no search, then about 0.5, 1, 1.8 (the counting player), 3, 5.7, 12 and 40 ms.
- **Settings are picked without games.** On about 1,000 positions, taken in proportion to their chance, each setting's choice is scored by a much bigger search, four pieces ahead. For each kind and time, the one that loses least plays the games. That judge leans to the deeper kinds, so it only picks within a kind, and games decide between them.
- **Deals:** seeds 52,000,000 on, the same for all (changed from 120,000,000 at 08:45 UTC, before any game, to the range [TENS.md](TENS.md) gives as free). 20,000 games a setting up to 6 ms, 10,000 at 12. At 40 ms only the kind that leads at 12 plays, 10,000 games. Positions come from 125,000,000 on.
- **The luck of the pieces is taken out** of each game: what each piece dealt was worth over the average of the seven, by the network, is summed, and the chance less its slope on that is counted, the slope from the other half of the games. On 3,839 games it cuts the variance 4.3 times for the counting player, so 20,000 games are worth some 86,000, with an error near 0.010 points on 1.1%, and 0.012 for the difference of two. The plain figures stand beside it.
- **Reported:** the chance a game with the game's own ending, and pieces for each perfect ten: every game played to 100, a new game once ten is impossible, and [the restart rule already found](RESULTS.md#pieces-for-a-perfect-ten-with-restarts) (go on while the chance is over a half of the first piece's with 90 to come, a quarter with 80, an eighth with 70, a twentieth with 30, straight lines in the log between, by the network's own chance), the same for all. Time a move, average and median, one job at a time on the same 200 games.
- **At equal time** two kinds differ if it's over three errors; two to three is probably. Times are to be within 5% of each other.
- **A stronger player:** a setting that leads today's best by over three errors, in no more than 1.05 times its time on average, plays it once more on 40,000 unused deals, 56,000,000 on, and is the new best if it leads there by over three. One that needs more time is confirmed the same way, and named with its time.
- **Read** each setting once, when its games are all in.

**Picked, 08:45 UTC, before any of the games** ([settings](tools/tentime.txt), scores of the [first 52](results/tens/time/pick-1.txt) and [32 more](results/tens/time/pick-2.txt)). Times are over 60 whole games, one at a time:

| About | Wide | Near ties | Full third piece | Fourth piece on nearest ties |
|---|---|---|---|---|
| none: 0.4 ms, nearly all of it the count at the end | | | | |
| 0.7 | `wide0.5` 0.73 | | | |
| 1.6 | `wide1` 1.59 | | | |
| 2 | `counting` 2.06 | `near2` 2.08 | | |
| 3 | `wide3` 3.47 | `near3` 3.29 | | |
| 5.7 | `wide6` 5.74 | `near6` 5.67 | `full6` 5.54 | `fourth6` 5.93 |
| 10 | `wide12` 10.4 | `near12` 9.5 to 10.5 | `full12` 11.0 | `fourth12` 10.7 |

- **`today`** now takes 4.8 to 5.2 ms, as it remembers boards. It plays too.
- **By that judge** the gain flattens early: today's setting loses 0.06% of the chance a move, the best at any time next to nothing. Narrow last replies (`near3`) lose as little as today's in under half its time on the same boards.
- **One look was thrown away:** the first scoring mixed up boards remembered for different settings, a fault of the scoring only. It was seen because deeper searches came out worse. Fixed, and all was scored again.
- **8,376 positions** scored the first list and about 4,100 the second, in place of 1,000.

**The 40 ms setting, picked 25 December, 12:54 UTC, before any of its games:** `fourth40`. The four kinds at 12 ms, 10,000 games each, stand at +0.034 ± 0.017 points over today's best (fourth piece), +0.030 ± 0.018 (wide), +0.028 ± 0.012 (near ties) and +0.013 ± 0.015 (full third), [all here](results/tens/time/12ms.csv). None is past three errors and they don't differ from each other, but the plan says the leader plays, and that's the fourth piece. It takes 41.8 ms on average over two lots of 24 games (39.2 and 44.3). Of the three widths timed it's the one nearest 40.

**Done, 25 December, 14:20 UTC, but for the confirmation:** [results](RESULTS.md#perfect-tens-against-time-a-move-level-from-25-to-5-ms-then-a-few-percent-more-for-much-more-time). Only `fourth40` leads today's best by over three errors (+0.070 ± 0.017), so both play 40,000 fresh deals, 56,000,000 to 56,039,999, read once. **Today's best plays first.** Before any game of `fourth40`, the coordinator decides whether it plays with today's network or with the best new one. Its search loads the new networks unchanged: with `k2` the program played today's settings as `tenplay.c` does in 40 games of 40.

**The confirmation, fixed 25 December, 14:46 UTC, before any game of `fourth40` on these deals and with none of today's best's read.** The coordinator chose the pair, as the target is the strongest player:
- **The challenger:** search `fourth40` in [`tentime.txt`](tools/tentime.txt) with the network and ending Turbo2 takes to [its own test](#a-new-best-perfect-ten-player-on-fresh-deals-fixed-25-december-1259-utc-before-any-of-its-games-and-before-turbo7s-searching-games-of-d1-and-d2-were-read): `d1`, `turbo6/d1-ending.bin` in the store, sha256 `0b0e23adb58432c4…`. If Turbo2 changes its pick before the first game, the new one plays, and that's noted here.
- **Today's best:** search `today` with `ten-ending-2.bin`, sha256 `acfdd008ddef4fb3…`.
- **Deals:** 56,000,000 to 56,039,999, each player once, level 0. **One look,** with [`tools/tentime.py`](tools/tentime.py), when all 80,000 games are in.
- **It passes** if it leads by over three errors, luck out. Then it's the best player at about 39 ms a move, and today's best stays the best at 5 ms unless Turbo2's test says otherwise. If it doesn't pass, it doesn't, and the other network gets no second try on these deals.
- **A win is for the pair.** It doesn't say how much is the search and how much the network.
- **Time a move** of the pair is measured afterwards, beside today's best on the same 200 games, by turns.
- **Expected:** `fourth40` led by 6.4 ± 1.6% with today's network and `d1` is likely worth 2 or 3%. They may not add up in full, so 5 to 9%. The error should be near 0.009 points.

**Done, read once 25 December, 19:25 UTC: it passes.** 1.184 ± 0.006% against 1.100 ± 0.007%, +0.083 ± 0.009, 9.4 errors, at 34 ms a move against 4.4 ([results](RESULTS.md#the-strongest-perfect-ten-player-1184-at-34-ms-a-move)).

**Expected:** 5 to 10% more tens from 40 ms, most of it from the deeper kinds, and today's 5.7 ms beating wide search by 2 or 3%, too little to settle. **Cost:** about 32 core-hours, eight hours here, and three more to confirm.

- **Waiting** (25 December): the whole games haven't been started, and nothing is running. [Notes for whoever goes on](TENS.md), with the build, times, weights and traps. In short: put 24 playouts of six pieces, the luck out, on near ties in [`src/tenplay.c`](src/tenplay.c) (`quick` in `src/tenquick.c` plays one), and play the 100,000 deals from seed 42,000,000 that the third-piece player has. A phone has time for about three playouts, so what they gain there has to be asked too.

### Do short playouts on near ties make more perfect tens? (fixed 25 December, 07:03 UTC, before any position or game that counts)

By Turbo2, taken over from Turbo13. On paper [24 playouts of six pieces](RESULTS.md#could-cheap-playouts-choose-better-still) promise 8.9% more tens (3.8 to 15.7). That came from places where two searches had disagreed, and nobody has tried it in games. A test in games takes 7 to 14 hours of four cores, so ordinary near ties come first. They settle the settings and show whether games are worth it.

**1. Positions, about 2 hours of four cores** ([`src/tennear.c`](src/tennear.c)). Boards from today's player's own games (seeds 45,000,000 on), one random piece each, wherever it sees a near tie. Every landing in the tie gets:

- what chooses today: its value three pieces ahead;
- 24 playouts of six pieces by the network alone, the luck of the pieces taken out. The first 8 and 16 are read too;
- **a rival for the same time:** three pieces ahead with next to no pruning (`WIDE=3 SLACK=1`), 29 ms a landing against 32 for 24 playouts;
- the judge: 12 playouts by the player that looks two ahead, down to 10 to come, on other pieces. Few on many positions tells more an hour than 100 on few.

About 6,000 near ties each from 12 to 24, 25 to 49 and 50 to 100 to come, taken more often on better boards and counted for less. Luck is subtracted at its full worth, not by a fitted slope, so that a few playouts can't fit their own noise.

- **How a landing scores:** a x its playouts' mean over the mean of the tie's + b x ln(its value three ahead). a and b are fitted to the judge on one half of the games and used on the other half, both ways round. One pair of weights for all stretches. A pair for each stretch is shown beside it and decides nothing.
- **Reported:** the gain in % of all tens over today's choice, for 8, 16 and 24 playouts and for the rival, alone and with a fitted weight beside today's value. Errors by game.
- **How many go on:** the fewest that keep nine tenths of the gain of 24.
- **Whole games follow** if that player gains 5% or more by more than two errors. Under 3% it's closed. In between, the coordinator hears both figures and decides.

**2. Games** (changed at 08:03 UTC, before any that count and before any position was judged; the coordinator had asked for something cheaper). The first plan was 100,000 deals from 42,000,000 with a repeat on fresh ones, 14 hours a player with 24 playouts.

- **The luck of the pieces is taken out of each game** (`LUCK=1` in [`src/tenplay.c`](src/tenplay.c)): over the moves, how much better the dealt piece's best landing is than the mean of all seven's, by the network. Its mean is 0 for any player, so nobody is favoured. Turbo3's [`src/tentime.c`](src/tentime.c) does the same. On 2,000 deals kept for development (59,000,000 on), the spread of a deal's difference between two players falls from 4.0 to 2.0 points for playouts against today, and from 3.4 to 1.7 for the rival. So a deal does the work of about four (3.2 to 4.8).
- **Deals:** 40,000 fresh ones, 57,000,000 on (46,000,000 in the first writing, but others use those), in 80 parts by [`tools/tenneargames.sh`](tools/tenneargames.sh), played by all three players: today's, the one with playouts, the rival. Paired by deal, luck out, read once when all are in. The error is about 0.010 points, 0.9% of all tens, so a gain of 5% would be five errors. All settings come from the positions, so nothing is picked on these games and no repeat is needed.
- **It's a better player** if it gains more than three errors.
- **At equal time:** the rival takes the same time a move within 3%. The playouts are the better use of the time if they lead it by more than two and a half errors. If not, that is said beside any gain. If Turbo3 has found a better search for that time by then, it's the rival.
- **Cost:** 9 to 13 hours of four cores for all three, by the number of playouts.
- First, 200 games without the new option have to be the stored ones byte for byte.

**A phone:** in JavaScript a playout takes about 28 times as long, so 3 seconds leave a fast computer about 24 for a usual tie and a phone slowed 6 times about three. So a player with 8 or more is for fast computers as it stands, and a phone would need cheaper playouts. A stronger player that's too slow is still a result.

**I expect** 4 to 6% on positions: the 8.9% was the best of three kinds, from places picked for disagreement.

**Done, positions read once 25 December, 10:35 UTC: closed.** 24 playouts gain 2.3 ± 2.7%, under the 3% set above. 8 and 16 gain 0.7 ± 1.9 and 1.8 ± 2.5. No whole game was played, so deals 57,000,000 to 57,039,999 are still fresh. [Results](RESULTS.md#short-playouts-on-near-ties-too-little-to-be-worth-the-games)

### Can averages of short playouts teach the perfect-ten network? (draft by Turbo2, 25 December; the check just below is Turbo5's, fixed 16:15 UTC before any error was worked out)

**First, a cheap check (Turbo5, asked by the coordinator).** Turbo7's `d1` learned from its own values one piece further on, so it keeps some of its own errors. Are averages of short playouts nearer the truth among good landings of the same piece, for the time they take? If not, nothing is trained.

- **Boards:** the positions [Turbo8 judged](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values), 1,234 or more with two landings, never used to teach. **Good** landings are those within 10% of the position's best by the two-ahead value with next to no pruning. No playouts, neither the judge's nor these, choose them.
- **The truth:** its judge, 48 searched playouts of 12 pieces in six groups. The error is worked out from products of separate groups, so the judge's own noise drops out. It ends in the values of `ten-ending-2.bin`, and that network is a relative of `d1`. So its other judge, playouts down to 10 to come, is shown beside it, though it's noisy.
- **Candidates,** all by `d1` (`turbo7/ten-ahead-d1-model-6000.bin`) with the table for the last ten pieces: its value; one, two and three pieces on; and 64 playouts of 3, 6 and 12 pieces by the network alone, the luck of the pieces out. [`src/tenteachers.c`](src/tenteachers.c). A landing counts by its share of its position's mean.
- **It passes if both hold,** by over two errors, boards resampled:
  1. *With endless playouts* (their noise taken out), the six-piece average has less error than one piece on.
  2. *For the time:* at 8, 24 or 64 playouts a landing, noise included, it has less error than the best look-ahead that takes no more time.
- **If only the first holds** it may still teach, as a network averages over many boards. I report that and ask before training anything.

**Read 25 December, 16:20 UTC: both hold, but the second only at 64 playouts a landing, which is dear.** 1,286 positions with 3,459 good landings. Error is the typical miss, in % of the chance; ± from resampled positions.

| Values, all by `d1` | ms a landing | Error by the judge | By the full judge |
|---|---:|---:|---:|
| Its value | 0.001 | 5.7 ± 0.3 | 6.5 ± 0.9 |
| One piece on, `d1`'s own targets | 0.11 | 3.5 ± 0.2 | 4.6 ± 1.3 |
| Two on | 0.75 | 2.7 ± 0.1 | 4.1 ± 1.7 |
| Three on | 8.8 | 2.4 ± 0.1 | 3.9 ± 1.8 |
| Three-piece playouts: 8, 24, endless | 5.9, 18, | 2.5, 2.2, **2.0 ± 0.2** | 4.1, 3.9, 3.8 |
| Six-piece playouts: 8, 24, 64, endless | 12, 37, 98, | 3.6, 2.4, 2.0, **1.6 ± 0.1** | 4.9, 4.1, 3.9, 3.7 |
| Twelve-piece playouts: 24, 64, endless | 71, 190, | 3.6, 2.6, **1.8 ± 0.2** | 4.7, 4.0, 3.5 |

- **1 holds:** with their noise out, six pieces are nearer the truth than one piece on, by 7.7 errors (4.1 by the full judge).
- **2 holds, just as written:** at 64 playouts they beat three pieces on by 3.5 errors. The full judge can't tell them apart (0.5 errors). At 24 they're level, and at 8 they're worse.
- **So the averages do know something that looking ahead doesn't,** but one landing costs as much as about 900 values one piece on.
- **Not planned, seen afterwards:** three-piece playouts look like the better buy. One takes half as long as one of six pieces and has half the noise, for a little more error left at the end. If this goes on to training, how many playouts and how long is a choice to make on other boards.
- **Leaning towards playouts:** the judge ends in the values of a relative of `d1` after 12 pieces, so it may favour whatever agrees with that. The full judge doesn't, and points the same way for the first mark.

[Every figure](results/tens/loss/teachers.csv), [`tools/tenteachers.py`](tools/tenteachers.py).

**Which teacher, for equal computing? (Turbo5, fixed 25 December, before the average of four was valued on these boards by this check, and before its game on fresh deals was read)** If [`d1+d2+L2+R8`](#averaging-several-networks-values-for-perfect-tens-fixed-25-december-1508-utc-before-any-average-was-valued) passes that game, it joins as a third kind of target.

- **Same boards, same judges, same error** as above, so the figures compare. The playouts' figures have been seen, and the average's haven't.
- **New ones:** the average's own value; one and two pieces on by it; one piece on where `d1` picks three replies a piece and the average values only those (cheap); and playouts of 3, 6 and 12 pieces by `d1` alone that end in the average's value.
- **What counts as equal:** an ordinary update takes about 0.6 ms a board. A target may add up to 1.3 ms, so its run gets a third of the boards at worst, and the control gets the same core-hours. That allows a single short playout, not 64.
- **The pick:** the least error with the noise out, as a network averages noise over boards and can't average away a teacher's own mistakes. One playout's noise must be under 5.7%, the error of `d1`'s value. The short judge ranks. If the full judge puts another ahead of its pick by over two errors, that one is taken instead.
- **A single playout is less new than it looks.** Today's trainer already adds half of each next board's correction, luck out, all along its games (`TRACE`): that's a mix of single playouts of one piece, two, three and so on, for free. Making the trace longer (.875) was [a little worse](RESULTS.md) for perfect tens. So if a single playout ending in `d1`'s own value is picked, it's tried as a longer trace first and not as playouts.

`tenteachers mixed` in [`src/tenteachers.c`](src/tenteachers.c).

**Read 25 December, 17:04 UTC: the pick is one three-piece playout ending in the average's value.** Same boards and errors as in the table above ([every figure](results/tens/loss/teachers-average.csv), [`tools/tenteachers2.py`](tools/tenteachers2.py)):

| Values | ms a landing | Error, by `d1` | Error, by the average | One playout's noise |
|---|---:|---:|---:|---:|
| Its value | 0.001, 0.004 | 5.7 | 5.2 | |
| One piece on | 0.11, 0.38 | 3.5 | 3.3 | |
| Two on | 0.75, 3.2 | 2.7 | 2.5 | |
| Three-piece playouts | 0.74, 0.80 | 1.98 | **1.96** | 4.5, 5.3 |
| Six-piece playouts | 1.5, 1.6 | 1.6 | 1.7 | 9.0, 9.5 |

- **It's a near tie.** Ending in `d1`'s own value is only 0.4 errors behind, and the full judge can't tell the two apart (0.2). After three pieces it hardly matters whose value comes last.
- **The average gains less on paper than in games** (6% more tens). [Turbo8 found](RESULTS.md#averaging-networks-for-perfect-tens-one-mix-makes-8-more-without-search-the-one-that-was-to-decide-just-missed) that this kind of score ranks players badly, so it's no more than a guide here too.

### Teaching perfect tens from the average of four (Turbo5, fixed 25 December, 17:09 UTC, before any of it was trained)

**The question:** does a network taught by one three-piece playout a board, ending in the average's value, beat ordinary training from the same start in the same hours?

- **The playout comes free.** The training games go on from every board anyway, so the target is the average's value three pieces on in the same game, with the luck of those pieces taken out by the learner's own chances (`TEACHER=1`, `TEACHERSTEPS=3` in [`src/zen.c`](src/zen.c)). An update takes 1.07 times an ordinary one, timed side by side, not 3.6 times as separate playouts would.
- **What's different from the check:** these playouts deal kindly, with the odds put right by weights. The 4.5% was also only the noise between landings that share their pieces. On whole boards two targets in three are within 7 to 15% of the middle, and a few miss by far more. That's much like a trace of .875, which was a little worse than .5. So the noise could eat the gain.
- **The average's level is about 25% below `d1`'s.** That changes no choice, as landings of a piece share it, but the first updates go into learning it.
- **Checked:** with `d1` as its own teacher, held still, the simpler form (`TEACHERSTEPS=0`: the teacher's values one piece on, and the ordinary trace) gave the same games and gradients as ordinary training. With three steps the targets differ from one piece on by -0.029 on average, about what `d1`'s own optimism of 0.007 a piece or so adds up to.
- **Four runs from `d1`,** seeds 311 to 314, 82,400 updates each. That's the hours of 88,000 ordinary ones. All else is as in [Turbo7's long run](#perfect-tens-a-longer-run-with-look-ahead-targets-and-ordinary-training-beside-it-fixed-25-december-1425-utc-before-any-of-it-was-read).
- **The controls are Turbo7's eight:** four ordinary seeds and four with targets one piece further on, from the same start in the same hours. None has been read, and I won't look at their end scores before my four are finished. Hours are matched by updates, from two programs timed side by side on one machine, as the machines differ.
- **Halfway,** at 41,000 updates: all four without search on the 400,000 development deals from 46,000,000. If their mean is behind `d1`'s, they stop. Nothing is picked there.
- **At the end, without search:** the 400,000 deals from 48,000,000, read once, together with or after Turbo7's eight.
  - **The teacher works** if the four's mean beats `d1` by over two errors.
  - **It's the better teacher** if it beats the mean of the ordinary four by over two errors, by the deals and also by the spread between seeds. The same is given against the look-ahead four.
- **Then with search,** if the first holds: the four on the 20,000 deals from 50,000,000 beside Turbo7's eight. The one with the most tens gets its ending taught, then plays `ten-ending-3` on 60,000 fresh deals from 58,000,000, luck out. Over two errors to be the new best.
- **I expect** the first to hold by a little and the second to be close.

**Changed 25 December, 20:29 UTC, before any of the four had played a judged game.** Two things are new. The coordinator now has networks picked by games with search (point 18 at the top), as ordinary training led `d1` by 15% without it and only 1.3 ± 0.8% with it. And Turbo7's ordinary pair makes 0.668% at halfway without search, where this teacher, the average of four, makes 0.629% on the same deals. So the teacher has been overtaken by the control. The four could still pass it, as a target three pieces on knows more than the teacher's own play shows, but I now expect them not to. Where this differs from the above, this counts:
- **Halfway,** at 41,000 updates, with search as today's player: each seed plays 5,000 other deals of the 20,000 from 50,000,000, luck out, so together they cover them all, paired with `d1`. **They go on only if their mean gain over `d1` is more than the ordinary pair's at its own halfway,** the same hours, on the same deals. That gain was 1.3 ± 0.8%. The error here is about 1%, so this is a choice of what to spend hours on and not a finding. 100,000 deals without search, from 46,000,000, only spot a broken run.
- **The end, if they get there:** each of the four plays all 20,000. **The teacher works** if their mean beats `d1` by over two errors, and **it's the better one** if it beats the ordinary runs' mean by over two errors, by the deals and by the spread between seeds. The rate without search is given beside it and decides nothing.
- **The controls** may be two seeds of each kind and not four, if Turbo7's rule for 21:25 UTC says so. That's enough here.

**Halfway, 25 December, 22:32 UTC: they stop.** With search on the 20,000 deals, luck out, points of tens:

| | Less `d1` |
|---|---:|
| The taught four | +0.007 ± 0.011 |
| The ordinary pair, same updates | +0.015 ± 0.009 |
| The four less the pair | -0.008 ± 0.009 |

By the rule they needed more than the pair's +0.015. This isn't a finding that the teacher is worse, as the gap is under one error. It only shows no sign of the gain that would pay for the other half. None was broken: without search they make 0.62 to 0.64% on 100,000 deals. The final 60,000 deals from 58,000,000 stay unplayed. [Data](results/tens/averages/taught-halfway.csv).

### Does averaging networks gain anything with search? (Turbo5, fixed 25 December, 22:39 UTC, before any of its games)

Without search the average of four, `d1+d2+L2+R8`, makes [6.2 ± 1.6% more tens](RESULTS.md#averaging-networks-for-perfect-tens-one-mix-makes-8-more-without-search-the-one-that-was-to-decide-just-missed) than `d1`. Asked by the coordinator: is any of that left with search?

- **Games:** the 20,000 deals from 50,000,000, luck out, paired with `d1` as today's player. The error should be about 0.012 points, 1%.
- **Are its values better?** The four at today's search settings against `d1` at the same ones. **Yes** if it's ahead by over two errors. Only then are Turbo7's finished networks averaged.
- **Is it any use?** The four at about `d1`'s time a move. Timed on idle cores, 60 games each, `d1` takes 3.7 ms and the four 12.1 ms at the same settings. **`counting` decides,** at 4.4 ms, the cheapest setting that takes no less time than `d1`. So the average gets a little too much time, and falling short can't be blamed on that. **It's of use** if it's ahead of today's `d1` by over two errors. `wide1`, at 2.8 ms, is given beside it and decides nothing. [Times](results/tens/averages/search-times.csv).
- **To see where a gain goes:** `d1` at `wide1` and `counting` too, so the gain from averaging can be read at three depths of search.
- **Checked:** `d1` averaged with a copy of itself plays the same 250 games as `d1`, and `d1` here plays the same 250 as on Turbo7's machine.
- **I expect** neither to pass. Ordinary training gained 15% without search and 1.3% with it, so 6% may well leave about half a per cent. A gain under 2% would mostly be missed here.
- **Time:** about two hours on four cores.

The draft as it stood:

By Turbo2, asked for by the coordinator. It waits for Turbo7's first reading on [targets from values further ahead](#perfect-tens-does-a-better-network-still-help-with-search-and-does-looking-ahead-teach-a-better-one-fixed-25-december-1006-utc-before-any-result-of-it-was-read). If those teach nothing, this most likely won't either, and I'd advise against it.

- **Why it might work where [full playouts](RESULTS.md#perfect-tens-teaching-it-from-playouts-gained-nothing) didn't:** one of six pieces varies by a tenth of its answer, a full one by half.
- **Why it might not:** choosing by such averages directly gained [2.3 ± 2.7%](RESULTS.md#short-playouts-on-near-ties-too-little-to-be-worth-the-games) at near ties. A network can only learn part of what they know, though it would then know it everywhere in the search.
- **Labels:** about 60,000 boards from today's player's games, up to four landings each, 24 playouts of six pieces with the luck out, the same pieces for all landings. About 2.5 core-hours at 1.6 ms a playout.
- **Fit:** from `ten-ending-2.bin`, on the gaps between a board's landings in the log of the chance only. So scale can't pass for learning, as it did last time.
- **A control:** the same fit, boards and time, taught by the player's own value looking ahead. If it does as well, the playouts add nothing.
- **Picked** by what its changed moves are worth on boards kept back, by a judge that searches, and not by how small the misses are. One network of each kind goes on.
- **Games with search,** luck out, 20,000 deals from 50,000,000: the error should be near 0.012 points on 1.1%. It goes on if it's ahead of today's by over two errors. It's better if it's ahead by over three on 40,000 fresh deals from 57,000,000.
- **I expect** 0 to 3%, which 20,000 deals would mostly miss. So the first question when fixing this is whether a gain that small is worth about 10 hours of four cores.

## Twice the playout labels (fixed 24 December, 07:51 UTC, before the new labels are finished or any fit)

The record network learned from 781,118 positions with playouts. Its error on held-out positions still falls by about 20 for each doubling: 774, 753, 733 and 715 with an eighth, a quarter, a half and all of them. Does it go on? Asked by the coordinator.

- **New labels:** chunks 70001 to 71848, as many as the first set and made the same way ([`tools/playout_labels.sh`](tools/playout_labels.sh), Tetris-only 1 plays and judges). Turbo11 makes 70001 to 70924 and Turbo2 the rest. No other run has used these deals.
- **Fit:** [`tools/more_labels.sh`](tools/more_labels.sh). The record's own recipe and start (`models/leaves/tetris-only-1-leaffit-1.bin`) on both sets together. Steps grow with the labels, about 42,600 against 21,303, so each position is seen as often. Seeds 1 and 2.
- **Test:** the 15,367 held-out positions the curve was read on, never taught. Each network searches them two pieces ahead, against the record network and its second seed. Read once with [`tools/learnable.py`](tools/learnable.py), errors by race, the two seeds averaged.
- **Expected:** 695 of error left against 715, and 0.014 ± 0.004 Tetrises a race more by the playouts.
- **More labels still help** if the error left is lower by more than two standard errors. The Tetrises by playouts are given beside it and don't decide that.
- **It's worth a race** if they do help and the two seeds average at least 0.03 more Tetrises by the playouts, the mark set for the curve. 4,096 races measure to about 0.017, so an expected gain couldn't be seen in one. Otherwise no race, and the coordinator decides whether to go on doubling.
- **Limits:** the held-out positions come from the same kind of player as the labels, and have been read many times by now, though no network has been picked by them here.
- **Done, 24 December, 13:28 UTC: less error, the same choices.** Error left 699 against 715, −14.7 ± 4.9, so labels still help by the rule. By the playouts −0.007 ± 0.006 Tetrises a race, so no race. [Results](RESULTS.md#twice-the-playout-labels-less-error-the-same-choices)

## Can learning from its own search make the 40% player live longer? (fixed 24 December, 11:40 UTC, before any of its training; approved by the coordinator 11:37)

Asked by the coordinator, towards Andrew's mark of 25 million Tetrises a life at a 40% Tetris rate. The best player, `tetris-s24-36-24-96-steady40-54.bin`, makes about 12 million with the best 3 one ahead above log risk -14.6, and [about 20 million](#how-far-does-search-take-a-life-at-a-40-tetris-rate-fixed-24-december-0615-utc-before-any-life-at-a-new-setting) looking two ahead on the riskiest boards.

**Done, 24 December, 14:24 UTC: it falls short.** Sought makes 1.18 times the start's Tetrises a life (1.02–1.36) and plain 1.22 (1.08–1.38), so sought over plain is 0.97 (0.85–1.10). The gain is from more training, not from the search. [Results](RESULTS.md#training-the-40-player-on-its-own-search-no-better-than-the-same-training-without). It lands between 1.1 and 1.3, so two ahead with the pruner is the coordinator's to decide; I advise against it, as plain did as well.

**Has it been answered? No.** Every endless network learned from one-step targets and its own greedy play. Searched targets were only tried at 340 pieces: [+0.09 Tetrises with search when search also chose the moves, nothing when it didn't](RESULTS.md#self-play-that-learns-the-searching-players-values), and worse without search. More risky boards alone [fixed the risk's size but not the life](RESULTS.md#training-on-the-players-own-risky-boards).

**The idea.** The network's risk is that of a player that never searches. With search it dies about three times less often, and not evenly: some boards are only dangerous without it. So it goes on training as before, but the search picks the moves and the board learns what the search saw, points and risk apart (`SOUGHT=3 SOUGHT_ABOVE=-14.6` in [`both.c`](src/both.c)). Without the option training is unchanged, bit for bit (checked, 100 updates). As in all its training, 16 of 64 games start from boards on the way to death, here 1,235 of the searching player's own to begin with, and the rest is ordinary play, so nothing needs weighting back.

- **One ahead, not two, in training.** An update takes 0.24 s on four cores as before, 1.3 s with one ahead and about 16 with two ahead above -10, as so many training boards are risky. Each board learns from the ones after it, so one ahead repeated also carries further.
- **Arms,** both from `steady40-54`, seed 101, 4,000 updates with the rate falling throughout, the price held for a 40% rate by itself: **sought**, and **plain**, the same without the search. Plain shows what more training alone gives.
- **Each is set to play like the start:** its price for a 40 ± 0.5% rate over 2M pieces, and its search threshold for the start's share of moves searched (3.8%), so the time is the same. Both before any life is estimated.
- **Lives** by [`searchlives.py`](tools/searchlives.py), best 3 one ahead, new replay seeds 55 to 58, the start on the same ones. That's about ±5% a network.
- **It passes** if sought lives at least 1.3 times as long as the start at 40 ± 0.5%, with the 95% interval above 1. Its ratio to plain is given beside it. Without search is reported and decides nothing.
- **If it passes:** a second training seed, a plain run of equal computing (about 21,000 updates), and both networks two ahead above -12, seeds 55 and 56. That's about 25 core-hours more, and I'd ask first. Between 1.1 and 1.3: I report it and propose nothing long. Below that it stops.
- **Cost:** 5.8 core-hours for sought, 1.1 for plain, about 4 for the lives and 0.5 for the settings: **11.5 core-hours, 3 hours on four cores.**
- **I expect** 1.1 to 1.3 times, so more likely short of the mark than past it.
- **Tools:** [`sought.sh`](tools/sought.sh), [`sought_settings.py`](tools/sought_settings.py). Started 11:38 UTC.
- **A pruner for this search** is [being fitted](#can-a-pruner-make-the-endless-players-search-cheap-fixed-24-december-1111-utc-before-any-labels-or-training). If one ahead gains, or lands between 1.1 and 1.3, two ahead with it is the next arm to propose.

## Can a pruner make the endless player's search cheap? (fixed 24 December, 11:11 UTC, before any labels or training)

By Turbo9, asked by the coordinator. [Turbo5's curve](#how-far-does-search-take-a-life-at-a-40-tetris-rate-fixed-24-december-0615-utc-before-any-life-at-a-new-setting) reaches 25 to 32 million Tetrises a life only at 278 to 816 µs a move. The aim is those settings for about 100 µs. It stops when Turbo11's 340 network arrives, and goes on after.

**The room.** That search prunes nothing: it values every reply to all seven pieces, about 170 for each board it looks ahead from. From Turbo5's times, on one replay seed:

| Setting | µs a move | of which looking ahead |
|---|---:|---:|
| Best 3 above -14.6, today's | 61 | 36% |
| and two ahead above -12 | 104 | 62% |
| and two ahead above -14 | 278 | 86% |
| Best 3 on every board, two ahead above -12, 1.85 times the price | 816 | 95% |

**The pruner:** the usual shape, in `both.c` with `PRUNED=1`, off unless `PRUNE_MASS` is set. Checked: 200,000 pieces play the same without it, and with one told to keep every reply.

- **Taught** by [`endlessprune.c`](src/endlessprune.c) on boards the search asks about, 40% in ordinary play and 60% on the way to danger, from Turbo5's kind of spells (replay seed 60). A reply's loss is in points less the price of a life times the risk it adds, so added danger counts by itself. The [third round's recipe](#a-third-round-at-340-pieces-to-settle-the-method-fixed-24-december-0852-utc-before-any-of-it-is-trained), from the 10,000-piece dial's pruner, 20,000 steps.
- **Judged offline by what the search chooses,** on other boards (replay seed 61). The same search unpruned says how many points each choice loses. The measure is **the share of the search's gain that's kept**: 1 less the points lost with pruning over the points lost with no search at all. One and two ahead, in ordinary play and on the way to danger.
- **It passes if** some share kept makes looking ahead at least six times as fast and keeps at least 95% of the gain in each of the four. Then lives are played by replay, by Turbo5 or me.
- **Seen before this was fixed:** the 10,000-piece dial's pruner, untaught, on 3,000 one-ahead moves near ordinary play. Keeping 99% of its odds it's about seven times as fast and loses about a tenth of the gain.
- **Weak point:** the points lost are dominated by a few dangerous boards, so the errors are wide. They're given, by parts of the run.

**It passes offline** (11:45 UTC; taught on 1.76 million boards). At 90% of its odds, against the same search unpruned, errors over eight runs:

| | Moves | Times as fast | Search's gain kept | Other choice made |
|---|---:|---:|---:|---:|
| One ahead, ordinary play | 63,808 | 13.6 | 98.9 ± 0.3% | 0.2% |
| One ahead, towards danger | 96,192 | 10.1 | 98.1 ± 0.4% | 0.2% |
| Two ahead, ordinary play | 65 | 8.7 | 98.0 ± 2.4% | 3.1% |
| Two ahead, towards danger | 5,535 | 7.8 | 98.2 ± 1.2% | 0.4% |

The speeds are flattered, as each share is tried after the last on boards already in memory. **So times are taken in play instead,** 2 million pieces a setting, all four cores busy as in Turbo5's table (replay seed 61, his 51). A few moves in a hundred are searched, so other work now matters more:

| Setting | µs unpruned | µs pruned to 90% | Tetris rate, pruned |
|---|---:|---:|---:|
| Best 3 above -14.6, today's | 61 | 40 | 40.1% |
| and two ahead above -12 | 104 | 40 | 40.2% |
| and two ahead above -14 | 278 | 84 | 40.3% |
| Best 3 above -15, two ahead above -14 | | 88 | 40.3% |
| Best 3 on every board, 1.85 times the price | 584 | 154 | 40.3% |
| and two ahead above -12 | 816 | 150 | 40.0% |
| and two ahead above -14 | | 191 | 40.3% |

**The lives (fixed 11:55 UTC, before any is played with the pruner).** By [`searchlives.py`](tools/searchlives.py), pruned to 90%, replays 10, 20, 20, 20, seeds 51 and 52 as Turbo5's:
- **Five settings,** the ones under 100 µs first: today's search with two ahead above -12 and above -14; best 3 above -15 with two ahead above -14; then every board with two ahead above -12 and above -14.
- **The pruner holds** if, over the settings Turbo5 also played unpruned on the same seeds, the lives pooled are not shorter by more than two joint errors. The expected error of that ratio is about 15%, so a loss of a tenth couldn't be seen. The offline figure is the finer test.
- **The pick** is the longest life at up to 100 µs. As it's picked for being the best, its figure is then taken again on fresh seeds, 53 and 54, and only that one is quoted.

**First lives, and a flaw in the mark (12:51 UTC).** Seed 51, millions of Tetrises a life:

| Setting | Unpruned (Turbo5) | Pruned to 90% |
|---|---:|---:|
| -14.6, two ahead above -12 | 20.0 (15.3–26.1) | 17.1 (14.3–20.4) |
| -14.6, two ahead above -14 | 24.7 (18.1–33.7) | 16.4 (13.7–19.6) |
| -15, two ahead above -14 | | 19.3 (15.7–23.7) |
| every board, two ahead above -12 | 32.0 (22.6–45.2) | 32.0 (25.2–40.5) |

Pooled over the three pairs, pruned lives are 18% shorter, 1.9 joint errors. After the first two pairs it was 23% and 2.2. Seed 52 is still to come, and the rule stands as set.

**The mark of 95% of the gain was too lax for long lives.** Suppose a player dies once in 1.2 million Tetrises without search (a guess, from search being worth 5 to 6 times a life above -10) and once in 22 million with it. Losing 2% of that gain brings back 2% of the first death rate, which is a third of the second. A loss that size needs 99.8% kept, not 95%. By the same comparison as before, the loss sits where the coordinator suggested: above log risk -10, no search costs 467,000 points a move, against 393 from -14 to -10. There the pruner at 90% keeps 98.1 ± 0.4% one ahead and 98.2 ± 1.2% two ahead.

**The fix, fixed before any life is played with it:** `PRUNE_BELOW=-10` in [`both.c`](src/both.c). Boards above log risk -10 get the whole search and the rest are pruned to 90% as before. Such boards are about 1 move in 4,000, so it should cost about 3 µs a move. Checked over 200,000 pieces: with no limit the play is the old pruned play exactly, and with every board above the limit it's the unpruned play exactly.
- **Lives:** the same settings and seeds, replays 10, 20, 20, 20, beside the unpruned ones. It holds by the same rule: over the pairs, not shorter by more than two joint errors. That can only show a loss of about a fifth or more.
- **If the plain pruner at 90% passes on both seeds,** the fix is still the one to use, as it's nearly free and its loss offline is far smaller. The pick at up to 100 µs is then made among the fixed pruner's settings only, and confirmed on seeds 53 and 54.
- **Change at 12:52 UTC, before any life with the fix was finished:** the coordinator asked for no more time on the plain pruner, as it won't be used whatever its verdict. So it gets none: its seed 52 lives were stopped early on, and it ends at three pairs, 1.9 joint errors short. The fixed pruner is played now, on the same settings and seeds.
- **The limit of -10 was chosen from the same offline boards that showed the loss,** and was already a dividing line in that comparison. So those boards can't test it. The lives do, as they're played apart from them, though seed 51 is also where the plain pruner's lives looked short.
- **Change at 13:23 UTC, before the last stage of the first such life began:** my lives with the fix use replays 10, 20, 20, 10, not 20 in the last stage. Replays are mostly boards above -10, which the fix searches whole, so they take about as long as unpruned ones. The joint error with an unpruned life is mostly the unpruned one's, so little is lost.
- **Full lives with the fix on `steady40-54` are off** (the coordinator, 13:26 UTC). Turbo5 instead compares how often each player climbs into danger. My one life, in its last stage, is finished as a check when there's room.
- **Does this pruner carry over to `steady40-61-long`? (fixed 13:30 UTC, before its offline comparison)** Same comparison, that network and its price, boards on the way to danger from its own play. Only boards up to log risk -10 count, as the rest are searched whole. It carries over if, one ahead at each share, the gain kept in ordinary play and towards danger, under -14 and from -14 to -10, is nowhere lower than for `steady40-54` by more than two joint errors. If it is, I teach a new one from that network's labels, by the same recipe, and it's used if it keeps more.
- **It doesn't carry over, by the letter of that rule (13:48 UTC).** In ordinary play with the risk under -14, at a 95% share, it keeps 99.19 ± 0.26% on the longer-trained network against 99.77 ± 0.06%, 2.2 joint errors less. At the 90% in use it's 98.13 ± 0.66% against 99.28 ± 0.12%, 1.7 less. From -14 to -10, and towards danger, it keeps as much or more. The difference matters little: no search costs only 3 points a move there, so the 90% share loses about 0.06. But the rule is the rule, and a new one takes half an hour. [Data](results/endless-pruner/longer/).
- **The new one replaces it if (fixed before its labels were made)** at 90%, one ahead, on the same boards, it loses fewer points a move in ordinary play up to -10, and towards danger from -14 to -10 it isn't worse by more than two errors. Otherwise the present one is used for this network.
- **Settled at 13:49 UTC: the present pruner stands for seeds 53 to 56.** Turbo5 had fixed a rule for these lives at 12:58 UTC, before mine and before any of these figures: judge only the 90% in use, up to -10 ("Does the pruner carry over?", above). By that it passes, and I hadn't seen it when I wrote mine. Both verdicts are given here. No life on this network had been read by either of us. The teaching was stopped a minute in; a pruner of its own is a separate question, for after the lives.

## Luck counted as push: what TurboStack deals today, and myths at the same push (fixed 24 December, 12:52 UTC, before any hunt was played; the app's levels 1, 2 and 5 had been)

Andrew's question, through the coordinator. **Measuring only:** nothing is built or changed in either app, and how luck works isn't settled.

**Definitions (Andrew's):** each deal has seven worths. x = s times (worth less the seven's average), and the odds are softmax(x). *Push* is the root mean square of x over the seven outcomes and all the deals counted. *Luck dealt* is a game's sum of ln(7 x the odds of the piece dealt), averaged over games, and its shortcut is deals x push² / 2. P5 is the push TurboStack deals at +5 today, and level L has push |L| x P5 / 5, the sign saying help or hurt.

**Counting rules, TurboStack:**

- Worth is `app-luck/luck.js`'s, in units of 3,700 points, and s is its own pull for the level: 1 at +1, 2.4, 6.9, 14.4 and 29.4 at +2, +5, +10 and +20, and -1, -2.3, -7.1, -15.1 and -31.1 below 0. There's no limit in the file, so all ten are played.
- Every deal of the 130-line game counts, also the last one of a game that tops out. The main player is `nes-value`, greedy, told the pieces left.
- P5 is also measured for a stronger player, the record network with its search, and for a weaker one: the main player slipping on 1 landing in 20.

**Counting rules, the hunt:**

- Worth is ln(chance), by the network of `ten-luck.js` (`ten-ending-2.bin`), exact from 8 pieces to come with one Tetris to make. No piece counts for less than a thousandth of the best one's chance.
- A deal counts if it's before the last three and at least one of the seven pieces keeps the chance above 0. Luck deals only those. Games stop when ten is impossible.
- The player is that same network with 1.5 ms of search (the best 3 landings within 1, two pieces further with 3 replies). It's never told the level.
- **The last three pieces are dealt as at level 0 at every level,** so that nothing but push differs: third from last each type that still works comes 1 time in 4. So a game that gets there counts with its exact chance, not as 0 or 1. The app's own rule above level 0 is that the third from last never ends the hope. That's a jump that has nothing to do with push, so it's shown beside, from the same games.
- s for a wanted push is found by playing: a grid of s, a line between the logarithms, then the final games on other deals. The push really dealt is given with each result, and must be within 3% of what was wanted.

**Without finding s by playing:** (a) R is the root mean square of (worth less the seven's average) at level 0, and s = push / R at every level, in both games. (b) Every deal scaled by its own spread, in the hunt only. A deal where all seven are worth the same can't be given any push and counts with 0.

**Changed at 13:27 UTC, after the rough table, by Andrew through the coordinator: in the hunt, worth is the chance itself, not its logarithm.** No floor, and 0 for a piece that ends the hope. So x = s times (chance less the seven's average). The logarithm runs were stopped, the second floor dropped.

- **First, old beside new** at levels 0, 1, 2, 5, 10 and 20: old is `ten-luck.js`'s own odds and powers, new is this rule at push level x P5 / 5. Same draws, player, solver and games on both sides, and one level 0. Two tables, one for each way of dealing the third from last, never mixed.
- **Worth is in real units:** 12.25 times the plain chance, the chance of ten at level 0 with the last three dealt as there. It's the same in both tables, so that they come from the same games. For the second table that isn't quite the true chance over the last few pieces.
- Strengths were set on deals 400,000 on, and the tables use 100,000 to 105,999.
- Then the negative levels, where in the hunt the push lands, how the network's chance and the exact one compare on the same deals with 4 to 8 pieces to come, and (a) and (b) with this rule. (a)'s R comes from level 0 on deals 500,000 on.
- **In the TurboStack game too:** today's levels, the straight line through P5 and, at +10 and +20, a strength in proportion to the level (6.9 x level / 5), all on the same draws.

**Done, 15:10 UTC:** [Luck counted as push](RESULTS.md#luck-counted-as-push).

## Teaching the 10,000-piece dial what its own search finds (fixed 24 December, 13:45 UTC, before any labels to learn from)

The 340 record came from teaching the network what its search finds behind the boards its look ends on. The [10,000-piece record](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces)'s network has never had that step. It's one network for every price of a life, and it stays so.

- **Labels** ([`diallabels.c`](src/diallabels.c)): boards at the end of the record player's look (best 3, two ahead, 1 reply, kept to 97%), each looked at 3 pieces further by the same network and pruner. Points and the chance of death are backed up apart, at the board's own price. They're forecasts of the same network, not playouts, so a few unlucky deaths can't swamp them. The price of that: what the network doesn't know even 3 pieces later, it can't learn here.
- Before fixing this I looked at 9,000 trial labels, to see that the code works: 3 pieces further, an ordinary board's log risk moves by about 0.035 and a dangerous one's by 0.2, and dangerous ones turn out somewhat worse than forecast.
- **3 million boards, in three kinds:**
  - *Race*, half: the player's ordinary searched play, at the prices of a 10,000-piece race, any number of pieces left as likely.
  - *Danger*, a quarter: the same prices, but 1 to 8 random landings now and then, and then the player's own moves. A board is put in a band by the Tetrises it stands to lose (its forecast chance of death x the Tetrises to come), a factor of 4 a band, and no band above an ordinary board's may have more than about twice the rarest. So boards about to die count as often as uneasy ones, in place of nearly never.
  - *Any price*, a quarter: from 3 to 60,000 Tetrises a life, evenly on a log scale, half of them made as danger. This is to keep the other clocks and the endless settings.
- **The fit** ([`dialfit.c`](fitted/dialfit.c)): from the record network, both outputs, the loss the dial was trained with, 60,000 steps of 256 boards (about 5 passes), top rate 2e-4. A random landing on each board is held near its old value with weight .03. Rate and hold are what worked at 340 pieces. One fit, last network taken.

**Three places to stop.** All worths are the old network's, 5 pieces ahead, so they're its own opinion and flatter the step:

1. **Is there anything to learn?** On 3,200 ordinary positions: how much more the best of the search's three landings is worth 5 ahead than the one it takes. Under 2 Tetrises a race (10,000 moves), it stops. Being the best of three noisy figures, this is too high rather than too low. *It is being computed now, unread.*
2. **Did the network learn it?** On 100,000 boards of each kind from other games: the squared correction of worth must fall for all three kinds.
3. **Does it choose better?** The new network plays the same search on 40,000 ordinary and 10,000 dangerous held-out positions. Where its choice differs from the old one's, both are valued 5 ahead. **To race, it must gain at least 1 Tetris a race on ordinary positions, by more than two standard errors, and not lose on dangerous ones by more than two.**

**Then the race:** 512 of 10,000 pieces **with search at the record's setting and time a move**, same pruner and rate table, blocks 600–601, paired with the record player's stored races there, luck out. Those blocks are development, played before by this network but not used here. Expected error about 1.2.

- It goes on to a proposal for a reserved confirmation if it leads by more than 2.5 standard errors. From 1 to 2.5, blocks 602–603 are added once and all 1,024 read by the same mark. Under 1 it stops.
- Beside it, not deciding: the same without search, 1,024 races on blocks 20–23 against the stored ones. If Turbo10's four times the search gains nothing at this length, a gain without search may well not survive with it.
- **Other clocks,** if it leads: 1,000 and 3,000 pieces with search, 512 races each on blocks 600–601, both networks, and the Tetris rate and deaths at 5 prices from 100 to 60,000 Tetrises. No one of them may be worse by more than two errors.
- **Control,** if it leads: the same fit on labels 1 piece ahead, which is what its training already taught it. That says whether the search's view or just more fitting did it.
- **Before the fit** I read Turbo3's result for the endless player, which learns from its own search while playing. If the taught player there is no better than its control, I say so to the coordinator before racing.

**Expected:** 1 to 3 Tetrises, so the race may well end between the marks. At 340 pieces this step gave 0.04 of a Tetris, but one death there costs little, and here 7% of races end early.

**Stop 1 passed, read once, 13:48 UTC:** 13.0 ± 3.6 Tetrises a race, against 2. On 3,200 ordinary positions the search 5 ahead prefers another of the three landings 4.9% of the time. As said, that's its own opinion of the best of three, so it is a ceiling and not a forecast. On 1,280 dangerous ones it's 0.037 ± 0.016 Tetrises a move, 7.2% of the time.

**Stop 2 made clearer, 13:52 UTC, before the fit:** the squared error of points and of log risk must each fall for all three kinds, and that of worth for *race* and *danger*. At *any price*, worth is ruled by a few doomed boards at 60,000 Tetrises a life: its correction is 234 Tetrises on average on a trial part, against well under 1 on ordinary race boards. I saw this in a 300-step trial on two small parts, where worth at any price got worse while points got better.

**The control comes first, 14:33 UTC, with the fit running and nothing of it read:** Turbo3's endless player gained nothing from learning on its own search: 0.97 times (0.85–1.10) the lives of the same training without ([results](RESULTS.md#training-the-40-player-on-its-own-search-no-better-than-the-same-training-without)). So the same fit on labels 1 piece ahead, on the very same boards, is made before any race and goes through stop 3 too. **If stop 3 passes but the control does as well (less than two standard errors behind, paired by position file), I ask the coordinator before racing,** as any gain would then come from more fitting on these boards.

**Stops 2 and 3 passed, read once, 15:09 UTC:**

| Held-out boards | Squared correction learned: points | log risk | worth |
|---|---:|---:|---:|
| Race | 16% | 18% | 30% |
| Danger | 34% | 33% | 39% |
| Any price | 27% | 28% | 27% |

With search, the new network chooses otherwise on 2.5% of 40,000 ordinary positions, and gains **1.41 ± 0.61 Tetrises a race** by the old network's look 5 ahead: over the mark of 1, and 2.3 standard errors. That's about a tenth of the ceiling of stop 1. On 10,000 dangerous positions it chooses otherwise on 3.7%: -0.002 ± 0.009 Tetrises a move, so not shown to be worse, but the error is wide. The control is being fitted ([figures](results/dial-teaching/)).

**Closed, 16:05 UTC: the control does as well, so nothing is raced.** Same boards, same fit, labels only 1 piece ahead ([figures](results/dial-teaching/choices.txt), [every changed choice](results/dial-teaching/changed-choices.csv)):

| With search, 40,000 ordinary positions | Chooses otherwise | Gain, Tetrises a race | Variance held by the ten largest |
|---|---:|---:|---:|
| Taught, 3 pieces ahead | 2.5% | 1.41 ± 0.61 | 85% |
| Control, 1 piece ahead | 1.2% | 1.14 ± 0.45 | 88% |
| Taught less control, paired | | **0.27 ± 0.43** | 81% |

On 10,000 dangerous positions the two differ by 0.0001 ± 0.005 Tetrises a move, which says nothing either way.

- **So the search's view isn't shown to add anything,** as with Turbo3's endless player. A difference of up to about 1.1 a race isn't ruled out.
- **Both gains are weak evidence.** They rest on a handful of boards: one position gives each network 1.66 Tetrises, more than any other does. They're also the old network's own opinion, 5 ahead. The playout check of the changed choices (`diallabels play`) is written and tried, but wasn't needed.
- **The hint left over:** one piece ahead is what ordinary training teaches. If the control's gain is real, the dial simply isn't trained out.

**Times (UTC):** stop 1 at 13:50, labels 13:45–14:30, fit 14:30–15:15, stops 2 and 3 by 15:45, races 15:45–16:30.

## Does more time than 100 µs a move still lengthen a life at 40%? (fixed 24 December, 14:25 UTC, before any life or climb at these settings)

By Turbo5, asked by the coordinator. [The 43 million player](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) takes 102 µs a move. Same network (`steady40-61-long`), price (1.81 times its own), pruner (90%, whole search above -10), pieces and build (`SWIFT=2`) for every setting.

| Setting | What's added | µs a move, one short stream, cores busy |
|---|---|---:|
| `3@-16+2x3@-12` | today's, the one to beat | 107 |
| `3@-16+2x3@-14` | two ahead on more boards | 107 |
| `3@-16+2x3@-15` | on many more | 146 |
| `6@-16+2x3@-12` | six landings, not three | 184 |

Two ahead above -15.5 or lower takes over 1,000 µs, as it's then most boards. That's left out.

- **Full lives are too coarse to choose by.** On two seeds each life has an error of about 15%, so a ratio has about 20%, and a gain of 1.15 can't be told from none. **Climbs to log risk -10 are much finer.** The first three settings choose alike above -12, so what they gain should show as fewer climbs from -13 to -10. Climbs are taken over ten seeds, 57 to 66, 20 million pieces a setting, for an error of about 5% on a ratio.
- **Full lives on seeds 57 and 58** for all four, replays 10, 20, 10, 10.
- **The score** is the climbs a piece of today's setting over the setting's own. For six landings, which plays differently above -10 too, that's multiplied by the ratio of the later stages' chances of dying, from the full lives.
- **The pick** is the highest score, if it's at least 1.15. If none is, nothing goes further, and the finding is that these don't pay.
- **The claim comes only from fresh seeds:** the pick and today's setting on 71 to 80 for climbs, with full lives on 71 and 72. It holds if the 95% range of the ratio by climbs is above 1. The lives are given beside it whatever they say.
- **A Tetris rate outside 40 ± 0.5%** over the twenty million pieces is put right by the price and the setting played again. Both are published.
- **Three ahead** is played only if one of the first three reaches 1.15, or if a replay of it turns out cheap.
- **Times a move** are taken on one core with the rest idle, five blocks of 100,000 pieces, turn about, for all of them.
- **Expected:** 1.2 to 1.5 times for the best, in 3 to 4 hours, so by about 18:15 UTC.
- **17:45 UTC, the four are done and none reaches 1.15.** Scores: two ahead above -14 1.01, above -15 1.11, six landings 1.08 (climbs 0.99 times later stages 1.09).
- **Three ahead is played after all, fixed before any of its results count.** On a 200,000-piece trial its climbs took 16 s where today's take 4, and a whole seed about twice today's, so its replay is cheap. `3@-16+3x3@-12`, ×1.81, climbs on 57 to 66. It chooses differently above -10 too, so it's scored like six landings, with full lives on 57 and 58. The same 1.15 mark, and the same fresh seeds if it passes. If its climbs alone gain less than 1.0 times, the lives are skipped and it stops there. By about 20:00 UTC.
- **Done (18:30 UTC): it stops.** Three ahead's climbs are 0.96 times as rare (0.90–1.02), so its lives are skipped. No setting goes to fresh seeds, and 71 to 80 are unused. [Results](RESULTS.md#more-than-100-µs-a-move-a-little-more-not-enough-to-go-on-with).

## Do many networks together know what one doesn't? (fixed 24 December, before any combination was scored)

By Turbo3, asked by the coordinator for a new way at the [0.31 Tetrises](RESULTS.md#twice-the-playout-labels-less-error-the-same-choices) a perfect chooser would add to the 340-piece record.

**Done, 24 December: it stops.** The mixture of all networks is worth +0.022 ± 0.009, under 0.04. [Results](RESULTS.md#do-many-networks-together-know-what-one-doesnt-hardly-002-of-the-031).

**Which positions hold it has been answered:** [boards with holes, and close calls](RESULTS.md#where-the-rest-of-the-headroom-is). What stops it being taught is that [each playout label is mostly luck and says little about its neighbours](RESULTS.md#is-the-rest-learnable-its-real-whoever-plays-on-but-one-cell-changes-it). More labels, weights, inputs, holes counted for more, and paying for the choice all failed.

**The idea.** Labels without luck: what a weighted average of many networks' searches says. The record's largest step, [0.6 points of max](RESULTS.md#taught-by-the-two-5x-networks), came from such a teacher. Averages were last tried [with search](RESULTS.md#averaging-doesnt-help-with-search) on four copies of one family, all weaker than today's, with equal weights and scored by races. Nobody has asked the playouts how much a mixture knows.

- **Step 1, minutes, no new play.** The 15,367 held-out positions already have the values of every network in [`yardstick`](results/playouts/yardstick.csv.gz), [`sees`](results/playouts/sees.csv.gz), [`more-labels`](results/playouts/more-labels.csv.gz) and [`self-play-kept`](results/playouts/self-play-kept-heldout.csv.gz), each searched two ahead. Fit weights so that the mixture's gaps between landings match the playouts' (ridge, its strength chosen inside the training part), on four fifths of the races, and score its choices on the last fifth, five times over. So no position is scored by weights that saw it.
- **Mixtures:** the record and its twin averaged; all networks of the record's family (taught by playouts); all networks; and all, with their own weights on boards with two or more holes.
- **Judged by** worth over the record network by the playouts, Tetrises a race, errors by race. The mixture of all networks decides, the others explain.
- **0.08 or more and three errors clear:** a teacher worth having, and I propose teaching from it. A student keeps perhaps a third, 0.03. **Under 0.04:** the networks share the same blind spots, and this stops. **Between:** reported to the coordinator with an honest price.
- **I expect** about 0.04. The networks mostly learned from the same kind of self-play.
- **Weak point:** relatives of the player that played the positions out are flattered a little. [Playouts by an unrelated player](results/playouts/alike.csv.gz) exist for 2,000 of the positions and are the check if it passes.

## The strongest 340-piece player with time to think (fixed 24 December, before any of its positions was played)

By Turbo3, asked by the coordinator. [Playing close calls out](RESULTS.md#playing-close-calls-out-while-it-plays) 256 times before choosing gained 0.230 ± 0.055 Tetrises a race for about half a second a move, and was set aside as too slow. Someone watching a game can wait that long. So: the strongest player at no more than about **1 second a move on one core**, on average. Its record is a separate one, "with time to think", never set beside the 0.8 ms one as if equal in time.

**Tried since?** No. Only [8 to 32 playouts a landing](RESULTS.md#a-few-playouts-during-play-at-the-closest-calls-no-better-than-more-search), and [plain search at up to 77 times the time](RESULTS.md#what-a-faster-player-buys-tetrises-against-time-a-move), +0.136 ± 0.033.

**What stored playouts say** (6,714 positions, looked at for this plan): once the search's gap is allowed for, three-piece playouts share 0.84 of what ten-piece ones say, with 5.5 times less noise variance and a third of the play. So most of the playouts should be short, with fewer long ones for what comes later.

- **Chooser:** [today's record player](RESULTS.md#two-small-gains-together-0034-tetrises-at-340-pieces-in-the-records-time), with its pruner and wider search on holes.
- **Tuning on positions, not races.** Positions from its own races on seeds used for nothing else. Its choice and up to five rivals within 60 points are each played on many times with the same pieces, luck out, recording the value after 3, 5, 10 and 20 pieces: once by the label player (two ahead, .01), once by greedy play, which is far cheaper. A deeper search's values are kept beside them. Any way of spending playouts can then be tried on the records.
- **The judge is independent:** other pieces, 30 pieces on, by a stronger player (price .002). It chooses nothing. Settings are picked on half of the positions and the figure given is from the other half.
- **Changed after a pilot of 498 close calls (14:58 UTC), before the main positions:** the judge plays at .01 with twice the playouts, not .002, as its noise is what limits the tuning. The players that play on are the label player's search at .03 in place of .01 and greedy play. Greedy play costs 19 times less but explains only a quarter as much of the judge; .03 explains as much as .01 for 2.6 times less work; .1, .3 and 1 fall off in turn.
- **What gets tuned:** lengths and how they're combined; who plays on; how far behind a rival may start; when it's dropped; more playouts where a hole is on offer or two exist; and a deeper search first.
- **Compared at equal time with the old way** (64 and 256 ten-piece playouts, within 35 points), judged on the same positions.
- **Stops** if by about 2.5 hours of tuning no setting shows the old +0.23 on the held-out half.
- **Then one race:** 512 races on blocks 896–897, given for this only, against today's record player on the same pieces, luck out, with plain, Tetris rate, NES score, topping out, average luck and time a move beside it. **It passes at +0.15 or more and over three errors.** Settings are committed before it starts. No partial results are read.
- **First tuning, read 15:58 UTC: not there yet.** 2,336 close calls. On the half used for picking, playouts of 10 pieces with rivals up to 60 points behind and a three-ahead look made +0.27 after 10 pieces and +0.31 after 30, where the old way made +0.14 and +0.18. On the held-out half it's **+0.19 ± 0.06 and +0.18 ± 0.07**, and the old way +0.15 and +0.18. So the lead was mostly luck of the picking, and +0.23 isn't shown. The three-ahead look alone, without playouts, made +0.16 ± 0.06 for a few milliseconds.
- **Second and last try, fixed before its positions are played:** a look four ahead as well (mass .95, about 0.1 s a move), rivals up to 120 points behind two ahead if three ahead leaves them within 35, then playouts to 10 pieces. The weights come from the same positions, five folds by race. One setting is judged: all three looks and 128 playouts a landing. New positions from seeds 31 to 34, 45 minutes. **It goes on to the race at +0.23 or more, averaged over the judge's 10 and 30 pieces**, and stops below. Beside it, deciding nothing: the looks alone, fewer playouts, and the old way.
- **Read 16:43 UTC: +0.203 ± 0.022, under 0.23, so no race.** The looks alone make +0.183 ± 0.021 for a small part of the time. [Results](RESULTS.md#a-340-piece-player-with-time-to-think-a-look-four-ahead-does-nearly-all-of-it). What to do with that is put to the coordinator.

### The look alone, raced (fixed 24 December, 16:57 UTC, before any of its races; approved by the coordinator at 16:47)

The tuning missed its mark, but [the look without playouts](RESULTS.md#a-340-piece-player-with-time-to-think-a-look-four-ahead-does-nearly-all-of-it) showed +0.183 ± 0.021 on positions for a seventeenth of the time allowed. It was picked after that table was seen, so only the race counts.

- **Player:** [`src/lookrace.c`](src/lookrace.c), today's record player, but at a close call it looks three and four ahead, keeping 95% of the pruner's odds. A rival is worth `LOOK=0.130007,-1.2667,1.898,-2.23922`: its gaps two, three and four ahead times the first three, plus the last. Fitted on all 4,092 calls. Checked: on 148 stored calls it picks what the stored values say, and without `LOOK` it repeats the record player's 16 races.
- **Race:** 340 pieces, 1,024 races on blocks 896–899, given for this. Today's record player plays the same pieces, on the same machine in turns. Luck out by taught seed 1. Read once, when all are in. [`tools/lookrace.sh`](tools/lookrace.sh), [`tools/lookrace.py`](tools/lookrace.py).
- **It passes at +0.15 or more and over three errors:** the record "with time to think", always given with its time a move and never set beside the 0.8 ms record as if equal in time.
- **If it's under +0.15 but over three errors:** a real gain confirmed at its own time a move, smaller than hoped for. It's still the strongest 340-piece player we've confirmed, and is described that way, with the mark it missed.
- **Two to three errors:** probably better, not confirmed. **Under two:** no gain shown, and the estimate from positions is said to have been too high.
- **No fresh tuning whatever it says,** and no more races added.
- **Beside it:** plain difference, Tetris rate, NES score, topping out, average luck, and time a move from the races themselves.
- **Expected:** +0.16, error about 0.04. About 6 to 9 core-hours, two hours or so on four cores.
- **If it holds,** the three-ahead look alone goes to the fast player on development blocks, under its own plan.

**Done 24 December, 19:14 UTC: it passes.** +0.174 ± 0.039 Tetrises a race, luck out, 4.5 errors, at 90 ms a move against 1.40 in the same races ([results](RESULTS.md#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time)). The job hit its two-hour limit with 228 of 256 files in and went on from there; nothing was read before all were.

**The three-ahead look alone: dropped before any race, 24 December.** I'd guessed a few ms a move. It takes 14, for an estimated +0.10 that ordinary search already makes in 2.4 to 5.7 ms. See the same results.

- **The race's own cost** at a second a move would be 48 core-hours, 12 on four cores. I'll weigh that when the settings are known: half a second is likelier.
- **I expect** +0.25 to +0.35 in the race. The error should be about 0.05, so +0.15 alone wouldn't pass.

## A network for the long middle of 1,000 pieces (fixed 24 December, 15:20 UTC, before any of its networks was looked at)

Turbo3's idea, given to me (Turbo8) by the coordinator. The record network plans 340 pieces, so with more than that left it's always told 340. That's 660 of 1,000 moves, all at one setting of its clock, and training spent only one move in 340 there. Does a copy that learns only for those moves play them better? It costs no time a move: the copy plays while more than 340 pieces are left, and the record 1,000-piece player takes over.

- **Training:** searching self-play as in [the kept labels](#self-play-that-keeps-the-playout-labels-fixed-24-december-0716-utc-before-any-training-but-timing), from the 340 record network, with the same labels at the same weight (3,000), rate .00003, 6,000 updates, deals 711 and 712. New is `MID=300` in [`src/zen.c`](src/zen.c): clocks run from 340 to 301 and start again on the same board, and at 300 the frozen record network says what a board is worth. So nearly all its boards are from the middle of a long race, never near-empty starts. In a test it dies about once in 20,000 pieces, close to what the race player does in the middle. [`tools/middle.sh`](tools/middle.sh). The network read is the 3,000-update average, as before.
- **Survival:** the 1,000-piece player prices dying (`LATER_WORTH=44`) by an output that was refitted, since self-play's own is far off for a searching player. Self-play spoils that output again. So its 65 weights are fitted anew to say what the record's says, on boards of the middle, everything else frozen.
- **A longer true horizon: left out.** What dying costs after the 340 pieces is already in that price, which follows the pieces really left. Taught into the values it would have to be one fixed price, and it would be learned from a player that looks less far ahead than the one that plays. Networks trained at 500 and 1,000 pieces gained nothing at 1,000 ([results](RESULTS.md#horizon-500-for-long-play)).
- **Control, no training:** `kept-701` and `kept-702`, the same self-play at every clock, used in the middle in the same way. Better than those is what training for the middle alone has to be.

**The gate, by playouts, read once:**

- 1,024 new 1,000-piece races by the 1,000-piece record player, blocks 5,200 to 5,203. From their moves with more than 340 pieces left, a random sample, the same for all four networks. Each network chooses with the record's search, at a price that values as many boards within 1%, set on other positions of the same races.
- Where the choice differs, both landings are played on 30 pieces by the record 1,000-piece player, the same pieces for both, luck out, as [`tools/pruneplay1000.sh`](tools/pruneplay1000.sh) does it, a death counted at 88 points for each later piece. How many positions and playouts is set by a trial on the control networks alone, for an error of about 0.03 a network.
- In Tetrises a race of 660 such moves, errors by race.
- **Go on** if the two seeds' mean is at least +0.06 and more than two errors. Otherwise stop. Races only after asking the coordinator, against whichever 1,000-piece player is the record then.
- **Weak points:** the judge is the record network itself, which leans to its own choices, so a small minus isn't proof of harm. The positions are ones the record reaches, not ones the new player would.

**Changed 24 December, 15:36 UTC, after a trial on the two controls and before any middle network was looked at:**

- 60,000 positions with 64 playouts gave +0.058 and +0.142, but ten moves hold 94% of the variance, the same dangerous boards in both networks. The biggest two are +7,826 and −3,711 points, seven pieces apart in one race. By race they cancel, and the error looks like 0.05 to 0.07 when it's 0.09 to 0.10. So those two numbers say nothing yet.
- So all moves with more than 340 pieces left are used, about 670,000 of them, less the 2,500 that set prices, with 32 playouts each. The error is the larger of the one by race and the one by move, and the share of the ten largest moves is printed beside it. The rule for going on stays as it was.

**Expected:** +0.05 of 72 Tetrises, −0.05 to +0.15. About one chance in three of passing the gate.
**Times (UTC):** training 15:16 to about 17:30, the control's choices and playouts meanwhile on the other two cores, the gate about 18:15.

**Done, 24 December, 17:47 UTC: it stops.** The two seeds' mean is +0.015 ± 0.027, under +0.06, and below the controls' +0.058 ± 0.030. [Results](RESULTS.md#a-network-trained-only-for-the-long-middle-no-gain).

## The 10,000-piece dial grown from the endless player trained twice as long (fixed 24 December, 16:06 UTC, before its training; approved by the coordinator)

The record's network was [grown](#the-high-dial-grown-again-from-a-better-parent-fixed-24-december-0301-utc-before-any-training) from `steady40-54`, 6.2 million Tetrises a life at 40%, in place of a parent with about 3 million. That gave +4.0 ± 1.2 Tetrises over two starts without search, and +3.1 ± 1.2 with it. `steady40-61-long`, the same shape, makes about 13 million. Does the step pay again? By [`tools/grown-dial.sh`](tools/grown-dial.sh), training seed 3.

- **Leg 1,** as before: 11,700 updates, `WAS=.99`, then its own rate table.
- **Gate:** 1,024 races without search, blocks 20-23, luck out, paired with the first regrown dial's stored races at the same point (626.1, `grown` in [gate.csv](results/grown-dial/gate.csv)). **It goes on with a lead of at least 2 Tetrises and more than two standard errors.** Read once, no extra races. The larger of the errors by race and by block-and-part of 64 races is used.
- **Leg 2 is four times as long,** 46,800 updates, the rate falling over the last 2,925. In [teaching the dial](#teaching-the-10000-piece-dial-what-its-own-search-finds-fixed-24-december-1345-utc-before-any-labels-to-learn-from) more fitting alone seemed to help, so it may not be trained out.
- **The parent's share:** a save at 11,700 updates of a long leg still has its full learning rate, so it would look worse than a finished network. So the state just before the rate would begin to fall in a leg of 11,700 is kept and finished at 11,700, about 10 minutes more. Up to there the two are one run.
- **Its own pruner,** and dangerous boards searched whole, as in the endless player. The limit of risk is chosen before the races, on boards on the way to death from its own play, and written here first.
- **Races:** 1,024 with search at the record's time a move, blocks 600-603, against the record player's stored ones, luck out. Expected error 0.9. A lead of more than 2.5 standard errors goes to a proposal for a reserved confirmation; otherwise it stops. If it wins, the finished 11,700 network plays the same races, to split the gain between the parent and the longer leg.
- **Weak points:** one training seed. After leg 2 the last growth's lead shrank. A dial from this parent may die earlier: both regrown dials ended more races early than the larger one.
- **Two seeds, changed 16:18 UTC while leg 1 trains, with no race of either played:** Turbo12 trains a second one, training seed 4, same parent, script and settings, on its own machine. Asked by the coordinator.
  - **The gate is on the two together:** for each race, the mean of the two new dials' Tetrises less the first regrown dial's, luck out. They pass if that leads by at least 2 and by more than two standard errors, the larger of the two kinds as above. Neither is read before both are done; then each is given alone too, deciding nothing.
  - If they pass, each takes its own leg 2 of 46,800 updates. Then both race without search again on blocks 20-23, luck out, and **the better one is the candidate:** it alone gets a pruner and the 1,024 races with search on 600-603. Those blocks play no part in the choice, so its lead there isn't flattered by it.
  - If they fail, both stop.
  - The extra 11,700 finish, for the parent's share, is needed for one seed only: this one.
- **Leg 2 starts gently, changed 24 December, 17:00 UTC, with neither gate read:** both seeds use `RAMP=200`, the learning rate rising from nothing over the first 200 updates. Agreed between Turbo11 and Turbo12.
  - **Why:** seed 4's leg 2, begun early while its gate waited, broke at its restart: 82 deaths in the first 49,600 pieces, where earlier second legs had 1 or 2, and a mean height of 12.34, not about 10.1. It was stopped at about 500 updates.
  - **Likely cause:** a new leg starts Adam without its running averages, and this form of it has no correction for that, so the first steps are about three times too long.
  - **Tested on eight starts** from three dials without the ramp: two broke, both of this new dial. With it, both of those were healthy, and so was the one sound start tried ([the runs](results/grown-dial/restart-jolt.csv)).
  - **A leg 2 counts as sound** if over updates 101 to 1,000 its mean height is within 0.5 of the end of its own leg 1 and its clean deaths stay in single figures. One that fails is stopped, and nothing else is tried before both sessions know.
- **Expected:** 2 to 4 Tetrises. **Times (UTC):** gate about 17:00, leg 2 to about 19:20, pruner to 20:40, races to 21:40.

**The gate fails, read once 24 December, 17:27 UTC, so both seeds stop.** 1,024 races of 10,000 pieces without search, blocks 20-23, paired with the first regrown dial at the same point of its training:

| | Tetrises, luck out | Lead | As played | Ended early |
|---|---:|---:|---:|---:|
| First regrown dial, parent 6.2 million a life | 626.1 | | 626.0 | 144 |
| Seed 3, parent 13 million | 627.5 | +1.4 ± 1.4 | 629.5 | 143 |
| Seed 4, the same | 626.5 | +0.4 ± 1.5 | 630.0 | 130 |
| **The two together** | | **+0.9 ± 1.4** | +3.8 ± 4.0 | |

- **The bar was 2, and more than two standard errors.** A lead of up to about 3.6 isn't ruled out, so this says "not shown", not "no gain".
- **A parent that lives twice as long no longer gives a clearly better dial.** The step before, from 3 to 6.2 million, gave 4.0 ± 1.2. The parent's extra skill is in living long at a 40% Tetris rate; a 10,000-piece race is played near 65 to 70%.
- **Not raced with search,** and leg 2 was never finished by either seed, so nothing here says what longer training would do.
- **Useful for others:** a run started from a finished network can break in its first updates. Turbo12 found it and cured it with `RAMP=200`.
- [Seed 3's races](results/grown-dial/gate-long-3.csv), [seed 4's](results/grown-dial/gate-long-4.csv), read by [`growngate.py`](tools/growngate.py). Networks: `tetris-s24-36-24-96-high-dial-long-{3,4}-leg-1.bin`.

## What did the record dial's second leg of training buy? (fixed 24 December, 17:30 UTC, before its races; approved by the coordinator)

More search, the search's own view and a longer-lived parent have each given nothing clear at 10,000 pieces. Longer training is untested. This is a cheap look before paying for it: the record network, `high-dial-3`, which has had 23,400 updates, plays 1,024 races without search on blocks 20-23 with its own rate table, paired with its own stored races from after the first 11,700 (`grown` in [gate.csv](results/grown-dial/gate.csv)). Luck out, the larger of the errors by race and by part, read once by [`growngate.py`](tools/growngate.py).

- **At least 3 Tetrises, and more than two standard errors:** longer training is worth a plan, 46,800 more updates and two seeds, with whichever price draw wins in Turbo10's comparison.
- **Less:** the present recipe is taken as used up at 10,000 pieces. Each doubling of training usually buys less than the one before.
- **Weak point:** each leg ends with a falling learning rate, and part of any gain may be that second fall and not the length.

**It bought 3.55 ± 1.39 Tetrises, read once 24 December, 17:48 UTC, so longer training is worth a plan.** 629.7 against 626.1 with luck out over 1,024 races, 2.6 standard errors; as played +1.5 ± 4.3. It ended early in 151 races against 144. The ten largest races hold 35% of the variance. [Every race](results/grown-dial/gate-high-dial-3.csv). The lead is only just over the bar of 3, on one training seed, and the second fall of the learning rate may be part of it. The plan waits for Turbo10's comparison of price draws.

## A deeper look at 10,000 pieces, only where it could change the choice (fixed 24 December, 17:31 UTC, before any of its positions; asked by the coordinator)

[Four times the time spread over every move](RESULTS.md) gained the record player 1.4 ± 1.2 Tetrises over 10,000 pieces. At 340 pieces that kind of time bought little too, yet [looking three and four ahead at close calls](RESULTS.md#a-340-piece-player-with-time-to-think-a-look-four-ahead-does-nearly-all-of-it) is worth far more on positions. Does it pay with the dial?

**Seen beforehand:** on 3,200 positions the record network itself thinks the best of its three landings five ahead is worth 13 ± 4 Tetrises a race more than the one it takes. That's its own opinion, so a ceiling. In a timing try on 200 positions, three ahead changed 5 choices and took about 11 ms with other work running; four ahead took 76. No playout of a deeper look's choice has been seen.

- **Positions:** 200,000 fresh ones from the record player's ordinary searched play, a life priced for a random number of pieces left out of 10,000 (`diallabels positions`, kind *race*, seeds 801-1000). Counted per 10,000 moves they give Tetrises a race.
- **The look:** the player's three landings, valued three pieces ahead in place of two, the same network, pruner and share (97%). Every position is looked at, so that how close a call must be can be chosen afterwards from the stored values.
- **The judge:** where the choice changes, the record player plays on from both landings, the same pieces for both, 30 pieces, 24 times, luck out, and the last board is worth what the dial says. So real deaths beyond 30 pieces come in only as its forecast.
- **Dangerous boards apart:** the 10,000 of *danger* made for [teaching the dial](#teaching-the-10000-piece-dial-what-its-own-search-finds-fixed-24-december-1345-utc-before-any-labels-to-learn-from), judged the same way. They're not in the total, being far commoner there than in play. Within the 200,000, the gain is also split by how much the board stands to lose.
- **Errors:** the larger of by file and by position. The ten largest positions' share of the variance is read before the gain. **Over a half and the result is unsettled:** then 200,000 more positions are added, once.
- **It passes with at least +3 Tetrises a race and more than two errors.** Expected error about 1.
- **How close:** the smallest limit on the gap two ahead, of 10, 20, 40, 80 and 160 points, that keeps 90% of the gain on odd files. Its gain on even files is the figure to go by. Then the time a move is known, and I propose a race, with its size and cost.
- **Four ahead comes after,** on the positions within that limit, if three ahead passes, or if it's above 0 by two errors but under 3. If three ahead isn't above 0 by two errors, it all stops.
- **My guess:** +2 to +4, so it may miss.

**Unsettled at first, 19:06 UTC, the gain unread:** the ten largest of 200,000 positions hold 63% of the variance (on dangerous boards 76% of 10,000). So 200,000 more are being made, seeds 1001-1200, as fixed above. **One thing added, still without the gain or any sign seen:** boards of band 3 and up, which stand to lose at least .8 of a Tetris, are 2% of positions and hold 53% of the squares. All their changed choices, in both halves and whatever they showed, get 240 more playouts on other pieces, pooled with the 24. Choosing by band and not by result keeps that fair. If the ten largest still hold over half after both, the answer is "unsettled" and it stops there.

Tools: `look` and `play` in [`diallabels.c`](src/diallabels.c), [`tools/deeperlook.sh`](tools/deeperlook.sh), [`tools/deeperlook.py`](tools/deeperlook.py).

**Three ahead passes, read once 24 December, 20:36 UTC: +5.18 ± 0.45 Tetrises a race on positions,** 400,000 of them; the ten largest now hold 43% of the variance, so it counts as settled ([results](RESULTS.md#a-deeper-look-at-close-calls-at-10000-pieces-5-tetrises-a-race-on-positions)). By the rule the limit is 160 points: on odd files 80 keeps 89.7% of the gain, just short of 90. At 160 the even files give +4.83 ± 0.53. Four ahead, within 160, is running on the first 100,000 positions.

**Four ahead, 24 December, 22:33 UTC:** 2.0 ± 0.6 more than three ahead on the same 100,000 positions, for 63 ms more a move. Too slow to race, so it stops here.

### The race of the deeper look (fixed 24 December, 20:38 UTC, before any race with it but a few to try the program)

Turbo1 runs it; it's read once, when all 1,024 races are in, with [`tools/moregate.py`](tools/moregate.py).

- **Player:** the record player, same network, pruner and share. When a rival among its three landings is less than 40 points behind two ahead, all such rivals are looked at three ahead, and the best is played. [`src/lookrace.c`](src/lookrace.c), Turbo3's, with `LOOK=0,1,0,0 MARGIN=40 TOP=3 DEEP=.97`. Without `LOOK` it replays a race of the record player move for move.
- **Why 40 and not the rule's 160:** it asks on 25% of moves in place of 65% and keeps most of the gain: +4.54 ± 0.50 on even files. Chosen after seeing the table, but every limit from 20 up gave 3.8 or more on both halves.
- **Races:** 1,024 of 10,000 pieces, blocks 600-603, against the record player's stored ones, luck out. Expected error 0.8. One command: [`tools/deeprace.sh`](tools/deeprace.sh). A first timing gave 1.98 ms a move against 1.11, with other programs running, so nearly twice as long; it's measured again on a quiet core.
- **It passes with at least +2 Tetrises and more than 2.5 errors,** the larger of by race and by part. Then it and a version at the record's own time a move both go to fresh reserved blocks. The settings of that second one are chosen from positions meanwhile, not from these races.
- **Expected:** +3 to +5. Races give less if the player errs in ways the judge, the same network, can't see.

**The first run of this race was of a broken player, found 24 December, 22:37 UTC, after reading it.** It lost by 11.2 ± 2.3 Tetrises, ending 119 of 1,024 races early against the record player's 76. The cause is in `src/race.c`: built to remember values (`MEMO`), a dial's search valued a finished board at 0 instead of a death's price. The record player is raced without `MEMO`, so its races stand. My check replayed one race, in which nothing dangerous happens. Now the build has to repeat two races in which the record player dies as well, and with the look on, six races that end early or late are the same move for move with `MEMO` and without. The broken races are kept in [`deeper-40-broken.csv`](results/grown-dial/deeper-40-broken.csv).

**It's run again, repaired, with nothing else changed:** same settings, blocks, opponent and rule, fixed 22:39 UTC before any repaired race but those six. They were chosen for having died early with the broken look.

**Passes, read once 24 December, 23:58 UTC: +3.7 ± 0.8 Tetrises a race** ([results](RESULTS.md#looking-three-ahead-at-close-calls-beats-the-10000-piece-record-player-at-nearly-twice-its-time)). So the version at the record's own time goes to the fresh blocks, below.

### The record player's half of a 10,000-piece confirmation (fixed 24 December, 22:56 UTC, before any of its races; asked by the coordinator)

**Reserved: blocks 948–963,** 4,096 races. No plan, result or stored race file has them. Turbo2 plays the [record player](RESULTS.md#the-regrown-dial-with-wider-search-confirmed-at-10000-pieces) there now, before a challenger is named: its usual build, without `MEMO`, with the luck by the usual judge, as in blocks 600–603. If the deeper look above passes its repeated race, it plays the same blocks. If not, they wait for the next challenger.

- **The rows are stored unread,** in parts, in `results/grown-dial/record-*.csv`. Turbo2 plays blocks 948-959 and Turbo1 960-963. Nobody should read a score from them until a challenger's rule is fixed here, as knowing this player's luck could sway that rule.
- **Checked first:** the three stored races of blocks 600–603 that `tools/deeprace.sh` replays, two of them ending early, come out the same on this machine, luck included.
- **Script:** [`recordrows.sh`](tools/recordrows.sh).

### The deeper look at the record's own time (fixed 24 December, 20:58 UTC, before any forecast or playout for it)

The look costs about as much again as the whole search. Two savings pay for it, both in [`src/lookrace.c`](src/lookrace.c):

- **Search only what is close.** Landings more than `FIRST` points behind the best by the network alone aren't searched, and a landing with no rival left is played at once. With `FIRST` out of reach it plays the same race move for move.
- **Keep fewer replies:** a share of .97, .9, .8 or .7, two and three ahead.

Steps, on the 400,000 positions already there:

1. **Forecast** for every setting on odd files ([`tools/closeonly.py`](tools/closeonly.py)): what three ahead at .97 says of its choices against the record player's. No playouts. It leans towards .97, which is its own judge.
2. **Time** of the best ones, in races on block 62, in turns with the record player. Only those within 3% of its time stay in.
3. **Playouts,** as for the look itself, on odd files for the three best forecasts that are in time. The best by playouts is taken.
4. **Its gain is read on even files alone,** luck out, with the check of the ten largest moves. At +2 Tetrises or more and over two errors it's a candidate for reserved blocks. Below that it isn't raced.

**Changed 24 December, 21:00 UTC, after forecasts on 18 odd files and before any playout:**

- **Risky boards are always searched in full.** Skipping landings lost 9 to 28 Tetrises by forecast, most of the smallest loss on the 2% of boards that stand to lose 0.8 of a Tetris or more. With those exempt, `FIRST=300` saves 22% of the searching for a forecast 0.2.
- **The share three ahead can differ** from the share two ahead.
- **Eight settings go to playouts, not three,** as only about two choices in a thousand need new ones: the best forecasts in time, with limits set finely enough to use the time up, and at least two each from `FIRST` 300 and 200 and from a share of .9. The rest of the rule stands: chosen on odd files, read on even ones ([`tools/closejudge.py`](tools/closejudge.py)).

**Chosen on odd files, 24 December, 22:01 UTC: share .97, `FIRST=250`, limit 13,** at +3.6 ± 0.6. All eight gave +2.5 to +3.6, so the choice hardly matters. Ten positions hold 65% of the variance there, so the figure isn't settled. Only this one is judged on even files.

**Passes on even files, read once, 22:05 UTC: +2.4 ± 0.5 Tetrises a race,** luck out, ten largest moves 48% of the variance, so settled. Always looking three ahead gives +4.9 ± 0.6 on the same files. It's a candidate for reserved blocks, if the race of the plain version agrees and its time holds on a quiet core: `MARGIN=13 FIRST=250 tools/deeprace.sh OUTDIR time`.

### Confirming the deeper look on fresh blocks (fixed 24 December, 23:00 UTC, before the repaired race above is read and before any race of this version)

**Only if the repaired race of the plain version passes its rule.** The question: does the deeper look make a new record player at 10,000 pieces, at the record's own time?

- **Player:** the record player with `MARGIN=13 FIRST=250`, everything else as in [`tools/deeprace.sh`](tools/deeprace.sh). It took 0.97 times the record player's time on Turbo1's quiet machine.
- **Races:** 4,096 of 10,000 pieces, blocks 948-963, given out by the coordinator and never used before, against the record player's on the same pieces, played by Turbo2. Nobody looks at a score of either until both are complete. Read once.
- **The test:** Tetrises a race, paired, luck out. **It's the new record player if it leads by more than 2.5 standard errors,** the larger of by race and by part of 64 races. Expected error 0.4, expected lead 2.4 from positions, less if the player's mistakes are the judge's too.
- **Given beside it:** the lead as played, NES score, and races ended early for both. If the plain lead is negative by more than two of its own errors, that is said in the first line and it's no record.
- **Check of the program first:** it has to make the same moves with `MEMO` and without in ten races, some of which end early. *(Done, 23:02 UTC: the same in all ten, two of which end early.)*
- **The figure found here is the one to quote,** not the one from positions.
- **Started before the repaired race was read,** 23:46 UTC, by the coordinator's word, so that no cores stand idle. Turbo1 plays this version, four parts of 1,024, pushed unread. If the repaired race fails its rule, it stops after the part it's on and what's played decides nothing.

**Passes, read once 25 December, 02:20 UTC: a new record player at 10,000 pieces, +2.6 ± 0.4 Tetrises a race,** 6.3 errors, on all 4,096 races ([results](RESULTS.md#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces)). Blocks 948-963 now count as used at 10,000 pieces.

## 46,800 more updates for the 10,000-piece record dial (fixed 24 December, 17:52 UTC, before any of its training; approved by the coordinator)

[The second 11,700 updates bought 3.6 ± 1.4 Tetrises](#what-did-the-record-dials-second-leg-of-training-buy-fixed-24-december-1730-utc-before-its-races-approved-by-the-coordinator) without search, so the dial isn't trained out. This is one leg of 46,800 more, from the record network, three times all it has had.

- **Training:** `RAMP=200 MORE=46800 tools/grown-dial.sh models/tetris-s24-36-24-96-high-dial-3.bin SEED OUTDIR more`, seed 5 on Turbo12's machine and 6 on Turbo8's. Turbo8 starts at once with the present way of drawing prices, and starts again if the other way wins. The rate falls over the last 2,925 updates, as in the legs before. The prices to train at are drawn by whichever way wins Turbo10's comparison, or as now if neither is clearly better; that goes in here before the start.
- **If the new way of drawing prices wins (18:36 UTC, before any of these networks is raced; the coordinator's word):** its first seed gave +3.4 ± 1.3, in the middle, so its second decides, about 18:50. If it wins, both gate seeds are trained with it: 5 and a new one, 7, not 6. Seed 6, already well along with the present way, finishes and plays the same races as a separate reading of longer training alone. It has no part in the gate or in picking the candidate. If the new way doesn't win, nothing changes: 5 and 6 are the gate.
- **The new way won, narrowly, 18:47 UTC:** +2.2 ± 0.9 over two seeds, by Turbo10's rule ([results](RESULTS.md#training-the-10000-piece-dial-at-its-races-prices)). So seeds 5 and 7 are the gate, both with `RACE_DRAW=.9` and the record network's own rate table, `RATES` set to the whole path of `results/grown-dial/rate-table-leg-2.csv`. Both have to be set again after a restart. Seed 6 is the separate reading: what length alone buys. Turbo12 trains 5 from about 18:50 and Turbo8 trains 7 from about 19:30. Of the gain expected below, only about 1 Tetris should come from the way of drawing prices, as its clean repeat gave +1.0 ± 1.3.
- **Sound start:** over updates 101 to 1,000 the mean height is within 0.5 of 10.3, with at most 20 clean deaths, and at most 10 in the first 100 updates. If not, stop and say so. *(Loosened at 17:50 UTC, before any log was looked at. Single figures would have stopped healthy runs of this dial, which had 10 and 13 there; a broken start had 82 in its first 100. Turbo12's figures.)*
- **Gate:** each network with its own rate table, 1,024 races without search on blocks 20-23, luck out, paired with [the record network's](results/grown-dial/gate-high-dial-3.csv). **The mean of the two, race by race, must lead by at least 2 Tetrises and more than two errors,** the larger of by race and by part. Read once, both together, by [`growngate.py`](tools/growngate.py).
- **Is length still paying?** Both seeds' networks as they stood at 11,700 and 23,400 updates play the same races after the gate is read. They were still at the full learning rate, so they're compared with each other only, not with the finished ones. This decides nothing here.
- **If the gate passes, the better seed on blocks 20-23 is the candidate.** Being picked there flatters its lead there, so only the next races give the size of the gain. It gets its own pruner, checked on dangerous boards, then 1,024 races with search on blocks 600-603 at the record's time a move, against the record player's stored ones. More than 2.5 standard errors goes to a proposal for a reserved confirmation.
- **If it fails,** this recipe is taken as used up at 10,000 pieces.
- **Expected:** 2 to 4 Tetrises without search.

**The gate is now with search, on three seeds (20:15 UTC, 24 December, before any of these networks has been raced; the coordinator's change). This replaces the gate, the pick and the races above.** Turbo10's network trained at race prices led by 3.4 ± 1.3 Tetrises without search and by [0.5 ± 0.8 with it](RESULTS.md#training-the-10000-piece-dial-at-its-races-prices-nothing-left-of-it-with-search). So a gate without search misleads, and with search the error is smaller too.

- **Three trials of one thing:** as that way of drawing prices makes no difference with search, seeds 5, 6 and 7 all count alike as 46,800 more updates. 5 and 7 drew prices the new way, 6 the old.
- **Races:** each finished network with its own rate table and its own pruner, made as Turbo10 made its last one, at the record player's setting (best 3 two ahead, 1 reply, 97% of replies kept). 1,024 races on blocks 600-603, against the record player's stored ones (`grown97` in [new-pruner-97.csv](results/grown-dial/new-pruner-97.csv)), luck out. Time a move is measured beside the record player's on the same machine before the races; if it's more than 3% off, the share kept is set by time alone, first. All three seeds use Turbo10's script, `tools/dial-search-races.sh`.
- **The rule:** the mean of the three, race by race, must lead by **at least 2 Tetrises and more than 2.5 standard errors,** the larger of the errors by race and by part of 64 races. Each seed is given beside it, and how far the seeds differ.
- **If it passes,** the best of the three goes to fresh reserved blocks, given out by the coordinator, and only those give the size of the gain. **If not,** this recipe is taken as used up at 10,000 pieces.
- **Read once, all together,** by Turbo11 with [`moregate.py`](tools/moregate.py). Turbo10 races seed 6, Turbo12 seed 5 and Turbo8 seed 7. Nobody looks at a score before the reading; row counts, times and errors in the program are fine.
- **Dropped:** the races without search, and the special pruning of dangerous boards. The saves at 11,700 and 23,400 are only raced if the gate leaves a question they'd answer.
- **Expected:** 1 to 3 Tetrises, so it may well miss. The second 11,700 updates bought 3.6 ± 1.4, but that was without search too.

**Fails, read once 24 December, 22:17 UTC: +1.0 ± 0.8 Tetrises for the mean of the three,** against 2 needed. By the rule the recipe is used up at 10,000 pieces, and no seed goes to reserved blocks ([results](RESULTS.md#46800-more-updates-for-the-10000-piece-dial-no-clear-gain-with-search)).

## Could the 40% player learn from its own play on dangerous boards? A ceiling first (fixed 24 December, 18:45 UTC, before any position that counts)

By Turbo5, asked by the coordinator. At 340 pieces the record network gained from [playing close calls out and fitting to them](RESULTS.md#four-times-the-labels). For the [43 million player](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) nobody has looked at how much there is to learn that way.

**Tried already, and different:** [a bank of the player's own risky boards](RESULTS.md#training-on-the-players-own-risky-boards) for small survivors, by self-play and not playouts: no gain shown. [Training the 40% player on its own search](RESULTS.md#training-the-40-player-on-its-own-search-no-better-than-the-same-training-without): no better than the same training without. The [10,000-piece dial taught what its search finds](#teaching-the-10000-piece-dial-what-its-own-search-finds-fixed-24-december-1345-utc-before-any-labels-to-learn-from): its control did as well.

**The question:** if every choice on boards at log risk -12 and above were as good as playouts can tell, how much longer would a life be, at the same Tetris rate?

- **Positions:** the player's own replays towards death, from the stored starts of seeds 53, 54, 57 and 58, each played on twice more on new pieces. They come in four stages: from -13 to -10, on to -7, to -4, and to death. In each, about 450 of the moves above -12 are drawn, more often the riskier they are, and weighted back.
- **Choices:** the landing the player takes, with all its search, and its four best rivals by the network's own value, if their log risk is up to 1.5 above the best one's.
- **Playouts:** all five on 64 lots of pieces first. The two best rivals go on, unless their chance of dying looks over three times the player's own. Then 384 more, the same pieces for each, played by the same player for 10 pieces, or until the log risk is down to -14 or up by 3, or it dies. The chance of dying is then read from the network's risk, put right by what the stored replays say: it is 0.7 to 0.9 of the forecast at the four levels.
- **Two savings, tried on 20 positions for time and noise only:** ending at 10 pieces has under half the noise of playing to the end. In the playouts the pruner is on everywhere, which is 3 to 4.5 times faster; of 34 landings' chances, all but one were within about 10% of the full player's.
- **Tetrises at the player's own price.** A landing is worth its points less price times the chance of dying. What a choice gives up or gains in points counts as deaths at that price, so the answer is for an unchanged rate.
- **Noise in the choosing:** the choice is made on half of the 384 and scored on the other half, both ways round. So it can't flatter itself. It misses gains too small for 192 playouts to see, so it's also read with 48 and 96, to show whether it's still rising.
- **From moves to lives:** G is the share of a death's chance saved, added up over the moves on the way to it. A life is then about e^G times as long. That's right for many small savings. For a few large ones it can be some way out, so 1/(1 - G) is given beside it, where G is under 1.
- **The rule:** on to a plan for the lesson only if e^G is **at least 1.5 and G is over three standard errors from none**. If e^G is under 1.5, it stops. If it's under 1.5 but still rising so fast with more playouts that 1.5 is in sight, I say so and the coordinator decides. Errors are by start, drawn again 2,000 times. The share of variance held by the ten largest moves is printed, and each stage's part.
- **Weak points:** the network's own risk 10 pieces on is trusted, so what it misjudges for longer isn't seen. And a network never keeps all a ceiling holds: [about a sixth](RESULTS.md#can-a-network-learn-what-the-playouts-know-a-sixth-of-it-and-slowly) at 340 pieces. A sixth of a 1.5 ceiling is a life about 1.07 times as long.
- **I expect** e^G of 1.2 to 1.6. Rivals looked clearly worse than the player's choice on most of the trial positions. Done by about 20:45 UTC.

Program: [`dangerroom.c`](src/dangerroom.c), driven by `tools/dangerroom.py`.

**Done, 24 December, 21:48 UTC: it stops, with no lesson.** Choosing by 192 playouts gives e^G 0.42 (0.30–0.61), G -0.86 ± 0.19. It rises with more playouts, but an estimate made afterwards puts a perfect learner at about 1.07 (1.02–1.28), so 1.5 isn't in sight. My guess of 1.2 to 1.6 was too high, and the run took an hour longer than I said. [Results](RESULTS.md#learning-from-its-own-play-on-dangerous-boards-too-little-there-to-learn).

## One curve of Tetrises against time at 340 pieces, and is the look a better use of time than plain search? (fixed 24 December, before any of its races; asked for by the coordinator at 19:27 UTC, who gave blocks 896–899 again for it)

[The look four ahead](RESULTS.md#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) made 0.174 ± 0.039 more Tetrises than today's record player, for far more time. Would today's player do as well with plain search and that time? The [last curve](RESULTS.md#what-a-faster-player-buys-tetrises-against-time-a-move) was the previous record player's, on other blocks.

- **Player:** today's record player, plain search up to three pieces ahead, only the settings below changed. The price on boards with holes stays about 0.66 of the other, as now.
- **Races:** the look's own, 1,024 on blocks 896–899, luck out by taught seed 1. The usual setting and the look were played there already. Cheapest first. [`tools/timecurve.sh`](tools/timecurve.sh).

| Name | Kept (with holes) | Replies | Price (with holes) | ms a move, trial |
|---|---|---:|---|---:|
| 0.2 | .7368 (.8336) | 3 | .006 (.004) | 0.21 |
| 0.4 | .7368 (.8336) | 3 | .0022 (.00145) | 0.40 |
| usual, played | .7368 (.8336) | 3 | .000425 (.00028) | 0.86 to 1.04 |
| 2.4 | .95 (.95) | 3 | .0004 (.000264) | 2.2 |
| 6 | .95 (.95) | 3 | .00005 (.000033) | 5.6 |
| 20 | .95 (.95) | 6 | .00001 (.0000066) | 20 |
| the look's time | .98 (.98) | 12 | .00000625 (.0000041) | about 66 |
| the look, played | | | | 65 |

- **How they were set:** by time only, on block 60, one job at a time, with no score looked at. .95, and .98 with 12 replies, are from the last curve. The last price is read off between two timings, 71 ms at .000005 and 93 at .0000025.
- **The question:** the look less plain search at its time, same races, luck out. **More than three errors ahead:** the better use of the time. **Two to three:** probably. **Under two either way:** not told apart, and I say so. **Behind by more than two:** plain search is as good or better, and the record with time to think should be raced again with it.
- **What it can't show:** the error should be about 0.04, so a lead under about 0.1 won't be settled. I expect 0.04, so most likely it isn't. More likely the answer is an upper limit on how much better the look could be.
- **Plain search here is one way of spending the time,** picked without trying others at this length.
- **Reading:** each setting once, when its 1,024 races are in. Early ones may go in the morning's digest. Nothing is changed or added for what they say.
- **Times** are taken again at the end, one job at a time, all settings and the look in turn, on 16 races of block 60. If plain search's time is off from the look's by over 10%, it's said beside the answer.
- **Plot:** Tetrises against time, as AVIF, with the numbers as CSV in `results/time-curve/`. Room below 0.2 ms for a faster player on the same races later.
- **Cost:** about 12 core-hours, three hours on four cores. Most is the last setting.

**The coordinator's wish, sent 19:27 UTC and read after the start:** the last setting is a point on the curve, not a verdict. It's to say whether the look is far better, far worse or about level. The words above still say how it's described.

**Partial, 24 December, 20:58 UTC,** all but the last setting (times from the trial): less the usual setting, −0.206 ± 0.041 at 0.2 ms, −0.101 ± 0.039 at 0.4, −0.044 ± 0.032 at 2.2, +0.054 ± 0.035 at 5.6 and +0.096 ± 0.035 at 20.

**Done, 24 December, 23:52 UTC:** ordinary search at the look's time makes +0.067 ± 0.035 over the usual setting, and the look is 0.106 ± 0.037 ahead of it, 2.9 errors: probably the better use of the time. Turbo2's fast players joined the curve at the coordinator's wish, timed here. [Results](RESULTS.md#one-curve-of-tetrises-against-time-at-340-pieces-past-1-ms-more-time-buys-little).

## Does a look at close calls pay at 1,000 pieces? (fixed 24 December, 22:00 UTC, before any of its choices or playouts was looked at; asked by the coordinator)

By Turbo12. At 10,000 pieces [looking three ahead only when a rival is close](RESULTS.md#a-deeper-look-at-close-calls-at-10000-pieces-5-tetrises-a-race-on-positions) is worth 5.2 ± 0.5 Tetrises a race on positions. Is it at 1,000, for the [record player](RESULTS.md#1000-pieces-confirmed), and is it a better use of the time than ordinary search?

**Why it may not carry over.** The 10,000-piece player looks two ahead at three landings and stops, so three ahead is new to it. The 1,000-piece player already looks one to three ahead wherever that seems worth the time, by the same kind of search as at 340 pieces, with the same network and plan. There [three ahead at close calls](RESULTS.md#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) gave an estimated +0.10 for 14 ms a move, which ordinary search makes in 2.4 to 5.7. But that look asked about rivals up to 120 points behind and revalued every landing two ahead to find them. This one takes rivals from the scores the search already has, asks only within small limits, and so costs far less.

- **Positions:** all 1,007,690 moves of 1,024 new races by the record player, blocks 5,210 to 5,213, which nothing has used. So a sum over them is Tetrises a race.
- **The look:** the player's choice and its rivals within 2.5, 5, 10, 20 or 40 points in the search's own final scores, nine at most, valued three ahead. The best is played. Three shares of the pruner's odds are kept there: the player's own (.7018, or .92 with a hole), .9 and .97. The player's own share is also tried to 80 points.
- **Ordinary search in the same time, on the same positions:** keeping more replies (.85 with .96 on holes, and .95 with .97), keeping .95 and .98 at half the price, and half the price alone.

| Timing try, 640 positions, one core | ms a move |
|---|---:|
| Record player | 1.21 |
| Look, own share, within 10, 20, 40, 80 | 1.19, 1.26, 1.41, 1.89 |
| Look, .9, within 2.5, 5, 10, 20, 40 | 1.32, 1.37, 1.47, 1.82, 2.40 |
| Look, .97, the same | 1.39, 1.48, 1.69, 2.39, 3.53 |
| Half the price; .85; .95; .95 at half the price | 1.54; 1.80; 2.64; 3.71 |

- **The judge:** where any setting chooses differently, every landing chosen is played on by the usual cheap player, the same pieces for all, 30 pieces, luck out, a death at 88 points for each later piece. 16 times on dangerous boards (13 rows or 5 covered gaps after a landing) and 8 on calm ones, [Turbo8's saving](RESULTS.md#fewer-playouts-on-calm-boards-and-more-positions).
- **Errors:** the larger of by race and by position. The ten largest positions' share of the variance is printed; over a half counts as unsettled.
- **The bar, both parts:** (1) more than ordinary search makes in the same time on these positions, read straight between the settings above in time; (2) at least the rate [measured in races](RESULTS.md#in-equal-time-on-todays-build) for the previous best, +0.23 for 0.51 ms more, so 0.045 for each 0.1 ms.
- **The rule:** of the 16 looks, the one with the largest lead over ordinary search on half of the races is picked, and read on the other half. **It's worth proposing a race only if that lead is over two errors and it clears (2), and it's settled.** All 16 are printed over all the races too, but the best of those is flattered.
- **No races.** The table goes to the coordinator first.
- **Weak points:** the judge is the same network, and leans to the player's choices. What looks and ordinary search share of that cancels between them. Times are from an empty memory for each position, a little slower than in play, alike for all.
- **Expected:** gains of 0.05 to 0.2 and a lead of about 0, with an error near 0.045 on half the races. I think it's more likely to miss than to pass. Done by about 00:15 UTC.

**Seen in a try of the programs, 24 December, 22:00 UTC, before the full run and with no gain read:** on the 640 timing positions the looks change one choice at most, and so does each ordinary setting. The search has already looked three ahead at nearly all its closest rivals, so at its own share the look finds the same values again, and at .97 they move by a few points. So I now expect less, gains under 0.1. The rule stays as it is.

Programs: [`src/closelook.c`](src/closelook.c), [`tools/closelook.sh`](tools/closelook.sh), [`tools/closelook.py`](tools/closelook.py).

**Done, 25 December, 00:20 UTC: it misses, so no race is proposed.** Picked on one half of the races and read on the other, the best look is +0.012 ± 0.011 over ordinary search in the same time, or −0.011 ± 0.026 with the halves swapped. None of the 16 makes 0.045 for 0.1 ms. [Results](RESULTS.md#a-look-at-close-calls-doesnt-pay-at-1000-pieces). The plan and the note above were written a few minutes before the 22:00 they give. The run was stopped once by a time limit and went on from its finished parts.

## How small can the 40% endless network be? (fixed 24 December, 21:59 UTC, before any of its starts)

By Turbo5, asked by the coordinator. The [43 million player](RESULTS.md#43-million-tetrises-a-life-at-a-40-rate-for-about-100-µs-a-move) has 115,670 weights, and [318,862 did no better in equal time](RESULTS.md#a-larger-network-318862-weights-longer-lives-but-the-time-is-better-spent-on-search). A small one would matter for phones.

**What's known already:**

- **[Tetrises per life against size](RESULTS.md#tetrises-per-life-against-size),** by an older recipe: at a 36–38% rate without search, 13,342 weights make about 89,000 Tetrises a life and 51,898 about 450,000. With the best three judged one ahead on risky boards, 13,342 make 508,000 to 579,000. Nothing there is at equal time, or at a held 40%.
- **[37,238 weights by today's recipe](RESULTS.md#columns-or-size-both-and-size-more)** has been tried, and is a good sign of the answer: 893,000 a life in the benchmark's 33 µs, where the benchmark makes 4.6 times as many (3.6–5.8). That was one ahead and without a pruner. More time and a pruner, which are new here, could narrow it.

**Networks,** by the recipe of [`steady40-61-short`](RESULTS.md#one-stage-from-random-weights-held-at-a-40-tetris-rate), 19,500 updates, `SWIFT=1 ALL=19500 tools/endless40.sh`:

| Name | Filters / rows / columns / hidden | Weights | |
|---|---|---:|---|
| Benchmark | 24/36/24/96 | 115,670 | `steady40-61-short`, the opponent |
| Middle | 16/24/16/64 | 51,898 | to train |
| 37,000 | 14/22/16/48 | 37,238 | `steady40-92-short`, there already |
| Small | 8/12/8/32 | 13,342 | to train |

- **Starts:** 4,000 updates each, seeds 61, 111, 112, 113, a core each. The lowest that counts goes on, by the benchmark's rule: at least 20% of cleared lines as Tetrises, and at least half of those in columns 1 and 10 together. If none counts, 114 to 117 with `EDGE=1`; then the largest share in columns 1 and 10, reported as that.
- **Price:** each at its own that gives 40.0 ± 0.5% at the setting played, 2 million pieces of play seed 61.
- **Two budgets, 0.07 and 0.1 ms a move** (within 5%), on one core with the rest idle, `SWIFT=2`, fixed before any life. One ladder of search for all, climbed until the time is used up: the best three judged one ahead on more and more boards, then on all of them, with two ahead (three replies) on the riskiest, as the 43 million player does, and then on more. Networks read risk on different scales, so thresholds are found for each.
- **Pruner:** Turbo9's, unless offline it keeps less than 95% of the search's gain on a smaller network's risky boards. Then that network gets its own, made the same way, or plays without if that lets it search more in the time.
- **Lives:** [`searchlives.py`](tools/searchlives.py), replay seeds 71 and 72 for everyone first, each from risk levels it can reach. A size goes on to 73 to 80, with the benchmark, only if its 95% range after two reaches above 0.87. If that takes more than 12 core-hours in all, I ask first.

**What the ratio to the benchmark's Tetrises a life will mean, at each budget:**

- **Better:** at least 1.15, with the 95% range above 1.
- **As good:** the range above 0.87.
- **Worse:** the range below 0.87.
- **Otherwise not settled,** and I say so. Ten seeds give a ratio an error of about 10%, so a truly equal network would most likely end here.

**Also, with no opponent:** the small network's lives at its natural speed, without search by direct play, and with its usual search (best three above a line that 2 to 4% of moves pass), with the time of each.

- **Weak points:** one finished network a size, so training luck isn't in the ranges. Lives are replay estimates. The times are from this machine's wide vectors, and a phone's could favour small networks more or less.
- **Expected:** both worse at both budgets: the middle one at 0.3 to 0.6 of the benchmark, 37,000 at about 0.3, the small one at 0.05 to 0.15.
- **Cost:** about 4 core-hours of training and 8 of judging, so about 12, by about 02:00 UTC.

**Taken over by Turbo14, 25 December, 04:00 UTC,** with the networks trained and no life read. Settings are those in [`smallnets.sh`](tools/smallnets.sh), [checked](results/small-endless/checks.csv) at 04:23 UTC before any life:

| Network | About 0.07 ms | Time, rate | About 0.1 ms | Time, rate |
|---|---|---|---|---|
| 115,670 | best 3 above -14.985 | 82.2 µs, 40.2% | best 3 above -15.03 | 107.0 µs, 40.4% |
| 51,898 | above -13.946 | 80.0 µs, 40.3% | all, two ahead above -12.8 | 104.4 µs, 40.4% |
| 37,238 | above -11.785 | 78.7 µs, 40.0% | all, two ahead above -11.297 | 108.5 µs, 40.3% |
| 13,342 | all, two ahead above -11.3 | 81.0 µs, 39.9% | all, two ahead above -11.982 | 104.0 µs, 39.9% |

Times are six rounds in turns on one idle core of a slower machine than the budgets were named on, evened out by each round's mean, with errors of 1 to 3.5 µs. All are within 5% of each other. Rates are 2 million pieces of play seed 61. The coordinator agreed to 12 to 20 more core-hours for seeds 71 and 72, and is asked again before 73 to 80.

**An extra benchmark setting, added 25 December, 06:10 UTC, after reading seeds 71 and 72.** It changes none of the marks or verdicts above. At about 0.1 ms, 51,898 weights came out at 1.15 times the benchmark (0.86–1.54), not settled. But there the ladder gives the benchmark only more boards judged one ahead, and that took it from 12.0M to just 12.4M Tetrises a life, while 51,898 already looks two ahead on its riskiest boards. So the benchmark may simply be spending its time badly.

- **The setting:** the benchmark's search at 0.07 ms, one ahead above -14.985, with two ahead (three replies) above a line as low as the time allows. The line is set by time alone, to within 5% of 51,898's in turns on one idle core, and the price by the rate on play seed 61, 40.0 ± 0.5%. Both before any life.
- **Lives:** seeds 71 and 72, as for the rest.
- **If its Tetrises a life over 51,898's has a 95% range above 1,** I stop: that network isn't as good in equal time, and seeds 73 to 80 are skipped.
- **If not,** seeds 73 to 80 for 51,898 and whichever benchmark setting has the longer life after two seeds, at 0.1 ms only. The result is then read on those eight by the marks above, as the first two chose what to run. The coordinator has agreed to this.
- **Set by 07:02 UTC, before any life:** `3@-14.985+2x3@-13.82`, 1.29 times its price. It takes 0.987 ± 0.022 times 51,898's time over four rounds, at a 40.43% Tetris rate. [Settings tried](results/small-endless/fairer-setting.json).
- **Changed at 06:32 UTC:** Andrew is winding this work down, so seeds 73 to 80 won't be played whatever comes of it.

**Result, 25 December, 07:50 UTC:** [none is shown to match the benchmark](RESULTS.md#how-small-can-the-40-endless-network-be-none-shown-to-match-the-full-size-but-27-kb-gets-far). All three are worse at about 80 µs. At about 105 µs, 37,238 and 13,342 are worse and 51,898 is not settled: 1.15 (0.86–1.54) against the plan's setting, 0.79 (0.58–1.07) against the fairer one, which makes 18.1M Tetrises a life. Seeds 73 to 80 were called for by both rules and not played.

## The simplest from-scratch player for 1,000 pieces (fixed 24 December, 22:23 UTC, before any of its prices, training or races but a throwaway seed to try the programs)

By Turbo10, asked by the coordinator. [One command](RECIPE.md) makes a 340-piece player from random weights that is 0.19 Tetrises behind the record there. What's the least to change for races of 1,000? The [record](RESULTS.md#1000-pieces-confirmed), 72.23, comes at the end of a long chain of older networks.

**Already known**

- **The 340 recipe as it is comes near:** two seeds made 71.34, [0.66 ± 0.07 behind](RECIPE.md#the-same-players-at-1000-pieces) the record player of that morning in equal time, with search. 0.54 of it is what the same recipe loses at 340 pieces, three times over, and about 0.12 looks like early deaths.
- **Not known:** the gap to today's record player in *its* time, 1.12 ms a move and not 0.61.
- **A price added to a trained network** buys little: 0.10 ± 0.12 and 0.12 ± 0.09 for the record's, and only after its chances of dying were refitted to another network's. The recipe trains no such chances.
- **Turbo15's arms for 10,000 pieces,** in 340-piece races without search: a plan of 500 makes 21.20 Tetrises where 340 makes 21.59, and a fixed price of 120 Tetrises on dying 16.62. None has tried a plan of 1,000 from random weights. An older network trained on at 1,000 scored 1.3 points of max less in 1,000-piece races than at 340, without search and paid for NES score.

**1. The 340 recipe, nothing trained.** Seeds 20261224, 20261225 and 20261226, each with its own network, pruner and table.

- **Time:** each keeps .95 of its pruner's odds, the [better way found](RESULTS.md#in-equal-time-on-todays-build) to spend this much time. Its price of a look is set by the clock to within 0.02 of the record player's time a move: 256 races of block 60, taking turns, no score looked at.
- **Races:** 4,096 of 1,000 pieces each, blocks 700–715, where the record player's confirmation is stored. They were reserved then and are used now, and nothing here is chosen on them. Luck out by taught seed 1, paired, read once for all three.

**2. One change: 1,000 in place of 340** (`PIECES=1000 tools/simple.sh`). Practice boards count down from 1,000 pieces, and the pruner, the table and the playouts come from 1,000-piece races. Nothing else changes, sizes and rates included.

- **This is also the price on dying that follows the pieces left.** Practice counts the Tetrises to the end of the clock, so a death with 900 left costs what 900 pieces would have made, and one with 10 left almost nothing. It needs no price, no chance of dying and no second output. So race length and price are one change, not two arms.
- **What may go wrong:** what's still to come is three times as large and as noisy, so the same amount of practice may learn close choices less well. That's how a longer plan lost at 340.
- **Seeds 20261227 and 20261228,** both raced whatever they look like. If one collapses or builds a middle well, that's its result.
- **Races:** as in 1, the same blocks and time.

**What's read**

- **The mark: within 0.5 Tetrises of the record player.** Reached if the mean of the two seeds, with two errors added to the gap, is under 0.5. Missed if the gap is over 0.5 with two errors taken off. Unclear between.
- **The change earns its place** if its two seeds' mean leads the 340 recipe's three by more than two errors. The error is the larger of race luck and the spread between seeds.
- **What the gap is made of,** for both recipes: races that both finish, and deaths with over 340, 20 to 340 and under 20 pieces left, each as its share of the plain gap.
- **Beside it:** Tetris rate, NES score, topping out, plain differences, races with no Tetris, core-hours.
- **Expected:** the 340 recipe 0.6 to 0.8 behind. The change within ±0.3 of it, fewer early deaths and a lower Tetris rate.

**Limits:** two seeds. The recipe's networks have no columns, so today's fastest code can't play them: equal time counts that against them. No reserved blocks. It all stops for a 10,000-piece confirmation if one needs these cores.

**Done, 25 December, 05:39 UTC: the mark is missed and the change doesn't earn its place.** The 340 recipe is 0.71 ± 0.09 behind the record player. Practising at 1,000 pieces is 1.86 ± 0.11 behind, 1.16 ± 0.14 worse than the 340 recipe ([results](RECIPE.md#practising-at-1000-pieces)).

Programs: [`tools/simple.sh`](tools/simple.sh), [`tools/recipe1000.sh`](tools/recipe1000.sh).

## The longer-trained dials at 1,000 pieces, again (fixed 24 December, 22:40 UTC, before any of its races but six to try the program)

By Turbo10. Turbo11 found that `race.c` with `MEMO` valued a death at nothing in a dial's search. [The dials at 1,000 pieces](RESULTS.md#the-dials-trained-longer), 0.99 ± 0.16 and 1.11 ± 0.15 Tetrises behind Tetris-only 1, were played by such a build, so they may have been sold short.

- **The same races with the fix:** both dials, blocks 0–3, 1,024 races each, every setting as [before](#the-longer-trained-dials-at-1000-pieces-fixed-23-december-0619-utc-before-any-scored-race), luck out by taught seed 1, against the same stored races of Tetris-only 1.
- **The result stands** for a dial that is still more than two errors behind. If one isn't, it goes to the coordinator with a plan for equal time against today's record player, which is 0.6 better than Tetris-only 1.
- **Beside it:** each dial against its own faulty races, topping out, and dying with over 340 pieces left. Read once.
- **Expected:** little change. The first six races come out the same but for one that ends on its last piece.
- **Not affected:** adaptive search costing the first dial 35.1 ± 2.5 at 10,000 pieces, and the tables for it with its own pruner. Those builds had no `MEMO`.
- **Done, 25 December, 00:25 UTC: the result stands.** With search, the dials are 0.99 ± 0.16 and 1.11 ± 0.15 behind, as before. Only 7 and 10 races of 1,024 differ from the faulty ones ([results](RESULTS.md#the-dials-trained-longer)).

## A cheap look four ahead (fixed 25 December, 00:20 UTC, after timing cheaper looks and comparing them with the full one, and before any was judged; asked by the coordinator)

**Done, 25 December, 01:41 UTC: [neither passes](RESULTS.md#a-cheap-look-four-ahead-most-of-the-gain-at-an-eighth-of-the-time-but-short-of-the-rule), so it stops here.** At 8.35 ms the look adds 0.149 ± 0.009, ordinary search 0.078 ± 0.007: a lead of 0.071 ± 0.008 where 0.08 was needed. At 5.58 ms the lead is 0.049 ± 0.007.

[The look four ahead](RESULTS.md#the-look-four-ahead-raced-0174--0039-more-tetrises-at-about-64-times-the-time) gains 0.174 ± 0.039 Tetrises a race at 68 ms a move. How much is left at about 3, 10 and 20 ms, and does it beat ordinary search there?

**What makes it cheap** ([`src/farlook.h`](src/farlook.h), its own limits at each depth; with none it gives the stored values exactly, on 4,095 calls):

- **One reply, not three, at the last pieces.** Three replies at the first two steps don't need three at the third. With one, one and two replies going on, its gaps still go together 0.94 with the full look's where the gap is under 40 points, at a fifth of the time.
- **A narrower share of the pruner's odds at the last two pieces only:** .7 there and .95 before, 0.99 at half the time.
- **Which landings to ask about, from the player's own search,** already paid for. Within 60 points holds 12.9 of the 13.9 landings a race the full look prefers; within 40, 11.1; within 25, 8.3.
- **Dropping replies some points behind by the network,** Turbo11's saving, works less well here: 0.90 at 60 points.

**Part A, picking, on the 4,095 stored and judged calls** ([source](PLAN.md#the-strongest-340-piece-player-with-time-to-think-fixed-24-december-before-any-of-its-positions-was-played)):

- 12 shapes ([list](results/cheap-look/shapes.txt)), rivals within 25, 40, 60 or 120 points: 48 settings. A rival is worth a line in its gap by the player's own search and its gap by the look, fitted on other races, five folds.
- For each of the three times, the setting with the most gain among those adding at most 2, 9 and 19 ms a move on a quiet core. A landing the judge never saw, over 35 behind three ahead, counts as its three-ahead gap.
- A time where the best is under +0.08 is dropped.

- **Added 00:27 UTC, after reading those 48 on the stored calls and before any fresh race:** rivals 60 to 120 behind by the player's own search turn out to hold a third of the gain, and asking about them is most of the time. So a second list: a cheap look three ahead first (`t12` or `t1`), dropping rivals over 10, 20 or 35 points behind by it, then the look at what's left, its line taking both gaps. 10 shapes, within 60 or 120: 120 settings more. The rules above pick from both lists. More settings flatter the pick more, which part B's fresh races don't care about.

**Part B, judging, on fresh races of the record player** in place of half the files, so all the stored calls can pick and the error is smaller:

- 512 new races, seeds 41 to 44. At every move the record player, each picked look, and **ordinary search at the same time** (kept .95, the price set by time as [on the curve](RESULTS.md#one-curve-of-tetrises-against-time-at-340-pieces-past-1-ms-more-time-buys-little)) choose. Every landing any of them picks in place of the record's is played on beside it, 32 times on the same pieces, by the same judge as before, luck out. The value is the mean of those after 10 and after 30 pieces. So every changed choice is judged, for both kinds of player.
- **Passes, at a time, if** the look is ahead of ordinary search by 0.08 Tetrises or more and over 2.5 errors, paired by race. **Also** it must be 0.08 ahead of what ordinary search has made in races at such times: about +0.05 at 3 ms, +0.07 at 10 and +0.09 at 20, pooled by eye from the two curves. The ten largest moves' share of the variance is given.
- **If none passes, it stops there** and I say so. If one does, the cheapest that passes races on 896–899 under its own rule, fixed first.

**Picked, 25 December, 00:32 UTC** ([one look](results/cheap-look/pick-one-look.txt), [two](results/cheap-look/pick-two-looks.txt)): at 3 ms the best makes +0.075 ± 0.015, under 0.08, so **3 ms is dropped**. At 10 and at 20 ms it's the same one: `a113`, within 120, after `t12` within 35, **+0.161 ± 0.019** for 7.5 ms added, 8.35 in all as a player. So 20 ms is dropped too, and it's judged at its own time.

- **One more is judged, chosen by hand for the room between:** `d112`, within 120, after `t12` within 20, +0.131 ± 0.017 at 5.6 ms in all. Same rule, with +0.06 for what ordinary search makes in races there.
- **Ordinary search** at .95 kept: .00002 (.0000132 with holes) for 8.35 ms, .00005 (.000033) for 5.6, set by time.
- **The lines** are fitted again on all the stored calls ([lines](results/cheap-look/lines.txt)). As players the looks choose what the stored values say on 190 of 193 calls; the other three are landings the stored calls had left out.
- **Seeds** are 4,100 to 4,131, 16 races each, in place of 41 to 44, so it can stop and go on. [`tools/cheaplook.sh`](tools/cheaplook.sh), read once by [`tools/cheapjudge.py`](tools/cheapjudge.py) when all is in.

**Expected:** something like +0.13 at 10 ms, so a near thing. **Cost:** about 8 core-hours, most of it playouts. **Limits:** the judge is the same network, and gains are of one change at a time, added up; in races that estimate has held once (+0.183 said, +0.174 found).

## The best player at about 8 ms a move: the cheap look raced after all (fixed 25 December, 01:58 UTC, before any of its races and before the ordinary settings below were scored)

**Done, 25 December, 06:04 UTC: [it passes](RESULTS.md#the-best-player-at-about-8-ms-a-move-the-cheap-look-raced).** The look leads ordinary search by 0.066 ± 0.018, 3.6 errors, and the record player by 0.149 ± 0.019, luck out. Plain, neither shows. Ordinary search's time was 1.5% over the look's by all seven timings, 3.3% by the last four.

**The cheap look missed its bar on positions:** a lead of [0.071 ± 0.008](RESULTS.md#a-cheap-look-four-ahead-most-of-the-gain-at-an-eighth-of-the-time-but-short-of-the-rule) over ordinary search at the same time, where 0.08 was asked for. By that rule it stopped. **Racing it is the coordinator's decision afterwards** (01:42 UTC), since races at 8 ms are cheap, and any write-up says both.

- **Players, all on the same 4,096 races,** blocks 964–979, which nothing has used: the look `a113` exactly as judged; ordinary search in the same time, at its best setting; and the record player at its usual setting.
- **Ordinary search's best setting** hasn't been looked for at this time, only .95 kept been used. So four are tried, set to the look's time within about 5%: .9, .95 and .98 of the odds kept with three replies, and .95 with six. Their choices on the 512 races of part B are judged as the others were, luck out, and the best mean after 10 and 30 pieces races. This can only help ordinary search.
- **Same time:** its price is then set so the median of its time is from 0 to 3% over the look's, one job at a time in turns, races 0–15 of block 60. The time is that of whole races, 9.3 ms for the look at the machine's present speed, where it was 8.35 on the stored calls. Everything is timed again after the races.
- **The rule:** the look is **the best player at about 8 ms** if it leads ordinary search by over three errors, luck out, paired by race, read once when all are in, times within 3%. If it misses, **this line closes for good,** whatever the middle looks like.
- **Beside it:** the lead over the record player with its cost in time, plain Tetrises, Tetris rate, NES score, topped out, and each block.
- **Expected:** about +0.07 over ordinary search and +0.15 over the record, with an error of about 0.02. So a miss is quite possible even if +0.07 is true. **Cost:** about 3 core-hours to pick the setting and 10 for the races.

**Picked, 25 December, 03:12 UTC, before the races** ([scores](results/look8/pick.txt)): **.95 kept, three replies,** +0.079 ± 0.007. The other three are level with it, 0.002 to 0.006 behind. At price .0000125 (.00000825 with holes) its median time is 9.43 ms against the look's 9.34, 1.0% more, by [three turns each](results/look8/times-before.txt). One turn differs from another by up to 3%.

Programs: [`src/lookrace.c`](src/lookrace.c) with `ROOTED=1`, [`tools/look8race.sh`](tools/look8race.sh), [`tools/look8race.py`](tools/look8race.py).

## Strengths for every luck level, and perfect tens under the approved design (fixed 25 December, 00:15 UTC, before any game at these settings but a test of the program on 40)

Andrew has approved a design for luck. This measures two things it needs. Nothing is built from here, and how best to spend push isn't looked at.

**The design.** The odds are softmax(x), x = strength x (worth less the average worth of the pieces that can be dealt). *Push* is the root mean square of x over all outcomes and all choices. Level L has a push of 0.0425 x |L| in every mode, negative levels using it to hurt. It's never set by a score or a rate of tens.

- **Points:** worth as in [TurboStack](app-luck/luck.js), in units of 3,700 points.
- **Hunts:** worth = ln(chance of a ten), none less than a thousandth of the best piece's. The game without luck comes first, then whatever choice is left is pushed. The last piece is the I. The second from last always keeps the ten possible. Third from last, three types that can't lead to a ten are taken out at every level, and the other four are pushed like any deal, as one choice with four outcomes. The last two pieces aren't choices.

**Counting rules**

- **A choice's mean square is over its own outcomes, and push is over choices.** So the third from last weighs as much as any other. Pooling all outcomes instead would give it 4/7 of that. The sums are kept apart, and both strengths are given.
- **In a hunt a deal is a choice while some piece keeps ten possible.** The hunt ends once none does.
- Third from last, all types that work are worth the same, since the ten is then sure. It's checked in every game, as is that there are never more than four. How often none works, or more than three don't, is counted.

**1. Strengths, levels -20 to +20**

- **Hunts:** `ten-ending-2.bin` with 1.5 ms of search, never told the level. **Points:** `nes-value`, greedy, the 130-line game, as when P5 was measured.
- About 14 strengths a side, games 600,000 on, the same draws at each. ln(strength) is fitted as a smooth curve of ln(push), and each level is read from it. The error is from drawing the games again, all strengths together. The table must rise steadily with level.
- **How well a level is pinned down:** the range of strengths whose push is within 3% of what's wanted.
- **Check:** fresh games, 700,000 on, at the table's strengths. Each must be within 3% of its push or two errors, whichever is more.

**2. Perfect tens** at -10, -5, 0, +1, +2, +5, +10 and +20, 10,000 games a cell from 700,000 on, the same draws, player and solver throughout. Beside it today's app rule, its own odds and its own ending. That rule has no levels below 0, so those two cells stay empty. Nothing is filled in from earlier runs. Level 0 is the same game under both, and is played once.

A game that gets to the third from last counts with its exact chance, not as 0 or 1. One command, run again to go on: [`tools/pushluck.sh`](tools/pushluck.sh), with `ten3`.

**Done, 04:13 UTC:** [strengths and perfect tens](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it). Two changes on the way. The curve became a polynomial of degree 6, as a cubic missed the hunts by up to 2.6%; that was before any game at the table's strengths. And points at -1 and -8 missed the check by 3.2 and 3.0% on 500 games, just over the 3% allowed, so every level below 0 was played again on 2,000 other games, where all are within 1.7%. The strengths weren't changed for it.

## A trained dealer for hunts: the chance of a ten when luck is present (fixed 25 December, 08:10 UTC, before any training that counts)

By Turbo5. **Andrew's brief, 25 December:** the dealing rule is right as it is. What's missing is the chance it goes by: "we set the luck and we fine-tune the network to figure out what is the probability of achieving a myth using the original network, but with this luck setting. This is a training that needs to feed back into itself." The player stays blind to luck and trains only on even pieces.

- **P_L(board):** the chance of a ten when all that's still to come is dealt at level L by this same dealer, to the usual player. The approved design uses the chance under even dealing instead.
- **Two contenders, equal until played:** x = strength x ln P_L, with the design's floor, and x = strength x P_L. Each less the average over the seven, and each with an estimate trained and settled under its own dealing. "Maybe regular probability without log will be better once we have this other modification [...] This is a research question to answer." The last three pieces are as in the design.
- **The estimate:** ln odds of P_L = those of the ten network's own chance + a correction that fades to 0 at level 0. The correction is a small network on the ten network's frozen last hidden layer (64 numbers), ln of its chance, the pieces to come and the level: two layers of 32, 3,395 weights with two outputs that only serve training. **Untrained, the first contender is the approved design,** and it is where training starts.
- **Training:** a board's aim is the sum over the seven pieces of the odds this dealer gives times P_L after each, by a copy that follows slowly. It waits for no rare tens, there's no price on push, and since every kept deal is drawn a level at random from 0.5 to 22, one set of hunts serves every level. It works back from the end of the hunt, where the chances are known.
- **The strength** is one smooth curve of the level, moved while training until the push is 0.0425 x level, then checked by play.
- **Rounds:** practice hunts by the usual player, each at a random level, dealt by the dealer so far; train; again. It has settled when a round changes the tens at no level by more than two errors.
- **First look:** both contenders, the approved design, and odds of 1 + K q, on the same 2,000 hunts a level from 620,000 on, at +1, +2, +5, +10 and +20, at the same push. **The count that matters** comes after, once, on 10,000 hunts a level from 700,000 on, where the design is stored already.
- **Beside it:** how true P_L is against what happened, where the push falls, luck dealt, size, time a deal, training cost, rounds to settle. If time allows, a whole fine-tuned copy of the ten network, to see what the small correction loses.

**An earlier version is dropped, 08:05 UTC:** a worth of tens less a price on push, with the best xs for it. Its training blew up in every try: picking the best of its own errors, it came to believe in them. Nothing from it was played.

**So is the three-way comparison in the section below,** before any of its games. 1 + K q now only plays as a comparison here.

[`src/dealernet.h`](src/dealernet.h), [`src/dealertrain.c`](src/dealertrain.c), and `WORTH=net` in [`src/pushten.c`](src/pushten.c).

### The rule changed: a budget for every hunt, and a trained V (25 December, 09:20 UTC, after a first look and before the second round)

Plain and log chance stop here, half trained. After one round of 500 hunts a level, plain made 6.3, 12.3, 37.6 and 44% at +1, +2, +5 and +10 and log 2.4, 5.6, 19.8 and 35% (`results/luck/trained/first-looks.csv`). Paper had already said plain beats log at every level above +1, and that a budget with a full solve beats both.

The rule: a hunt starts with 100 x (.0425 x level)^2 of push. V(board, b) is the chance of a ten when the rest is dealt by this same dealer with b^2 left. A deal is the x that makes most of the odds times V, after paying the mean of x^2. The player stays blind.

- `src/pursenet.h`: ln odds of V = ln odds of the ten network's chance + one number for what the player's search adds + six rising curves of b, each 0 at b = 0. The network gives how much of each, never below none: 67 inputs, two layers of 32, 3,463 weights, 14 KB (7 KB in half precision). One pass a board serves every budget. No level goes in.
- `src/pursetrain.c`: from random weights, on kept deals of 16,000 hunts dealt by other rules at random levels. 1,024 deals a step, b at random, the target exact over the seven pieces by a slow copy that also deals. Back from the end over the first 60%. Then again on hunts it dealt itself.
- One bug worth remembering: a slope with a factor p (1 - p) never brings back an estimate stuck near 1. It cost the first plain and log dealers their late game.

From here: a second round adds 10,000 hunts dealt by round one with a budget of their own each, and trains from random weights again on everything. Settled when a round moves tens by no more than two errors at any level, on the same 1,000 hunts from 610,000. The settled one goes to Turbo8 once, for 10,000 hunts a level from 700,000, beside its table. If the second round isn't settled, a third.

**What came of it (25 December, 10:35 UTC).** Settled in two rounds: 2.7, 6.7, 41.0, 95.9 and 99.8% at +1, +2, +5, +10 and +20 after one, 2.7, 7.0, 40.8, 94.9 and 99.6 after two. The same without the board's hidden numbers, by the ten's chance and pieces to come alone: 2.8, 6.0, 42.1, 96.2 and 99.9. No difference is over two errors, so the details go.

- **The small one,** `results/luck/trained/small-1.bin` ([`src/dealv.h`](src/dealv.h), [`src/dealvtrain.c`](src/dealvtrain.c)): 573 weights, 2.3 KB, or 1.1 in half precision. One network and one rule above and below level 0, trained from random weights in 3 minutes. 2.9, 6.3, 43.5, 96.1 and 99.9% on the same hunts, and 0.14, 0 and 0% at -1, -2 and -5, where an even deal makes about 1%.
- **Near 0** (`small-1-near-0.csv`): the push of a deal goes to nothing in a straight line from both sides. Its slope is 12% steeper below 0 than above, which nothing in the rule asks for: the two sides learn their curves apart.
- **V was too hopeful:** 49 expected at +5, 41 played. The dealer picks the boards it reaches with little left, and picks what V overrates. Training on the push really left, and weighing errors by the push left alone, brought it down late in the hunt, not at the start. It bought no tens that show.
- `budget-2.bin` came from the first `pursetrain.c`, commit fab5c4ea, seed 2, on 26,000 hunts. The other two from commit bdb47bce, on the same hunts.

**Four rules on the same 1,000 hunts (25 December, 11:05 UTC).** Tens in %, and in brackets how many deals of a typical hunt are pushed noticeably: the best-placed piece comes 1 time in 4 or more, or some piece under 1 in 70. [All figures](results/luck/trained/four-rules-feel.csv), by [`tools/feelluck.py`](tools/feelluck.py).

| Level | Approved design | Push budget, trained | 1 + K x fair chance | Unlikeliness budget, trained |
|---:|---:|---:|---:|---:|
| +1 | 2.3 (0) | 3.1 (0) | 5.5 (0) | 3.0 (0) |
| +2 | 5.4 (0) | 6.1 (1) | 12.7 (0) | 7.2 (0) |
| +5 | 24.2 (3) | 41.3 (9) | 46.5 (3) | 33.8 (5) |
| +10 | 77.8 (7) | 95.9 (17) | 90.3 (9) | 81.5 (10) |
| +20 | 99.5 (13) | 97.2 (34) | 98.5 (12) | 94.1 (12) |

The last two spend the approved design's average luck, the sum of p ln(7p), within 3% from +5; at +1 and +2 the trained one spends more, 0.10 and 0.33 for 0.06 and 0.27. The push budget is the approved design's push, not its luck.

- **The closed form beats the trained unlikeliness budget at every level,** by 2.4 to 12.7 points, 3.6 to 7.1 errors. So that one is dropped after one round. The same allowance for every hunt wastes it on hunts that are already lost. 1 + K x fair chance (Turbo8's) spends almost nothing until a ten is in sight.
- **That shows in play:** at +5 its typical hunt is dealt no luck at all, 1 in 0.9, and one in twenty is 1 in 125 or worse. Its strongest deal is stronger than the design's: a push of 2.6 against 0.96 at the 99th percentile.
- **Tied at 0,** the push dealer's slope is the same from both sides. It cost something at +20: 97.2 ± 0.5 against 99.9 ± 0.1 for the untied one.

## Luck in hunts by the chance itself: odds of 1 + K q (fixed 25 December, 06:40 UTC, before any game with this rule)

By Turbo5, asked by the coordinator: the first candidate under [target B](#what-counts-decided-by-andrew-23-december-sydney). Does it make more perfect tens than [the approved design](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it) for the same push?

- **The candidate:** a piece's odds are in proportion to 1 + K q. q is the chance of a ten after its best landing with later deals fair: 12.25 times the network's plain chance, at most 1, and exact near the end as today. One K for the whole hunt, no floor. Third from last, three types that can't work are taken out as in the design, then each type that works counts 1 + K and each that doesn't 1.
- **The design:** odds by the logarithm of the same chance, with the strengths of its table.
- **The same for both:** the network, the exact count, the player (`ten-ending-2.bin` with 1.5 ms of search, never told the level), and the draws.
- **Push:** the root mean square of x, x being a piece's log odds less the average over the pieces that can come. Every choice counts once, the third from last too.

**1. A rough look at +5.** Five Ks and the design on 1,000 of the games the strengths were fitted on, 600,000 on. It says where K lies and gives early word. It decides nothing.

**2. K for +1, +2, +5, +10 and +20.** About 12 Ks on the 3,000 games from 600,000 on, read from a smooth curve as the design's strengths were.

**3. The comparison.** Fresh games from 1,200,000 on, both rules on the same ones: 20,000 at +1 and +2, 10,000 at +5, +10 and +20. A game that gets to the third from last counts with its exact chance.

- Each push has to be within 3% of 0.0425 times the level. What's left of the difference in push is taken out: the candidate's rate is moved along its own curve from part 2 to the design's measured push. The plain difference is given too.
- **It wins** if at +5 it's ahead by over three errors, paired by game, and at no other level behind by over two. **It loses** if it's behind at +5 by over two errors. Anything else is mixed, and then I give each level by itself.
- **If it wins:** +2 and +5 again with a weaker player: the same network taking its best landing at once, and any landing at all on 1 move in 50. Both rules get strengths of their own for that player, so the push is equal again. 20,000 games a cell.
- **Beside it:** luck dealt (1 in N, N being the exponential of a hunt's average sum of ln(odds dealt over fair odds)), the share of the push by pieces to come, how many choices a hunt has, and the time a deal takes.

**Changed, 25 December, 07:35 UTC, with K fitted and before any game of the comparison:**

- **The app doesn't wait for this.** It keeps the approved design at every level.
- **A third rule joins on the same games, at +1, +2, +5 and +10:** Turbo8's x = a q / (q + c), less its average, a = 1.75 + level / 4, c set by play at nine levels from +1 to +12 on the games from 600,000 on. It's judged against the design by the rule above, at those four levels.
- **The weaker player comes last.** Rates of tens inform; a level is its push.
- K for the comparison: 6.0, 15.9, 72.7, 414 and 30,500.

**Expected:** a small win at low levels. The rule would be exactly the best if push were charged as a sum of log-likelihood ratios. It's charged as a mean square per choice, so it could also lose at high levels, where a large K puts a lot of push on a few deals.

**Cost:** about 8 core-hours. [`src/pushten.c`](src/pushten.c) with `WORTH=tilt`, [`tools/pushluck.sh`](tools/pushluck.sh) with `ten3 K 3 tilt`.

## Two networks behind one slider on the endless page (fixed 25 December, 01:42 UTC, before any of these lives)

By Turbo5, asked by the coordinator. **Andrew's choice:** the page's slider keeps its range, 15 to 64% Tetrises, on two new networks, `steady40-61-long` up to a handover and `high-dial-1` above it. Where should the handover be, how long do games last on each side, and is `high-dial-1` better than the page's present high network at the top?

- **Search, the same for all:** best 3 on every board, 90% of the pruner's odds, two ahead (three replies) on the riskiest, everything valued on the riskiest 1 in 3,000 or so. Two ahead starts where it brings the time to 0.93 to 1.11 of the 43 million player's, taken in turns on one core. `SWIFT=2`.
- **Built as the page plays them:** the high dials look 333 pieces ahead and count a death as an empty board. The [stored 60% rows](RESULTS.md#the-same-search-at-other-tetris-rates-most-of-the-life-is-lost-past-40) were built without those two settings, so they aren't pooled with these.
- **Pruners:** one for both would save the page 600 KB, but `steady40-61-long`'s keeps only 82 ± 2% of the search's gain for `high-dial-1` at 64% towards danger, against 99% by the dials' own. So each has its own.
- **Lives:** replays on seeds 171 to 174 for every row, by [`tools/twonets.sh`](tools/twonets.sh), which has every setting.
  - **Changed at 02:00 UTC, with one seed of L57 in and nothing to compare it with:** the rows for the handover (55 to 58) and 15% get seeds 171 and 172 only. One seed took 17 minutes and is already within 8%. Seeds 173 and 174 follow only where the crossing's range is wider than two points.

| Row | Network | Tetris rate, tried | Time, 43M player 1 |
|---|---|---:|---:|
| L15, L20 | `steady40-61-long` | 14.6, 20.2% | 1.11, 1.06 |
| L55, L56, L57, L58 | the same | 55.1, 56.2, 57.7, 57.9% | 1.02, 0.98, 0.99, 1.01 |
| H56, H57, H58, H60, H64 | `high-dial-1` | 56.1, 57.6, 58.8, 60.5, 63.7% | 0.93, 0.93, 0.94, 0.96, 1.06 |
| P60, P64 | `tetris-rc-high-dial-1`, on the page now | 60.5, 64.1% | about 1, 0.97 |

- **`high-dial-1` can't go below about 56%,** at the dearest life it was trained for. `steady40-61-long` tops out at about 59%. So the handover has to be from 56 to 59%.
- **The handover:** a line through each network's log life against the rate it really plays, over its rows from 55 to 60%. The slider changes network at the first whole rate where `high-dial-1`'s line is higher. The crossing's 95% range comes from drawing the seeds' errors again. If the range is wider than two points, or the lines don't cross between 56 and 59%, I say it isn't clean and give the choice.
- **The top:** `high-dial-1` over the present network at 60 and 64%, each read at the same rate by the slope between the two rows. If the present one is ahead at either with the 95% range above 1, the coordinator hears before anything is built.
- **Error quoted on the page:** each range has the method's own check added, [16%](RESULTS.md#the-estimate-holds-for-real-lives-48-deaths-where-505-were-expected), which is one standard error.
- **The handover, 25 December, 04:26 UTC: 56%, an exception made after seeing the lives.** The two lines cross at 55.84% (95% range 55.50 to 56.12, all eight rows in at 04:44), so this missed the 56 to 59% window fixed above, and by that rule it isn't clean. It's accepted all the same: `high-dial-1` can't play below about 56%, and there it already lives at least about as long, 1.10 times (0.92 to 1.30) at the same rate. From 57% it's 1.99 times (1.76 to 2.24). At its lowest stop it really plays about 56.5%, which is what the page calls that stop.
- **15 and 20%** were played by Turbo1 and Turbo2, with the same script and seeds.
- **Weak points:** at 15 and 20% `steady40-61-long` is far from the price it was trained at. Its rate falls from 30 to 2% while the price goes up 1.7 times, so the slider will be touchy there.
- **I expect** the handover at 57 or 58%, and `high-dial-1` ahead by 1.2 to 2 times at the top.

## One curve of Tetrises against time at 10,000 pieces (fixed 25 December, 04:13 UTC, before any scored race of it; asked for by the coordinator)

**Done, 25 December, 08:51 UTC:** 0.43 ms a move gives up 5.4 ± 1.2 Tetrises against the record player, and two and four times its time gain nothing measurable (+1.4 ± 1.0, +0.9 ± 0.9), so no confirmation is proposed ([results](RESULTS.md#one-curve-of-tetrises-against-time-at-10000-pieces-past-1-ms-more-search-gains-nothing-we-can-see)).

How good can a fast player be at 10,000 pieces, and is there a worthwhile one with time to think? A description, not a record attempt, like [the curve at 340 pieces](#one-curve-of-tetrises-against-time-at-340-pieces-and-is-the-look-a-better-use-of-time-than-plain-search-fixed-24-december-before-any-of-its-races-asked-for-by-the-coordinator-at-1927-utc-who-gave-blocks-896899-again-for-it).

- **One network, pruner and rate table:** the [record player's](RESULTS.md#looking-three-ahead-at-close-calls-confirmed-at-10000-pieces). Only the search changes.
- **Races:** 512 of 10,000 pieces on blocks 600–601, the same for every row, luck out by high dial 1. Three rows are stored there already. The programs built for this curve repeat nine of their races exactly, six of them races that ended early.

| Setting | What it searches | ms a move, trial | Races |
|---|---|---:|---|
| greedy | nothing | 0.05 | new |
| about 0.1, 0.2 and 0.4 | picked below | | new |
| ordinary | best 3, two pieces ahead: the player before | about 0.9 | stored (`grown97`) |
| **record** | the record player: margin 13, landings over 250 behind skipped | 0.92 | new |
| ordinary4 | best 4, 2 replies, two ahead | 1.98 | new |
| close40 | best 3, and three ahead for rivals within 40 points | 2.00 | stored (`deeper40`) |
| ordinary6 | best 6, 3 replies, two ahead | 3.9 | stored (`more-time`) |
| close160 | as close40, within 160 points | 3.7 | new |

- **All were set by time alone,** on two races of block 60. My machine is about 15% slower today than when 0.79 ms was measured for the record player, so the two slow pairs land near 2 and 3.8 ms, not 1.6 and 3.4. Settings aren't moved for that: the order and the ratios are what count.
- **The three fast ones are picked first,** as nothing is known about them. Eleven candidates play 256 races each on block 24, which isn't on the curve. Around each time, the one with the most Tetrises, luck out, goes on: near 0.1 ms from `near100`, `one3less`, `one2`; near 0.2 from `one3`, `near100c13`, `near250c13`, `two50`; near 0.4 from `near250c40`, `near250c80`, `two100less`, `two100` ([`tools/deepcurve.sh`](tools/deepcurve.sh) has them). The new kind, `near`, looks one piece ahead and goes to two only at close calls. Being picked can't flatter them on the curve, as its races are others.
- **Reported for each:** Tetrises with luck out and as played, Tetris rate, NES score, races ended early, time, and the paired difference from the record player, with the larger of its errors by race and by part of 8 races. Expect about ± 1.1.
- **Read once, when all are in.** Three questions, each by its paired difference. Over three errors is said plainly, two to three as "probably", under two as "not told apart".
  1. Fast: what each fast player gives up against the record player.
  2. Slow: whether close160 leads the record player, and whether it leads close40.
  3. Shape or time: close40 against ordinary4, and close160 against ordinary6, at about the same time.
- **If close160 or close40 leads the record player by at least 3 and three errors,** I propose a confirmation on fresh blocks, with its cost. Nothing here makes a record.
- **Not fresh:** close40 passed its rule on blocks 600–603, so its row may be a little flattered. ordinary6 missed its bar on 600–601. The record player's settings came from positions, not from these races.
- **Times:** at the end, all settings in turns on six races of block 60, one job at a time on a quiet machine, in one session. Stored rows are timed with today's builds, which play the same moves.
- **My guess:** greedy loses over 100, 0.1 ms about 20, 0.4 ms under 5; close160 leads by 2 to 3; each close look leads ordinary search at its time by 1 to 3, mostly unsettled at this error.
- **Cost:** about 2 core-hours to pick, 11 to race. Four cores, about 3½ hours in all.

**The fast settings, picked 25 December, 05:08 UTC, before any race on the curve's blocks:** `near100` (675.3 ± 1.2 on block 24), `near250c13` (684.2 ± 1.1) and `near250c80` (690.1 ± 1.3). The first beat its rivals by nothing measurable, the third by 4.5 ± 1.9 or more. As the best of several they're flattered there. [All eleven](results/deep-curve/pick.txt).

Taking the luck out costs about 3.4 seconds a race, which I hadn't counted, so it's nearer 15 core-hours than 11.

## One curve of Tetrises against time at 1,000 pieces (fixed 25 December, 04:50 UTC, before any scored race of it; asked for by the coordinator)

How good is the 1,000-piece record player with less time, or more? And do we already own a better fast player there? A description, not a record attempt, in the form of [the curve at 340 pieces](#one-curve-of-tetrises-against-time-at-340-pieces-and-is-the-look-a-better-use-of-time-than-plain-search-fixed-24-december-before-any-of-its-races-asked-for-by-the-coordinator-at-1927-utc-who-gave-blocks-896899-again-for-it) and [the one at 10,000](#one-curve-of-tetrises-against-time-at-10000-pieces-fixed-25-december-0413-utc-before-any-scored-race-of-it-asked-for-by-the-coordinator).

- **One network, pruner and stopping table:** the [record player's](RESULTS.md#1000-pieces-confirmed), with its price on dying. Only the search changes. Beside it at the two fastest times, the network [taught to play fast](RESULTS.md#the-fast-player-confirmed) at 340, with its own pruner.
- **Races:** 2,048 of 1,000 pieces on blocks 700–707, the same for every row, luck out by taught seed 1. The record player's are stored from its confirmation. These blocks were reserved for that, and are in use for comparisons since. Today's build repeats seven of the stored races exactly, luck included, five of them ending early.

| Row | Kept (with a hole) | Price | with a hole | ms a move, setting it |
|---|---|---:|---:|---:|
| greedy | nothing searched | | | not measured |
| 0.04, alike | .7018 (.7018) | .170 | the same | 0.040 |
| 0.04, holes | .7018 (.92) | .325 | a quarter | 0.041 |
| 0.1, alike, holes | as above | .0220, .0553 | | 0.100, 0.100 |
| 0.2, alike, holes | as above | .006, .0150 | | 0.204, 0.201 |
| 0.4, alike, holes | as above | .00165, .00555 | | 0.404, 0.407 |
| **record, stored** | .7018 (.92) | .0004 | .0001 | 1.47 |
| 2.2 times the record's time | .95 (.95) | .000274 | .66 of it | 3.17 |
| 4.5 times | .95 (.95) | .0000427 | .66 of it | 6.57 |
| fast network 0.04, plain, priced | .7431 (.7164) | .173, .155 | the same | 0.039, 0.040 |
| fast network 0.1, plain, priced | .7376 (.7309) | .0224, .0210 | the same | 0.100, 0.102 |

- **All prices were set by time alone,** on block 60, one job at a time.
- **This machine takes 1.47 ms for the record player where 1.12 is quoted,** 1.6 to 1.7 on more races. A build from the day of the record is as slow here, so it's the machine. The fastest settings aren't slowed like that: at 340 prices they take what they took before. So the two slow rows are set by their ratio to the record player, not at 2.5 and 5 ms.
- **What's picked first, on blocks 8–15,** 2,048 races each, which aren't on the curve. At each fast time, whether boards with holes are searched like the rest ("alike") or more ("holes"). And for the fast network, what to do about pieces left past the 340 it plans: nothing ("plain"), or the record player's price on dying ("priced"), with its survival output refitted to say what the record's says. The one with more Tetrises, luck out, goes on, however small the lead. Being picked can't flatter it on the curve, as those races are others.
- **The slow rows aren't picked.** They're one way of spending the time, the way of the 340 curve. Another might do better.
- **Reported for each:** Tetrises with luck out and as played, Tetris rate, NES score, races ended early and when, time, and the paired difference from the record player. Expect errors of about ± 0.10.
- **Read once, when all are in.** Over three errors is said plainly, two to three as "probably", under two as "not told apart".
  1. What each fast player gives up against the record player.
  2. Whether the fast network beats the record's at about 0.04 and at 0.1 ms.
  3. Whether more time than the record's gains anything. The [last look](RESULTS.md#what-more-time-buys-at-1000-pieces-017-tetrises-for-twice-the-usual-then-nothing-we-can-see) had the same error, so a gain under 0.25 or so won't be settled.
- **If the fast network wins at a time, or a row beats the record player at no more time,** I propose a confirmation on fresh blocks, with its cost. Nothing here makes a record.
- **Times** are taken again at the end, all rows in turns on 16 races of block 60, one job at a time in one session: the median of the runs within 1.3 times the fastest.
- **My guess:** greedy 6 behind, 0.04 ms 2.5, 0.1 ms 1.3, 0.2 ms 0.7, 0.4 ms 0.4. The fast network ahead by 0.3 at 0.04 and 0.1 at 0.1. The slow rows +0.1 ± 0.1 each.
- **Cost:** about 1 core-hour to pick and 7 to race, 2½ hours in all. [`tools/curve1000.py`](tools/curve1000.py), whose steps carry on when run again.
- **Done, 25 December, 13:30 UTC:** [results](RESULTS.md#one-curve-of-tetrises-against-time-at-1000-pieces-past-04-ms-more-time-buys-little). The fast network is probably ahead at 0.04 ms (2.2 errors), not told apart at 0.1. More time than the record's gains nothing we can see. No confirmation is proposed.

## A bigger check of the endless estimates against real deaths (fixed 25 December, 04:58 UTC, before any of it was played)

Asked by the coordinator. The [first check](#do-the-long-lives-estimates-hold-for-real-lives-and-what-do-other-tetris-rates-give-fixed-24-december-1421-utc) saw 48 deaths where 50.5 were expected, 1.05 ± 0.16, and nearly all of the 40% record's range, 27.0 to 52.6M, is that ± 0.16. Two parts, because the same network at a second rate is out of reach: at a thousandth of its price a death takes 4.9 million pieces, over half a core-hour.

**Part 1 is on hold (25 December, 06:38 UTC), as perfect tens and dealing luck now come first ([point 18](#what-counts-decided-by-andrew-23-december-sydney)).** No game of it has been counted. To play it: `tools/reallives.sh OUT.csv WORKDIR H64 571001 571272`, whose test is stream 171000 at `PIECES=250000`: 0 deaths, 15,996 Tetrises, 99,997 lines. Its estimate is in: 3.24 million pieces a life ± 3.8%, so 84 deaths expected.

**1. The new page's high network at 64%, row H64 of [`twonets.sh`](tools/twonets.sh).** Another network, pruner line and rate, and the one whose lives the page will quote. (First written for the present one, row P64, at 200 expected deaths and 7.6 core-hours. Changed at 05:03 UTC, before any piece was played, at the coordinator's asking and by cost: this fits in 12 core-hours. Three of H64's four estimate seeds had been seen, and no real play.)

- **The estimate comes first:** seeds 171 to 174 in [H64.csv](results/two-networks/), pooled by their errors on the logarithm as in the first check. It should come out near ± 4%.
- **Real play:** 272 million pieces, streams 571001 to 571272, a million each, by [`reallives.sh`](tools/reallives.sh). At about 3.3 million pieces a life that's some 83 deaths, ± 11%. All of it counts, however many come.
- **It holds** if deaths seen over expected is within two joint errors of 1, about 23% either way.
- **Cost:** 10 to 12 core-hours at 130 to 155 µs a move. Played after part 2, or beside it on lent machines.

**2. The first check again, larger.** `steady40-61-long` at a ten-thousandth of its price, with the first check's search, pruner and levels.

- **Same build first:** stream 157002 must repeat its row in [direct.csv](results/real-lives/direct.csv) exactly. If it doesn't, nothing is pooled and this part stands by itself.
- **The estimate:** seeds 59 to 62 as 57 and 58 were done ([`diesestimate.sh`](tools/diesestimate.sh)), and all six pooled by their errors on the logarithm. It runs beside the real play to save time. Neither depends on the other, both are of fixed size, and no death is counted until all four seeds are in.
- **Real play:** 138 million pieces more, streams 158001 to 158138, pooled with the first 46 by adding up deaths and pieces. About 200 deaths in 184 million pieces. All of it counts.
- **It holds** if played over estimated is within two joint errors of 1, about 9% each.
  **The estimate is in (06:13 UTC, before any new death was counted):** 914,000 pieces a life ± 4.7%, all six seeds, which agree with each other. The four new ones alone make 916,000 and the first two made 911,000. So 201 deaths are expected in the 184 million pieces, joint error 8.5%, and it holds with 167 to 235. [Data](results/real-lives/estimates-59-62.csv).
- **Then the 40% record's range is given again** with this part's error in place of the first check's. If it doesn't hold, the estimate isn't multiplied by the ratio, as before.
- **Cost:** about 24 core-hours: 19 of play and 5 of estimates. Agreed by the coordinator. The ratio is quoted with its error whichever way it falls, and if it's over two errors from 1 the coordinator hears before anything else is quoted from the method.

**Part 2 done (07:55 UTC): it holds.** 202 deaths in 184 million pieces, 201 expected, 1.00 ± 0.08 of the estimated life. The 40% record's 37.7M now has a range of 31.3–45.5M. [Results](RESULTS.md#the-estimate-holds-for-real-lives-202-deaths-where-201-were-expected).

**How the parts are used:** they aren't pooled with each other. The record's range takes its error from part 2 alone, or from the first check until then. Part 1 says whether the method also holds for a dial at a high rate, where the page will quote lives, and lives there are given with its error.

**What neither can show:** as before, whether it still holds where lives are hundreds of times longer.

## Two tests on the recipe's gap at 340 pieces (fixed 25 December, 05:46 UTC, before any price, playout or race of them)

By Turbo10, approved by the coordinator. The simple recipe is [about 0.24 Tetrises a race behind the record player](RECIPE.md#why-it-stands-024-behind-the-record) and no single addition looks likely to close most of it. These try the two with something left. Both with search, 340 pieces, development blocks 0–31, 8,192 races a player, once, luck out by taught seed 1, each pair in equal time a move to within 0.02 by the clock (256 races of block 60, taking turns), set before any score. [`tools/gap340.sh`](tools/gap340.sh).

**1. The ceiling of a lesson from search.** Would teaching the network what a two-ahead search sees, before its playouts, add to them? In the recipe the teacher would be its own search. First the best case: the record network's.

- **Network:** [32809-2469936583](results/size-step/32809-2469936583.bin), the recipe's network already taught that way, gets the recipe's playout step unchanged ([`tools/last_step.sh`](tools/last_step.sh)).
- **Against:** the same seed with the same step and no lesson, [`rows-2469936583-105600-playouts`](models/playouts/rows-2469936583-105600-playouts.bin), at its price of .000058. Both with Tetris-only 1's pruner and table.
- **Rule:** if the lesson adds 0.05 or more and over two standard errors, the player's own search is tried as the teacher, on two seeds, with a plan of its own. If not, the idea is closed: a weaker teacher can't be expected to do better.
- **What one seed can do:** wrongly close a small gain. That's accepted, as a small gain isn't worth a step.
- **If it's closed,** the recipe stands about 0.2 behind and we say so. What's left would be the teachers with five times the arithmetic.

**2. More replies on boards with holes.** On boards with a hole keep 90% of the pruner's odds at the player's own price, and on the others 80% at a higher price that pays for it. That's the [setting](RESULTS.md#more-thinking-on-boards-with-holes) that gave the record player 0.024 ± 0.008.

- **Players:** `simple-20261224` and `simple-20261225`, whole recipe players with their own pruners and tables, against their own stored races at one setting for every board.
- **Rule:** it joins the recipe if the mean gain of the two is over two errors. The error is the larger of race luck and the spread between the two.
- **What it would add to the recipe:** three numbers and no step.

**Beside both:** NES score, Tetris rate, topping out, plain differences and races with no Tetris.

**Not started (25 December, 06:32 UTC), ready for whoever takes it.** No price, playout or race has been run. The programs were built once and repeat both players' stored races. From training/, with OUT any folder and Python with NumPy and PyTorch, in this order, each line resumable:

```bash
tools/gap340.sh OUT build    # must say "repeats its stored races" four times
tools/gap340.sh OUT step     # test 1's playouts and fit, four cores
PYTHON=python3 tools/gap340.sh OUT price    # nothing else running
tools/gap340.sh OUT races    # needs all three OUT/*.price; 32 blocks for each of four players
```

- **To do test 2 alone,** leave out `step`: `price` and `races` then skip test 1.
- **Stored races to compare the holes players with:** side `finished` in `results/tetris-full/whole-recipe-races.csv.gz` (20261224) and `second-seed.csv.gz` (20261225). Test 1's two sides are both raced by the script, as `taught` and `plain`.
- **There's no reading script yet.** [`tools/luck.py`](tools/luck.py) has `less` and `stat`, and [`tools/two_seeds.py`](tools/two_seeds.py) shows how they're used.
- **Time:** about 5 core-hours for both, a guess.

**Expected:** the lesson +0.02 to +0.05 on top of the playouts, so probably closed. The holes +0.02.

**Limits:** one seed for the first and two for the second. All of these networks have played blocks 0–31 before, but nothing here is chosen on them.

## One shared reading of the board, first check: does one goal's first part serve another's? (fixed 25 December, 06:40 UTC, before any program for it was run)

Andrew's idea, [point 19](#what-counts-decided-by-andrew-23-december-sydney). Three finished networks have the same 51,898 weights in the same places, and quite different goals:

- **340:** the record network's trained form, [`tetris-only-1-24000-avg3000`](models/taught/tetris-only-1-24000-avg3000.bin)
- **Ten:** [`ten-18000-avg1000`](models/hundred/ten-18000-avg1000.bin)
- **Survival:** [`survive-rc-1`](models/survive-rc-1.bin), 71 million pieces a life

**One thing the plan's summary left out: the ten player grew from a 340 network,** by 18,000 updates after a stage of its own. So a new goal has been learned from another goal's network before, with nothing frozen. Its first layers ended far from where they began: their change is 1.3 times the size of the filters, 2.2 times that of the row sums and 2.3 times that of the column sums. Weights can move a lot without the reading of the board changing as much, which is what this check asks. Survival shares no history with the other two.

**Fits, not self-play, in this first check.** The top is taught a finished network's own values, by the method of [`distil_zen.c`](fitted/distil_zen.c). It's quicker and steadier than self-play, ten can't be learned from random weights that quickly, and it asks the question directly: does this reading hold what that goal needs? It can't say whether self-play on a frozen part gets as far, which is for the next step.

**Where the network is cut:**

| Cut | Frozen | Trained on top |
|---|---|---|
| **After 592 numbers** | filters, row and column sums, 8,696 weights | both hidden layers and the output, 43,202 |
| **After 64 numbers** | those and the first hidden layer's 37,952 weights from the board | its 16 inputs for pieces left, the second hidden layer and the output, about 5,250 |

**For each goal,** all with the same boards, steps and rates, one seed:

- **Ceiling:** nothing frozen, all from random weights.
- **Floor:** a random first part, frozen, at each cut.
- **The question:** the first part of each of the other two goals, frozen, at each cut.
- **Beside them:** the goal's own first part, frozen. The teacher's answer is in it, so it only shows whether the fit works. It isn't the ceiling.

That's 9 fits a goal, 27 in all. Boards come from the teacher's play, half of them with one move in twenty at random. Each is saved at an eighth, a quarter, a half and all of its steps, which shows how fast it learns.

**Measured by play, without search:** Tetrises over 340 pieces on development blocks, luck out; the exact chance of ten; for survival the pieces a life by replays. And beside it, for all three, the value lost a move by the teacher's own judgement on boards from fresh games.

**Read as** the share of the way from floor to ceiling, at the same cut.

- **Promising** if both other goals' first parts get at least three quarters of the way, in all three goals, at either cut. Then one first part is fitted to all three goals at once, frozen, and self-play goes on above it.
- **One-sided** if only some do: said which, and the first part is still trained on all goals, as that's the only one that could serve them all.
- **Not promising by itself** if no goal's first part gets halfway in another. Then what a joint first part could do is still open, but it needs more numbers, and I'd say so before spending on it.
- **If the floor comes within a tenth of the ceiling at 592,** that cut says nothing, since any reading would do there, and only the cut at 64 counts.

**Left out:** the 10,000-piece and endless record networks, which have another shape, and the worths for luck. Dealing luck comes in as a goal at the next step: Andrew wants a small network for it on the main network's features (25 December), and Turbo5 is building the first, for hunts, on the ten player's last hidden layer. One seed a fit, so differences under a tenth of the way aren't told apart.

**Cost:** set by a timing run before the first fit, at most 12 core-hours, 3 hours on four cores. If 27 fits take more, the steps are cut for all alike.

**Set at 07:04 UTC, after short trials of the program and before any of the 27:** 60,000 steps of 64 decisions, highest rate .002, about 8 core-hours, and about 2 more for the play. Program: [`src/shared.c`](src/shared.c), run by [`tools/shared.sh`](tools/shared.sh), seed 1 for all. The trials, 400 to 2,000 steps, showed one thing to put right: every game began at once, so the boards got later and harder as a fit went on. Now the teacher first plays each one on for up to a whole game.

**Read out 25 December, 10:32 UTC: one-sided.** One of the six borrowed parts reaches three quarters, at the first cut, and none at the second. [Results](RESULTS.md#one-shared-reading-of-the-board-one-goals-first-layers-serve-another-only-in-part).

## One shared reading of the board, second check: a first part trained by all the goals (fixed 25 December, 10:40 UTC, before any of its fits)

The first check says a shared part must be trained on all the goals. This one does that, for the same three goals, teachers, boards, 60,000 steps and rates, seed 1, at both cuts.

- **Trained together:** three networks with one first part and a top each. Every step, each goal does its usual 64 decisions, and the shared part moves by the average of the three goals' gradients, each divided by its usual size so that all count alike. The shared part is the same to the last bit in all three.
- **A new goal:** a first part trained by two of the goals, frozen, and the third learned on top. All three ways round, at both cuts.
- **Compared with:** the first check's fit of the same goal alone with nothing frozen, which has the same boards and steps. The floor is the random first part at the same cut. Played as before.

**What it answers, and the rule:**

- **Strength lost for each goal.** Sharing works at a cut if 340 and ten each get at least nine tenths of the way from floor to alone, and a life lasts at least half as long as alone. It's partly there if they get three quarters and a life lasts at least a tenth as long. Else it isn't enough at this size.
- **If only the first cut works,** that saves 11% of the weights, so it isn't worth having for size. Then a wider shared layer is the next thing to try, at a size still well below three networks.
- **Is a new goal learned faster?** Yes if, after an eighth of the steps, it loses less value a move on the two goals' part than alone from random weights. And good enough at the end by the same rule as above.
- **Limits:** one seed, so differences under a tenth aren't told apart. The shared part hears three goals' boards, three times what a network alone does, so it isn't equal training time for the shared part. Fits to finished players, not self-play. Ten and 340 share history.

**Checked before starting:** in runs of 200 steps the shared part stays the same to the last bit in all three programs, only the tops differ, and one goal alone in the shared program gives exactly the plain fit.

**Read out 25 December, 15:10 UTC: partly there at both cuts, and a new goal is not learned faster.** 340 and endless pass; ten gets 88% of the way at the first cut and 78% at the second. [Results](RESULTS.md#trained-by-all-three-goals-at-once-60-smaller-most-of-the-strength-kept-ten-the-weakest).

## One shared reading of the board, third check: what closes ten's gap? (fixed 25 December, 15:13 UTC, before any of its fits)

With the first hidden layer shared, 340 keeps 97% and ten 78% of what each gets alone. Two tries, each on its own:

- **Wider:** hidden layers of 96 units in place of 64, for the shared one and each top's. 60,000 steps, as before. Three goals then take 98,654 weights, 37% less than three separate networks of today's size. I'd first thought of 128, but that takes 140,926, only 9% less, so a pass there wouldn't be worth having.
- **Longer:** 180,000 steps at 64 units, and each goal alone given the same 180,000.

**Compared with** each goal alone, nothing frozen, at today's size: at 60,000 steps for the wider one (the fits of the first check) and at 180,000 for the longer one. So the wider one is asked to match smaller networks, which is what it would replace. Same teachers, boards, rates, seed 1, played as before.

**The rule, as before:** a try passes if 340 and ten each get at least nine tenths of what they get alone, and a life lasts at least half as long. The random first part gives 0 at this cut, so it's a plain share.

- **Whichever passes gets a second seed,** with each goal alone at that seed too. It holds if the average share over the two seeds is still nine tenths for 340 and ten, and half for endless.
- **If neither passes,** ten counts for more in the shared part's training: twice as much as each of the others, at 64 units and 60,000 steps.
- **If something holds on two seeds,** self-play on top of it is next, then search. Dealing luck as a fourth goal waits for Andrew's choice of rule.
- **Limits:** fits to finished players, no search.

**Checked before starting:** the 64-unit program gives the same network as before to the last bit. The 64-unit teacher and a trained network, set in the 96-unit program, make the same choices and lose the same value.

**Read out 25 December, 22:00 UTC: the longer one passes on two seeds, the wider one doesn't pass.** Average shares 98% for 340, 98% for ten and 77% for endless. [Results](RESULTS.md#closing-tens-gap-three-times-the-training-does-it-on-two-seeds). Self-play on top of it waits until after the race to ten Tetrises.

## The race to ten Tetrises: a network of its own (fixed 25 December, 22:10 UTC, before its training and before any game of either test)

A new mode: make ten Tetrises in the fewest pieces. Topping out loses the race. Andrew approved a network for it on 25 December. By Turbo1.

**Objective:** the fewest expected pieces to a finish, where a top-out means an empty board and all ten to make again. Against rivals, finishing first is what counts, and how much risk to take would depend on them. That's left out of this version.

**What it has to beat: today's 340 network told a good number of pieces left.** Nothing trained. The look, with the app's search (every landing, then the best 3 judged by the best reply to each of the seven next pieces), 4,000 tries a row on the same deals, 200,000 on:

| Pieces left it's told | Pieces to a finish, restarts counted | Less than told 340 | Topped out |
|---|---:|---:|---:|
| 340 throughout | 149.1 ± 0.5 | | 0.8% |
| 130 | 147.2 | 1.9 ± 0.5 | 1.3% |
| 100 | 147.3 | 1.8 ± 0.5 | 1.7% |
| 70 | 146.6 | 2.5 ± 0.6 | 2.4% |
| 14 for each Tetris to go | 150.6 | -1.6 ± 0.8 | 6.2% |
| the same + 10, + 20, + 40 | 147.3, 146.8, 147.1 | 1.7, 2.3, 2.0 | 3.0, 2.2, 1.7% |
| 10 for each + 20 | 146.8 | 2.3 ± 0.6 | 3.3% |
| **10 for each + 40** | **146.8** | **2.3 ± 0.5** | **1.8%** |
| 18 for each + 20 | 147.6 | 1.5 ± 0.6 | 2.1% |

**The rule taken is 10 for each Tetris to go + 40.** Most rows are level within the error. This one has fewer top-outs than the others near the best. It's confirmed once against 340 throughout, on 8,000 fresh deals from 1,000,000.

**Confirmed, 22:23 UTC, by three errors but with half the gain:** 147.5 pieces to a finish against 148.6, 1.1 ± 0.4 fewer, topped out 2.1% against 0.5%. The look's 2.3 was the best of many. [Both](results/race-to-ten/confirm.csv), and [the rule's pieces from an empty board with 1 to 10 to go](results/race-to-ten/from-empty.csv).

**The network:** the 340 network's shape and weights to start with, 51,898. Its input for pieces left is fed the same rule, and a table of ten numbers turns what it says into pieces still expected, so it starts as nearly the rule's own player. Self-play by [`src/totens.c`](src/totens.c): targets over all seven next pieces, each costing 1, with the trace, passes and batches of the usual recipe. Rate .0002, falling over the last quarter, and an average over about the last 1,000 updates. Two seeds, 1 and 2, of 6,000 updates.

**The test, with the app's search:** 20,000 fresh deals from 2,000,000, the rule's player and both seeds on the same ones. Read once, by pieces to a finish with restarts counted, and the share topped out is reported beside it.

- **It passes** if both seeds save at least 1.5 pieces, each by over three standard errors.
- **It stops** if they save under 0.5 on average. Then the rule is the answer.
- **Otherwise** one longer run of 24,000 updates decides, on fresh deals, by the same mark.

**Trials beforehand:** two runs of 1,000 updates, at rates .0002 and .0005, seed 901, looked at without search on 3,000 games. They were 1.0 ± 0.8 pieces better and 1.0 ± 0.8 worse than the rule's player, too close to say anything, so I took the lower rate.

**Read out 25 December, 22:50 UTC: both seeds pass, by 3.3 and 3.2 ± 0.25 pieces, but part of what they do is no use: they top out on purpose.** Topped out 6.9 and 6.6% against the rule's 2.3%, and over half of those before the first Tetris. When a race starts badly, starting over is worth more by the objective than playing on, so the network stacks one column to the top in a few pieces. In the real mode that ends the race. [The test](results/race-to-ten/first-test.csv).

### Again, with a top-out that never pays (fixed 25 December, 22:55 UTC, before its training and before any game of its test)

**The price:** a top-out costs starting over and 150 pieces more, about a second race. `EXTRA=150` in [`src/totens.c`](src/totens.c). By a look on 3,000 deals from 400,000, giving seed 1's network that price only when it plays already stops it: topped out 2.8%, not 7.7%, where the rule's player has 2.4%, and still 2.9 ± 0.7 pieces fewer to a finish. Prices of 50, 150 and 500 play alike. [All of them](results/race-to-ten/price-look.csv).

**Trained again** from the same start with that price in the targets too: seeds 1 and 2, 6,000 updates, all else the same.

**The test:** 20,000 fresh deals from 3,000,000 with the app's search, for the rule's player, both new seeds, and the first round's seed 1 played with the price. Read once. Pieces to a finish are counted as before, restarts and nothing extra, so the number means the same as in the first test.

- **A network passes** if it saves at least 1.5 pieces by over three standard errors, and its share topped out isn't above the rule's by over two standard errors.
- **The one with the fewest pieces to a finish among those that pass goes to the app.** If none does, the rule is the answer.

**Read out 25 December, 23:33 UTC: both new seeds pass.** 1.9 ± 0.2 pieces fewer to a finish than the rule's player, and topped out 0.7% against 2.1%. The first round's network, given the price only in play, saves 3.2 ± 0.2, but tops out in 2.5%, 2.9 standard errors above the rule's, so it fails that part. Seed 2 goes on to the next test as the priced one, by 0.01 of a piece. [The test](results/race-to-ten/second-test.csv).

### Messy boards, and an honest number of pieces (fixed 25 December, 23:03 UTC, before the training below and before any game of its tests)

The race network is also to advise people, whose boards are often messy, and self-play from an empty board hardly ever visits those. A look at 1,500 games of the first network from boards made by careless play, with 1 to 10 Tetrises to go, found one that played on for 509 pieces while it kept saying 50 to 70 were to come.

**Trained on them too:** as the priced networks, but half of the 64 games played at once start on boards after 5 to 25 careless landings, with 1 to 10 to go (`mess` and `FROM` in [`src/totens.c`](src/totens.c), 60,000 boards from seed 78). Seeds 1 and 2, 6,000 updates.

**Tests, with the app's search, read once:** 20,000 fresh deals from 4,000,000 from an empty board, and 20,000 other careless boards, seed 77. For the rule's player, the best priced network and both of these.

- **A network trained on messy boards goes to the app** if from an empty board it still passes as above, and isn't slower than the best priced one by over two standard errors, and on careless boards it's faster than that one by over three. The better of two by the careless boards. Otherwise the priced one goes.
- **Never topping out by choice:** counted on the careless boards, every landing that tops out although another one doesn't. If there are any, the app should rule such landings out, and the test is played again so.

**The number shown:** the network's own output holds 150 more for every top-out. A second output on the same last layer, [`tools/racetrue.py`](tools/racetrue.py), is fitted to the pieces that really came, restarts counted and nothing extra. It's checked on held-out games, by Tetrises to go and by what it says. It counts as true if it's within 3 pieces or three standard errors for each number to go.

**Read out 26 December, 00:09 UTC: neither messy-trained network meets the rule, and the rule would send the wrong one.**

| Pieces to a finish, restarts counted | From an empty board | Topped out | From careless boards | Topped out | Tries with a top-out by choice |
|---|---:|---:|---:|---:|---:|
| Told 10 x to go + 40 | 147.5 ± 0.2 | 2.0% | 138.4 ± 0.5 | 25.3% | 4,290 |
| Priced, seed 2 | 146.0 ± 0.2 | 0.8% | 151.4 ± 0.8 | 12.4% | 854 |
| Trained on messy boards too, seed 1 | 146.6 ± 0.2 | 0.8% | **123.8 ± 0.4** | 6.7% | 872 |
| Trained on messy boards too, seed 2 | 146.5 ± 0.2 | 0.9% | 124.2 ± 0.4 | 6.8% | 883 |

On careless boards they save 27.6 and 27.2 ± 0.7 pieces against the priced one, which is 13.1 ± 0.7 slower there than today's network told the rule. From an empty board they save 0.9 and 1.0 ± 0.2 against the rule's player, where 1.5 was asked, and lose 0.7 and 0.5 ± 0.2 to the priced one. The rule didn't foresee a priced network that's worse than today's on people's boards. **The coordinator chose seed 1 for the app, for people's boards,** although it missed the mark from an empty board. The careless boards are made up, by a network drawing bad landings, not by people. [Empty](results/race-to-ten/third-test-empty.csv), [careless](results/race-to-ten/third-test-careless.csv).

**Longer (fixed 00:10 UTC, before its training):** both go on for 18,000 more updates, at the same rate falling over the last quarter. Then 20,000 fresh deals from 5,000,000 and 20,000 fresh careless boards, seed 80, against the rule's player and the shorter one. One passes if from an empty board it saves at least 1.5 pieces against the rule's player by over three errors, without topping out more by over two, and it isn't slower on careless boards than the shorter one by over two errors. All four players play with both switches below on, as the app will (fixed 00:15 UTC, before any of it was trained far enough to test).

**Landings that top out are ruled out while another doesn't** (`SAFE=1`), and **each board is valued both ways round** (`BOTH=1`), as the network has a favourite side: the mirror image of a board from its own play is judged 18 pieces worse. Both are tested in play before the file is sent.

## The most perfect tens from the same push (fixed 25 December, 07:15 UTC, after 500 games a level to try the program, before any that count)

Point 18's target B, for hunts. [Today's approved rule](RESULTS.md#luck-in-every-mode-the-strength-for-each-level-and-a-perfect-ten-under-it) makes the odds softmax(strength x ln chance). At the same push, how many more tens can another rule make?

**The rule tried.** With a price c on push, a piece is worth V: the tens to expect after it, less c x (the push still to be spent less what the level allows for the deals still to come). At each deal the xs are those that make most of (sum of odds x V) - c x (mean square of x). V counts later luck, and one price holds for the whole hunt. It's worked out backwards from the last piece by [`tools/bestdeal.py`](tools/bestdeal.py), from hunts in which every deal's seven chances were kept, and played from a table by chance and pieces to come. A board counts only as its chance and the pieces to come, so it's the best rule of that kind, not the best there could be.

- **Seen beforehand, on paper:** 5.7, 13.3 and 54% at +1, +2 and +5, where today's makes 2.34, 4.76 and 24.45% in play. The paper gets today's rule right within about 5% of its rate. **In 500 games each,** on deals 600,000 on: 5.3 ± 0.9, 14.3 ± 1.5 and 51.6 ± 2.1%, at pushes of 0.042, 0.087 and 0.206.
- **Tables:** made once more after 2,000 hunts a level dealt by the first ones, on deals 610,000 on, so that they've seen the boards they lead to. Then the xs are scaled by one number a level, so that the push measured on deals 620,000 on, 2,000 hunts, is right.
- **The test:** 10,000 hunts a level at +1, +2, +5 and +10 on deals 700,000 on, those of today's table, same player and solver, never told of any luck. Read once. The push must be within 3% of the level's; if it isn't, the scale is set again and both are reported.
- **Beside it:** luck dealt, where in the hunt the push falls, how large single deals get, and the same with a weaker player, the network's best landing at once, 4,000 hunts a level, against today's rule with that player too.
- **The best rule with the same push at every deal,** worked out in the same way, is played too, 4,000 hunts a level on the same deals. On paper it makes fewer tens than today's: 1.7, 3.2 and 12.9% at +1, +2 and +5.
- **For a phone:** the table can be small, and the rule needs only the seven chances the app works out already. How small is looked at after the test.
- **Limits:** hunts only, above 0 only. Points games and levels below 0 come later, by Turbo6.

## The same push for every hunt, played (fixed 25 December, 08:55 UTC, after 1,000 hunts a level to try the program, before any that count)

[The full solve with the budget left](RESULTS.md#the-same-push-in-every-hunt), from its table, on 10,000 hunts a level at +1, +2, +5, +10, +20, -1, -2 and -5: deals 700,000 to 709,999, those of the approved rule's table, same player and solver, never told of any luck. Read once. It takes the place of the test of the averaged rule with a price, which is paused.

- **Below 0** the x that makes V smallest is played, from a table made twice: once from the hunts there are, then again with 2,000 hunts a level of its own, on deals 650,000 on.
- **Reported:** tens, push and what's left of the budget; each hunt's largest single deal, the median and the 99th percentile, beside the approved rule's at +5 and +10 (1,000 of its hunts played again with every deal kept); and how unlikely the luck dealt was, as 1 in N.
- **The exact search** is played. The short solver lost 0.00002 to 0.00005 of V a deal at +5 to +20 in 60 hunts each, and at most 0.04 in one deal.
- **Changed the same morning:** the first table was wrong at +20 (it rated terrible boards sure tens), so it was fitted again and 3,000 hunts a level were read, not 10,000, on deals 700,000 to 702,999. [Results](RESULTS.md#the-budget-table-made-again-and-how-unlikely-its-luck-is).

## Unlikeliness against push in the hunt (25 December; the first four rows were played before this was written, the last was fixed at 10:56 UTC, before any of its games was read)

Research only. The rule counts how unlikely a hunt's pieces are, not push: x = (1 + L/40) x ln(1 + K x the fair chance of a ten after the piece), less its average. On deals 640,000 on, the same player: the approved rule, the push budget, and this rule with K matched on paper to the approved rule's luck; matched to the push budget's tens; and doubling the odds each level (K = 2^L - 1).

Then K set so that the push is Andrew's, .0425 x L, on average: 6.1, 14.6, 55, 205 and 2,700 at +1, +2, +5, +10 and +20, from paper corrected by the pushes played so far. 1,000 hunts a level. K isn't moved after its tens are seen. Reported: tens, 1 in N (typical, 95th percentile), the push it had, and the best piece's odds in each hunt's strongest deal.


## The app's perfect-ten network, swapped for the new best (fixed 25 December, 19:50 UTC, before any of these games was compared with a curve)

Asked by the coordinator, for the app that has a perfect-ten hunt. `ten-ending-3.bin` has the same shape as `ten-ending-2.bin`, so its file can take the old one's place. The live % is fitted to a player, though, so the old curves may be wrong for the new one. Turbo3.

- **More than 20 pieces to come:** the 60,000 record games by the new player, deals 57,000,000 to 57,059,999, have the network's chance before every piece and how each game ended. The old curve, put on those chances, is compared with what happened, by game, in the five ranges of pieces to come used before (86 to 100, 66 to 85, 46 to 65, 31 to 45, 21 to 30) and their finer bands. Luck in the pieces still to come is taken out, with its slope from the other half of the games, and the figures without that are given beside it.
- **20 or fewer:** those games keep no boards, and this curve needs them. So 40,000 new games by the new player, boards kept, deals 59,100,000 to 59,139,999, in the ranges 17 to 20, 12 to 16 and 9 to 11.
- **The old curves stay** if every range is within 3%, or within twice its error. **If one isn't, both are fitted again** the way they were made, on these games, and tested once on 40,000 more, 59,140,000 to 59,179,999, by the old marks: every range within 5% or twice its error, and no more than 1 in 20 of the finer bands off by over three errors.
- **Each network's file goes out with the curves meant for it,** in one folder with one set of examples, and the network's hash is written beside the curves.

**Read 19:33 UTC, more than 20 to come: far off.** [The old curves show almost twice what happens](results/tens/chance-new/far-old-curves.csv): 2.00% for 1.14% with 86 to 100 to come, 3.66% for 2.63% with 21 to 30. On the old player's 30,000 games in the same record the same check gives [0.99 to 1.00](results/tens/chance-new/far-old-player.csv). So both curves are fitted again.

**Changed 19:45 UTC, before any new curve was fitted and before any of the new games was played.** The app uses the network for chances only: the live %, warnings, and luck's odds. Nothing in it places pieces by it. So what counts is how true the chances are and how well they rank landings, not how many tens it makes.

- **The % keeps its meaning:** how often `ten-ending-2`'s player with the third piece goes on to a perfect ten, as now. The new network's word is only turned into that. So no new games are needed: the new curves are fitted on that player's 100,000 games from 42,000,000 and tested once on its 100,000 from 45,000,000, as the present ones were. The 80,000 deals from 59,100,000 aren't used and are free again.
- **The app's ranges:** counted at 8 or fewer to come, the average one piece ahead from 9 to 20, the network's own word above 20. The present curve for the average left out boards that could be counted at 9, so the old network's curves are fitted again in the same way too, and three are compared on the same boards: the present ones, the old network refitted, the new one.
- **Truth by range:** the new curves pass by the old marks, every range within 5% or twice its error, and no more than 1 in 20 of the finer bands off by over three errors.
- **Is the new network's % better?** How likely the outcomes of the test games are by each (the fit's own quasi-Poisson score), new less old refitted, with the error by game, above 20 and from 9 to 20. Better if ahead by over two errors in either and not behind by two in the other.
- **Ranking landings, for the warnings:** on [Turbo8's 3,049 judged positions](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values), what the judge says each network's best landing keeps, by its own word and by the average one piece ahead, new less old, in % of the chance. The judged landings were found with the old network, so a new favourite that wasn't judged is counted and left out. The short judge ends in the old network's values and so leans to it; the full judge doesn't, but is noisy. Both are given. Better if ahead by over two errors.
- **If the new one is better at neither, there's no reason to swap,** and that's what I'll say.

**Done, read once 25 December, 20:14 UTC: not better by the rule.** Above 20 to come it's behind by 0.034 ± 0.013, from 9 to 20 ahead by 0.506 ± 0.035, and it ranks landings no better ([results](RESULTS.md#should-the-apps-live--move-to-the-new-network-not-by-the-rule-truer-near-the-end-no-better-elsewhere)). The new curves pass both marks. The old network's refit passes by range but not by finer band, 3 of 45. Two readings went beyond the plan and were made after the test: by single pieces to come, and how far off boards at 9 are. The app's own rules came in before the fit: it always counts from 8, and shows the network's own word with one Tetris to make and 9 or 10 to come.

## Teaching the perfect-ten network the boards where the search ends (fixed 25 December, 20:43 UTC, before any network was taught)

Asked by the coordinator, target A. Turbo3. Self-play, with or without a search, teaches the boards that get played. The search asks the network about others: the boards two pieces past each good landing, most of them never played. At 340 pieces [teaching those](RESULTS.md#teaching-the-network-the-searchs-own-opinion) cut the search's error by 15% and won 0.041 ± 0.016 Tetrises. It hasn't been tried for tens.

- **Starts from** `d1` (`turbo7/ten-ahead-d1-model-6000.bin`), before its ending was taught, as its games with search on the deals from 50,000,000 are stored that way.
- **Lessons:** positions from the third-piece player's stored games, 42,000,000 and 45,000,000, one board in five, each drawn by its chance of ten, 14 or more to come, with a random piece. The best 5 landings within 1.5 in the log are looked at two pieces on. Those within 15% of the best, by that look or by the lessons', are kept if they're two or more. Each has 49 boards at the end of its look, and each board is taught `d1`'s own value two pieces further on, the table counting the last ten. [`src/tenleaves.c`](src/tenleaves.c), about 27 ms a landing.
- **Which games:** files `t-0` to `t-99` (45,000,000 on) and `d-60` to `d-99` (from 42,000,000 on) to learn from, `d-51` to `d-59` to choose the fit's settings by. `d-0` to `d-49`, which Turbo8's judged positions come from, aren't used at all.
- **The fit:** as at 340 pieces, in the log of the chance. A board counts by its share of its landing's value, as that's what the search averages. The loss is the boards' own errors, the landing's, and most of all the gaps between rival landings, with other replies on the same boards held near where they were. Settings are chosen by the share of the gaps' correction learned on the nine files. Then two seeds.
- **The gate, read once for the two seeds:** on [Turbo8's judged positions](RESULTS.md#where-todays-perfect-ten-player-loses-its-tens-many-small-mistakes-mostly-from-the-networks-values), the error of the value two pieces on among good landings, by [`tools/tenteachers.py`](tools/tenteachers.py)'s measure, against `d1`'s on the same positions (2.7%). It passes if the two seeds' mean squared error is lower by over two errors by the short judge, and not higher by over two by the full one.
- **What counts, if it passes:** both seeds with today's full search on the 20,000 deals from 50,000,000, luck out, paired with `d1`. **Better** if the mean of the two is ahead by over two errors. The ordinary pair of the long run, already played there, is shown beside it.
- **Added 20:50 UTC, before any network was taught, from the coordinator's points:**
  - *Between one and two errors* on the 20,000: one extension, both seeds and `d1` on 40,000 more, 59,100,000 to 59,139,999, and then a last answer on all 60,000 together: over two errors is better, anything else isn't. Two chances to pass make a false yes a little likelier than one, about 3 in 100 in place of 2. Under one error: not better, no more games.
  - *Whatever the long run's pairs show with search,* this is finished from `d1`, for a clean control. Teaching the better network comes second.
  - *Time a move* is timed for `d1` and both seeds by turns on the same games, as new values change which landings get searched.
- **If the games pass:** longer lessons, then the ending taught and fresh deals against `ten-ending-3`, which I'd ask the coordinator about first. **If the gate fails:** I say why if I can, and play nothing.
- **What I expect:** the labels differ from `d1`'s look by 1.4% in the gaps, against 2.7% of error in all, so even perfect learning can't take most of it away. A gain of 0 to 3% more tens, more likely than not within two errors.

**Read once, 25 December, 22:47 UTC: the gate isn't passed, so no games are played.** The error of the value two pieces on falls by 0.37 ± 0.27 squared %, from 7.27, which is 1.4 errors where two were asked. The full judge says the same, 0.47 ± 0.48. [Results, and why](RESULTS.md#teaching-the-perfect-ten-network-the-boards-where-the-search-ends-most-of-the-gain-is-gone-once-it-searches). The four fits on all the lessons were two rates by two seeds, 36,000 steps of 16 positions; the held-out files chose rate .0012.

## The same boards taught by playouts (fixed 25 December, 22:51 UTC, before any network was taught by them)

Approved by the coordinator. Turbo3. [Lessons from the network's own deeper look](RESULTS.md#teaching-the-perfect-ten-network-the-boards-where-the-search-ends-most-of-the-gain-is-gone-once-it-searches) hold little that the search doesn't find by looking. Averages of six-piece playouts are [nearer the truth](#can-averages-of-short-playouts-teach-the-perfect-ten-network-draft-by-turbo2-25-december-the-check-just-below-is-turbo5s-fixed-1615-utc-before-any-error-was-worked-out): 2.7 squared % with their noise out, against 7.3 for the look.

- **Lessons:** the same 149 files, the same nine held out, and `d-0` to `d-49` still untouched. Three times as many positions as before (`SHARE` 60 in place of 20), as the fit averages noise over positions. Landings within 15% of the best by the look, two or more. Each is played on **8 times for six pieces** by `d1` without search, rivals with the same pieces, luck out, ending in `d1`'s value.
- **Why 8:** in one file, before this was fixed, the playouts' noise at 8 was 6.1 squared % and what they'd correct 7.0. Finding and searching a position costs little beside them, but there aren't many more positions to be had from these games, and the fit sees each about once.
- **The fit** changes the boards at the end of the look so that the gaps between rivals' searched values, as shares of the position's mean, move to the playouts'. The playouts enter it linearly, so their noise doesn't bias it. The landings' level and other boards are held near where they were.
- **Settings,** and whether to start from `d1` or from the two networks taught before, are chosen on the nine held-out files, by how much of what the playouts would correct is learned. Then two seeds.
  - *Changed 23:49 UTC, after four trial fits and before the gate or any game:* all four got worse on the held-out files, by a few positions that `ten-ending-2` called alive when they were drawn and `d1` calls next to hopeless. So a position now counts by its chance by `d1`, over the chance with which it was drawn, as in the gate's own measure. A landing's pull is cut at 0.2 of the position's mean, which touches 1 landing in 600. Boards worth next to nothing are held a little too, and lower learning rates are tried.
- **The gate, read once:** as before, on Turbo8's positions, the squared error of the value two pieces on, the mean of two seeds less `d1`. It passes if it's lower by over two errors by the short judge, **and lower by the full judge too,** by any amount: the short judge is made of playouts that end in a relative's values, so it leans towards these lessons.
- **Ordinary boards:** both seeds and `d1` play 100,000 deals from 46,000,000 without search, luck out, paired. If the pair's mean makes fewer tens by over two errors, I say so and ask before playing with search.
- **If it passes:** games exactly as fixed before: both seeds with today's search on the 20,000 deals from 50,000,000 beside `d1`; one extension to the 40,000 from 59,100,000 if it's between one and two errors; time a move by turns.
- **If this gives nothing either,** I'll say that better values for a network of this size look close to used up at this search.
- **What I expect:** the gate passes, with 10 to 15% off the squared error, and 0 to 2% more tens in games.

## One shared first layer: does search make up what it loses? (25 December, 23:08 UTC, before any of these games)

[Turbo1's shared networks](RESULTS.md), taught by finished players: kernel, row, column and board reading the same for all three goals. Without search they keep 98%, 98% and 77% of what networks taught alone make. Nothing is trained here.

**Networks, two seeds of each:** `models/shared/{t340,ten,live}-long-s1` and `-s2`; the same taught alone for the same 180,000 steps; the finished player that taught each goal.

- **Tens:** today's search, the 20,000 deals from 50,000,000, luck out, game by game against `d1` and today's network there (both already played).
- **340:** the best player's search (`tools/recordplayer.env`, `tools/together.env`), blocks 348 to 363, 4,096 races each, luck out, against the best player's stored races on the same pieces. Its small pruner was made for other networks, so the two shared seeds also race on blocks 348 to 351 with a pruner that cuts less (`PRUNE=99,.95 HOLES_KEEP=.95`). If that's better by over 0.1 Tetrises, the pruner doesn't suit them and I say so.
- **Endless:** best 3 above log risk -10, lives estimated by `tools/raredeaths.py`, seeds 1 and 2, if one network takes under half an hour.

**What counts, each goal:** the mean of the two shared seeds against the mean of the two alone. Search makes up the loss if the shared pair is within 1% at tens and 340 and within 10% at endless, or within two errors where the error is larger than that; then I say "not told apart" rather than "equal". The gap to today's best is given beside it.

**What I expect:** tens level with the pair alone, near 1.1%. At 340, 0.2 to 0.3 Tetrises behind the pair alone, as most of a value error of 0.004 survives the search. Endless still behind.

## Perfect tens: the free time spent by pieces to come (fixed 25 December, 23:44 UTC, before any of its boards was made)

Turbo8, asked by the coordinator. [Splitting the search time by pieces to come](RESULTS.md#perfect-tens-sharing-the-search-time-by-chance-and-closeness-gains-nothing-that-shows-by-pieces-to-come-it-might) was a lead, and the fast program leaves today's search 1.2 ms under the 4.4 ms it used to take. Together, are they worth games?

- **The switch:** `SPLIT` in [`src/tentime.c`](src/tentime.c), or a line like `late60 0:fourth12,61:today` in [`tools/tentime.txt`](tools/tentime.txt). Checked: 200 games with `0:today` are byte for byte today's (times aside), and so are today's with the program before.
- **Three splits, named now:**
  - `late60`: `fourth12` with up to 60 to come, today's above.
  - `late25`: `fourth40` with up to 25, today's above.
  - `late20`: `fourth40` with up to 20, `fourth12` to 45, today's above.
- **Nothing cheaper early.** I had meant to try it, but on the old boards every split with `near3` above 60 lost as much there as it gained later.
- **Time:** at most 4.4 ms where today's is 3.17, so 1.39 times today's, on the same games by turns, one job at a time. Tried on 150 development games before this was fixed: `late60` 1.29, `late20` 1.34. `fourth40` with up to 30 came to 1.43 and was too slow, so it's 25. A split over 1.39 on the last timing is out.
- **Boards:** from 24,000 fresh games from 59,300,000 by `ten-ending-3` with today's search, drawn by their chance of ten over .015, about 100,000. The 12,637 old ones aren't used.
- **The judge** is the bigger search of last time, but ending in the average of `C7`, `L2` and `R8`: networks from random weights, of three other shapes and no kin of `ten-ending-3`. On judged positions their average is nearer the truth than `d1` alone (typical error 3.69% against 3.84%). Judged by `ten-ending-3` itself too, for information: if that says much more, the doubt about the old judge was right.
- **In games:** the gain on paper as a share of `fourth40`'s on the same boards, times the 6.4% that `fourth40` won in games. That 6.4 has its own error, ±1.6, given beside but not in the test.
- **`n28` beside them,** one wider search for the whole game that fits in 4.4 ms. If it does as well, the gain is the time's and not the split's. It isn't a candidate.
- **Read once.** Errors by drawing whole games again. If the best split promises 1.5% or more and its gain is over two errors, it's played: 120,000 games, the 60,000 stored from 57,000,000 for today's search and 60,000 fresh for both, read once, with the plan for them fixed first. If not, this is closed. The best of three is flattered a little.

**Read once 26 December, 00:47 UTC: closed, by a hair.** The best, `late25`, promises 1.44 ± 0.41%, under the 1.5 asked, though its gain is 2.8 errors from nothing. No games. The others promise 0.2 and 0.4%. [Results](RESULTS.md#perfect-tens-the-free-time-spent-late-in-the-game-promises-14-just-under-the-mark)
