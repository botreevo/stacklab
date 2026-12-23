// How kind is a deal? The chance that the strongest player makes the goals, from the first 97 pieces alone. The weights are kind.bin
// (ten) or kind-goals.bin (1 to 9), written by tools/kindpack.py from src/kind.c's network. const kind = makeKind(arrayBuffer); kind(pieces) gives a chance for each goal
// in kind.goals. pieces: 97 numbers, 0 to 6 for I O J L S Z T. Later ones are ignored.
(function (root) {
  root.makeKind = function (buffer) {
    const f = new Float32Array(buffer), H = 64, X = H + 10, G = f[0], goals = Array.from(f.subarray(1, 1 + G));
    let at = 1 + G; const take = n => f.subarray(at, at += n), W = [take(H * X), take(H * X), take(H * X)], out = take(G * H), bias = take(G);
    if (at !== f.length) throw Error('kind.bin is the wrong length');
    const sig = x => 1 / (1 + Math.exp(-x));
    const times = (w, x, y) => { for (let i = 0; i < H; i++) { let a = 0; for (let k = 0; k < X; k++) a += w[i * X + k] * x[k]; y[i] = a; } };
    function kind(pieces) {
      if (!(pieces.length >= 97)) throw Error('kind needs 97 pieces');
      const x = new Float64Array(X), y = new Float64Array(X), z = new Float64Array(H), r = new Float64Array(H), c = new Float64Array(H); let odd = 0;
      for (let t = 0; t < 97; t++) {
        const p = pieces[t]; if (!(p >= 0 && p < 7 && p === Math.floor(p))) throw Error('a piece is 0 to 6');
        if (p === 6) odd = 1 - odd;
        for (let k = 0; k < 7; k++) x[H + k] = +(k === p);
        x[H + 7] = t / 97; x[H + 8] = odd; x[H + 9] = 1;
        times(W[0], x, z); times(W[1], x, r); y.set(x);
        for (let i = 0; i < H; i++) y[i] = x[i] * sig(r[i]);
        times(W[2], y, c);
        for (let i = 0; i < H; i++) x[i] += sig(z[i]) * (Math.tanh(c[i]) - x[i]);
      }
      return goals.map((_, g) => { let a = bias[g]; for (let i = 0; i < H; i++) a += out[g * H + i] * x[i]; return sig(a); });
    }
    kind.goals = goals; return kind;
  };
  if (typeof module !== 'undefined') module.exports = root.makeKind;
})(typeof globalThis !== 'undefined' ? globalThis : this);
