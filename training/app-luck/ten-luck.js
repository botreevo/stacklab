// Luck that leans on one thing: that ten Tetrises in 100 pieces, a perfect clear with the last of them, stay possible and become likely. The odds of the seven pieces for a board and a level.
// README.md, "Luck for a perfect ten", says it in words.
//   const ten = makeTenLuck(bytes);                       // the bytes of ten-value.weights, or of ten-value-16.weights, half the size
//   ten.odds({ board, left, tetrises }, level)             // seven odds that add up to 1, for I O J L S Z T
//       board: 20 rows from the top, column j at bit 9 - j. left: pieces still to be dealt, this one included. tetrises: made so far. level: 0 for even odds, 10 for a ten in 9 games of 10 if the player is strong
//   ten.chance({ board, left, tetrises })                 // the chance of a perfect ten to show a player, 0 to 1, with every piece still unseen. For luck 0 and a strong player, `best`. Not for dealing
//   ten.chances({ board, left, tetrises })                 // what they come from: a strong player's chance of a perfect ten after each piece's best landing, 0 if there's none
//   ten.best({ board, left, tetrises }, piece)            // where a strong player lands it (0 to 6): { rows, lines }, or null if ten is gone wherever it goes
//   ten.prepare({ board, left, tetrises }, ms, piece)     // the last Tetris is solved exactly from 8 pieces to come, which can take a while. This works ahead for up to ms milliseconds, for every place `piece` can go, and says whether it's done: call it again until it is
//       any of the others with { rough: true } beside board, left and tetrises answers at once there too, by the network
//   ten.possible({ board, left, tetrises })                // false once ten can't be made. It's sure when it says false; odds are even from then on
(function (root) {
  'use strict';
  const GOAL = 10, POWER = [0, 0.02, 0.045, 0.09, 0.15, 0.22, 0.285, 0.36, 0.455, 0.55, 0.75], LEAST = 0.001; // POWER: by level, 0 to 10, chosen so that a strong player makes a perfect ten in 1%, 2, 4, 8, 15, 25, 40, 60, 75 and 90% of games. LEAST: before the last three pieces, no piece counts for less than this share of the best one's chance, so that low levels stay close to even
  const GRIDS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]];
  const TURNS = GRIDS.map(p => p.map(g => { const c = []; for (let k = 0; k < 16; k++) if (g >> 15 - k & 1) c.push([k >> 2, k & 3]); return c; }));
  // for shown: ln(what happens / what the network says), by pieces to come and by ln(what it says x 12.25), on straight lines between. tools/tenclaims.py fits it
  const SHOWN = {left:[5.0,6.0,7.0,8.0,9.0,10.0,12.0,17.0,25.0,38.0,55.0,75.0,100.0],ln:[-15.5,-13.0,-11.0,-9.0,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1.0],w:[[8.514,7.515,5.942,4.938,2.523,2.948,2.703,0.614,0.121,0.12,-0.019],[7.482,6.934,5.647,3.828,3.391,1.978,0.685,0.289,0.161,0.168,0.142],[6.869,5.82,4.233,2.208,1.214,1.067,0.398,0.263,0.249,0.191,-0.061],[6.15,5.803,4.065,2.075,0.907,0.325,0.287,0.346,0.271,0.174,-0.047],[5.298,4.613,3.254,1.672,0.784,0.471,0.442,0.324,0.186,0.213,-0.023],[4.592,3.712,2.619,1.336,0.66,0.537,0.473,0.313,0.209,0.05,0.025],[3.566,2.559,1.781,0.926,0.44,0.312,0.381,0.176,0.267,0.137,-0.125],[2.15,1.224,0.714,0.572,0.578,0.466,0.373,0.267,0.217,0.228,-0.965],[1.233,0.625,0.276,0.256,0.577,0.362,0.305,0.228,0.237,-0.164,-2.1],[0.742,0.648,0.402,0.553,0.423,0.277,0.308,0.294,0.183,-0.606,-2.445],[0.555,0.807,0.511,0.458,0.375,0.313,0.288,0.268,-0.03,-0.761,-2.19],[0.469,0.829,0.83,0.662,0.516,0.387,0.292,0.214,-0.158,-0.743,-1.791],[0.421,0.914,1.184,0.992,0.653,0.156,0.269,0.116,-0.231,-0.674,-1.39]]};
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
    ask.hope = hope; return ask;
  }
  root.makeTenLuck = function (bytes) {
    // SOLVED: with this many pieces to come or fewer and one Tetris to make, chances are exact. rough: a call with { rough: true } goes by the network there too, for a quick answer while the solver is busy, and dealing with 9 to come does, where all seven pieces' landings would take seconds
    const network = reader(bytes), solver = makeSolver(16), SOLVED = 8, SHOW = SHOWN, counted = new Map(), solved = (m, n) => m === 1 && n <= SOLVED, five = (rows, y) => { let v = 0; for (let j = 0; j < 10; j++) if (rows[y] >> 9 - j & 1) v |= 1 << j; return v; };
    const endgame = (rows, n, end) => { if (!n) return 1; const v = solver(five(rows, 19) | five(rows, 18) << 10, five(rows, 17) | five(rows, 16) << 10, n, end || 0); return v === null ? v : v / (n > 2 ? 12.25 : n > 1 ? 7 : 1); }; let rough = false; // the solver counts the last three pieces as the game deals them
    // Tetrises still to make if every cell counts from here, or -1 if ten is gone: too many or too few cells, or a stack that can't all go
    const toMake = (rows, n, tetrises) => { const c = cells(rows) + 4 * n, m = c / 40; return c % 40 || m + tetrises !== GOAL || height(rows) > Math.min(15, 4 * m) || m > n ? -1 : m; };
    function chance(rows, n, tetrises) { // of a perfect ten for a strong player, n pieces to come after this board
      const m = toMake(rows, n, tetrises); if (m < 0) return 0; if (!n) return 1;
      if (solved(m, n) && !rough) return endgame(rows, n);
      if (n > 2) return Math.exp(Math.max(-8, Math.min(10, network(rows, n))) - 10);
      const key = n + ':' + tetrises + ':' + rows.join(); let v = counted.get(key); if (v !== undefined) return v;
      v = 0; for (let q = 0; q < 7; q++) if (n > 1 || q === 0) { let top = 0; for (const a of landings(rows, q)) top = Math.max(top, chance(a.rows, n - 1, tetrises + (a.lines === 4))); v += n > 1 ? top / 7 : top; }
      if (counted.size > 50000) counted.clear(); counted.set(key, v); return v;
    }
    const chances = ({ board, left, tetrises }) => TURNS.map((_, q) => { if (toMake(board, left, tetrises) < 0) return 0; let top = 0; for (const a of landings(board, q)) top = Math.max(top, chance(a.rows, left - 1, tetrises + (a.lines === 4))); return top; });
    // The chance to show a player: that `best` makes the perfect ten from here if every piece to come is dealt at luck 0 and the last three by the game's own ending. That ending makes a chance 12.25 times as big, or 7 with two to come
    function shown({ board, left, tetrises }) {
      const v = chance(board, left, tetrises); if (!v || !left) return v;
      const x = v * (left > 2 ? 12.25 : left > 1 ? 7 : 1); if (left <= 4 || solved(toMake(board, left, tetrises), left)) return Math.min(1, x);
      const at = (list, y) => { y = Math.max(list[0], Math.min(list[list.length - 1], y)); let i = 0; while (i < list.length - 2 && y >= list[i + 1]) i++; return [i, (y - list[i]) / (list[i + 1] - list[i])]; };
      const [i, a] = at(SHOW.left, left), [j, b] = at(SHOW.ln, Math.log(x)), w = SHOW.w, on = k => w[k][j] + b * (w[k][j + 1] - w[k][j]);
      return Math.min(1, x * Math.exp(on(i) + a * (on(i + 1) - on(i))));
    }
    // Works ahead for at most `ms` milliseconds (none given: to the end), and says whether all is ready. With `piece`, the one in play: for every place it can land. After true, odds, chance and best are quick there
    function prepare({ board, left, tetrises }, ms, piece) {
      const end = ms === undefined ? 0 : Date.now() + ms, one = (rows, n, made) => !solved(toMake(rows, n, made), n) || endgame(rows, n, end) !== null;
      if (piece === undefined) { if (one(board, left, tetrises)) return left > SOLVED || TURNS.every((_, q) => landings(board, q).every(a => one(a.rows, left - 1, tetrises + (a.lines === 4)))); return false; }
      return landings(board, piece).every(a => one(a.rows, left - 1, tetrises + (a.lines === 4)));
    }
    const best = ({ board, left, tetrises }, q) => { let top = 0, pick = null; for (const a of landings(board, q)) { const v = chance(a.rows, left - 1, tetrises + (a.lines === 4)); if (v > top) { top = v; pick = a; } } return pick; };
    const power = level => { if (!Number.isFinite(level) || level < 0) throw new RangeError('luck level'); if (level >= 10) return 0.75 * Math.min(1e6, 1.25 ** (level - 10)); const i = Math.floor(level); return POWER[i] + (level - i) * (POWER[i + 1] - POWER[i]); };
    function odds(at, level) {
      const by = power(level), even = () => Array(7).fill(1 / 7); if (!by) return even();
      const v = chances(at), top = Math.max(...v); if (!top) return even();
      const least = at.left > 3 ? LEAST : 0, e = v.map(x => Math.max(x / top, least)).map(x => x ? x ** by : 0), sum = e.reduce((a, b) => a + b, 0); return e.map(x => x / sum);
    }
    const may = (f, dealing) => (at, ...more) => { rough = !!at.rough || dealing && at.left > SOLVED; try { return f(at, ...more); } finally { rough = false; } };
    return { odds: may(odds, true), prepare, chance: may(shown), chances: may(chances, true), best: may(best), possible: at => may(chances, true)(at).some(x => x > 0), power, network, shown: SHOW, hope: rows => solver.hope(five(rows, 19) | five(rows, 18) << 10, five(rows, 17) | five(rows, 16) << 10) };
  };
  if (typeof module !== 'undefined') module.exports = root.makeTenLuck;
})(typeof globalThis !== 'undefined' ? globalThis : this);
