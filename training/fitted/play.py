"""Play the last n pieces from the same held-out boards and piece sequences: depth-by-depth networks against the student.
usage: play.py RUN [N ...]"""
import json, sys
from fitted import *
from score import chain

def student():
    so = here / 'student.so'; subprocess.run(['gcc', '-std=gnu11', '-O3', '-march=native', '-fopenmp-simd', '-shared', '-fPIC', '-w', here / 'student.c', '-lm', '-o', so], check=True)
    S = ctypes.CDLL(str(so)); S.load(str(here.parent / 'models/student-selfplay-14596.bin').encode())
    def value(boards, n):
        b = np.ascontiguousarray(boards, np.uint16); o = np.empty(len(b), np.float32); S.values(ptr(b), ctypes.c_long(len(b)), n, ptr(o)); return o
    value.lib = S; return value

def look(value, boards, n):
    """The mean over the next piece of its best placement, with n pieces left on these boards."""
    child, r, over, start = expand(boards); q = r.copy(); live = ~over
    if n > 1: q[live] += value(child[live], n - 1)
    return np.maximum.reduceat(q, start[:-1]).reshape(-1, 7).mean(1)

def step(value, b, total, dead, piece, left, search=0):
    """Place one piece on every live board. value(boards, n) with n pieces left; left counts this one.
    search=k chooses among the best k placements by looking one piece ahead."""
    on = np.flatnonzero(~dead)
    if not len(on): return
    child, r, over, start = expand(b[on]); g = np.arange(len(on)) * 7 + piece[on]
    size = start[g + 1] - start[g]; end = np.cumsum(size); idx = np.repeat(start[g] - (end - size), size) + np.arange(end[-1])
    q = r[idx].copy(); live = ~over[idx]
    if left > 1: q[live] += value(child[idx][live], left - 1)
    if search and left > 1:
        best = np.concatenate([a + np.argsort(-q[a:z], kind='stable')[:search] for a, z in zip(end - size, end)])
        deep = r[idx[best]].copy(); up = live[best]; deep[up] += look(value, child[idx[best[up]]], left - 1)
        q[:] = -np.inf; q[best] = deep
    for k, a, z in zip(on, end - size, end):
        i = idx[a + q[a:z].argmax()]; total[k] += r[i]; dead[k] = over[i]; b[k] = child[i]

def play(value, boards, pieces):
    """Points and top-outs. pieces is boards x n."""
    b = boards.copy(); total = np.zeros(len(b)); dead = np.zeros(len(b), bool); n = pieces.shape[1]
    for t in range(n): step(value, b, total, dead, pieces[:, t], n - t)
    return total, dead

if __name__ == '__main__':
    torch.set_num_threads(int(os.environ.get('THREADS', 4))); run = sys.argv[1]; nets = chain(run, 400); S = student()
    F_ = lambda b, n: predict(nets[n], b)
    test = np.load(D / 'test.npz'); boards = np.ascontiguousarray(test['normal_board'], np.uint16)
    for n in map(int, sys.argv[2:] or [len(nets) - 1]):
        rng = np.random.default_rng(n); p = rng.integers(0, 7, (len(boards), n))
        (x, dx), (y, dy) = play(F_, boards, p), play(S, boards, p); d = x - y
        print(json.dumps(dict(run=run, n=n, boards=len(boards), fitted=round(x.mean(), 1), student=round(y.mean(), 1), difference=round(d.mean(), 1),
              se=round(d.std() / len(d)**.5, 1), fitted_topped=round(float(dx.mean()), 4), student_topped=round(float(dy.mean()), 4))), flush=True)
