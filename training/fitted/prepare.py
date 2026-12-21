"""Board population from the frozen baselines, and exact test values. usage: prepare.py base|3|4"""
import sys, time
from multiprocessing import Pool
from lib import *
D = here / 'data'; D.mkdir(exist_ok=True)
TEST = range(56, 64)  # whole networks, so whole games, are held out

def one(i):
    want = 500 if i in TEST else 900
    return population(here.parent / f'models/{i:02d}.bin', 5000 + i, want, 25)

def siblings(boards, rng, count):
    """Every live placement for one random piece on each of `count` boards."""
    child, r, dead, start = expand(boards[:count]); g = np.arange(count) * 7 + rng.integers(0, 7, count)
    idx = np.concatenate([np.arange(start[k], start[k + 1]) for k in g])
    size = np.array([start[k + 1] - start[k] for k in g])
    return dict(child=child[idx], reward=r[idx], dead=dead[idx], start=np.r_[0, np.cumsum(size)])

if __name__ == '__main__':
    t = time.time(); what = sys.argv[1]; rng = np.random.default_rng(1)
    if what == 'base':
        with Pool(4) as p: out = p.map(one, range(64), chunksize=1)
        tr = [out[i] for i in range(64) if i not in TEST]; te = [out[i] for i in TEST]
        trn, trd = (np.concatenate([x[k] for x in tr]) for k in (0, 1))
        ten, ted = (np.concatenate([x[k] for x in te]) for k in (0, 1))
        seen = {x.tobytes() for x in np.concatenate([trn, trd])}
        new = lambda a: np.array([x for x in np.unique(a, axis=0) if x.tobytes() not in seen])
        ten, ted = (rng.permutation(new(a)) for a in (ten, ted))
        trd = trd[rng.permutation(len(trd))[:len(trd) // 2]]
        np.savez(D / 'train.npz', normal=trn, disrupted=trd)
        z = {}
        for kind, b in (('normal', ten), ('disrupted', ted)):
            s = siblings(b, rng, 1000); live = ~s['dead']
            z |= {f'{kind}_board': b, **{f'{kind}_{k}': v for k, v in s.items()}}
            for n in (1, 2):
                z[f'{kind}_v{n}'] = exact(b, n)
                q = np.zeros(len(live)); q[live] = exact(s['child'][live], n); z[f'{kind}_q{n}'] = q
        np.savez(D / 'test.npz', **z)
        print('train', trn.shape, trd.shape, 'test', ten.shape, ted.shape)
    else:
        n = int(what); z = np.load(D / 'test.npz'); out = {}
        boards, positions = {3: (300, 40), 4: (24, 0)}[n]
        for kind in ('normal', 'disrupted'):
            out[f'{kind}_v{n}'] = exact(z[f'{kind}_board'][:boards], n)
            end = z[f'{kind}_start'][positions]; live = ~z[f'{kind}_dead'][:end]
            q = np.zeros(end)
            if end: q[live] = exact(z[f'{kind}_child'][:end][live], n)
            out[f'{kind}_q{n}'] = q
        np.savez(D / f'exact{n}.npz', **out)
    print(what, f'{time.time() - t:.0f}s')
