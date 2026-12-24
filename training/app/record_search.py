"""The record player in plain Python, to read and to port from: `fixed` is the simple search, `move` its own. Slow, up to a second or so a move.
Run from training/app/, with numpy.

python3 record_search.py fixed fixed-moves.json [N]       plays the first N moves there with the fixed search, and compares
python3 record_search.py check record-moves.json [N]      the same with its own search"""
import json, math, sys
import numpy as np
from export import clock, read
GRIDS = [0x00F0, 0x2222, 0x00F0, 0x2222, 0x0660, 0x0660, 0x0660, 0x0660, 0x0E20, 0x44C0, 0x8E00, 0x6440, 0x0E80, 0xC440, 0x2E00, 0x4460,
         0x06C0, 0x4620, 0x06C0, 0x4620, 0x0C60, 0x2640, 0x0C60, 0x2640, 0x0E40, 0x4C40, 0x4E00, 0x4640]  # the app's, four a piece
TURNS = [list(dict.fromkeys(GRIDS[4 * p:4 * p + 4])) for p in range(7)]
FIRST = [sum(len(t) for t in TURNS[:p]) for p in range(7)]           # the pruner's number for a piece's first orientation
CELLS = {g: [(k // 4, k % 4) for k in range(16) if g >> (15 - k) & 1] for g in GRIDS}
VALUE, PRUNER, TABLE = read('record-value.weights'), read('record-pruner.weights'), json.load(open('record-search.json'))

def heights(rows): return [next((20 - y for y in range(20) if rows[y] >> (9 - x) & 1), 0) for x in range(10)]

def landings(rows, piece):
    """Each as (rows after, Tetris made, topped out, the pruner's number): every resting place that sliding and turning on the way down reaches."""
    h = heights(rows); turns = TURNS[piece]; out = []
    free = lambda t, y, x: all(0 <= x + c <= 9 and y + r < 20 and (y + r < 0 or not rows[y + r] >> (9 - x - c) & 1) for r, c in CELLS[turns[t]])
    seen = {(t, -4, x) for t in range(len(turns)) for x in range(-2, 10) if free(t, -4, x)}; todo = list(seen)
    while todo:
        t, y, x = todo.pop()
        for n in ((t, y + 1, x), (t, y, x - 1), (t, y, x + 1), ((t + 1) % len(turns), y, x), ((t - 1) % len(turns), y, x)):
            if n not in seen and free(*n): seen.add(n); todo.append(n)
    for t, y, x in sorted(seen):
        if (t, y + 1, x) in seen: continue
        cells = [(y + r, x + c) for r, c in CELLS[turns[t]]]; new = list(rows)
        for r, c in cells:
            if r >= 0: new[r] |= 1 << (9 - c)
        kept = [r for r in new if r != 1023]; gone = 20 - len(kept); new = [0] * gone + kept
        tucked = any(20 - r <= h[c] for r, c in cells)
        out.append((tuple(new), gone == 4, max(heights(new)) > 15, ((FIRST[piece] + t) * 10 + min(c for _, c in cells)) * 2 + tucked))
    return out

def network(w, boards, extra, leak):
    act = lambda x: np.where(x > 0, x, leak * x); n = len(boards)
    b = np.ones((n, 21, 12)); b[:, :20, 1:11] = (np.array(boards)[:, :, None] >> np.arange(9, -1, -1)) & 1
    s = np.lib.stride_tricks.sliding_window_view(b, (4, 3), (1, 2))
    a = act(np.einsum('nyxab,abk->nyxk', s, w[0][:, :, 0]) + w[1])
    r = act(np.einsum('nyxk,xkj->nyj', a, w[2][0]) + w[3]); c = act(np.einsum('nyxk,ykj->nxj', a, w[4][:, 0]) + w[5])
    h = act(np.concatenate([r.reshape(n, -1), c.reshape(n, -1), np.tile(extra, (n, 1))], 1) @ w[6] + w[7])
    return (act(h @ w[8] + w[9]) + h) @ w[10] + w[11]

class Player:
    """Points here count Tetrises only, 1200 each, whatever the game pays."""
    def __init__(self): self.boards = self.passes = 0
    def value(self, places, left):
        """Of each landing: 1200 if it made a Tetris, plus what the network expects from the `left` pieces after it. Nothing after topping out."""
        v = [1200. * p[1] for p in places]; live = [i for i, p in enumerate(places) if not p[2]]
        if left > 0 and live:
            self.boards += len(live)
            for i, y in zip(live, network(VALUE, [places[i][0] for i in live], clock(left), .05)[:, 0]): v[i] += 1000 * y
        return v
    def lines(self, rows, left): return 4 * left - 60 + sum(bin(r).count('1') for r in rows)
    def replies(self, rows, z, piece):
        """The likeliest landings of a next piece by the pruner's scores z, until they make up 0.8."""
        places = landings(rows, piece); keep = []; got = 0
        if places: y = np.array([z[p[3]] for p in places]); share = np.exp(y - y.max()); share /= share.sum()
        else: return []
        for i in np.argsort(-share, kind='stable'):
            if keep and got >= .8: break
            keep.append(places[i]); got += share[i]
        return keep
    def look(self, rows, deeper):
        """For the fixed search: 340 pieces left and 130 lines left, whatever the board."""
        self.passes += 1; z = network(PRUNER, [rows], np.array([1, 1, 0], float), 0)[0]; total = 0
        for q in range(7):
            keep = self.replies(rows, z, q)
            if not keep: continue                                    # a top-out: nothing more comes
            v = self.value(keep, 340)
            if deeper:
                best = sorted(range(len(v)), key=lambda i: -v[i])[:3]
                v = [1200. * keep[i][1] + (0 if keep[i][2] else self.look(keep[i][0], False)) for i in best]
            total += max(v)
        return total / 7
    def fixed(self, rows, piece):
        """The best 4 landings, each looked at two pieces ahead, going on from the best 3 replies to the first."""
        places = landings(rows, piece); v = self.value(places, 340); best = sorted(range(len(v)), key=lambda i: -v[i])[:4]
        return max(best, key=lambda i: 1200. * places[i][1] + (0 if places[i][2] else self.look(places[i][0], True)), default=None)
    def ahead(self, rows, left, deeper):
        """The average over the next piece of the best reply's points and value, looking `deeper` pieces beyond that from the best three."""
        if left <= 0: return 0
        n = min(130, max(1, (self.lines(rows, left) - self.beyond) // 10)); self.passes += 1; total = 0
        z = network(PRUNER, [rows], np.array([n / 130, min(n, 10) / 10, n <= 4], float), 0)[0]
        for q in range(7):
            keep = self.replies(rows, z, q)
            if not keep: continue                                    # a top-out: nothing more comes
            v = self.value(keep, left - 1)
            if deeper:
                best = sorted(range(len(v)), key=lambda i: -v[i])[:3]
                v = [1200. * keep[i][1] + (0 if keep[i][2] else self.ahead(keep[i][0], left - 1, deeper - 1)) for i in best]
            total += max(v)
        return total / 7
    def move(self, rows, piece, left):
        """The index in landings(rows, piece) of the one to play, with `left` pieces to come, this one included."""
        self.beyond = max(0, self.lines(rows, left) - 1300); places = landings(rows, piece); levels = TABLE['levels']
        if not places: return None
        value = self.value(places, left - 1); depth = [0] * len(places); moved = [0.] * 3; seen = [0] * 3; tall = max(heights(rows))
        band = 3 * ((tall >= 4) + (tall >= 8) + (tall >= 11)) + (left >= 12) + (left >= 60)
        while True:
            later = [0.] * 4                                         # how much a value looked into d deep is still likely to move, on average
            for d in (2, 1, 0): later[d] = later[d + 1] + (levels[d]['prior'] * levels[d]['shift'][band] + moved[d]) / (levels[d]['prior'] + seen[d])
            score = [v + later[d] for v, d in zip(value, depth)]; order = sorted(range(len(score)), key=lambda i: -score[i]); best = order[0]
            if len(order) < 2: return best
            top, pick = TABLE['price'], None
            for i, d in enumerate(depth):
                if d == 3: continue
                gap = score[best] - score[order[1] if i == best else i]; s = levels[d]['spread'][band]; t = gap / s * 10; k = int(t); g = levels[d]['gain']
                worth = 0 if k >= 120 else s * (g[k] + (t - k) * (g[k + 1] - g[k])) / levels[d]['cost'][band]
                if worth > top: top, pick = worth, i
            if pick is None: return best
            d = depth[pick]; v = 1200. * places[pick][1] + (0 if places[pick][2] else self.ahead(places[pick][0], left - 1, d))
            moved[d] += v - value[pick]; seen[d] += 1; value[pick] = v; depth[pick] += 1

if __name__ == '__main__':
    unpack = lambda s: tuple(int(r, 16) for r in s); same = n = boards = passes = 0
    for m in json.load(open(sys.argv[2]))[:int(sys.argv[3]) if len(sys.argv) > 3 else None]:
        p = Player(); rows = unpack(m['rows']); pick = p.fixed(rows, m['piece']) if sys.argv[1] == 'fixed' else p.move(rows, m['piece'], m['pieces_left']); got = landings(rows, m['piece'])[pick][0]; ok = got == unpack(m['rows_after']); same += ok; n += 1
        boards += p.boards; passes += p.passes
        if not ok: print('differs', m)
    print(f'{same} of {n} moves the same; {boards / n:.0f} boards and {passes / n:.0f} pruner runs a move')
