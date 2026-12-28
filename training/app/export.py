"""Writes our networks in the TurboStack app's checkpoint format (WTCK) and its way round, and checks them. Run from training/app/ with numpy.

python3 export.py value IN.bin OUT.weights [BITS]     a row-and-column value network, WIDTH=16 CAP=340, 24/16/64
python3 export.py pruner IN.net OUT.weights [BITS]    a pruning network, 16/24/128
python3 export.py endless IN.bin OUT.weights [BITS]   the endless player, WIDTH=16 CAP=1, 24/16/64: three outputs: points to come in thousands, the log of the risk, and Tetrises in the next 100 pieces
python3 export.py further IN.bin OUT.weights [BITS]   the endless player trained further, as `endless` with its own forecast
python3 export.py dialled IN.bin OUT.weights [BITS]   the 10,000-piece player: a dial's network with its price fixed, three outputs as `endless`
python3 export.py show FILE.weights LINES_LEFT ROWS [PIECES_LEFT]     what the plain forward pass below makes of a board
BITS=16 or 8 rounds the weights (each output's own scale for 8) and writes them as floats again: to measure what small storage costs."""
import struct, sys
import numpy as np
NAMES = ['conv/kernel', 'conv/bias', 'rows/kernel', 'rows/bias', 'cols/kernel', 'cols/bias', 'dense1/kernel', 'dense1/bias', 'dense2/kernel', 'dense2/bias', 'out/kernel', 'out/bias']
def write(path, arrays):
    with open(path, 'wb') as f:
        f.write(b'WTCK' + struct.pack('<II', 1, len(arrays)))
        for n, a in zip(NAMES, arrays):
            f.write(struct.pack('<I', len(n)) + n.encode() + struct.pack('<I', a.ndim) + struct.pack(f'<{a.ndim}I', *a.shape) + a.astype('<f4').tobytes())
def read(path):
    b = open(path, 'rb').read(); at = 12; out = []; assert b[:4] == b'WTCK'
    for _ in range(struct.unpack('<I', b[8:12])[0]):
        n = struct.unpack_from('<I', b, at)[0]; at += 4 + n; d = struct.unpack_from('<I', b, at)[0]; shape = struct.unpack_from(f'<{d}I', b, at + 4); at += 4 + 4 * d
        k = int(np.prod(shape)); out.append(np.frombuffer(b, '<f4', k, at).reshape(shape)); at += 4 * k
    return out
def value(path):
    x = np.fromfile(path, '<f4'); at = 0; got = []
    for s in ((13, 16), (161, 24), (289, 16), (608, 64), (65, 64), (65,), (65,)): k = int(np.prod(s)); got.append(x[at:at + k].reshape(s)); at += k
    assert at == len(x); kernel, rows, cols, dense, residual, out, _ = got  # the last is the chance of surviving, which the app doesn't need
    kernel, bias = kernel[:12].reshape(4, 3, 16)[:, ::-1], kernel[12]       # ours counts columns from the right
    d = np.concatenate([dense[:432], dense[432:592].reshape(10, 16, 64)[::-1].reshape(160, 64), dense[592:607]])
    return [kernel.reshape(4, 3, 1, 16), bias, rows[:160].reshape(1, 10, 16, 24)[:, ::-1], rows[160], cols[:288].reshape(18, 1, 16, 16), cols[288], d, dense[607], residual[:64], residual[64], out[:64, None], out[64:]]
def endless(path, fixed=np.append(np.exp(-.5 * (np.arange(14) - 13.) ** 2), 1), forecast='../models/app/forecast-endless.bin'):
    """The same shape. Its 15 clock inputs never change, so they are folded into dense1's bias and their weights are zero: whatever the app feeds them, the answer is the same."""
    x = np.fromfile(path, '<f4'); a = value(path)
    a[7] = (a[7] + fixed @ a[6][592:]).astype('<f4'); a[6] = a[6].copy(); a[6][592:] = 0; risk = x[-65:]; f = np.fromfile(forecast, '<f4')
    a[10], a[11] = np.stack([a[10][:, 0], risk[:64], f[:64]], 1), np.array([a[11][0], risk[64], f[64]]); return a
def further(path): return endless(path, forecast='../models/app/forecast-endless-further.bin')
def dialled(path, price=772496, low=3600, high=72e6):
    """A dial's network at one price for good, folded in the same way."""
    u = 2 * np.log(price / low) / np.log(high / low) - 1; return endless(path, np.concatenate([[u], np.exp(-8 * (u - (np.arange(9) - 4) / 4) ** 2), np.zeros(5)]), '../models/app/forecast-long.bin')
def endless_worth(w, rows, price=1611401110.88):
    """The board's worth in points when the endless player plays on: Tetris points to come less the price of dying x the risk of it. Also the two apart, and F, Tetrises expected in the next 100 pieces."""
    q, risk, f = forward(w, walled(rows), np.zeros(15), .05); return 1000 * q - price * np.exp(min(risk, 0)), q, risk, max(f, 0)
def pruner(path):
    x = np.fromfile(path, '<f4')[3:]; at = 0; got = []
    for s in ((13, 16), (161, 24), (289, 16), (596, 128), (129, 128), (129, 380)): k = int(np.prod(s)); got.append(x[at:at + k].reshape(s)); at += k
    assert at == len(x); c, r, l, d, e, o = got
    return [c[:12].reshape(4, 3, 1, 16), c[12], r[:160].reshape(1, 10, 16, 24), r[160], l[:288].reshape(18, 1, 16, 16), l[288], d[:595], d[595], e[:128], e[128], o[:128], o[128]]
def rounded(a, bits):
    top = 2 ** (bits - 1) - 1; axes = tuple(range(a.ndim - 1)) if bits == 8 and a.ndim > 1 else None
    if bits == 8 and a.ndim == 1: bits = 16; top = 32767                    # biases keep 16
    s = np.abs(a).max(axis=axes, keepdims=True) / top; s = np.where(s == 0, 1, s); return np.rint(a / s) * s
def pieces_left(lines, cells): return min(340, max(1, (10 * lines + 84 - cells) // 4))
def correction(lines): return float(np.interp(lines, [1, 5, 10, 20, 40, 70, 100, 130], [117, -120, -100, 81, 324, 697, 1050, 1492]))  # to add to a forecast of the game's points
def clock(n):
    d = np.arange(14) - 13 * np.log1p(n) / np.log1p(340); return np.append(np.exp(-.5 * d * d), n / 340)
def walled(rows):
    b = np.ones((21, 12)); b[:20, 1:11] = [[int(rows[3 * y:3 * y + 3], 16) >> (9 - x) & 1 for x in range(10)] for y in range(20)]; return b
def forward(w, board, extra, leak):
    """The app's own forward pass (src/value.wac): only `extra` and `leak` differ between dist5, our value network and the pruner."""
    act = lambda x: np.where(x > 0, x, leak * x); w = [a.astype(float) for a in w]
    a = act(np.array([[np.tensordot(board[y:y + 4, x:x + 3], w[0][:, :, 0], 2) for x in range(10)] for y in range(18)]) + w[1])
    r = act(np.einsum('yxk,xkj->yj', a, w[2][0]) + w[3]); c = act(np.einsum('yxk,ykj->xj', a, w[4][:, 0]) + w[5])
    h = act(np.concatenate([r.ravel(), c.ravel(), extra]) @ w[6] + w[7]); return (act(h @ w[8] + w[9]) + h) @ w[10] + w[11]
if __name__ == '__main__':
    what, path = sys.argv[1:3]
    if what == 'show':
        w = read(path); rows = sys.argv[4]; lines = int(sys.argv[3]); b = walled(rows); n = w[6].shape[0] - 592
        if n == 15: p = int(sys.argv[5]) if len(sys.argv) > 5 else pieces_left(lines, int(b[:20, 1:11].sum())); print('pieces left', p, 'points still to come', round(1000 * float(forward(w, b, clock(p), .05)[0]), 2))
        else: print(np.round(forward(w, b, np.array([lines / 130, min(lines, 10) / 10, lines <= 4], float), .01 if w[10].shape[1] == 2 else 0) * (1000 if w[10].shape[1] == 2 else 1), 3))
    else:
        w = {'value': value, 'pruner': pruner, 'endless': endless, 'further': further, 'dialled': dialled}[what](path)
        if len(sys.argv) > 4: w = [rounded(a, int(sys.argv[4])) for a in w]
        write(sys.argv[3], w)
