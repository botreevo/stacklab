# Plan

What the parallel training sessions are working towards, and the rules that keep their results comparable. The coordinator keeps this file current. Results go in [RESULTS.md](RESULTS.md).

## Goals

1. **Best player at 340 pieces**, starting from an empty board. Andrew chose 340 to stand in for the older 130-line game, which takes 346 pieces on average because about 84 cells are left on the board. Any training history is allowed.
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

Greedy, 340-piece races, blocks 0–3 ([details](RESULTS.md)): the from-scratch generator network scores 26,888 ± 143, the best single Zen network 22,052 ± 183. The generator is the player to beat, and the 4,800-point gap is the main thing to explain: network shape, seven-piece targets, or training compute.

## Tracks

| Track | Question |
|---|---|
| Best player | How far does the generator network improve when trained on races of this length? |
| Strength for compute | With the same search and equal time per move, do small Zen networks catch the generator network? |
| Seven-piece targets | Does a long phase of targets averaged over all seven next pieces lift small Zen networks past 21,000? |
| Network shape | Does a network that knows rows and columns beat the band-pooled one in self-play? Do deeper ones: more conv layers, 4×4 filters, no bands, an extra dense layer? Shapes are screened cheaply on fitted values first, and the best for their cost go to self-play. |
| Simple recipe | Can Zen's trainer, with the row-and-column shape and seven-piece targets, match the generator from scratch in less than its 22 core-hours? |
| Fitted values | Does backward induction on a fixed board population beat self-play, and which shape fits exact values? |

Parked until shape and targets are settled, because the gain is about 1%: mirroring boards at random during training (`SYM=4`, `SYM=5`), and whether strong networks become symmetric without help.

## Working together

- Pull before pushing to `training`, and merge rather than force-push. Give each experiment its own section and files.
- Commit code, tables and small models here. Raw runs and large checkpoints go in the private lab repo. Session disks are temporary, so push anything worth keeping as soon as a run ends.
- Publish null results too, briefly.
