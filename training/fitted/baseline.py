"""How well the frozen baselines already predict these depths, as a reference."""
import json, sys
from fitted import *

def load(path, n, w=32, cap=100):
    x = np.fromfile(path, np.float32); k = x[:10 * w].reshape(10, w); x = x[10 * w:]; F_ = 4 * w + 16
    dense, out = x[:F_ * w].reshape(F_, w), x[F_ * w:F_ * w + w]
    d = np.arange(14) - 13 * np.log1p(n) / np.log1p(cap); basis = np.r_[np.exp(-.5 * d * d), n / cap, 1]
    net = Bands(w)
    with torch.no_grad():
        for p, v in ((net.conv.weight, k[:9].T), (net.conv.bias, k[9]), (net.a.weight, dense[:4 * w].T), (net.a.bias, basis @ dense[4 * w:]),
                     (net.b.weight, out[None] * 1000 / SCALE), (net.b.bias, np.zeros(1))): p.copy_(torch.from_numpy(np.array(v, np.float32)))
    return net

if __name__ == '__main__':
    test = dict(np.load(D / 'test.npz'))
    for n in (3, 4):
        if (D / f'exact{n}.npz').exists(): test |= dict(np.load(D / f'exact{n}.npz'))
    b = test['normal_board']; m = here.parent / 'models/38.bin'; o = np.empty(len(b), np.float32)
    C.original(str(m).encode(), ptr(np.ascontiguousarray(b)), ctypes.c_long(len(b)), 3, ptr(o))
    print('port vs trainer, max difference in points:', abs(predict(load(m, 3), b) - o).max(), 'sd', o.std())
    for n in range(1, 5):
        for kind in ('normal', 'disrupted'):
            r = [measure(load(here.parent / f'models/{i:02d}.bin', n), n, test, kind) for i in range(0, 64, 4)]
            if r[0]: print(n, kind, json.dumps({k: round(float(np.mean([x[k] for x in r])), 2) for k in r[0]}))
