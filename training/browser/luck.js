// Luck by the pieces for the 100-piece deal: the odds of the seven pieces, for a board, the pieces left, the Tetrises so far and a luck setting.
// How it works and what was measured: README.md beside this file. No dependencies, no random numbers, and nothing is kept between calls.
// odds and chances use only arithmetic that the language defines to the last bit, so they're the same on every device: check.js tests that.
//   const luck = makeLuck(arrayBuffer);         // the bytes of luck.bin
//   luck.odds(state, z)                         // 7 odds adding up to 1, for I O J L S Z T
//   luck.chances(state, player[, piece])        // the chance of each final count, 0 to 10 Tetrises. player: their average, or what level() gives
//   luck.restart(state, player, goal)           // whether a new game is the better bet for `goal` or more Tetrises
//   luck.level(games[, {varying}])              // how good a player is, from their games, oldest first
// state: {board: 200 cells from the top left, row by row, 0 = empty; left: pieces still to be dealt, this one included; tetrises: made so far}
(function (root) {
  'use strict';
  // The network: every 3 by 4 window to H numbers, each row of windows to R, each column of them to C, and all of that with the clock to D.
  const H = 16, R = 24, C = 16, D = 64, CLOCK = 16, SEEN = 18 * R + 10 * C, F = SEEN + CLOCK, OWN = 2 * D + CLOCK + 1, BUMPS = 8, IN = OWN + BUMPS, HIDDEN = 128, COUNTS = 11;
  const CEILING = 15, POINTS = [0, 40, 100, 300, 1200]; // a stack higher than 15 rows ends the game
  // Rotations of I O J L S Z T: 4 by 4 grids, first bit top left
  const TURNS = [[0x00F0, 0x2222], [0x0660], [0x0E20, 0x44C0, 0x8E00, 0x6440], [0x0E80, 0xC440, 0x2E00, 0x4460], [0x06C0, 0x4620], [0x0C60, 0x2640], [0x0E40, 0x4C40, 0x4E00, 0x4640]]
    .map(turns => turns.map(grid => { const cells = []; for (let k = 0; k < 16; k++) if (grid >> 15 - k & 1) cells.push([k >> 2, k & 3]); return cells; }));
  // e^x from + - * / alone. Math.exp may differ in its last digits between browsers, and the same game must deal the same pieces everywhere.
  function exp(x) {
    if (x < -700) return 0; if (x > 700) throw new Error('exp out of range');
    const n = Math.floor(x * 1.4426950408889634 + 0.5), r = x - n * 0.693147180369123816490 - n * 1.90821492927058770002e-10; let sum = 1, two = n < 0 ? 0.5 : 2, scale = 1; // ln 2 in two parts
    for (let k = 14; k > 0; k--) sum = 1 + sum * r / k;
    for (let k = n < 0 ? -n : n; k; k >>= 1) { if (k & 1) scale *= two; two *= two; }
    return sum * scale;
  }
  const leak = x => x > 0 ? x : 0.05 * x;
  const popcount = r => { let n = 0; for (; r; r &= r - 1) n++; return n; };

  // Boards are 20 rows of 10 bits, the leftmost cell the highest bit. Every resting place of a piece that can be reached by dropping, sliding
  // and turning, without kicks.
  function landings(rows, piece) {
    const turns = TURNS[piece], T = turns.length, wide = 14, tall = 24, fits = new Uint8Array(T * wide * tall), reach = new Uint8Array(T * wide * tall), todo = [];
    const at = (t, row, col) => (t * tall + row + 4) * wide + col + 3; // row -4 to 19, col -3 to 10
    for (let t = 0; t < T; t++) for (let col = -2; col <= 9; col++) {
      let open = true; // from the top down to the first obstacle
      for (let row = -4; row < 20; row++) {
        let ok = true; for (const [y, x] of turns[t]) { const i = row + y, j = col + x; if (j < 0 || j > 9 || i > 19 || i >= 0 && rows[i] >> 9 - j & 1) { ok = false; break; } }
        if (!ok) { open = false; continue; }
        fits[at(t, row, col)] = 1; if (open) { reach[at(t, row, col)] = 1; todo.push([t, row, col]); }
      }
    }
    const go = (t, row, col) => { if (row < 20 && col > -3 && col < 10) { const k = at(t, row, col); if (fits[k] && !reach[k]) { reach[k] = 1; todo.push([t, row, col]); } } };
    while (todo.length) { const [t, row, col] = todo.pop(); go(t, row + 1, col); go(t, row, col - 1); go(t, row, col + 1); go((t + 1) % T, row, col); go((t + T - 1) % T, row, col); }
    const boards = [];
    for (let t = 0; t < T; t++) for (let col = -2; col <= 9; col++) for (let row = -4; row < 20; row++) {
      if (!reach[at(t, row, col)] || row < 19 && fits[at(t, row + 1, col)]) continue;
      const b = Int32Array.from(rows); for (const [y, x] of turns[t]) if (row + y >= 0) b[row + y] |= 512 >> x + col;
      let to = 19; for (let i = 19; i >= 0; i--) if (b[i] !== 1023) b[to--] = b[i];
      const lines = to + 1; while (to >= 0) b[to--] = 0;
      let over = false; for (let i = 0; i < 20 - CEILING; i++) if (b[i]) over = true;
      boards.push({ rows: b, lines, over });
    }
    return boards;
  }

  function makeLuck(buffer) {
    const bytes = new DataView(buffer), all = new Float32Array(buffer.byteLength >> 2); for (let i = 0; i < all.length; i++) all[i] = bytes.getFloat32(4 * i, true); // whatever the device's byte order
    let at = 0; const take = n => all.subarray(at, at += n);
    const kernel = take(13 * H), byRow = take((10 * H + 1) * R), byCol = take((18 * H + 1) * C), dense = take(F * D), residual = take((D + 1) * D), out = take(D + 1);
    const mean = take(OWN), scale = take(OWN), first = take((IN + 1) * HIDDEN), second = take((HIDDEN + 1) * COUNTS), settingFor = take(17), reference = take(1)[0], settings = take(1)[0], zs = take(settings), pulls = take(settings), places = take(COUNTS), clocks = take(100 * CLOCK), kindMean = take(OWN), kindScale = take(OWN), kindFirst = take((IN + 1) * HIDDEN), kindSecond = take((HIDDEN + 1) * COUNTS), kindGames = take(COUNTS), chanceSteady = take(1)[0], shapes = take(1)[0], spreads = take(shapes * 29);
    if (at !== all.length) throw new Error('luck.bin is the wrong size');
    // What every window at every place adds to its row and to its column
    const rowPart = new Float32Array(10 * 4096 * R), colPart = new Float32Array(18 * 4096 * C), seen = new Float64Array(H);
    for (let p = 0; p < 4096; p++) {
      for (let k = 0; k < H; k++) { let v = kernel[12 * H + k]; for (let b = 0; b < 12; b++) if (p >> b & 1) v += kernel[b * H + k]; seen[k] = leak(v); }
      for (let x = 0; x < 10; x++) for (let j = 0; j < R; j++) { let v = 0; for (let k = 0; k < H; k++) v += seen[k] * byRow[(x * H + k) * R + j]; rowPart[(x * 4096 + p) * R + j] = v; }
      for (let y = 0; y < 18; y++) for (let j = 0; j < C; j++) { let v = 0; for (let k = 0; k < H; k++) v += seen[k] * byCol[(y * H + k) * C + j]; colPart[(y * 4096 + p) * C + j] = v; }
    }
    const clock = left => Float64Array.from(clocks.subarray((left - 1) * CLOCK, left * CLOCK)); // what the network is told of the pieces left
    const windowAt = (rows, y, x) => { let p = 0; for (let i = 0; i < 4; i++) p |= ((y + i === 20 ? 4095 : 2049 | rows[y + i] << 1) >> x & 7) << 3 * i; return p; };

    // Judges boards with the same number of pieces left. The first is judged in full and the rest by where they differ from it.
    function judge(left) {
      const time = clock(left); let base = null;
      return function (rows) {
        const x = base ? Float64Array.from(base.x) : new Float64Array(SEEN), h = base ? Float64Array.from(base.h) : new Float64Array(D), windows = new Int32Array(180); let touched = 0;
        for (let y = 0; y < 18; y++) {
          let same = !!base; for (let i = y; same && i < y + 4 && i < 20; i++) same = rows[i] === base.rows[i];
          if (same) { for (let c = 0; c < 10; c++) windows[y * 10 + c] = base.windows[y * 10 + c]; continue; }
          const sum = new Float64Array(R); for (let j = 0; j < R; j++) sum[j] = byRow[10 * H * R + j];
          for (let c = 0; c < 10; c++) { const p = windowAt(rows, y, c), k = (c * 4096 + p) * R; windows[y * 10 + c] = p; if (!base || base.windows[y * 10 + c] !== p) touched |= 1 << c; for (let j = 0; j < R; j++) sum[j] += rowPart[k + j]; }
          for (let j = 0; j < R; j++) x[y * R + j] = leak(sum[j]);
        }
        for (let c = 0; c < 10; c++) if (touched >> c & 1) {
          const sum = new Float64Array(C); for (let j = 0; j < C; j++) sum[j] = byCol[18 * H * C + j];
          for (let y = 0; y < 18; y++) { const k = (y * 4096 + windows[y * 10 + c]) * C; for (let j = 0; j < C; j++) sum[j] += colPart[k + j]; }
          for (let j = 0; j < C; j++) x[18 * R + c * C + j] = leak(sum[j]);
        }
        if (!base) for (let i = 0; i < CLOCK; i++) for (let j = 0; j < D; j++) h[j] += time[i] * dense[(SEEN + i) * D + j];
        for (let i = 0; i < SEEN; i++) { const v = base ? x[i] - base.x[i] : x[i]; if (v) for (let j = 0, k = i * D; j < D; j++) h[j] += v * dense[k + j]; }
        if (!base) base = { rows, windows, x, h: Float64Array.from(h) };
        const own = new Float64Array(IN); let value = out[D];
        for (let j = 0; j < D; j++) h[j] = leak(h[j]);
        for (let j = 0; j < D; j++) { let v = residual[D * D + j]; for (let i = 0; i < D; i++) v += h[i] * residual[i * D + j]; const sum = h[j] + leak(v); own[j] = h[j]; own[D + j] = sum; value += sum * out[j]; }
        own.set(time, 2 * D); own[OWN - 1] = value; return { value, own };
      };
    }
    // A small network on what the big one makes of a board, and one number more: 11 sums
    function small(own, extra, mean, scale, first, second) {
      const x = Float64Array.from(own), h = new Float64Array(HIDDEN), p = new Float64Array(COUNTS);
      for (let i = 0; i < OWN; i++) x[i] = (x[i] - mean[i]) * scale[i];
      for (let i = 0; i < BUMPS; i++) { const d = extra * (BUMPS - 1) - i; x[OWN + i] = exp(-0.5 * d * d); }
      for (let j = 0; j < HIDDEN; j++) h[j] = first[IN * HIDDEN + j];
      for (let i = 0; i < IN; i++) for (let j = 0; j < HIDDEN; j++) h[j] += x[i] * first[i * HIDDEN + j];
      for (let c = 0; c < COUNTS; c++) p[c] = second[HIDDEN * COUNTS + c];
      for (let j = 0; j < HIDDEN; j++) for (let c = 0, v = leak(h[j]); c < COUNTS; c++) p[c] += v * second[j * COUNTS + c];
      return p;
    }
    // The chance of each final count from a judged board, for a player at setting `level`
    function finals(rows, left, tetrises, own, level) {
      const p = small(own, level / 8, mean, scale, first, second), final = new Array(COUNTS).fill(0);
      let cells = 0; for (const r of rows) cells += popcount(r);
      const most = Math.min(10, Math.floor((cells + 4 * left) / 40)); let top = -Infinity, sum = 0; // no more Tetrises than there are cells for
      for (let c = 0; c <= most; c++) top = Math.max(top, p[c]);
      for (let c = 0; c <= most; c++) sum += p[c] = exp(p[c] - top);
      for (let c = 0; c <= most; c++) final[Math.min(10, c + tetrises)] += p[c] / sum;
      return final;
    }
    function read(state) {
      const { board, left, tetrises } = state, rows = new Int32Array(20);
      if (!board || board.length !== 200 || !(left >= 1 && left <= 100 && left === Math.floor(left)) || !(tetrises >= 0 && tetrises <= 10)) throw new Error('not a state of the 100-piece deal');
      for (let i = 0; i < 200; i++) if (board[i]) rows[i / 10 | 0] |= 512 >> i % 10;
      return rows;
    }
    // Once `piece` is known: the strongest network places it, and the forecast judges what's left. The last piece goes where it clears most.
    // Gives the chances if they're already settled, or else a function from a setting to them.
    function place(rows, left, tetrises, piece, look) {
      const end = n => Array.from({ length: COUNTS }, (_, c) => c === n ? 1 : 0), boards = landings(rows, piece); let best = null, top = -Infinity;
      if (left === 1) return end(Math.min(10, tetrises + (boards.some(b => b.lines === 4 && !b.over) ? 1 : 0)));
      if (look) look(rows);
      for (const b of boards) { const seen = b.over ? null : look(b.rows), v = POINTS[b.lines] + (seen ? 1000 * seen.value : 0); if (v > top) { top = v; best = { b, seen }; } }
      if (!best || best.b.over) return end(tetrises);
      return level => finals(best.b.rows, left - 1, Math.min(10, tetrises + (best.b.lines === 4 ? 1 : 0)), best.seen.own, level);
    }
    function after(state, level) { // 7 lists, for each piece that could come now
      const rows = read(state), look = state.left > 1 ? judge(state.left - 1) : null;
      return [0, 1, 2, 3, 4, 5, 6].map(q => { const p = place(rows, state.left, state.tetrises, q, look); return Array.isArray(p) ? p : p(level); });
    }
    // Odds of I O J L S Z T at luck z. They're exactly even at 0, and for the last three pieces, which luck leaves alone.
    function odds(state, z) {
      if (!z || state.left <= 3) return new Array(7).fill(1 / 7);
      let i = 0; const to = Math.min(Math.max(z, zs[0]), zs[settings - 1]); while (i < settings - 2 && zs[i + 1] < to) i++;
      const pull = pulls[i] + (to - zs[i]) / (zs[i + 1] - zs[i]) * (pulls[i + 1] - pulls[i]);
      const worth = after(state, reference).map(f => f.reduce((sum, v, c) => sum + v * places[c], 0)), mean = worth.reduce((a, b) => a + b, 0) / 7;
      const o = worth.map(v => exp(pull * (v - mean))), sum = o.reduce((a, b) => a + b, 0); return o.map(v => v / sum);
    }
    const averageOf = average => { const a = 2 * Math.min(8, Math.max(0, average)), i = Math.min(15, Math.floor(a)); return settingFor[i] + (a - i) * (settingFor[i + 1] - settingFor[i]); };
    // How good a game is: LEVELS, averages of 0, .25, ... 7 Tetrises. A steady player's games are all at one level. One who varies draws the level of every
    // game from a spread of them: KINDS has steady players of every level, then five widths of spread, and how likely each is before any game is seen.
    const LEVELS = Array.from({ length: 29 }, (_, i) => i / 4), SETTINGS = LEVELS.map(averageOf), HALF = 20, MOST = 200;
    const KINDS = LEVELS.map((_, i) => ({ before: chanceSteady / 29, draws: LEVELS.map((_, t) => t === i ? 1 : 0) })); for (let i = 0; i < shapes; i++) KINDS.push({ before: (1 - chanceSteady) / shapes, draws: Array.from(spreads.subarray(i * 29, i * 29 + 29)) });
    // How well the game in hand fits every level, by its board, pieces left and Tetrises so far
    function fits(state, own) {
      if (state.left === 100) return LEVELS.map(() => 1);
      const p = small(own, state.tetrises / 8, kindMean, kindScale, kindFirst, kindSecond), top = Math.max(...p); let last = 0, best = -Infinity; const l = Array.from(p, (v, k) => { if (kindGames[k] > 0) last = k; return Math.max(v - top, -20.7) - kindGames[k]; });
      for (let k = last + 1; k < COUNTS; k++) l[k] = l[last]; // the network has seen no player that good
      const f = LEVELS.map(a => { const k = Math.min(9, Math.floor(a / 0.7)), w = a / 0.7 - k, v = l[k] * (1 - w) + l[k + 1] * w; best = Math.max(best, v); return v; }); return f.map(v => exp(v - best));
    }
    // What a list of games, oldest first, says of the player: the chances of the level of their next game. An abandoned game counts as how it
    // could have ended, worked out again as the level settles. A game counts half as much as one HALF later.
    let starts = null;
    function level(games, { varying = false, half = HALF } = {}) {
      if (!starts) { const rows = new Int32Array(20), own = judge(100)(rows).own; starts = SETTINGS.map(t => finals(rows, 100, 0, own, t)); }
      const seeds = new Set(), used = [], kinds = varying ? KINDS : KINDS.slice(0, 29), log = kinds.map(k => Math.log(k.before));
      for (const g of games) { // the first game on a seed counts, and only at even odds
        if (g.practice || g.luck || g.seed !== undefined && seeds.has(g.seed)) continue;
        if (g.seed !== undefined) seeds.add(g.seed); if (g.finished || g.left < 100) used.push(g);
      }
      const recent = used.slice(-MOST), fixed = new Array(COUNTS).fill(0), open = [];
      recent.forEach((g, i) => {
        const weight = 0.5 ** ((recent.length - 1 - i) / half); if (g.finished || g.left === 0) { fixed[Math.min(10, g.tetrises)] += weight; return; }
        const rows = read(g), own = judge(g.left)(rows).own; open.push({ weight, ends: SETTINGS.map(t => finals(rows, g.left, g.tetrises, own, t)) });
      });
      const counts = kinds.map(k => starts[0].map((_, c) => { let v = 0; for (let t = 0; t < 29; t++) v += k.draws[t] * starts[t][c]; return Math.log(Math.max(v, 1e-9)); }));
      let weights, steady;
      const settle = h => { // from how many games ended on each count
        const l = log.map((v, j) => counts[j].reduce((sum, q, c) => sum + h[c] * q, v)), top = Math.max(...l); let all = 0; weights = new Array(29).fill(0); steady = 0;
        kinds.forEach((k, j) => { const p = exp(l[j] - top); all += p; if (j < 29) steady += p; k.draws.forEach((v, t) => { weights[t] += p * v; }); }); steady /= all; weights = weights.map(v => v / all);
      };
      settle(fixed);
      for (let i = 0; open.length && i < 40; i++) { const h = fixed.slice(); for (const { weight, ends } of open) ends.forEach((f, t) => f.forEach((v, c) => { h[c] += weight * weights[t] * v; })); settle(h); }
      return { average: weights.reduce((sum, w, t) => sum + w * LEVELS[t], 0), steady, varying, weights, games: recent.length };
    }
    function forPlayer(player, state, own, f) { // f of a setting, averaged over how good this game may be, given how it's going
      if (typeof player === 'number') return f(averageOf(player));
      const fit = player.varying ? fits(state, own) : player.weights.map(() => 1), w = player.weights.map((v, t) => v * fit[t]), all = w.reduce((a, b) => a + b, 0), sum = new Array(COUNTS).fill(0); let used = 0;
      w.forEach((v, t) => { if (v > 1e-6 * all) { used += v; f(SETTINGS[t]).forEach((q, c) => { sum[c] += v * q; }); } }); return sum.map(v => v / used);
    }
    function now(state, level) { const rows = read(state); return finals(rows, state.left, state.tetrises, judge(state.left)(rows).own, level); }
    // Before the piece is known, or with `piece` (0 to 6) once it is known and not yet placed.
    function chances(state, player, piece) {
      const rows = read(state), { left, tetrises } = state, own = judge(left)(rows).own;
      if (piece === undefined) return forPlayer(player, state, own, t => finals(rows, left, tetrises, own, t));
      const placed = place(rows, left, tetrises, piece, left > 1 ? judge(left - 1) : null); return Array.isArray(placed) ? placed : forPlayer(player, state, own, placed);
    }
    // The fewest pieces a hit, over games that may be quit and started again: go on while the chance is at least .6 x a new game's x pieces left / 100.
    function restart(state, player, goal) {
      const atLeast = s => chances(s, player).reduce((sum, v, c) => c >= goal ? sum + v : sum, 0), fresh = atLeast({ board: new Array(200).fill(0), left: 100, tetrises: 0 });
      if (state.tetrises >= goal) return { chance: 1, fresh, goOnFrom: 0, restart: false };
      const chance = atLeast(state), goOnFrom = 0.6 * fresh * state.left / 100; return { chance, fresh, goOnFrom, restart: chance === 0 || chance < goOnFrom };
    }
    return { odds, chances, level, restart, now, after, fits: state => fits(state, judge(state.left)(read(state)).own) }; // now and after take the network's own setting, for the tests
  }
  if (typeof module !== 'undefined' && module.exports) module.exports = makeLuck; else root.makeLuck = makeLuck;
})(typeof globalThis !== 'undefined' ? globalThis : this);
