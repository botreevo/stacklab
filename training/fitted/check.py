"""Two checks on race endings: is each depth's prediction what play then scores, and what does search add?
usage: check.py FIRST_BLOCK LAST_BLOCK RUN N [N ...]"""
from ends import *

if __name__ == '__main__':
    torch.set_num_threads(int(os.environ.get('THREADS', 4))); first, last, run = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    nets = chain(run, 400); S = student(); ns = list(map(int, sys.argv[4:])); p, kept = ends(S, first, last, max(ns))
    fit_ = lambda b, k: predict(nets[k], b); se = lambda d: float(d.std() / len(d)**.5); base = kept[0][1]
    for n in ns:
        b0, t0, d0 = kept[n]; on = np.flatnonzero(~d0); rng = np.random.default_rng(n); out = dict(n=n, boards=len(on)); T = 16
        for name, f in (('fitted', fit_), ('student', S)):  # T random continuations from every board
            b = np.repeat(b0[on], T, 0); q = rng.integers(0, 7, (len(b), n)); got, _ = play(f, b, q); got = got.reshape(-1, T).mean(1)
            said = f(b0[on], n); out |= {f'{name}_predicts': round(float(said.mean()), 1), f'{name}_scores': round(float(got.mean()), 1), f'{name}_gap': round(float((said - got).mean()), 1), f'{name}_gap_se': round(se(said - got), 1)}
        print(json.dumps(out), flush=True); end = {}
        for name, f, k in (('student', S, 0), ('fitted', fit_, 0), ('student+search', S, 3), ('fitted+search', fit_, 3)):
            b, total, dead = b0.copy(), t0.copy(), d0.copy()
            for t in range(340 - n, 340): step(f, b, total, dead, p[:, t], 340 - t, k)
            end[name] = total; d = total - base; print(json.dumps(dict(n=n, ending=name, change=round(d.mean(), 1), se=round(se(d), 1), topped=round(float(dead.mean()), 4))), flush=True)
        d = end['fitted+search'] - end['student+search']; print(json.dumps(dict(n=n, fitted_minus_student_under_search=round(d.mean(), 1), se=round(se(d), 1))), flush=True)
