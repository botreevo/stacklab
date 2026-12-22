# Plan

What the parallel training sessions are working towards, and the rules that keep their results comparable. The coordinator keeps this file current. Results go in [RESULTS.md](RESULTS.md).

## Goals

1. **Best player at 340 pieces**, starting from an empty board. Andrew chose 340 as a rough equivalent of the older 130-line game, erring slightly short of its 346-piece average. Any training history is allowed.
2. **The simplest from-scratch recipe that gets there.** Random weights, no imported boards, labels or weights, one command. Whatever wins under goal 1 is a target for this to reproduce. Every part has to earn its place: once a recipe works, remove its parts one at a time and drop any that make no measurable difference.
3. **Good play at other lengths**, 1,000 pieces above all, up to 10,000 and eventually endless games. Second to 340 (Andrew, repeated 22 December). Race length, time per move and score make a three-dimensional frontier, looked at in slices: score against time at 340, 1,000 and 10,000 pieces, and points per piece against length at a fixed time per move. Andrew's open question: can a player be trained to survive longer than we can simulate, and if so, what is the highest average points per piece it can score while keeping that property? All singles is 16 points per piece, all Tetrises 120, and today's best about 90. Start with a player trained only to survive.

## Open question: network size

Andrew's earlier experiments found that small networks top out around 22,000–23,000 in greedy 130-line games, against 27,000 for the larger position-aware generator network, but that with search added the two gave about the same strength for the same compute. He settled on small networks because they are simpler and seem easier to train. That is worth revisiting. The width sweep found no gain from size, but it only added filters to the band-pooled shape, so it does not show that larger networks in general stop improving.

## Benchmark

- **Headline:** mean points in 340-piece races from empty, no preview, plotted against compute per move. Every network gets a greedy score (one evaluation per reachable landing). Contenders also get scores with search, at a few budgets.
- **Compute** is single-core time per move on one named machine, with network evaluations per move alongside, since time also depends on how well each network's code is optimised. Compare a small network with search against a large one without at equal compute. Greedy scores alone favour large networks.
- **The frontier.** Andrew wants score against time per move tracked, and to hear of every player that beats the previous frontier significantly. [`tools/frontier.py`](tools/frontier.py) tests a player against the old frontier interpolated at its time, on the same reserved races, and again with its time raised by 40% (10% if timed side by side with an old player). It counts at two standard errors both ways. The coordinator reports it to Andrew.
- **Also report** 100- and 1,000-piece races, and continuous play (points per piece and deaths per million). Run 10,000-piece races only for a new best player, with few games.
- **Streams:** blocks 0–31 are for development and for picking models. They have been used heavily, so a score there flatters whatever was picked on it. Blocks 100–115 are for confirming a player already chosen: do not pick anything on them. **Blocks 116–131 are the same for 1,000-piece races,** set aside on 22 December when no saved race or note had used them. First use, fixed beforehand: the student three ahead at .001, the student at .002 on its own table and the 27K network at .004, 4,096 races each, once, tested first minus second, first minus third and second minus third.
- **Tetris rate.** Give the share of all cleared lines that were cleared by Tetrises beside every score or lifetime, at 340 pieces and in endless play (Andrew's request).
- **Long play must be raced directly**, with each network planning only as far ahead as it was trained to. Planning further costs a lot: 49,000 to 167,000 points over 10,000 pieces for four of five copies. Copies that tie at 340 pieces can still differ by about 80,000 at 10,000, so test several. For 10,000 pieces, networks trained to a horizon of 500 average 70,000 ± 12,000 more than those trained to 340 (662,000 against 592,000, greedy), for about 190 fewer points at 340.
- **Always** compare frozen networks on the same streams, with paired differences and standard errors. Say how many seeds, and whether the player was picked from several. Training score is a poor guide.
- A network trained to horizon H plans min(pieces left, H) ahead. State CAP, PLAY_H and RACE_H.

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

- **Best player, confirmed on blocks 100–115:** the student (below) with adaptive search up to three pieces ahead, at a price of .001: 30,121 ± 52 at about 1.7 ms a move, topping out in 4.8% of races. Two pieces ahead gets 29,977 ± 56 (5/3) at 1.6 ms and 29,836 ± 59 (adaptive) at 0.46 ms. Spending more than price .001 gained nothing clear.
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
- Commit code, tables and small models here. Raw runs and large checkpoints go in the private lab repo. Session disks are temporary, so push anything worth keeping as soon as a run ends.
- Keep every long run attached to your session: start it, or a watcher that waits for it, as a background task. A run that is only detached stops when an idle session loses its machine. This helps you notice a restart but doesn't prevent one: two watched machines restarted on 22 December. So save resumable state every few minutes, have one command that restarts whatever is missing, set a reminder near each expected finish, and push state to the lab repo at each checkpoint.
- Check speed after a restart. Replacement machines have been 2 to 3 times slower, so "equal time" across a restart isn't equal. Report updates and seconds per update, and compare arms that ran side by side or at matched cost.
- Quote scoring rates as points per piece, not per 100. Older tables can stay as they are.
- Publish null results too, briefly.
- Andrew wants to see results as charts. Push the CSV behind every result (learning curves, score against time per move, paired differences) with standard errors, so it can be plotted.
