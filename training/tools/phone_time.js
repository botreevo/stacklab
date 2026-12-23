// How long a goals network of any size takes to choose a move in a browser, in plain JavaScript as browser/luck.js.
//   node tools/phone_time.js check MODEL ASK       the full-size network's chances against src/goals.c's: ASK is lines of "n hexboard,chance1,...,chance10"
//   node tools/phone_time.js unpack MODEL PACKED BITS    a packed file of tools/round_goals.py (BITS 16, 8 or mixed) against the same in MODEL, and the time it takes
//   node tools/phone_time.js time MODEL BOARDS [chrome]   a move for each size, on boards from BOARDS= of src/goals.c, in Node or in Chromium
// Time depends on the size and not on the weights, so the smaller sizes are the full network's first filters, sums and units: they play badly.
'use strict';
const fs = require('fs'), path = require('path'), SIZES = { 'full 16/24/16/64': [16, 24, 16, 64], 'small 8/12/8/32': [8, 12, 8, 32], 'tiny 4/8/4/16': [4, 8, 4, 16] };
const luck = fs.readFileSync(path.join(__dirname, '../browser/luck.js'), 'utf8').replace('function makeLuck(buffer) {', 'root.landings = landings;\n  function makeLuck(buffer) {'); // its landings, which it keeps to itself
function player(all, [H, R, C, D], full) { // this runs in the page too, so it uses nothing from outside
  const [H0, R0, C0, D0] = full, IN = 16, leak = x => x > 0 ? x : .05 * x; let at = 0;
  const cut = (rows, cols, keep, width) => { const o = new Float32Array(keep.length * width); keep.forEach((i, r) => { for (let j = 0; j < width; j++) o[r * width + j] = all[at + i * cols + j]; }); at += rows * cols; return o; };
  const seq = n => Array.from({ length: n }, (_, i) => i), nest = (n, a, b) => seq(n).flatMap(x => seq(a).map(k => x * b + k));
  const kernel = cut(13, H0, seq(13), H), byRow = cut(10 * H0 + 1, R0, [...nest(10, H, H0), 10 * H0], R), byCol = cut(18 * H0 + 1, C0, [...nest(18, H, H0), 18 * H0], C);
  const dense = cut(18 * R0 + 10 * C0 + IN, D0, [...nest(18, R, R0), ...nest(10, C, C0).map(i => i + 18 * R0), ...seq(IN).map(i => i + 18 * R0 + 10 * C0)], D), residual = cut(D0 + 1, D0, [...seq(D), D0], D); at += 2 * (D0 + 1); // two outputs that goals.c doesn't use
  const head = cut(D0 + 1, 10, [...seq(D), D0], 10), SEEN = 18 * R + 10 * C, rowPart = new Float32Array(10 * 4096 * R), colPart = new Float32Array(18 * 4096 * C), f = new Float64Array(H);
  for (let p = 0; p < 4096; p++) {
    for (let k = 0; k < H; k++) { let v = kernel[12 * H + k]; for (let b = 0; b < 12; b++) if (p >> b & 1) v += kernel[b * H + k]; f[k] = leak(v); }
    for (let x = 0; x < 10; x++) for (let j = 0; j < R; j++) { let v = 0; for (let k = 0; k < H; k++) v += f[k] * byRow[(x * H + k) * R + j]; rowPart[(x * 4096 + p) * R + j] = v; }
    for (let y = 0; y < 18; y++) for (let j = 0; j < C; j++) { let v = 0; for (let k = 0; k < H; k++) v += f[k] * byCol[(y * H + k) * C + j]; colPart[(y * 4096 + p) * C + j] = v; }
  }
  const windowAt = (rows, y, x) => { let p = 0; for (let i = 0; i < 4; i++) p |= ((y + i === 20 ? 4095 : 2049 | rows[y + i] << 1) >> x & 7) << 3 * i; return p; };
  function judge(n) { // boards with n pieces to come: the first in full, the rest by where they differ
    const time = seq(IN).map(k => { const d = k - 13 * Math.log1p(n) / Math.log1p(340); return k < 14 ? Math.exp(-.5 * d * d) : k === 14 ? n / 340 : 1; }); let base = null;
    const x = new Float64Array(SEEN), h = new Float64Array(D), s = new Float64Array(D), windows = new Int32Array(180), sum = new Float64Array(Math.max(R, C));
    return (rows, outs) => { // outs: which of the ten outputs are wanted
      let touched = 0; if (base) { x.set(base.x); h.set(base.h); } else h.fill(0);
      for (let y = 0; y < 18; y++) {
        let same = !!base; for (let i = y; same && i < y + 4 && i < 20; i++) same = rows[i] === base.rows[i];
        if (same) { for (let c = 0; c < 10; c++) windows[y * 10 + c] = base.windows[y * 10 + c]; continue; }
        for (let j = 0; j < R; j++) sum[j] = byRow[10 * H * R + j];
        for (let c = 0; c < 10; c++) { const p = windowAt(rows, y, c), k = (c * 4096 + p) * R; windows[y * 10 + c] = p; if (!base || base.windows[y * 10 + c] !== p) touched |= 1 << c; for (let j = 0; j < R; j++) sum[j] += rowPart[k + j]; }
        for (let j = 0; j < R; j++) x[y * R + j] = leak(sum[j]);
      }
      for (let c = 0; c < 10; c++) if (touched >> c & 1) {
        for (let j = 0; j < C; j++) sum[j] = byCol[18 * H * C + j];
        for (let y = 0; y < 18; y++) { const k = (y * 4096 + windows[y * 10 + c]) * C; for (let j = 0; j < C; j++) sum[j] += colPart[k + j]; }
        for (let j = 0; j < C; j++) x[18 * R + c * C + j] = leak(sum[j]);
      }
      if (!base) for (let i = 0; i < IN; i++) for (let j = 0; j < D; j++) h[j] += time[i] * dense[(SEEN + i) * D + j];
      for (let i = 0; i < SEEN; i++) { const v = base ? x[i] - base.x[i] : x[i]; if (v) for (let j = 0, k = i * D; j < D; j++) h[j] += v * dense[k + j]; }
      if (!base) base = { rows, windows: windows.slice(), x: x.slice(), h: h.slice() };
      for (let j = 0; j < D; j++) h[j] = leak(h[j]);
      for (let j = 0; j < D; j++) s[j] = residual[D * D + j];
      for (let i = 0; i < D; i++) { const v = h[i]; for (let j = 0, k = i * D; j < D; j++) s[j] += v * residual[k + j]; }
      for (let j = 0; j < D; j++) s[j] = h[j] + leak(s[j]);
      return outs.map(k => { let z = head[D * 10 + k]; for (let j = 0; j < D; j++) z += s[j] * head[j * 10 + k]; return 1 / (1 + Math.exp(-z)); });
    };
  }
  return { judge, weights: 13 * H + (10 * H + 1) * R + (18 * H + 1) * C + (SEEN + IN) * D + (D + 1) * D + (D + 1) * 10 };
}
function race(all, boards, sizes, full, landings, rounds) { // microseconds a move for each size, and for the landings alone: the fastest of so many rounds, taken in turns
  const now = () => performance.now(), names = Object.keys(sizes), out = {}, P = names.map(n => player(all, sizes[n], full)); let kept = 0; out['landings alone'] = { move: Infinity };
  names.forEach((n, i) => { const t = now(); player(all, sizes[n], full); out[n] = { move: Infinity, start_ms: now() - t, weights: P[i].weights }; });
  const move = p => { let count = 0; for (let i = 0; i < boards.length; i++) { const b = boards[i], m = landings(b.rows, i % 7); if (p) { const look = p.judge(b.left - 1), k = [b.k]; let top = -1; for (const a of m) if (!a.over) { const v = look(a.rows, k)[0]; if (v > top) top = v; } kept += top; } count += m.length; } return count; };
  for (let r = 0; r < rounds; r++) for (const [n, p] of [['landings alone', null], ...names.map((n, i) => [n, P[i]])]) { const t = now(), c = move(p), e = 1000 * (now() - t) / boards.length; if (e < out[n].move) out[n].move = e; out.landings = c / boards.length; }
  out.kept = kept; return out;
}
function unpack(bytes, bits) { // a packed goals network as the 32-bit floats of the usual file
  const [H, R, C, D] = [16, 24, 16, 64], shapes = [[12, H, 0], [10 * H, R, 0], [18 * H, C, 0], [18 * R + 10 * C, D, 15], [D, D, 0], [D, 10, 0]], small = i => bits === '8' || bits === 'mixed' && i < 4, view = new DataView(bytes); let at = 0;
  const half = () => { const v = view.getUint16(at, true), e = v >> 10 & 31, m = v & 1023; at += 2; return (v >> 15 ? -1 : 1) * (e ? (1 + m / 1024) * 2 ** (e - 15) : m * 2 ** -24); }, float = () => { at += 4; return view.getFloat32(at - 4, true); };
  const L = shapes.map(([i, o, t]) => new Float32Array((i + t + 1) * o)), scales = [], row = (l, r, o, f) => { for (let j = 0; j < o; j++) l[r * o + j] = f(j); };
  shapes.forEach(([i, o, t], n) => { if (!small(n)) return; row(L[n], i + t, o, float); scales[n] = [i, t].map(k => k ? Float32Array.from({ length: o }, float) : null); });
  shapes.forEach(([i, o, t], n) => { if (!small(n)) for (let r = 0; r < i + t + 1; r++) row(L[n], r, o, half); });
  shapes.forEach(([i, o, t], n) => { if (small(n)) for (let r = 0; r < i + t; r++) row(L[n], r, o, j => view.getInt8(at++) * scales[n][r < i ? 0 : 1][j]); });
  const all = new Float32Array(L.reduce((s, l) => s + l.length, 130)); let to = 0; L.forEach((l, n) => { if (n === 5) to += 130; all.set(l, to); to += l.length; }); if (at !== bytes.byteLength) throw new Error('wrong size'); return all;
}
const [what, model, file, where] = process.argv.slice(2), raw = fs.readFileSync(model), all = new Float32Array(raw.buffer.slice(raw.byteOffset, raw.byteOffset + raw.length)), FULL = SIZES['full 16/24/16/64'];
if (what === 'check') {
  const p = player(all, FULL, FULL); let worst = 0, n = 0;
  for (const line of fs.readFileSync(file, 'utf8').trim().split('\n')) {
    const [q, ...c] = line.split(','), [left, hex] = q.split(' '), rows = Int32Array.from({ length: 20 }, (_, y) => parseInt(hex.slice(3 * y, 3 * y + 3), 16)), cells = [...rows].reduce((s, r) => { for (; r; r &= r - 1) s++; return s; }, 0);
    const most = Math.min(10, +left, Math.floor((cells + 4 * left) / 40)), look = p.judge(+left); if (n % 2) look(new Int32Array(20), [0]); // half of them by their difference from another board
    if ((cells + 4 * left) % 40 === 0) continue; look(rows, [...Array(most).keys()]).forEach((v, k) => { worst = Math.max(worst, Math.abs(v - c[k])); }); n++;
  }
  console.log(`${n} boards, furthest apart ${worst.toExponential(1)}`);
} else if (what === 'unpack') {
  const b = fs.readFileSync(file), bytes = b.buffer.slice(b.byteOffset, b.byteOffset + b.length); let t = performance.now(), got = unpack(bytes, where), took = performance.now() - t, off = 0; for (let i = 0; i < 20; i++) { t = performance.now(); unpack(bytes, where); took = Math.min(took, performance.now() - t); }
  got.forEach((v, i) => { if (v !== all[i] && !(i >= 51768 && i < 51898)) off++; }); console.log(`${b.length} bytes, ${off} weights differ, ${took.toFixed(1)} ms`);
} else (async () => {
  const b = fs.readFileSync(file), boards = []; for (let o = 0; o + 52 <= b.length && boards.length < 2000; o += 52 * 7) { // every seventh board
    const left = b[o + 40], k = b.readFloatLE(o + 44) - b[o + 41] - 1; if (left < 2 || k < 0) continue;
    boards.push({ left, k, rows: Array.from({ length: 20 }, (_, y) => { const r = b.readUInt16LE(o + 2 * y); let v = 0; for (let x = 0; x < 10; x++) if (r >> x & 1) v |= 512 >> x; return v; }) }); }
  let got;
  if (where === 'chrome') {
    const { chromium } = require('playwright'), browser = await chromium.launch(), page = await browser.newPage(); await page.addScriptTag({ content: luck + `\n${player}\n${race}` });
    got = await page.evaluate(([all, boards, sizes, full]) => { for (const b of boards) b.rows = Int32Array.from(b.rows); return race(Float32Array.from(all), boards, sizes, full, globalThis.landings || window.landings, 8); }, [Array.from(all), boards, SIZES, FULL]); await browser.close();
  } else { const g = {}; new Function('module', 'globalThis', 'self', 'window', luck).call(g, undefined, g, g, g); for (const b of boards) b.rows = Int32Array.from(b.rows); got = race(all, boards, SIZES, FULL, g.landings || globalThis.landings, 8); }
  console.log(`${boards.length} boards, ${got.landings.toFixed(1)} landings a move`);
  for (const [n, r] of Object.entries(got)) if (r.move) console.log([n, r.weights || '', r.weights ? (r.weights * 4 / 1024).toFixed(1) + ' KB' : '', r.move.toFixed(1) + ' µs a move', r.start_ms ? r.start_ms.toFixed(0) + ' ms to start' : ''].join(' | '));
})();
