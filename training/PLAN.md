# Plan

What the parallel training sessions are working towards, and the rules that keep their results comparable. The coordinator keeps this file current. Results go in [RESULTS.md](RESULTS.md).

## Goals

1. **Best player at 325 pieces**, starting from an empty board. 325 pieces hold exactly the cells of 130 lines, so this stands in for the older 130-line game. Any training history is allowed.
2. **The simplest from-scratch recipe that gets there.** Random weights, no imported boards, labels or weights, one command. Whatever wins under goal 1 is a target for this to reproduce.
3. **Good play at other lengths**, up to 10,000 pieces. Second to 325. Very long games matter mostly through the death rate, so measure them cheaply.

## Benchmark

- **Headline:** mean points in 325-piece races from empty, no preview, no search: one network evaluation per reachable landing. Players that search are reported in a separate table with their time per move.
- **Also report** 100- and 1,000-piece races, and continuous play (points per 100 and deaths per million). Run 10,000-piece races only for a new best player, with few games.
- **Streams:** blocks 0–31 are for development and for picking models. They have been used heavily, so a score there flatters whatever was picked on it. Blocks 100–115 are for confirming a player already chosen: do not pick anything on them.
- **Always** compare frozen networks on the same streams, with paired differences and standard errors. Say how many seeds, and whether the player was picked from several. Training score is a poor guide.
- A network trained to horizon H plans min(pieces left, H) ahead. State CAP, PLAY_H and RACE_H.

## Tracks

| Track | Question |
|---|---|
| Benchmark and the 27k network | How do Zen and the older position-aware generator network compare under identical rules, and does the latter improve with more training? |
| Network shape | Does a network that knows rows and columns beat the band-pooled one in self-play? |
| Symmetric training | Does valuing a board as the larger of its two orientations, during training, get every seed to commit to a well? |
| Best Zen player | How far do decay, continuation, aligned ensembles and distillation take the existing width-32 pool? |
| Fitted values | Does backward induction on a fixed board population beat self-play, and which shape fits exact values? |

## Working together

- Pull before pushing to `training`, and merge rather than force-push. Give each experiment its own section and files.
- Commit code, tables and small models here. Raw runs and large checkpoints go in the private lab repo. Session disks are temporary, so push anything worth keeping as soon as a run ends.
- Publish null results too, briefly.
