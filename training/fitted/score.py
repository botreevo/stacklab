"""Score saved specialists: exact expected points when they play, and one- against two-piece search labels.
usage: score.py RUN... (RUN is a tag such as position-1-all, or baseline-38)"""
import json, sys
from fitted import *

class Mean:
    def __init__(s, nets): s.nets = nets
    def infer(s, boards): return sum(n.infer(boards) for n in s.nets) / len(s.nets)

def chain(run, depth=4):
    if run.startswith('baseline'):
        from baseline import load
        return [None] + [load(here.parent / f"models/{run.split('-')[1]}.bin", n) for n in range(1, depth + 1)]
    if run.startswith('double') and run[-1] not in 'ab':  # both networks, averaged
        both = list(zip(chain(run + '-a', depth)[1:], chain(run + '-b', depth)[1:])); return [None] + [Mean(x) for x in both]
    nets = [None]
    for n in range(1, depth + 1):
        if not (D / f'{run}-{n}.pt').exists(): break
        net = (Position if run.startswith('double') else NETS[run.split('-')[0]])(); net.load_state_dict(torch.load(D / f'{run}-{n}.pt')); nets.append(net)
    return nets

def search(nets, boards, n, k):
    """k pieces of exhaustive search, with the depth n-k network at the leaves."""
    c = Children(boards); q = c.reward.astype(np.float64)
    if k == 1: q = c.q(nets[n - k])
    else:
        for i in range(0, len(c.live), 4000):
            j = c.live[i:i + 4000]; q[j] += search(nets, c.child[j], n - 1, k - 1)
    return c.label(q)

def played(nets, boards, n):
    """Expected points over the next n pieces, enumerating every piece sequence, playing by the networks."""
    out = np.zeros(len(boards))
    for s in range(0, len(boards), 4000):
        c = Children(boards[s:s + 4000]); q = c.q(nets[n - 1]) if n > 1 else c.reward
        i = np.array([a + q[a:b].argmax() for a, b in zip(c.start[:-1], c.start[1:])]); v = c.reward[i].astype(np.float64)
        if n > 1:
            live = np.flatnonzero(~c.dead[i]); v[live] += played(nets, c.child[i[live]], n - 1)
        out[s:s + 4000] = v.reshape(-1, 7).mean(1)
    return out

if __name__ == '__main__':
    torch.set_num_threads(4); test = dict(np.load(D / 'test.npz'))
    for n in (3, 4):
        if (D / f'exact{n}.npz').exists(): test |= dict(np.load(D / f'exact{n}.npz'))
    for run in sys.argv[1:]:
        nets = chain(run)
        for n in range(1, len(nets)):
            for kind in ('normal', 'disrupted'):
                if f'{kind}_v{n}' not in test: continue
                b = test[f'{kind}_board']; m = measure(nets[n], n, test, kind); v = test[f'{kind}_v{n}']
                k = min(len(v), {1: 1000, 2: 1000, 3: 300, 4: 24}[n]); w = played(nets, b[:k], n); lost = v[:k] - w
                m |= dict(optimal=float(v[:k].mean()), played=float(w.mean()), lost=float(lost.mean()), lost_se=float(lost.std() / k**.5))
                if n in (3, 4) and not run.startswith('baseline'):
                    k2 = min(k, 60)
                    for s in (1, 2): e = search(nets, b[:k2], n, s) - v[:k2]; m |= {f'search{s}_rmse': rms(e), f'search{s}_bias': float(e.mean())}
                print(json.dumps(dict(run=run, n=n, kind=kind, **{x: round(float(y), 3) for x, y in m.items()})), flush=True)
