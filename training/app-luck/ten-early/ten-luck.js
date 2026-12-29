// For the app's mended pair, taught from played-out boards: ../ten-deep90/ten-luck.js with other networks and curves. The levels of `odds` are the old network's still; luck's strengths will be in strengths.csv. README.md says what is new
// Luck that leans on one thing: that ten Tetrises in 100 pieces, a perfect clear with the last of them, stay possible and become likely. The odds of the seven pieces for a board and a level.
// README.md, "Luck for a perfect ten", says it in words.
//   const ten = makeTenLuck(bytes, pruner, bytes2);       // bytes: ten-mended-ending-16.weights. bytes2: ten-mended-careless-16.weights. pruner, only for best's search: those of ten-pruner-16.weights
//   ten.odds({ board, left, tetrises }, level)             // seven odds that add up to 1, for I O J L S Z T
//       board: 20 rows from the top, column j at bit 9 - j. left: pieces still to be dealt, this one included. tetrises: made so far. level: 0 for even odds, 10 for a ten in 9 games of 10 if the player is strong
//   ten.chance({ board, left, tetrises }, ms)             // the chance of a perfect ten to show a player, 0 to 1, for a board between pieces: the next one still unseen, luck 0, a strong player who searches. Not for dealing. From 20 pieces to come it looks one piece ahead, about 10 ms
//   ten.rate({ board, left, tetrises }, piece, limit)      // what each place `piece` can go keeps, best first, to warn by: { exact, landings: [{ rows, lines, chance }] }. A landing that isn't there has lost the ten
//   ten.look({ board, left, tetrises }, limit)             // the same number for one board: { chance, exact }. limit: how many boards may be tried to count it exactly, 20,000 unless given
//   ten.chances({ board, left, tetrises })                 // what they come from: a strong player's chance of a perfect ten after each piece's best landing, 0 if there's none
//   ten.best({ board, left, tetrises }, piece, limit, near, ms) // where a strong player lands it (0 to 6): { rows, lines }, or null if ten is gone wherever it goes. With limit (20,000) it counts out the last nine pieces. With near (0.03) too it searches before that: our best player, twice the perfect tens of the network alone. Give makeTenLuck the pruner's bytes for that, or it's several times slower. ms: it stops by then, the count too, and plays the best so far
//   ten.play({ board, left, tetrises }, piece, limit, near, ms) // best, and chance for the board it leaves: { rows, lines, chance }, both within ms and counted only once
//   ten.prepare({ board, left, tetrises }, ms, piece)     // the last Tetris is solved exactly from 8 pieces to come, which can take a while. This works ahead for up to ms milliseconds, for every place `piece` can go, and says whether it's done: call it again until it is
//       any of the others with { rough: true } beside board, left and tetrises answers at once there too, by the network
//   ten.possible({ board, left, tetrises })                // false once ten can't be made. It's sure when it says false; odds are even from then on
(function (root) {
  'use strict';
  const GOAL = 10, POWER = [0, 0.02, 0.045, 0.09, 0.15, 0.22, 0.285, 0.36, 0.455, 0.55, 0.75], LEAST = 0.001; // POWER: by level, 0 to 10, chosen so that a strong player makes a perfect ten in 1%, 2, 4, 8, 15, 25, 40, 60, 75 and 90% of games. LEAST: before the last three pieces, no piece counts for less than this share of the best one's chance, so that low levels stay close to even
  const GRIDS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]];
  const TURNS = GRIDS.map(p => p.map(g => { const c = []; for (let k = 0; k < 16; k++) if (g >> 15 - k & 1) c.push([k >> 2, k & 3]); return c; }));
  // for shown: ln(what happens / what is said), by pieces to come (left) and by ln(what is said) (ln), on straight lines between. far is for the network's chance x 12.25, near, from NEAR pieces to come, and early, from EARLY, for the average one piece ahead. tools/tensearched.py fits them
  const NEAR = 20, EARLY = 85, SHOWN = {left:[3,4,5,6,7,8,9,10,12,17,25,38,55,75,100],ln:[-15.5,-13.0,-11.0,-9.0,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1.0],far:[[9.124,7.43,6.075,4.714,3.68,2.979,2.262,1.531,0.786,0.032,-1.106],[8.364,6.733,5.437,4.154,3.202,2.572,1.947,1.327,0.711,0.098,-0.817],[7.775,6.206,4.955,3.721,2.82,2.241,1.685,1.154,0.646,0.156,-0.561],[7.284,5.795,4.588,3.375,2.492,1.943,1.442,0.993,0.589,0.217,-0.316],[6.851,5.461,4.308,3.098,2.201,1.663,1.212,0.848,0.551,0.285,-0.102],[6.465,5.164,4.071,2.871,1.947,1.417,1.016,0.741,0.542,0.351,0.039],[1.658,1.53,1.423,1.305,1.202,1.128,1.042,0.928,0.791,0.675,0.514],[1.551,1.448,1.363,1.261,1.163,1.092,1.007,0.892,0.788,0.679,0.545],[1.366,1.307,1.259,1.186,1.094,1.015,0.925,0.859,0.773,0.73,0.592],[1.017,1.043,1.063,1.051,0.979,0.904,0.849,0.817,0.807,0.754,0.627],[0.642,0.767,0.867,0.938,0.952,0.949,0.947,0.883,0.81,0.719,0.583],[0.254,0.494,0.694,0.884,0.969,0.965,0.933,0.892,0.76,0.645,0.47],[-0.071,0.277,0.565,0.826,0.953,0.962,0.941,0.86,0.719,0.564,0.335],[-0.334,0.107,0.459,0.787,0.967,0.975,0.957,0.836,0.643,0.462,0.211],[-0.577,-0.046,0.375,0.774,1.005,1.056,0.941,0.682,0.505,0.343,0.098]],early:[[-0.361,-0.146,0.027,0.201,0.333,0.422,0.512,0.601,0.692,0.782,0.917],[-0.235,-0.047,0.104,0.258,0.376,0.457,0.539,0.623,0.709,0.795,0.925],[-0.139,0.03,0.165,0.303,0.41,0.484,0.561,0.64,0.722,0.805,0.931],[-0.064,0.093,0.217,0.343,0.44,0.507,0.579,0.653,0.731,0.811,0.934],[-0.007,0.145,0.264,0.38,0.468,0.53,0.596,0.665,0.738,0.814,0.931],[0.036,0.187,0.305,0.417,0.499,0.555,0.615,0.678,0.744,0.813,0.92],[0.068,0.22,0.338,0.452,0.534,0.586,0.639,0.694,0.75,0.808,0.895],[0.096,0.248,0.369,0.484,0.565,0.614,0.661,0.708,0.756,0.803,0.872],[0.146,0.298,0.42,0.538,0.619,0.663,0.7,0.733,0.766,0.795,0.832],[0.244,0.392,0.514,0.636,0.721,0.761,0.779,0.784,0.787,0.775,0.752],[0.359,0.498,0.614,0.734,0.82,0.863,0.884,0.87,0.801,0.742,0.664],[0.492,0.617,0.723,0.833,0.898,0.915,0.912,0.874,0.78,0.699,0.58],[0.618,0.73,0.821,0.906,0.944,0.942,0.912,0.859,0.766,0.666,0.516],[0.728,0.831,0.909,0.975,1.002,0.99,0.927,0.848,0.738,0.629,0.469],[0.831,0.927,0.997,1.05,1.054,1.01,0.904,0.787,0.688,0.587,0.429]],near:[[12.534,10.066,8.09,6.108,4.61,3.601,2.58,1.547,0.504,-0.545,-2.126],[10.925,8.676,6.889,5.127,3.828,2.977,2.14,1.315,0.501,-0.306,-1.509],[9.679,7.607,5.966,4.365,3.211,2.479,1.784,1.125,0.494,-0.114,-1.007],[8.649,6.748,5.233,3.751,2.7,2.057,1.477,0.958,0.487,0.05,-0.579],[7.744,6.025,4.638,3.255,2.273,1.694,1.21,0.816,0.488,0.193,-0.239],[6.911,5.38,4.136,2.861,1.934,1.406,0.999,0.711,0.502,0.306,-0.025],[0.757,0.802,0.834,0.857,0.856,0.843,0.817,0.778,0.726,0.723,0.697],[0.72,0.772,0.813,0.85,0.862,0.856,0.837,0.804,0.744,0.706,0.694],[0.656,0.721,0.777,0.835,0.865,0.866,0.848,0.829,0.762,0.728,0.7],[0.541,0.63,0.708,0.795,0.839,0.843,0.832,0.814,0.799,0.777,0.739],[0.421,0.538,0.637,0.735,0.79,0.81,0.82,0.822,0.82,0.813,0.801],[0.299,0.442,0.556,0.664,0.734,0.771,0.801,0.824,0.843,0.858,0.879],[0.196,0.356,0.481,0.601,0.685,0.736,0.782,0.824,0.862,0.899,0.951],[0.111,0.282,0.418,0.549,0.645,0.706,0.766,0.823,0.879,0.933,1.013],[0.032,0.214,0.358,0.501,0.608,0.679,0.751,0.822,0.893,0.964,1.071]]};
  // The network knows boards whose empty column is on the right. So it's asked about the board as it is if the left edge column is higher than the right one, about its mirror image if it's lower, and about both if they're level: then the larger claim counts.
  // Each claim has a cap, for the network sometimes calls a hopeless board likely: with 12 or more to come, a claim x 12.25 above it counts as the least there is, e^-18. On straight lines of the logarithm between these. It's 1.5 times the highest claim on 3 million boards of real games
  const CAP = { left: [12, 17, 25, 38, 55, 75, 100], most: [0.15, 0.09, 0.055, 0.035, 0.0235, 0.0155, 0.0085] };
  const cap = n => { if (n < 12) return Infinity; const { left, most } = CAP; let i = 0; while (i < 5 && n >= left[i + 1]) i++; return most[i] * (most[i + 1] / most[i]) ** ((n - left[i]) / (left[i + 1] - left[i])); };
  const mirrored = rows => Array.from(rows, v => { let m = 0; for (let j = 0; j < 10; j++) m |= (v >> j & 1) << 9 - j; return m; });
  const cells = rows => { let n = 0; for (let v of rows) for (; v; v &= v - 1) n++; return n; }, height = rows => { const y = rows.findIndex(v => v); return y < 0 ? 0 : 20 - y; };
  const FIRST = TURNS.map((_, p) => TURNS.slice(0, p).reduce((n, t) => n + t.length, 0));
  // every board `piece` can make, by dropping, sliding and turning, no kicks: { rows, lines cleared }. Not those that clear one, two or three lines or end over 15 rows: ten is gone there
  // With `scores`, the pruner's 380 for this board: only the likeliest landings, until their shares make up 0.95, at most 8. Landings that lose the ten count in the shares and take places too
  function landings(rows, piece, scores) {
    const turns = TURNS[piece], T = turns.length, h = scores && Array.from({ length: 10 }, (_, j) => { const y = rows.findIndex(v => v >> 9 - j & 1); return y < 0 ? 0 : 20 - y; }), likely = [], at = (t, r, c) => (t * 24 + r + 4) * 14 + c + 3, fits = new Uint8Array(T * 24 * 14), reach = new Uint8Array(T * 24 * 14), todo = [], out = [], seen = new Set();
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4, open = true; r < 20; r++) {
      const ok = turns[t].every(([y, x]) => { const i = r + y, j = c + x; return j >= 0 && j < 10 && i < 20 && (i < 0 || !(rows[i] >> 9 - j & 1)); });
      if (!ok) { open = false; continue; } fits[at(t, r, c)] = 1; if (open) { reach[at(t, r, c)] = 1; todo.push([t, r, c]); }
    }
    const go = (t, r, c) => { if (r < 20 && c > -3 && c < 10) { const k = at(t, r, c); if (fits[k] && !reach[k]) { reach[k] = 1; todo.push([t, r, c]); } } };
    while (todo.length) { const [t, r, c] = todo.pop(); go(t, r + 1, c); go(t, r, c - 1); go(t, r, c + 1); go((t + 1) % T, r, c); go((t + T - 1) % T, r, c); }
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4; r < 20; r++) {
      if (!reach[at(t, r, c)] || r < 19 && fits[at(t, r + 1, c)] || !scores && turns[t].every(([y]) => r + y < 0)) continue;
      if (scores) { likely.push([scores[((FIRST[piece] + t) * 10 + Math.min(...turns[t].map(([, x]) => c + x))) * 2 + turns[t].some(([y, x]) => 20 - r - y <= h[c + x])], t, r, c]); continue; }
      make(t, r, c);
    }
    if (scores && likely.length) { const top = Math.max(...likely.map(a => a[0])), all = likely.reduce((a, l) => a + (l[0] = Math.exp(l[0] - top)), 0); likely.sort((a, b) => b[0] - a[0]); for (let k = 0, got = 0; k < likely.length && k < 8 && (!k || got < 0.95 * all); k++) { got += likely[k][0]; make(...likely[k].slice(1)); } }
    return out;
    function make(t, r, c) {
      const b = Array.from(rows); for (const [y, x] of turns[t]) if (r + y >= 0) b[r + y] |= 512 >> x + c;
      const kept = b.filter(v => v !== 1023), lines = 20 - kept.length; if (lines && lines !== 4) return;
      const after = Array(lines).fill(0).concat(kept), key = after.join(); if (seen.has(key) || after.slice(0, 5).some(v => v)) return; seen.add(key); out.push({ rows: after, lines });
    }
    return out;
  }
  // The network: the app's own shape (src/value.wac, the same as nes-value), told the pieces to come. Its output is the natural logarithm of the chance, plus 10
  // The pruner has the same shape with 128 hidden numbers, no leak, three other extra inputs and 380 outputs: one for each landing of every piece. `inputs` gives the extra ones
  function reader(bytes, leak, inputs) {
    const view = new DataView(bytes.buffer || bytes, bytes.byteOffset || 0), w = [], half = view.getUint32(4, true) === 2; let at = 12; const int = () => (at += 4, view.getUint32(at - 4, true));
    for (let i = 0; i < 12; i++) { const name = int(); at += name; let n = 1; for (let d = int(); d > 0; d--) n *= int(); if (half) { const unit = view.getFloat32(at, true); at += 4; w.push(Float32Array.from({ length: n }, (_, k) => unit * view.getInt16(at + 2 * k, true))); at += 2 * n; } else { w.push(Float32Array.from({ length: n }, (_, k) => view.getFloat32(at + 4 * k, true))); at += 4 * n; } }
    const [ck, cb, rk, rb, lk, lb, d1, b1, d2, b2, ok, ob] = w, D = b1.length, act = x => x > 0 ? x : leak * x, seen = new Float32Array(4096 * 16), rowShare = new Map(), colShare = new Map(), clocks = [];
    for (let p = 0; p < 4096; p++) for (let k = 0; k < 16; k++) { let a = cb[k]; for (let i = 0; i < 12; i++) if (p >> 11 - i & 1) a += ck[i * 16 + k]; seen[p * 16 + k] = act(a); }
    const window = (line, y, j) => { const s = 9 - j; return ((line[y] >> s & 7) << 9 | (line[y + 1] >> s & 7) << 6 | (line[y + 2] >> s & 7) << 3 | line[y + 3] >> s & 7) * 16; };
    // Each four rows and each three columns add their own share to the D hidden numbers. Landings on one board have most of them in common, so shares are kept
    const share = (from, bias, n, first, add) => { const x = Float32Array.from(bias), h = new Float32Array(D); add(x); for (let m = 0; m < n; m++) { const v = act(x[m]), q = (first + m) * D; for (let k = 0; k < D; k++) h[k] += v * d1[q + k]; } if (from.size > 20000) from.clear(); return h; };
    function rowOf(line, y) { const key = ((line[y] * 4096 + line[y + 1]) * 4096 + line[y + 2]) * 32 + y + line[y + 3] * 2 ** 41; let h = rowShare.get(key);
      if (!h) { h = share(rowShare, rb, 24, y * 24, x => { for (let j = 0; j < 10; j++) { const p = window(line, y, j); for (let k = 0; k < 16; k++) { const v = seen[p + k], q = (j * 16 + k) * 24; for (let m = 0; m < 24; m++) x[m] += v * rk[q + m]; } } }); rowShare.set(key, h); } return h; }
    function colOf(line, cols, j) { const key = cols[j] + ',' + cols[j + 1] + ',' + cols[j + 2] + ',' + j; let h = colShare.get(key);
      if (!h) { h = share(colShare, lb, 16, 432 + j * 16, x => { for (let y = 0; y < 18; y++) { const p = window(line, y, j); for (let k = 0; k < 16; k++) { const v = seen[p + k], q = (y * 16 + k) * 16; for (let m = 0; m < 16; m++) x[m] += v * lk[q + m]; } } }); colShare.set(key, h); } return h; }
    const clock = n => { if (!clocks[n]) { const h = Float32Array.from(b1); inputs(n).forEach((v, j) => { for (let k = 0; k < D; k++) h[k] += v * d1[(592 + j) * D + k]; }); clocks[n] = h; } return clocks[n]; };
    // y += x w, four rows of w at a time, which is quicker
    const parts = Array(28), times = (y, x, w) => { const m = y.length; for (let i = 0, q = 0; i < x.length; i += 4, q += 4 * m) { const a = x[i], b = x[i + 1], c = x[i + 2], d = x[i + 3]; for (let k = 0; k < m; k++) y[k] += a * w[q + k] + b * w[q + m + k] + c * w[q + 2 * m + k] + d * w[q + 3 * m + k]; } };
    return (rows, n) => {
      const line = Array.from({ length: 21 }, (_, y) => y === 20 ? 4095 : 2049 | rows[y] << 1), cols = Array(12).fill(1048575), h = Float64Array.from(clock(n)), g = Float64Array.from(b2);
      for (let j = 0; j < 10; j++) { let c = 0; for (let y = 0; y < 20; y++) c = c * 2 + (rows[y] >> 9 - j & 1); cols[j + 1] = c; }
      for (let y = 0; y < 18; y++) parts[y] = rowOf(line, y); for (let j = 0; j < 10; j++) parts[18 + j] = colOf(line, cols, j);
      for (let i = 0; i < 28; i += 4) { const a = parts[i], b = parts[i + 1], c = parts[i + 2], d = parts[i + 3]; for (let k = 0; k < h.length; k++) h[k] += a[k] + b[k] + c[k] + d[k]; }
      for (let i = 0; i < D; i++) h[i] = act(h[i]); times(g, h, d2);
      for (let k = 0; k < D; k++) g[k] = act(g[k]) + h[k]; const z = Float64Array.from(ob); times(z, g, ok); return z.length > 1 ? z : z[0];
    };
  }
  const clockOf = n => { const c = 13 * Math.log(1 + n) / Math.log(341); return Array.from({ length: 15 }, (_, j) => j < 14 ? Math.exp(-((j - c) ** 2) / 2) : n / 340); }, linesOf = l => [l / 130, Math.min(l, 10) / 10, l <= 4 ? 1 : 0];
  // The last Tetris solved exactly. A board is its four lowest rows, 10 bits each: lo = rows 0, 1 (floor first), hi = rows 2, 3, the leftmost column in bit 0
  const LATE = {};
  // each turn: per grid row (from the top) its cells as bits by grid column 0-3
  const SHAPES = GRIDS.map(p => p.map(g => [0, 1, 2, 3].map(r => { let m = 0; for (let c = 0; c < 4; c++) if (g >> 15 - (r * 4 + c) & 1) m |= 1 << c; return m; })));
  const FULL = 1023, OFF = 3; // grid column c0 from -3 to 9 is bit c0+OFF
  function makeSolver(bits) {
    let until = 0, asked = 0, size = 1 << (bits || 16), mask = size - 1, used = 0, keyLo = new Uint32Array(size), keyHi = new Uint32Array(size), val = new Float32Array(size);
    const slot = (lo, hi, n) => { let h = Math.imul(lo ^ Math.imul(hi, 0x9e3779b1), 0x85ebca6b); h ^= h >>> 15; h = Math.imul(h, 0xc2b2ae35); h ^= h >>> 13; h &= mask; const k = hi | 0x80000000; while (keyHi[h] && (keyLo[h] !== lo || keyHi[h] !== k >>> 0)) h = h + 1 & mask; return h; }; // n follows from the cells
    function grow() { const a = keyLo, b = keyHi, v = val, old = size; size *= 2; mask = size - 1; keyLo = new Uint32Array(size); keyHi = new Uint32Array(size); val = new Float32Array(size); for (let i = 0; i < old; i++) if (b[i]) { const s = slot(a[i], b[i] & 0xfffff); keyLo[s] = a[i]; keyHi[s] = b[i]; val[s] = v[i]; } }
    const pop = x => { x -= x >>> 1 & 0x55555555; x = (x & 0x33333333) + (x >>> 2 & 0x33333333); return Math.imul(x + (x >>> 4) & 0x0f0f0f0f, 0x01010101) >>> 24; };
    // Could it still end in one Tetris? Some column is empty all the way (the last I goes there), and every gap left on either side of it is a multiple of four cells: no row goes before the end, so pieces can't cross the column or join two gaps
    function hope(lo, hi) {
      const r0 = lo & FULL, r1 = lo >>> 10, r2 = hi & FULL, r3 = hi >>> 10; let free = ~(r0 | r1 | r2 | r3) & FULL;
      next: while (free) { const w = free & -free; free ^= w; const l = w - 1, c = pop(r0 & l | (r1 & l) << 10 | (r2 & l) << 20) + pop(r3 & l); if (c & 3) continue;
        let a = ~r0 & FULL ^ w, b = ~r1 & FULL ^ w, d = ~r2 & FULL ^ w, e = ~r3 & FULL ^ w;
        while (a | b | d | e) {
          let A = 0, B = 0, C = 0, D = 0; if (a) A = a & -a; else if (b) B = b & -b; else if (d) C = d & -d; else D = e & -e;
          for (;;) { const p = (A | A << 1 | A >> 1 | B) & a, q = (B | B << 1 | B >> 1 | p | C) & b, r = (C | C << 1 | C >> 1 | q | D) & d, u = (D | D << 1 | D >> 1 | r) & e; if (p === A && q === B && r === C && u === D) break; A = p; B = q; C = r; D = u; }
          if (pop(A | B << 10 | C << 20) + pop(D) & 3) continue next; a ^= A; b ^= B; d ^= C; e ^= D;
        }
        return true;
      }
      return false;
    }
    const fit = Array.from({ length: 4 }, () => new Int32Array(9)), reach = Array.from({ length: 4 }, () => new Int32Array(9));
    // Every landing of piece q that stays within the four rows and completes none: calls out[k] = lo, hi. Grid rows: R = 0 has the grid's top row at board row 7, so R = 7 has it at the floor
    const stack = Array.from({ length: 11 }, () => Array.from({ length: 7 }, () => new Uint32Array(160)));
    function land(lo, hi, q, out) {
      const T = SHAPES[q].length, row = [lo & FULL, lo >>> 10, hi & FULL, hi >>> 10]; let k = 0;
      // where each turn fits, by the grid's top row y = 7..0 and column
      const wall = y => y < 0 ? 0xffff : y > 3 ? 0xE007 : row[y] << 3 | 0xE007;
      const w = W; for (let y = -3; y < 8; y++) w[y + 3] = wall(y);
      for (let t = 0; t < T; t++) { const s = SHAPES[q][t], F = fit[t]; for (let R = 0; R < 8; R++) { let bad = 0; for (let r = 0; r < 4; r++) { const m = s[r]; if (!m) continue; const line = w[7 - R - r + 3]; for (let c = 0; c < 4; c++) if (m >> c & 1) bad |= line >> c; } F[R] = ~bad & 0x1fff; } F[8] = 0; }
      for (let t = 0; t < T; t++) reach[t][0] = fit[t][0]; // all of it is above the board there, but for the turns that reach the grid's fourth row
      for (let R = 0; R < 8; R++) {
        if (R) for (let t = 0; t < T; t++) reach[t][R] = fit[t][R] & reach[t][R - 1];
        for (let again = true; again;) { again = false; for (let t = 0; t < T; t++) { const F = fit[t][R]; let a = reach[t][R] | (T > 1 ? (reach[(t + 1) % T][R] | reach[(t + T - 1) % T][R]) & F : 0), b; do { b = a; a |= (a << 1 | a >> 1) & F; } while (a !== b); if (a !== reach[t][R]) { reach[t][R] = a; again = true; } } }
        for (let t = 0; t < T; t++) { let e = reach[t][R] & ~fit[t][R + 1]; if (!e) continue; const s = SHAPES[q][t];
          for (; e; e &= e - 1) { const c = 31 - Math.clz32(e & -e) - 3; let a = lo, b = hi, ok = true; for (let r = 0; r < 4; r++) { const m = s[r]; if (!m) continue; const y = 7 - R - r; if (y > 3) { ok = false; break; } const z = c < 0 ? m >> -c : m << c; if (y < 2) a |= z << 10 * y; else b |= z << 10 * (y - 2); }
            if (ok && (a & FULL) !== FULL && a >>> 10 !== FULL && (b & FULL) !== FULL && b >>> 10 !== FULL && hope(a, b)) { out[k++] = a; out[k++] = b; } } }
      }
      return k;
    }
    const W = new Int32Array(12);
    // the chance of the ten with n to come, as the game ends it: third from last each piece that works comes 1 time in 4, second from last the one that works comes, and the last is an I
    function solve(lo, hi, n) {
      if (n === 1) return 1; // 36 cells, no full row and an empty column: only an I is missing
      let s = slot(lo, hi); if (keyHi[s]) return val[s];
      if (until && !(++asked & 63) && Date.now() > until) throw LATE; let sum = 0; const out = stack[n];
      for (let q = 0; q < 7; q++) { const o = out[q], k = land(lo, hi, q, o); let top = 0; for (let i = 0; i < k; i += 2) { const v = solve(o[i], o[i + 1], n - 1); if (v > top) { top = v; if (n < 4) break; } } sum += top; if (n === 2 && top) break; }
      const v = n === 2 ? sum : n === 3 ? sum / 4 : sum / 7;
      if (++used * 3 > size * 2) grow(); s = slot(lo, hi); keyLo[s] = lo; keyHi[s] = (hi | 0x80000000) >>> 0; val[s] = v; return v;
    }
    // null if it isn't done by the time `end` (0: no limit). What was solved is kept, so asking again goes on from there
    const ask = (lo, hi, n, end) => { if (!hope(lo, hi)) return 0; if (used > 1000000) { used = 0; keyHi.fill(0); } until = end; try { return solve(lo, hi, n); } catch (e) { if (e !== LATE) throw e; return null; } };
    ask.hope = hope;
    // With two or three Tetrises to make: every way to play is tried, on the twelve lowest rows, r[0] the floor. Rows go only four at once, and with one to make `solve` takes over
    const keep = 1 << 18, kept = Array.from({ length: 4 }, () => new Uint32Array(keep)), value = new Float32Array(keep), [ka, kb, kc, kd] = kept; let used2 = 0, most = 0;
    const place = (a, b, c, d) => { let h = Math.imul(a ^ Math.imul(b, 0x9e3779b1) ^ Math.imul(c, 0x27d4eb2f) ^ Math.imul(d, 0x165667b1), 0x85ebca6b); h ^= h >>> 15; h = Math.imul(h, 0xc2b2ae35); h ^= h >>> 13; h &= keep - 1; while (ka[h] && (ka[h] !== a || kb[h] !== b || kc[h] !== c || kd[h] !== d)) h = h + 1 & keep - 1; return h; };
    const fit2 = Array.from({ length: 4 }, () => new Int32Array(17)), reach2 = Array.from({ length: 4 }, () => new Int32Array(17)), W2 = new Int32Array(19), many = Array.from({ length: 10 }, () => Array.from({ length: 7 }, () => []));
    // No m Tetrises can come from r any more, its rows from i on? Each needs an I standing in four rows that touch by then. Whatever the choice of rows and columns for those, all other cells still empty
    // must be areas that are multiples of four, for a piece lies within one. Rows are neighbours if they touch now, or once some of those fours are gone (near, a bit for each)
    const empty = new Int32Array(12), near = new Int32Array(12), rows = Array.from({ length: 4 }, () => new Int32Array(12)), left = new Int32Array(12), part = new Int32Array(12);
    function areas(H) {
      for (let y = 0; y < H; y++) left[y] = empty[y];
      for (let y = 0; ;) {
        while (y < H && !left[y]) y++; if (y === H) return true; let todo = 1 << y, seen = todo, c = 0; part[y] = left[y] & -left[y];
        while (todo) { const i = 31 - Math.clz32(todo & -todo), f = left[i]; todo &= todo - 1; let t = part[i], b; do { b = t; t |= (t << 1 | t >> 1) & f; } while (t !== b); part[i] = t;
          for (let u = near[i]; u; u &= u - 1) { const j = 31 - Math.clz32(u & -u), more = t & left[j]; if (!(seen >> j & 1)) { if (more) { part[j] = more; seen |= 1 << j; todo |= 1 << j; } } else if (more & ~part[j]) { part[j] |= more; todo |= 1 << j; } } }
        for (; seen; seen &= seen - 1) { const j = 31 - Math.clz32(seen & -seen); c += pop(part[j]); left[j] ^= part[j]; } if (c & 3) return false;
      }
    }
    function wells(m, H) { // rows[m]: the 4m rows still there
      if (!m) return areas(H); const at = rows[m], rest = rows[m - 1], h = 4 * m;
      for (let k = 0; k <= h - 4; k++) {
        const p = at[k], q = at[k + 1], s = at[k + 2], t = at[k + 3]; let a = empty[p] & empty[q] & empty[s] & empty[t]; if (!a) continue;
        for (let i = 0, j = 0; i < h; i++) if (i < k || i > k + 3) rest[j++] = at[i];
        const join = k > 0 && k < h - 4, x = join ? at[k - 1] : 0, y = join ? at[k + 4] : 0, nx = near[x], ny = near[y]; if (join) { near[x] |= 1 << y; near[y] |= 1 << x; }
        let ok = false; for (; a && !ok; a &= a - 1) { const w = a & -a; empty[p] ^= w; empty[q] ^= w; empty[s] ^= w; empty[t] ^= w; ok = wells(m - 1, H); empty[p] ^= w; empty[q] ^= w; empty[s] ^= w; empty[t] ^= w; }
        if (join) { near[x] = nx; near[y] = ny; } if (ok) return true;
      }
      return false;
    }
    const lost = (r, i, m) => { if (m < 2) return false; const H = 4 * m; for (let y = 0; y < H; y++) { empty[y] = ~r[i + y] & FULL; near[y] = (y ? 1 << y - 1 : 0) | (y < H - 1 ? 1 << y + 1 : 0); rows[m][y] = y; } return !wells(m, H); };
    // the boards piece q can make of r, no higher than 4m rows and with no row full: twelve rows each, then 1 if it made a Tetris
    function land2(r, q, m, out) {
      const S = SHAPES[q], T = S.length, H = 4 * m; let k = 0; for (let y = -3; y < H + 4; y++) W2[y + 3] = y < 0 ? 0xffff : y >= H ? 0xE007 : r[y] << 3 | 0xE007;
      for (let t = 0; t < T; t++) { const s = S[t], F = fit2[t]; for (let R = 0; R < H + 4; R++) { let bad = 0; for (let i = 0; i < 4; i++) { const m = s[i]; if (!m) continue; const line = W2[H + 6 - R - i]; for (let c = 0; c < 4; c++) if (m >> c & 1) bad |= line >> c; } F[R] = ~bad & 0x1fff; } F[H + 4] = 0; reach2[t][0] = F[0]; }
      for (let R = 0; R < H + 4; R++) {
        if (R) for (let t = 0; t < T; t++) reach2[t][R] = fit2[t][R] & reach2[t][R - 1];
        for (let again = true; again;) { again = false; for (let t = 0; t < T; t++) { const F = fit2[t][R]; let a = reach2[t][R] | (T > 1 ? (reach2[(t + 1) % T][R] | reach2[(t + T - 1) % T][R]) & F : 0), b; do { b = a; a |= (a << 1 | a >> 1) & F; } while (a !== b); if (a !== reach2[t][R]) { reach2[t][R] = a; again = true; } } }
        for (let t = 0; t < T; t++) for (let e = reach2[t][R] & ~fit2[t][R + 1]; e; e &= e - 1) {
          const c = 31 - Math.clz32(e & -e) - 3, s = S[t]; for (let y = 0; y < 12; y++) out[k + y] = r[y]; let ok = true; for (let i = 0; i < 4; i++) { const m = s[i]; if (!m) continue; const y = H + 3 - R - i; if (y >= H) { ok = false; break; } out[k + y] |= c < 0 ? m >> -c : m << c; } if (!ok) continue;
          let full = 0, z = 0; for (let y = 0; y < H; y++) if (out[k + y] === FULL) full++; if (full && full !== 4) continue;
          if (full) { for (let y = 0; y < H; y++) if (out[k + y] !== FULL) out[k + z++] = out[k + y]; for (let y = H - 4; y < H; y++) out[k + y] = 0; }
          if (lost(out, k, m - (full > 0))) continue; out[k + 12] = +(full > 0); k += 13;
        }
      }
      return k;
    }
    function solve2(r, n, m) {
      if (n < m) return 0; const a = (r[0] | r[1] << 10 | r[2] << 20 | 0x80000000) >>> 0, b = r[3] | r[4] << 10 | r[5] << 20, c = r[6] | r[7] << 10 | r[8] << 20, d = r[9] | r[10] << 10 | r[11] << 20; let h = place(a, b, c, d); if (ka[h]) return value[h];
      if (used2 >= most || until && !(++asked & 7) && Date.now() > until) throw LATE; let sum = 0;
      for (let q = 0; q < 7; q++) { const o = many[n][q], k = land2(r, q, m, o); let top = 0;
        for (let i = 0; i < k; i += 13) { let v = 0; const w = m - o[i + 12]; if (w === 1) { const lo = o[i] | o[i + 1] << 10, hi = o[i + 2] | o[i + 3] << 10; if (hope(lo, hi)) v = solve(lo, hi, n - 1); } else v = solve2(o.slice(i, i + 12), n - 1, w); if (v > top) { top = v; if (n < 4) break; } }
        sum += top; if (n === 2 && top) break; }
      const v = n === 2 ? sum : n === 3 ? sum / 4 : sum / 7; used2++; h = place(a, b, c, d); ka[h] = a; kb[h] = b; kc[h] = c; kd[h] = d; value[h] = v; return v;
    }
    // null if it takes more than `limit` boards, all those since the last fresh() counted, or isn't done by `end`. fresh(true) starts the count again but keeps what was solved, so the next call is quicker
    let before = 0;
    ask.fresh = again => { before = again ? before + used2 : 0; used2 = 0; if (!before || before > keep / 2) { ka.fill(0); before = 0; } };
    // Can ten still be made from here, by some pieces? Stops at the first way. A board that has none is remembered as 0. Throws LATE after `end`
    function lives(r, n, m) {
      if (n < m) return false; if (m === 1) { const lo = r[0] | r[1] << 10, hi = r[2] | r[3] << 10; return hope(lo, hi) && lives1(lo, hi, n); }
      const a = (r[0] | r[1] << 10 | r[2] << 20 | 0x80000000) >>> 0, b = r[3] | r[4] << 10 | r[5] << 20, c = r[6] | r[7] << 10 | r[8] << 20, d = r[9] | r[10] << 10 | r[11] << 20; let h = place(a, b, c, d); if (ka[h]) return value[h] > 0;
      if (until && !(++asked & 7) && Date.now() > until) throw LATE;
      for (let q = 0; q < 7; q++) { const o = many[n][q], k = land2(r, q, m, o); for (let i = 0; i < k; i += 13) if (lives(o.slice(i, i + 12), n - 1, m - o[i + 12])) return true; }
      if (used2 + before < keep * 3 / 4) { h = place(a, b, c, d); ka[h] = a; kb[h] = b; kc[h] = c; kd[h] = d; value[h] = 0; used2++; } return false;
    }
    function lives1(lo, hi, n) {
      if (n === 1) return true; let s = slot(lo, hi); if (keyHi[s]) return val[s] > 0; if (until && !(++asked & 63) && Date.now() > until) throw LATE; const out = stack[n];
      for (let q = 0; q < 7; q++) { const o = out[q], k = land(lo, hi, q, o); for (let i = 0; i < k; i += 2) if (lives1(o[i], o[i + 1], n - 1)) return true; }
      if (++used * 3 > size * 2) grow(); s = slot(lo, hi); keyLo[s] = lo; keyHi[s] = (hi | 0x80000000) >>> 0; val[s] = 0; return false;
    }
    ask.alive = (r, n, m, end) => { until = end; if (lost(r, 0, m)) return false; try { return lives(r, n, m); } catch (e) { if (e !== LATE) throw e; return null; } };
    ask.more = (r, n, m, limit, end) => { if (used > 1000000) { used = 0; keyHi.fill(0); } until = end || 0; most = Math.min(limit, keep * 3 / 4 - before); if (lost(r, 0, m)) return 0; try { return solve2(r, n, m); } catch (e) { if (e !== LATE) throw e; return null; } };
    return ask;
  }
  root.makeTenLuck = function (bytes, more, bytes2) {
    // SOLVED: with this many pieces to come or fewer and one Tetris to make, chances are exact. rough: a call with { rough: true } goes by the network there too, for a quick answer while the solver is busy, and dealing with 9 to come does, where all seven pieces' landings would take seconds
    const network = reader(bytes, 0.05, clockOf), network2 = reader(bytes2, 0.05, clockOf), pruner = more && reader(more, 0, linesOf), solver = makeSolver(16), SOLVED = 8, COUNTED = 9, LIMIT = 20000, SHOW = SHOWN, counted = new Map(), solved = (m, n) => m === 1 && n <= SOLVED, five = (rows, y) => { let v = 0; for (let j = 0; j < 10; j++) if (rows[y] >> 9 - j & 1) v |= 1 << j; return v; };
    const endgame = (rows, n, end) => { if (!n) return 1; const v = solver(five(rows, 19) | five(rows, 18) << 10, five(rows, 17) | five(rows, 16) << 10, n, end || 0); return v === null ? v : v / (n > 2 ? 12.25 : n > 1 ? 7 : 1); }; let rough = false; // the solver counts the last three pieces as the game deals them
    // The network's word for a board, asked the way round it knows, within the cap
    const edge = (rows, bit) => { const y = rows.findIndex(v => v & bit); return y < 0 ? 0 : 20 - y; };
    const claim = (net, rows, n) => { const c = Math.exp(Math.max(-8, Math.min(10, net(rows, n))) - 10); return 12.25 * c > cap(n) ? Math.exp(-18) : c; };
    const one = (net, rows, n) => { const d = edge(rows, 512) - edge(rows, 1); return d > 0 ? claim(net, rows, n) : d < 0 ? claim(net, mirrored(rows), n) : Math.max(claim(net, rows, n), claim(net, mirrored(rows), n)); };
    // Both networks, each so asked, averaged in the logarithm
    const said = (rows, n) => Math.sqrt(one(network, rows, n) * one(network2, rows, n));
    // Tetrises still to make if every cell counts from here, or -1 if ten is gone: too many or too few cells, or a stack that can't all go
    const toMake = (rows, n, tetrises) => { const c = cells(rows) + 4 * n, m = c / 40; return c % 40 || m + tetrises !== GOAL || height(rows) > Math.min(15, 4 * m) || m > n ? -1 : m; };
    function chance(rows, n, tetrises) { // of a perfect ten for a strong player, n pieces to come after this board
      const m = toMake(rows, n, tetrises); if (m < 0) return 0; if (!n) return 1;
      if (solved(m, n) && !rough) { const v = endgame(rows, n, stop); if (v === null) throw OVER; return v; } // stop: only while best searches with a time limit
      if (n > 2) return said(rows, n);
      const key = n + ':' + tetrises + ':' + rows.join(); let v = counted.get(key); if (v !== undefined) return v;
      v = 0; for (let q = 0; q < 7; q++) if (n > 1 || q === 0) { let top = 0; for (const a of landings(rows, q)) top = Math.max(top, chance(a.rows, n - 1, tetrises + (a.lines === 4))); v += n > 1 ? top / 7 : top; }
      if (counted.size > 50000) counted.clear(); counted.set(key, v); return v;
    }
    const chances = ({ board, left, tetrises }) => TURNS.map((_, q) => { if (toMake(board, left, tetrises) < 0) return 0; let top = 0; for (const a of landings(board, q)) top = Math.max(top, chance(a.rows, left - 1, tetrises + (a.lines === 4))); return top; });
    // The chance to show a player: that a strong player who searches makes the perfect ten from here, if every piece to come is dealt at luck 0 and the last three by the game's own ending
    const makes = n => n > 2 ? 12.25 : n > 1 ? 7 : 1, average = (rows, n, made) => Math.min(1, chances({ board: rows, left: n, tetrises: made }).reduce((a, b) => a + b, 0) / 7 * makes(n)); // how much bigger the ending makes a chance; and the average over the seven next pieces of the chance after the best landing
    function shown({ board, left, tetrises }, ms) {
      const end = ms ? Date.now() + 0.95 * ms : 0; // with a time limit, what's shown without a count is worked out first
      const m = toMake(board, left, tetrises); if (m < 0) return 0; if (left <= 2 || solved(m, left)) { const v = left > 2 && !rough ? endgame(board, left, end) : chance(board, left, tetrises); return Math.min(1, (v === null ? said(board, left) : v) * (left ? makes(left) : 1)); }
      if (m === 1 && left <= 10) return Math.min(1, 12.25 * chance(board, left, tetrises)); // the network was taught these exactly, and the curves are for the others
      const exact = () => { if (m > 3 || left > COUNTED || rough) return null; solver.fresh(end > 0); return exactly(board, left, tetrises, LIMIT, false, end); }; let v = end ? null : exact(); if (v !== null) return v; // this player counts out the end too, and then plays perfectly
      const near = left <= EARLY, x = near ? end ? quickly(() => average(board, left, tetrises)) : average(board, left, tetrises) : chance(board, left, tetrises) * makes(left), w = left <= NEAR ? SHOW.near : near ? SHOW.early : SHOW.far; if (!x) return 0; if (end && (v = exact()) !== null) return v;
      const at = (list, y) => { y = Math.max(list[0], Math.min(list[list.length - 1], y)); let i = 0; while (i < list.length - 2 && y >= list[i + 1]) i++; return [i, (y - list[i]) / (list[i + 1] - list[i])]; };
      const [i, a] = at(SHOW.left, left), [j, b] = at(SHOW.ln, Math.log(x)), on = k => w[k][j] + b * (w[k][j + 1] - w[k][j]);
      return Math.min(1, x * Math.exp(on(i) + a * (on(i + 1) - on(i))));
    }
    // Works ahead for at most `ms` milliseconds (none given: to the end), and says whether all is ready. With `piece`, the one in play: for every place it can land. After true, odds, chance and best are quick there
    function prepare({ board, left, tetrises }, ms, piece) {
      const end = ms === undefined ? 0 : Date.now() + ms, one = (rows, n, made) => !solved(toMake(rows, n, made), n) || endgame(rows, n, end) !== null;
      if (piece === undefined) { if (one(board, left, tetrises)) return left > SOLVED || TURNS.every((_, q) => landings(board, q).every(a => one(a.rows, left - 1, tetrises + (a.lines === 4)))); return false; }
      return landings(board, piece).every(a => one(a.rows, left - 1, tetrises + (a.lines === 4)));
    }
    const best = ({ board, left, tetrises }, q) => { let top = 0, pick = null; for (const a of landings(board, q)) { const v = chance(a.rows, left - 1, tetrises + (a.lines === 4)); if (v > top) { top = v; pick = a; } } return pick; };
    // The same chance by a closer look. Counted exactly with 8 to come or fewer if one Tetris is left to make, or 9 with two or three if no more than `limit` boards have to be tried; else the average, over the seven next pieces, of the network's chance after the best landing
    const twelve = rows => Array.from({ length: 12 }, (_, y) => five(rows, 19 - y));
    function exactly(rows, n, made, limit, others, end) { // others: some landing it's compared with has more than one Tetris to make. null after `end`, too
      const m = toMake(rows, n, made); if (m < 0) return 0; if (!n) return 1; const late = () => { const v = endgame(rows, n, end); return v === null ? v : Math.min(1, v * makes(n)); }; if (solved(m, n)) return late();
      if (n <= 3) return average(rows, n, made); if (m === 1) return others && n <= COUNTED ? late() : null; return m <= 3 && n <= COUNTED ? solver.more(twelve(rows), n, m, limit, end) : null;
    }
    function look({ board, left, tetrises }, limit = LIMIT) { solver.fresh(); const v = exactly(board, left, tetrises, limit); const was = rough; rough = v === null; const c = rough ? average(board, left, tetrises) : v; rough = was; return { chance: c, exact: v !== null }; }
    // What each place `piece` can go keeps: { exact, landings: [{ rows, lines, chance }] }, best first. One that isn't there has lost the ten. Either all are counted, or none is and all are averages, so they can be compared
    function count({ board, left, tetrises }, piece, limit, end, order) { // their exact chances, all if `exact` says so. In this order if one is given, and then null or none for those not reached
      const l = order || landings(board, piece).map(a => ({ rows: a.rows, lines: a.lines, chance: 0 })), n = left - 1, made = a => tetrises + (a.lines === 4), others = l.some(a => toMake(a.rows, n, made(a)) > 1); solver.fresh(end > 0);
      return { l, n, made, exact: l.every(a => (a.chance = exactly(a.rows, n, made(a), limit, others || order, end)) !== null) };
    }
    function rate(at, piece, limit = LIMIT) {
      const { l, n, made, exact } = count(at, piece, limit); if (!exact) { const was = rough; rough = true; for (const a of l) a.chance = average(a.rows, n, made(a)); rough = was; }
      return { exact, landings: l.filter(a => a.chance > 0).sort((a, b) => b.chance - a.chance) };
    }
    // The average over the seven next pieces of the chance after the best landing, on `more` pieces further along the best three landings of each
    const options = (rows, q, n, made, scores) => landings(rows, q, scores).map(a => ({ rows: a.rows, lines: a.lines, made: made + (a.lines === 4), v: 0 })).map(a => { const key = n + String.fromCharCode(...a.rows); a.v = seenAhead.get(key); if (a.v === undefined) seenAhead.set(key, a.v = chance(a.rows, n, a.made)); return a; }).filter(a => a.v > 0).sort((a, b) => b.v - a.v);
    function ahead(rows, n, made, more) {
      const m = toMake(rows, n, made); if (m < 0) return 0; if (solved(m, n)) return chance(rows, n, made); const key = more + ':' + n + String.fromCharCode(...rows); let sum = seenAhead.get(key); if (sum !== undefined) return sum; if (stop && Date.now() > stop) throw OVER; sum = 0;
      const scores = pruner && pruner(rows, Math.max(1, Math.floor((cells(rows) + 4 * n - 60) / 10)));
      for (let q = 0; q < 7; q++) { const l = options(rows, q, n - 1, made, scores); if (l.length) sum += more ? Math.max(...l.slice(0, 3).filter(a => a.v >= l[0].v * Math.exp(-1)).map(a => ahead(a.rows, n - 1, a.made, more - 1))) : l[0].v; }
      seenAhead.set(key, sum / 7); return sum / 7;
    }
    const seenAhead = new Map(), OVER = {}; let stop = 0;
    // With 10 or more to come after it: the best five by the network are looked at two pieces ahead, and those within `near` of the best by that three ahead, in at most `ms` milliseconds
    function search({ board, left, tetrises }, piece, near, ms) {
      const start = Date.now(); seenAhead.clear(); const n = left - 1, l = options(board, piece, n, tetrises), five = l.slice(0, 5).filter(a => a.v >= l[0].v * Math.exp(-1.5)); if (five.length < 2) return five[0] || null;
      const pick = (of, more) => { let top = -1, best = null; for (const a of of) { a.u = ahead(a.rows, n, a.made, more); if (a.u > top) { top = a.u; best = a; } } return best; };
      stop = ms ? start + 0.95 * ms : 0; let first = five[0]; // out of time, the best so far by whole rounds stands
      try { first = pick(five, 1); const close = five.filter(a => a.u >= first.u * Math.exp(-near)); return close.length > 1 && first.u > 0 ? pick(close, 2) : first; } catch (e) { if (e !== OVER) throw e; return first; } finally { stop = 0; }
    }
    const quickly = f => { const was = rough; rough = true; try { return f(); } finally { rough = was; } }; // by the network throughout, with nothing solved: that takes no time to speak of
    // Without a count at the end: the best three landings by the network, those within 1 in the log of the best, in the order of the search two pieces ahead, then the others by the network
    function ranked({ board, left, tetrises }, piece) {
      seenAhead.clear(); const n = left - 1, l = options(board, piece, n, tetrises), three = l.slice(0, 3).filter(a => a.v >= l[0].v * Math.exp(-1)); if (three.length < 2) return l;
      for (const a of three) a.u = ahead(a.rows, n, a.made, 1); return three.sort((a, b) => b.u - a.u).concat(l.slice(three.length));
    }
    // The best player. From 9 to come after it by counting, where `limit` boards are enough. Else, there, the first of `ranked` that keeps ten possible for sure. Before that, `search`.
    // With a time limit it counts in the order of `ranked`, and when time or boards run out it plays the best of those it has counted
    function choose(at, piece, limit, near, ms) {
      const start = ms ? Date.now() : 0, by = share => ms ? start + share * ms : 0; if (!limit || at.left > COUNTED + 1) return near >= 0 && at.left > COUNTED + 1 ? search(at, piece, near, ms) : best(at, piece);
      const first = near >= 0 && ms ? quickly(() => ranked(at, piece)) : null, all = count(at, piece, limit, by(0.9), first), top = all.l.reduce((a, b) => b.chance > a.chance ? b : a, { chance: 0 });
      if (all.exact || first && top.chance) return top.chance ? top : null; if (!(near >= 0)) return best(at, piece);
      for (const a of first || ranked(at, piece)) { const m = toMake(a.rows, all.n, a.made); if (m > 3 || a.chance !== 0 && solver.alive(twelve(a.rows), all.n, m, by(1)) !== false) return a; } return null;
    }
    // A hint with 21 to 85 to come after the landing: of the `keep` landings liked best at once, the one with the best average one piece ahead. { rows, lines, once, ahead } of each, the pick first
    function hint({ board, left, tetrises }, piece, keep = 2) {
      const n = left - 1, l = landings(board, piece).map(a => ({ rows: a.rows, lines: a.lines, made: tetrises + (a.lines === 4) })); for (const a of l) a.once = chance(a.rows, n, a.made) * makes(n);
      const best = l.filter(a => a.once > 0).sort((a, b) => b.once - a.once); if (n > EARLY || n <= NEAR) return best.slice(0, 1); const some = best.slice(0, keep); for (const a of some) a.ahead = average(a.rows, n, a.made); return some.sort((a, b) => b.ahead - a.ahead);
    }
    const place = (at, piece, limit, near, ms) => { const a = choose(at, piece, limit, near, ms); return a && { rows: a.rows, lines: a.lines }; };
    // `best` and then `chance` for the board it leaves, both within `ms`. Counted once if it can be
    function play(at, piece, limit = LIMIT, near = 0.03, ms) {
      const end = ms ? Date.now() + ms : 0, a = choose(at, piece, limit, near, ms && 0.85 * ms); if (!a) return null; const left = at.left - 1;
      return { rows: a.rows, lines: a.lines, chance: a.chance > 0 ? a.chance : shown({ board: a.rows, left, tetrises: at.tetrises + (a.lines === 4) }, end && Math.max(1, end - Date.now())) };
    }
    const power = level => { if (!Number.isFinite(level) || level < 0) throw new RangeError('luck level'); if (level >= 10) return 0.75 * Math.min(1e6, 1.25 ** (level - 10)); const i = Math.floor(level); return POWER[i] + (level - i) * (POWER[i + 1] - POWER[i]); };
    function odds(at, level) {
      const by = power(level), even = () => Array(7).fill(1 / 7); if (!by) return even();
      const v = chances(at), top = Math.max(...v); if (!top) return even();
      const least = at.left > 3 ? LEAST : 0, e = v.map(x => Math.max(x / top, least)).map(x => x ? x ** by : 0), sum = e.reduce((a, b) => a + b, 0); return e.map(x => x / sum);
    }
    const may = (f, dealing) => (at, ...more) => { rough = !!at.rough || dealing && at.left > SOLVED; try { return f(at, ...more); } finally { rough = false; } };
    return { average: may(({ board, left, tetrises }) => average(board, left, tetrises)), hint: may(hint), odds: may(odds, true), prepare, look: may(look), rate: may(rate), chance: may(shown), chances: may(chances, true), best: may(place), play: may(play), possible: at => may(chances, true)(at).some(x => x > 0), power, network, network2, said, cap, mirrored, shown: SHOW, hope: rows => solver.hope(five(rows, 19) | five(rows, 18) << 10, five(rows, 17) | five(rows, 16) << 10) };
  };
  if (typeof module !== 'undefined') module.exports = root.makeTenLuck;
})(typeof globalThis !== 'undefined' ? globalThis : this);
