// Luck for the TurboStack app: the odds of the seven pieces for a board and a level, 0 for an even deal. -2 to +2 are measured and there's no limit past them. A reference to port from: README.md says it in words.
// It uses the app's own Zen network (src/zen.wac) as it is, so there are no new weights. Sums inside the network are 32-bit, as there; everything after it is 64-bit.
//   const luck = makeLuck(bytes);          // the 19,972 bytes that src/zenweights.wac decodes to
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
  const BASIS = [2.00500878e-37, 5.38018616e-32, 5.31109225e-27, 1.92874985e-22, 2.57675711e-18, 1.26641655e-14, 2.28973485e-11, 1.52299797e-8, 3.72665317e-6, 0.000335462628, 0.0111089965, 0.135335283, 0.606530660, 1, 1, 1].map(f);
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
  root.makeLuck = function (bytes) {
    const view = new DataView(bytes.buffer || bytes, bytes.byteOffset || 0), w = new Float32Array(4993); for (let i = 0; i < 4993; i++) w[i] = view.getFloat32(4 * i, true);
    const act = x => x > 0 ? x : f(x * f(0.05)), patches = new Float32Array(512 * 32);
    for (let p = 0; p < 512; p++) for (let k = 0; k < 32; k++) { let a = w[288 + k]; for (let i = 0; i < 9; i++) if (p >> i & 1) a = f(a + w[i * 32 + k]); patches[p * 32 + k] = act(a); }
    function forecast(rows) { // Zen.forecast: points in the next 100 pieces
      const x = new Float32Array(144), h = new Float32Array(32), line = y => y === 20 ? 4095 : 2049 | (y < 0 ? 0 : rows[y] << 1);
      for (let y = 0; y < 20; y++) { const a = line(y - 1), m = line(y), c = line(y + 1), band = (y / 5 | 0) * 32;
        for (let j = 0; j < 10; j++) { const p = a >> j & 7 | (m >> j & 7) << 3 | (c >> j & 7) << 6; for (let k = 0; k < 32; k++) x[band + k] += patches[p * 32 + k]; } }
      for (let i = 0; i < 128; i++) x[i] = f(x[i] * f(0.1)); x.set(BASIS, 128);
      for (let i = 0; i < 144; i++) for (let k = 0; k < 32; k++) h[k] = f(h[k] + f(x[i] * w[320 + i * 32 + k]));
      let v = 0; for (let k = 0; k < 32; k++) v = f(v + f(act(h[k]) * w[4928 + k])); return f(v * 1000);
    }
    const worths = rows => TURNS.map((_, piece) => { let best = -Infinity; for (const a of landings(rows, piece)) { const v = POINTS[a.lines] + (a.over ? 0 : forecast(a.rows)); if (v > best) best = v; } return best === -Infinity ? 0 : best; });
    const pull = level => { if (!Number.isFinite(level)) throw new RangeError('luck level'); if (level > 2) return 2.4 + PAST.up * (level - 2); if (level < -2) return -2.3 + PAST.down * (level + 2); const l = level; for (let i = 1; i < PULL.length; i++) if (l <= PULL[i][0]) { const [a, p] = PULL[i - 1], [b, q] = PULL[i]; return p + (q - p) * (l - a) / (b - a); } };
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
