// Luck for the TurboStack app: the odds of the seven pieces for a board and a level, 0 for an even deal. -2 to +2 are measured and there's no limit past them. A reference to port from: README.md says it in words.
// A board is judged by nes-value, told 100 pieces left, with the curve that keeps it above 0: ../app/README.md, "Keep it above zero". Sums are 64-bit here, so the app's 32-bit ones differ in about the 7th digit.
//   const luck = makeLuck(bytes);          // the bytes of ../app/nes-value.weights
//   luck.odds(rows, linesLeft, level)      // seven odds that add up to 1, for I O J L S Z T. rows: 20 numbers from the top, column j at bit 9 - j, as Board.rows
//   luck.worths(rows, linesLeft)           // what the odds come from: each piece's best points now plus to come
//   luck.deal(odds, u)                     // the piece for a number from 0 up to 1, in a solo game
//   luck.shared(today, odds, seed, turn)   // the piece for one player in a room, where everyone shares the draws. For the referee alone: its numbers give the seed away
//   luck.race(words, odds)                 // the same from eight random numbers that can be sent to a page for one turn, and luck.fair(words, odds, piece) for the referee to check its answer
(function (root) {
  'use strict';
  const f = Math.fround, POINTS = [0, 40, 100, 300, 1200], SCALE = 3700;
  const PULL = [[-2, -2.3], [-1.5, -1.5], [-1, -1], [-0.5, -0.5], [0, 0], [0.5, 0.5], [1, 1], [1.5, 1.65], [2, 2.4]]; // level to pull, straight lines between, and on past the ends as steeply as below: no limit
  const PAST = { up: 1.5, down: 1.6 }; // the pull a whole level adds beyond +2 and -2
  const GRIDS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]];
  const TURNS = GRIDS.map(p => p.map(g => { const c = []; for (let k = 0; k < 16; k++) if (g >> 15 - k & 1) c.push([k >> 2, k & 3]); return c; }));
  // every board `piece` can make, by dropping, sliding and turning, no kicks: { rows, lines cleared, over }
  function landings(rows, piece) {
    const turns = TURNS[piece], T = turns.length, at = (t, r, c) => (t * 24 + r + 4) * 14 + c + 3, fits = new Uint8Array(T * 24 * 14), reach = new Uint8Array(T * 24 * 14), todo = [], out = [];
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4, open = true; r < 20; r++) {
      const ok = turns[t].every(([y, x]) => { const i = r + y, j = c + x; return j >= 0 && j < 10 && i < 20 && (i < 0 || !(rows[i] >> 9 - j & 1)); });
      if (!ok) { open = false; continue; } fits[at(t, r, c)] = 1; if (open) { reach[at(t, r, c)] = 1; todo.push([t, r, c]); }
    }
    const go = (t, r, c) => { if (r < 20 && c > -3 && c < 10) { const k = at(t, r, c); if (fits[k] && !reach[k]) { reach[k] = 1; todo.push([t, r, c]); } } };
    while (todo.length) { const [t, r, c] = todo.pop(); go(t, r + 1, c); go(t, r, c - 1); go(t, r, c + 1); go((t + 1) % T, r, c); go((t + T - 1) % T, r, c); }
    for (let t = 0; t < T; t++) for (let c = -2; c <= 9; c++) for (let r = -4; r < 20; r++) {
      if (!reach[at(t, r, c)] || r < 19 && fits[at(t, r + 1, c)]) continue;
      if (turns[t].every(([y]) => r + y < 0)) continue;
      const b = Array.from(rows); for (const [y, x] of turns[t]) if (r + y >= 0) b[r + y] |= 512 >> x + c;
      const kept = b.filter(v => v !== 1023), lines = 20 - kept.length, after = Array(lines).fill(0).concat(kept);
      out.push({ rows: after, lines, over: after.slice(0, 5).some(v => v) }); // a stack over 15 rows ends the game
    }
    return out;
  }
  // app/README.md in words: 4 by 3 windows to 16 numbers, whole rows of windows to 24, whole columns to 16, then 64 and 64 with a skip, told 100 pieces left, then the curve that keeps it above 0
  function nes(bytes) {
    const view = new DataView(bytes.buffer || bytes, bytes.byteOffset || 0), w = []; let at = 12; const int = () => (at += 4, view.getUint32(at - 4, true));
    for (let i = 0; i < 12; i++) { const name = int(); at += name; let n = 1; for (let d = int(); d > 0; d--) n *= int(); w.push(Float64Array.from({ length: n }, (_, k) => view.getFloat32(at + 4 * k, true))); at += 4 * n; }
    const [ck, cb, rk, rb, lk, lb, d1, b1, d2, b2, ok, ob] = w, leak = Math.fround(0.05), act = x => x > 0 ? x : leak * x, seen = new Float64Array(4096 * 16), clock = Array.from({ length: 14 }, (_, j) => Math.exp(-((j - 13 * Math.log(101) / Math.log(341)) ** 2) / 2)).concat(100 / 340).map(f);
    for (let p = 0; p < 4096; p++) for (let k = 0; k < 16; k++) { let a = cb[k]; for (let i = 0; i < 12; i++) if (p >> 11 - i & 1) a += ck[i * 16 + k]; seen[p * 16 + k] = act(a); }
    return rows => {
      const line = Array.from({ length: 21 }, (_, y) => y === 20 ? 4095 : 2049 | rows[y] << 1), x = new Float64Array(607), h = Float64Array.from(b1), g = Float64Array.from(b2);
      for (let y = 0; y < 18; y++) x.set(rb, y * 24); for (let j = 0; j < 10; j++) x.set(lb, 432 + j * 16);
      for (let y = 0; y < 18; y++) for (let j = 0; j < 10; j++) { const s = 9 - j, p = ((line[y] >> s & 7) << 9 | (line[y + 1] >> s & 7) << 6 | (line[y + 2] >> s & 7) << 3 | line[y + 3] >> s & 7) * 16;
        for (let k = 0; k < 16; k++) { const v = seen[p + k], q = (j * 16 + k) * 24, u = (y * 16 + k) * 16; for (let m = 0; m < 24; m++) x[y * 24 + m] += v * rk[q + m]; for (let m = 0; m < 16; m++) x[432 + j * 16 + m] += v * lk[u + m]; } }
      for (let i = 0; i < 592; i++) x[i] = act(x[i]); x.set(clock, 592);
      for (let i = 0; i < 607; i++) for (let k = 0; k < 64; k++) h[k] += x[i] * d1[i * 64 + k];
      for (let k = 0; k < 64; k++) h[k] = act(h[k]); for (let i = 0; i < 64; i++) for (let k = 0; k < 64; k++) g[k] += h[i] * d2[i * 64 + k];
      let v = ob[0]; for (let k = 0; k < 64; k++) v += (act(g[k]) + h[k]) * ok[k]; v = f(v); return 500 * (v + Math.sqrt(v * v + 0.01));
    };
  }
  root.makeLuck = function (bytes) {
    const forecast = nes(bytes);
    const worths = rows => TURNS.map((_, piece) => { let best = -Infinity; for (const a of landings(rows, piece)) { const v = POINTS[a.lines] + (a.over ? 0 : forecast(a.rows)); if (v > best) best = v; } return best === -Infinity ? 0 : best; });
    const pull = level => { if (!Number.isFinite(level)) throw new RangeError('luck level'); if (level > 2) return PULL[8][1] + PAST.up * (level - 2); if (level < -2) return PULL[0][1] + PAST.down * (level + 2); const l = level; for (let i = 1; i < PULL.length; i++) if (l <= PULL[i][0]) { const [a, p] = PULL[i - 1], [b, q] = PULL[i]; return p + (q - p) * (l - a) / (b - a); } };
    function odds(rows, linesLeft, level) {
      if (!level) return Array(7).fill(1 / 7);
      const v = worths(rows, linesLeft), by = pull(level), top = by > 0 ? Math.max(...v) : Math.min(...v), e = v.map(x => Math.exp(by * (x - top) / SCALE)), sum = e.reduce((a, b) => a + b, 0); return e.map(x => x / sum);
    }
    const deal = (p, u) => { let c = u * p.reduce((a, b) => a + b, 0), k = 0; for (; k < 6; k++) if ((c -= p[k]) < 0) break; return k; };
    // The same from numbers the referee sends: words, eight whole numbers from 0 to 2^32 - 1 that nobody could work the match's secret out of. words[0] is today's piece, the rest the waits
    const today = words => Math.floor(words[0] * 7 / 4294967296), times = (words, p) => { const t = today(words), wait = p.map((_, i) => -Math.log((words[i + 1] + 0.5) / 4294967296)), first = wait[t] / 7; return p.map((q, i) => (i === t ? first : first + wait[i]) / q); };
    const race = (words, p) => { const t = times(words, p); let k = today(words); for (let i = 0; i < 7; i++) if (t[i] < t[k]) k = i; return k; };
    // Whether a page that says it was dealt `piece` can be right: it's the referee's own answer, or so close that a last bit could decide it
    const fair = (words, p, piece) => { const t = times(words, p); return t[piece] <= Math.min(...t) * (1 + 1e-6); };
    // In a room, on the referee alone: `mix` runs backwards, so a page that got these waits could work out the seed and every piece to come. Everyone's piece for a turn from one set of random draws. today: the piece the app deals now for that turn, floor(7 x mulberry32). turn: from 0. seed: the match's, 32 bits
    const mix = x => { x = Math.imul(x ^ x >>> 16, 0x7feb352d); x = Math.imul(x ^ x >>> 15, 0x846ca68b); return (x ^ x >>> 16) >>> 0; };
    function shared(today, p, seed, turn) {
      const h = mix(seed ^ mix(turn + 0x3c6ef372 | 0)), wait = p.map((_, i) => -Math.log((mix(h + Math.imul(i, 0x9e3779b9) | 0) + 0.5) / 4294967296)), first = wait[today] / 7;
      let k = today, low = first / p[today]; for (let i = 0; i < 7; i++) if (i !== today) { const e = (first + wait[i]) / p[i]; if (e < low) { low = e; k = i; } }
      return k;
    }
    return { odds, worths, forecast, landings, deal, pull, shared, race, fair };
  };
  if (typeof module !== 'undefined') module.exports = root.makeLuck;
})(typeof globalThis !== 'undefined' ? globalThis : this);
