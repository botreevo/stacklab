// Luck that leans on one thing: that ten Tetrises in 100 pieces, a perfect clear with the last of them, stay possible and become likely. The odds of the seven pieces for a board and a level.
// README.md, "Luck for a perfect ten", says it in words.
//   const ten = makeTenLuck(bytes, late);                  // the bytes of ten-value.weights, or of ten-value-16.weights, half the size, and of ten-late.weights. Without the last it plays the end worse and is slow there
//   ten.odds({ board, left, tetrises }, level)             // seven odds that add up to 1, for I O J L S Z T
//       board: 20 rows from the top, column j at bit 9 - j. left: pieces still to be dealt, this one included. tetrises: made so far. level: 0 for even odds, 10 for a ten in 9 games of 10 if the player is strong
//   ten.chance({ board, left, tetrises })                 // the chance of a perfect ten to show a player, 0 to 1, with every piece still unseen. For luck 0 and a strong player, `best`. Not for dealing
//   ten.chances({ board, left, tetrises })                 // what they come from: a strong player's chance of a perfect ten after each piece's best landing, 0 if there's none
//   ten.best({ board, left, tetrises }, piece)            // where a strong player lands it (0 to 6): { rows, lines }, or null if ten is gone wherever it goes
//   ten.possible({ board, left, tetrises })                // false once ten can't be made. It's sure when it says false; odds are even from then on
(function (root) {
  'use strict';
  const GOAL = 10, POWER = [0, 0.02, 0.045, 0.09, 0.15, 0.22, 0.285, 0.36, 0.455, 0.55, 0.75], LEAST = 0.001; // POWER: by level, 0 to 10, chosen so that a strong player makes a perfect ten in 1%, 2, 4, 8, 15, 25, 40, 60, 75 and 90% of games. LEAST: before the last three pieces, no piece counts for less than this share of the best one's chance, so that low levels stay close to even
  const GRIDS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]];
  const TURNS = GRIDS.map(p => p.map(g => { const c = []; for (let k = 0; k < 16; k++) if (g >> 15 - k & 1) c.push([k >> 2, k & 3]); return c; }));
  // for shown: ln(what happens / what the big network says), by pieces to come and by ln(what it says x 12.25), on straight lines between. First without the small network, then with. tools/tenclaims.py fits it
  const SHOWN = [{left:[5.0,6.0,7.0,8.0,9.0,10.0,12.0,17.0,25.0,38.0,55.0,75.0,100.0],ln:[-15.5,-13.0,-11.0,-9.0,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1.0],w:[[7.986,10.079,8.616,6.081,2.83,1.56,1.956,1.093,0.279,0.05,0.2],[6.878,8.704,7.156,5.898,4.053,2.63,0.992,0.119,0.1,0.112,-0.232],[5.518,7.78,4.92,3.834,2.849,1.831,0.943,0.393,0.171,-0.119,-0.079],[5.182,4.532,3.103,1.328,0.485,0.205,0.191,0.141,0.163,-0.305,-0.558],[4.855,4.105,2.723,1.086,0.415,0.271,0.236,0.109,0.125,-0.363,-0.652],[4.522,3.688,2.44,0.916,0.314,0.31,0.294,0.069,-0.035,-0.297,-0.638],[3.949,3.112,2.109,0.749,0.213,0.282,0.303,-0.056,-0.044,-0.333,-0.581],[3.002,2.539,1.805,0.662,0.235,0.046,0.123,-0.03,-0.105,-0.249,-0.363],[2.106,2.365,1.612,0.252,0.349,0.393,0.005,-0.025,-0.15,-0.017,-0.107],[1.092,1.728,1.411,0.207,0.385,0.136,-0.008,-0.049,-0.126,-0.097,-0.059],[0.089,0.554,0.592,0.572,0.369,-0.252,0.041,-0.08,-0.153,-0.159,-0.132],[-0.799,-0.395,-0.121,-0.052,-0.32,-0.045,-0.031,-0.048,-0.135,-0.192,-0.224],[-1.636,-1.272,-0.929,-0.517,0.026,0.119,-0.03,-0.136,-0.185,-0.231,-0.306]]},
    {left:[5.0,6.0,7.0,8.0,9.0,10.0,12.0,17.0,25.0,38.0,55.0,75.0,100.0],ln:[-15.5,-13.0,-11.0,-9.0,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1.0],w:[[7.97,8.633,6.753,5.87,3.512,1.344,2.162,1.239,0.067,0.107,0.135],[6.846,8.376,6.344,4.469,3.234,1.51,1.005,-0.257,0.215,0.184,0.017],[5.52,7.812,4.258,2.478,1.541,1.1,0.896,0.369,0.341,0.06,0.186],[5.233,4.382,2.807,1.159,0.438,0.228,0.274,0.142,0.327,0.102,-0.276],[4.868,3.965,2.634,1.08,0.427,0.31,0.338,0.228,0.326,0.029,0.317],[4.514,3.597,2.479,1.033,0.351,0.379,0.441,0.376,0.156,0.127,0.78],[3.935,3.116,2.265,0.998,0.288,0.433,0.441,0.219,0.213,0.072,1.02],[3.025,2.676,2.002,0.698,0.227,0.305,0.271,0.212,0.191,0.297,1.106],[2.155,2.583,1.785,0.143,0.299,0.659,0.255,0.249,0.196,0.719,1.229],[1.063,1.973,1.735,0.537,0.682,0.303,0.26,0.251,0.192,0.584,1.171],[-0.127,0.582,0.792,0.835,0.583,0.163,0.361,0.209,0.491,0.677,1.042],[-1.249,-0.611,-0.135,0.205,0.082,0.258,0.264,0.261,0.459,0.653,0.932],[-2.338,-1.689,-0.985,-0.043,0.672,0.455,0.275,0.328,0.442,0.593,0.826]]}];
  const cells = rows => { let n = 0; for (let v of rows) for (; v; v &= v - 1) n++; return n; }, height = rows => { const y = rows.findIndex(v => v); return y < 0 ? 0 : 20 - y; };
  // every board `piece` can make, by dropping, sliding and turning, no kicks: { rows, lines cleared }. Not those that clear one, two or three lines or end over 15 rows: ten is gone there
  function landings(rows, piece) {
    const turns = TURNS[piece], T = turns.length, at = (t, r, c) => (t * 24 + r + 4) * 14 + c + 3, fits = new Uint8Array(T * 24 * 14), reach = new Uint8Array(T * 24 * 14), todo = [], out = [], seen = new Set();
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4, open = true; r < 20; r++) {
      const ok = turns[t].every(([y, x]) => { const i = r + y, j = c + x; return j >= 0 && j < 10 && i < 20 && (i < 0 || !(rows[i] >> 9 - j & 1)); });
      if (!ok) { open = false; continue; } fits[at(t, r, c)] = 1; if (open) { reach[at(t, r, c)] = 1; todo.push([t, r, c]); }
    }
    const go = (t, r, c) => { if (r < 20 && c > -3 && c < 10) { const k = at(t, r, c); if (fits[k] && !reach[k]) { reach[k] = 1; todo.push([t, r, c]); } } };
    while (todo.length) { const [t, r, c] = todo.pop(); go(t, r + 1, c); go(t, r, c - 1); go(t, r, c + 1); go((t + 1) % T, r, c); go((t + T - 1) % T, r, c); }
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4; r < 20; r++) {
      if (!reach[at(t, r, c)] || r < 19 && fits[at(t, r + 1, c)] || turns[t].every(([y]) => r + y < 0)) continue;
      const b = Array.from(rows); for (const [y, x] of turns[t]) if (r + y >= 0) b[r + y] |= 512 >> x + c;
      const kept = b.filter(v => v !== 1023), lines = 20 - kept.length; if (lines && lines !== 4) continue;
      const after = Array(lines).fill(0).concat(kept), key = after.join(); if (seen.has(key) || after.slice(0, 5).some(v => v)) continue; seen.add(key); out.push({ rows: after, lines });
    }
    return out;
  }
  // The network: the app's own shape (src/value.wac, the same as nes-value), told the pieces to come. Its output is the natural logarithm of the chance, plus 10
  function reader(bytes) {
    const view = new DataView(bytes.buffer || bytes, bytes.byteOffset || 0), w = [], half = view.getUint32(4, true) === 2; let at = 12; const int = () => (at += 4, view.getUint32(at - 4, true));
    for (let i = 0; i < 12; i++) { const name = int(); at += name; let n = 1; for (let d = int(); d > 0; d--) n *= int(); if (half) { const unit = view.getFloat32(at, true); at += 4; w.push(Float32Array.from({ length: n }, (_, k) => unit * view.getInt16(at + 2 * k, true))); at += 2 * n; } else { w.push(Float32Array.from({ length: n }, (_, k) => view.getFloat32(at + 4 * k, true))); at += 4 * n; } }
    const [ck, cb, rk, rb, lk, lb, d1, b1, d2, b2, ok, ob] = w, act = x => x > 0 ? x : 0.05 * x, seen = new Float32Array(4096 * 16), rowShare = new Map(), colShare = new Map(), clocks = [];
    for (let p = 0; p < 4096; p++) for (let k = 0; k < 16; k++) { let a = cb[k]; for (let i = 0; i < 12; i++) if (p >> 11 - i & 1) a += ck[i * 16 + k]; seen[p * 16 + k] = act(a); }
    const window = (line, y, j) => { const s = 9 - j; return ((line[y] >> s & 7) << 9 | (line[y + 1] >> s & 7) << 6 | (line[y + 2] >> s & 7) << 3 | line[y + 3] >> s & 7) * 16; };
    // Each four rows and each three columns add their own share to the 64 hidden numbers. Landings on one board have most of them in common, so shares are kept
    const share = (from, bias, n, first, add) => { const x = Float32Array.from(bias), h = new Float32Array(64); add(x); for (let m = 0; m < n; m++) { const v = act(x[m]), q = (first + m) * 64; for (let k = 0; k < 64; k++) h[k] += v * d1[q + k]; } if (from.size > 20000) from.clear(); return h; };
    function rowOf(line, y) { const key = ((line[y] * 4096 + line[y + 1]) * 4096 + line[y + 2]) * 32 + y + line[y + 3] * 2 ** 41; let h = rowShare.get(key);
      if (!h) { h = share(rowShare, rb, 24, y * 24, x => { for (let j = 0; j < 10; j++) { const p = window(line, y, j); for (let k = 0; k < 16; k++) { const v = seen[p + k], q = (j * 16 + k) * 24; for (let m = 0; m < 24; m++) x[m] += v * rk[q + m]; } } }); rowShare.set(key, h); } return h; }
    function colOf(line, cols, j) { const key = cols[j] + ',' + cols[j + 1] + ',' + cols[j + 2] + ',' + j; let h = colShare.get(key);
      if (!h) { h = share(colShare, lb, 16, 432 + j * 16, x => { for (let y = 0; y < 18; y++) { const p = window(line, y, j); for (let k = 0; k < 16; k++) { const v = seen[p + k], q = (y * 16 + k) * 16; for (let m = 0; m < 16; m++) x[m] += v * lk[q + m]; } } }); colShare.set(key, h); } return h; }
    const clock = n => { if (!clocks[n]) { const c = 13 * Math.log(1 + n) / Math.log(341), h = Float32Array.from(b1); for (let j = 0; j < 15; j++) { const v = j < 14 ? Math.exp(-((j - c) ** 2) / 2) : n / 340; for (let k = 0; k < 64; k++) h[k] += v * d1[(592 + j) * 64 + k]; } clocks[n] = h; } return clocks[n]; };
    return (rows, n) => {
      const line = Array.from({ length: 21 }, (_, y) => y === 20 ? 4095 : 2049 | rows[y] << 1), cols = Array(12).fill(1048575), h = Float32Array.from(clock(n)), g = Float32Array.from(b2);
      for (let j = 0; j < 10; j++) { let c = 0; for (let y = 0; y < 20; y++) c = c * 2 + (rows[y] >> 9 - j & 1); cols[j + 1] = c; }
      for (let y = 0; y < 18; y++) { const s = rowOf(line, y); for (let k = 0; k < 64; k++) h[k] += s[k]; } for (let j = 0; j < 10; j++) { const s = colOf(line, cols, j); for (let k = 0; k < 64; k++) h[k] += s[k]; }
      for (let i = 0; i < 64; i++) h[i] = act(h[i]); for (let i = 0; i < 64; i++) { const v = h[i], q = i * 64; for (let k = 0; k < 64; k++) g[k] += v * d2[q + k]; }
      let z = ob[0]; for (let k = 0; k < 64; k++) z += (act(g[k]) + h[k]) * ok[k]; return z;
    };
  }
  // The small network for the last Tetris, 4 to 9 pieces to come: chances that otherwise have to be counted out. Two layers in 8 bits, tools/tenpack.py
  function lateReader(bytes) {
    const view = new DataView(bytes.buffer || bytes, bytes.byteOffset || 0), H = [46, view.getUint32(4, true), view.getUint32(8, true)]; let at = 12;
    const floats = n => Float32Array.from({ length: n }, () => (at += 4, view.getFloat32(at - 4, true))), act = x => x > 0 ? x : 0.05 * x;
    const layers = [1, 2].map(i => { const unit = floats(H[i]), bias = floats(H[i]), w = new Int8Array(view.buffer, view.byteOffset + at, H[i] * H[i - 1]); at += w.length; return { unit, bias, w }; }), last = floats(H[2]), base = floats(1)[0];
    return (rows, n) => {
      const on = [40 + n - 4]; for (let y = 0; y < 4; y++) for (let j = 0; j < 10; j++) if (rows[19 - y] >> 9 - j & 1) on.push(10 * y + j);
      const h = Array.from(layers[0].unit, (u, i) => { let v = 0; for (const j of on) v += layers[0].w[i * H[0] + j]; return act(layers[0].bias[i] + u * v); });
      let z = base; for (let i = 0; i < H[2]; i++) { let v = 0; for (let j = 0; j < H[1]; j++) v += layers[1].w[i * H[1] + j] * h[j]; z += last[i] * act(layers[1].bias[i] + layers[1].unit[i] * v); }
      return 0.08 / (1 + Math.exp(-z));
    };
  }
  root.makeTenLuck = function (bytes, lateBytes) {
    // EXACT: with this many pieces to come or fewer and one Tetris to make, chances are counted out
    const network = reader(bytes), late = lateBytes && lateReader(lateBytes), EXACT = late ? 3 : 4, SHOW = late ? SHOWN[1] : SHOWN[0], counted = new Map(), small = (m, n) => late && m === 1 && n > EXACT && n < 10;
    // Tetrises still to make if every cell counts from here, or -1 if ten is gone: too many or too few cells, or a stack that can't all go
    const toMake = (rows, n, tetrises) => { const c = cells(rows) + 4 * n, m = c / 40; return c % 40 || m + tetrises !== GOAL || height(rows) > Math.min(15, 4 * m) || m > n ? -1 : m; };
    function chance(rows, n, tetrises) { // of a perfect ten for a strong player, n pieces to come after this board
      const m = toMake(rows, n, tetrises); if (m < 0) return 0; if (!n) return 1;
      if (small(m, n)) return late(rows, n);
      if (n > EXACT || m > 1 && n > 2) return Math.exp(Math.max(-8, Math.min(10, network(rows, n))) - 10);
      const key = n + ':' + tetrises + ':' + rows.join(); let v = counted.get(key); if (v !== undefined) return v;
      v = 0; for (let q = 0; q < 7; q++) if (n > 1 || q === 0) { let top = 0; for (const a of landings(rows, q)) top = Math.max(top, chance(a.rows, n - 1, tetrises + (a.lines === 4))); v += n > 1 ? top / 7 : top; }
      if (counted.size > 50000) counted.clear(); counted.set(key, v); return v;
    }
    const chances = ({ board, left, tetrises }) => TURNS.map((_, q) => { if (toMake(board, left, tetrises) < 0) return 0; let top = 0; for (const a of landings(board, q)) top = Math.max(top, chance(a.rows, left - 1, tetrises + (a.lines === 4))); return top; });
    // The chance to show a player: that `best` makes the perfect ten from here if every piece to come is dealt at luck 0 and the last three by the game's own ending. That ending makes a chance 12.25 times as big, or 7 with two to come
    function shown({ board, left, tetrises }) {
      const v = chance(board, left, tetrises); if (!v || !left) return v;
      const x = v * (left > 2 ? 12.25 : left > 1 ? 7 : 1); if (left <= 4 || small(toMake(board, left, tetrises), left)) return Math.min(1, x);
      const at = (list, y) => { y = Math.max(list[0], Math.min(list[list.length - 1], y)); let i = 0; while (i < list.length - 2 && y >= list[i + 1]) i++; return [i, (y - list[i]) / (list[i + 1] - list[i])]; };
      const [i, a] = at(SHOW.left, left), [j, b] = at(SHOW.ln, Math.log(x)), w = SHOW.w, on = k => w[k][j] + b * (w[k][j + 1] - w[k][j]);
      return Math.min(1, x * Math.exp(on(i) + a * (on(i + 1) - on(i))));
    }
    const best = ({ board, left, tetrises }, q) => { let top = 0, pick = null; for (const a of landings(board, q)) { const v = chance(a.rows, left - 1, tetrises + (a.lines === 4)); if (v > top) { top = v; pick = a; } } return pick; };
    const power = level => { if (!Number.isFinite(level) || level < 0) throw new RangeError('luck level'); if (level >= 10) return 0.75 * Math.min(1e6, 1.25 ** (level - 10)); const i = Math.floor(level); return POWER[i] + (level - i) * (POWER[i + 1] - POWER[i]); };
    function odds(at, level) {
      const by = power(level), even = () => Array(7).fill(1 / 7); if (!by) return even();
      const v = chances(at), top = Math.max(...v); if (!top) return even();
      const least = at.left > 3 ? LEAST : 0, e = v.map(x => Math.max(x / top, least)).map(x => x ? x ** by : 0), sum = e.reduce((a, b) => a + b, 0); return e.map(x => x / sum);
    }
    return { odds, chance: shown, chances, best, possible: at => chances(at).some(x => x > 0), power, network };
  };
  if (typeof module !== 'undefined') module.exports = root.makeTenLuck;
})(typeof globalThis !== 'undefined' ? globalThis : this);
