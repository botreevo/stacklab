# Plan

What the parallel training sessions are working towards, and the rules that keep their results comparable. The coordinator keeps this file current. Results go in [RESULTS.md](RESULTS.md).

## Goals

1. **Best player at 340 pieces**, starting from an empty board. Andrew chose 340 as a rough equivalent of the older 130-line game, erring slightly short of its 346-piece average. Any training history is allowed.
2. **The simplest from-scratch recipe that gets there.** Random weights, no imported boards, labels or weights, one command. Whatever wins under goal 1 is a target for this to reproduce. Every part has to earn its place: once a recipe works, remove its parts one at a time and drop any that make no measurable difference.
3. **Good play at other lengths**, up to 10,000 pieces. Second to 340. Very long games matter mostly through the death rate, so measure them cheaply.

## Open question: network size

Andrew's earlier experiments found that small networks top out around 22,000–23,000 in greedy 130-line games, against 27,000 for the larger position-aware generator network, but that with search added the two gave about the same strength for the same compute. He settled on small networks because they are simpler and seem easier to train. That is worth revisiting. The width sweep found no gain from size, but it only added filters to the band-pooled shape, so it does not show that larger networks in general stop improving.

## Benchmark

- **Headline:** mean points in 340-piece races from empty, no preview, plotted against compute per move. Every network gets a greedy score (one evaluation per reachable landing). Contenders also get scores with search, at a few budgets.
- **Compute** is single-core time per move on one named machine, with network evaluations per move alongside, since time also depends on how well each network's code is optimised. Compare a small network with search against a large one without at equal compute. Greedy scores alone favour large networks.
- **Also report** 100- and 1,000-piece races, and continuous play (points per 100 and deaths per million). Run 10,000-piece races only for a new best player, with few games.
- **Streams:** blocks 0–31 are for development and for picking models. They have been used heavily, so a score there flatters whatever was picked on it. Blocks 100–115 are for confirming a player already chosen: do not pick anything on them.
- **Always** compare frozen networks on the same streams, with paired differences and standard errors. Say how many seeds, and whether the player was picked from several. Training score is a poor guide.
- A network trained to horizon H plans min(pieces left, H) ahead. State CAP, PLAY_H and RACE_H.

## Where things stand

Greedy, 340-piece races, blocks 0–3 ([details](RESULTS.md)): the from-scratch generator network scores 27,158 ± 140, the best single Zen network 22,052 ± 183. The generator is the player to beat, and the 5,100-point gap is the main thing to explain: network shape, seven-piece targets, or training compute.

All three matter:

- **Targets.** After an hour each and a decayed finish, two band-pooled width-32 networks trained on seven-piece targets score about 24,040, about 1,500 above the same networks trained on ordinary targets (blocks 16–19). Always compare decayed networks: ordinary targets lose about 2,000 without it.
- **Size and shape.** Students fitted to the generator's values tie at about 4,000 weights, whatever their shape. At about 40,000, rows and columns lead bands by about 2,000. This ranks shapes; it doesn't show their ceilings.

## Tracks

| Track | Question |
|---|---|
| Best player | How far does the generator network improve when trained on races of this length? |
| Student in self-play | Does the 26,256-point Zen-format student pass its teacher when it continues with seven-piece targets? |
| Pruning network | Done one piece ahead: about 4 times faster, no measurable loss. Two pieces ahead is next. |
| Adaptive search | One effort dial, the price of time in points per µs, with effort varying by position. Does its score-against-compute curve sit above the fixed settings? |
| Distil search | How much of what search adds can greedy play absorb, if a network is fitted to search values? |
| Strength for compute | With the same search and equal time per move, do small Zen networks catch the generator network? |
| Seven-piece targets | Does a long phase of targets averaged over all seven next pieces lift small Zen networks well past 22,000, and where do they level off? |
| Network shape | Does a network that knows rows and columns beat the band-pooled one in self-play? Do deeper ones: more conv layers, 4×4 filters, no bands, an extra dense layer? The comparison that counts gives every shape seven-piece targets for equal time, since ordinary targets may hold them all back. Shapes are also screened cheaply on fitted values first, and the best for their cost go to self-play. |
| Simple recipe | Starting with the cheap band-pooled shape: when should seven-piece targets switch on (from the start, 2k, 8k, 30k updates, never), at equal training time? Then, can the best shape match the generator from scratch in less than its 22 core-hours? |
| Fitted values | Does backward induction on a fixed board population beat self-play, and which shape fits exact values? |
| Teacher and student | If each shape is fitted to the generator's values, how well does it play? This separates what a shape can represent from what self-play finds. |

Parked until shape and targets are settled, because the gain is about 1%: mirroring boards at random during training (`SYM=4`, `SYM=5`), and whether strong networks become symmetric without help.

## Working together

- Pull before pushing to `training`, and merge rather than force-push. Give each experiment its own section and files.
- Commit code, tables and small models here. Raw runs and large checkpoints go in the private lab repo. Session disks are temporary, so push anything worth keeping as soon as a run ends.
- Publish null results too, briefly.
- Andrew wants to see results as charts. Push the CSV behind every result (learning curves, score against time per move, paired differences) with standard errors, so it can be plotted.
