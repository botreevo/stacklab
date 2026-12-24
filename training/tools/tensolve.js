// The last Tetris of a perfect ten, solved exactly. A board is its four lowest rows, 10 bits each: lo = rows 0,1 (floor first), hi = rows 2,3, column x at bit x (from the left).
(function (root) { 'use strict';
const GRIDS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]];
// each turn: per grid row (from the top) its cells as bits by grid column 0-3
const SHAPES = GRIDS.map(p => p.map(g => [0, 1, 2, 3].map(r => { let m = 0; for (let c = 0; c < 4; c++) if (g >> 15 - (r * 4 + c) & 1) m |= 1 << c; return m; })));
const FULL = 1023, OFF = 3; // grid column c0 from -3 to 9 is bit c0+OFF
root.makeSolver = function (bits) {
  let size = 1 << (bits || 16), mask = size - 1, used = 0, keyLo = new Uint32Array(size), keyHi = new Uint32Array(size), val = new Float32Array(size);
  const count = { asked: 0, live: 0, by: {} };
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
    count.asked++; let sum = 0; const out = stack[n];
    for (let q = 0; q < 7; q++) { const o = out[q], k = land(lo, hi, q, o); let top = 0; for (let i = 0; i < k; i += 2) { const v = solve(o[i], o[i + 1], n - 1); if (v > top) { top = v; if (n < 4) break; } } sum += top; if (n === 2 && top) break; }
    const v = n === 2 ? sum : n === 3 ? sum / 4 : sum / 7; if (v) count.live++; count.by[n] = (count.by[n] || 0) + 1;
    if (++used * 3 > size * 2) grow(); s = slot(lo, hi); keyLo[s] = lo; keyHi[s] = (hi | 0x80000000) >>> 0; val[s] = v; return v;
  }
  const pack = rows => { const f = r => { let m = 0; for (let j = 0; j < 10; j++) if (r >> 9 - j & 1) m |= 1 << j; return m; }; return [f(rows[19]) | f(rows[18]) << 10, f(rows[17]) | f(rows[16]) << 10]; };
  return { solve: (lo, hi, n) => hope(lo, hi) ? solve(lo, hi, n) : 0, pack, land, hope, count, memory: () => size * 12, boards: () => used };
};
if (typeof module !== 'undefined') module.exports = root.makeSolver; })(typeof globalThis !== 'undefined' ? globalThis : this);
