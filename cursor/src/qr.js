// A QR code of `text`, as rows of true (dark) and false: bytes, at the lowest level of repair, since it's read from a bright screen close by.
const qr = (() => {
  const REPAIR = [7,10,15,20,26,18,20,24,30,18,20,24,26,30,22,24,28,30,28,28,28,28,30,30,26,28,30,30,30,30,30,30,30,30,30,30,30,30,30,30];
  const BLOCKS = [1,1,1,1,1,2,2,2,2,4,4,4,4,4,6,6,6,6,7,8,8,9,9,10,12,12,12,13,14,15,16,17,18,19,19,20,21,22,24,25];
  const exp = [], logs = [];
  for (let i = 0, x = 1; i < 255; i++) { exp[i] = x; logs[x] = i; x = x << 1 ^ (x > 127 ? 0x11d : 0); }
  const times = (a, b) => a && b ? exp[(logs[a] + logs[b]) % 255] : 0;
  const spots = v => {
    if (v === 1) return [];
    const n = Math.floor(v / 7) + 2, step = v === 32 ? 26 : Math.ceil((v * 4 + 4) / (n * 2 - 2)) * 2, out = [6];
    for (let p = v * 4 + 10; out.length < n; p -= step) out.splice(1, 0, p);
    return out;
  };
  const roomOf = v => {
    let bits = (16 * v + 128) * v + 64;
    if (v > 1) { const n = Math.floor(v / 7) + 2; bits -= (25 * n - 10) * n - 55; if (v > 6) bits -= 36; }
    return bits >> 3;
  };
  const repairOf = (data, n) => {
    let gen = [1];
    for (let i = 0; i < n; i++) { const next = [...gen, 0]; gen.forEach((g, k) => next[k + 1] ^= times(g, exp[i])); gen = next; }
    const left = [...data, ...Array(n).fill(0)];
    for (let i = 0; i < data.length; i++) { const f = left[i]; if (f) gen.forEach((g, k) => left[i + k] ^= times(g, f)); }
    return left.slice(data.length);
  };
  const MASKS = [(x, y) => (x + y) % 2, (x, y) => y % 2, (x, y) => x % 3, (x, y) => (x + y) % 3, (x, y) => ((x / 3 | 0) + (y >> 1)) % 2,
    (x, y) => x * y % 2 + x * y % 3, (x, y) => (x * y % 2 + x * y % 3) % 2, (x, y) => ((x + y) % 2 + x * y % 3) % 2];
  const ugly = m => {
    const n = m.length; let score = 0, dark = 0;
    for (let turn = 0; turn < 2; turn++) for (let a = 0; a < n; a++) {
      let run = 0, last = null, line = '';
      for (let b = 0; b < n; b++) {
        const c = turn ? m[b][a] : m[a][b]; line += c ? 1 : 0; if (!turn && c) dark++;
        if (c === last) { run++; if (run === 5) score += 3; else if (run > 5) score++; } else { run = 1; last = c; }
      }
      for (let i = 0; i + 11 <= n; i++) { const s = line.slice(i, i + 11); if (s === '10111010000' || s === '00001011101') score += 40; }
    }
    for (let y = 1; y < n; y++) for (let x = 1; x < n; x++) if (m[y][x] === m[y - 1][x] && m[y][x] === m[y][x - 1] && m[y][x] === m[y - 1][x - 1]) score += 3;
    return score + Math.floor(Math.abs(dark / n / n * 20 - 10)) * 10;
  };
  return text => {
    const bytes = [...new TextEncoder().encode(text)];
    let v = 1;
    while (v <= 40 && roomOf(v) - REPAIR[v - 1] * BLOCKS[v - 1] < bytes.length + (v < 10 ? 2 : 3)) v++;
    if (v > 40) throw Error('too long for a QR code');
    const all = roomOf(v), blocks = BLOCKS[v - 1], each = REPAIR[v - 1], room = all - blocks * each;
    let bits = '0100' + bytes.length.toString(2).padStart(v < 10 ? 8 : 16, '0') + bytes.map(b => b.toString(2).padStart(8, '0')).join('') + '0000';
    bits = bits.slice(0, room * 8);
    const data = (bits.padEnd(Math.ceil(bits.length / 8) * 8, '0').match(/.{8}/g)).map(b => parseInt(b, 2));
    for (let pad = 0xec; data.length < room; pad ^= 0xec ^ 0x11) data.push(pad);
    const short = blocks - all % blocks, len = Math.floor(all / blocks) - each, parts = [];
    for (let i = 0, at = 0; i < blocks; i++) { const n = len + (i >= short ? 1 : 0); const d = data.slice(at, at += n); parts.push([d, repairOf(d, each)]); }
    const words = [];
    for (let i = 0; i <= len; i++) for (const [d] of parts) if (i < d.length) words.push(d[i]);
    for (let i = 0; i < each; i++) for (const [, r] of parts) words.push(r[i]);
    const n = v * 4 + 17, m = Array.from({ length: n }, () => Array(n).fill(null)), fixed = m.map(r => r.map(() => false));
    const set = (x, y, c) => { if (x >= 0 && y >= 0 && x < n && y < n) { m[y][x] = !!c; fixed[y][x] = true; } };
    for (let i = 0; i < n; i++) { set(6, i, i % 2 === 0); set(i, 6, i % 2 === 0); }
    for (const [cx, cy] of [[3, 3], [n - 4, 3], [3, n - 4]]) for (let y = -4; y <= 4; y++) for (let x = -4; x <= 4; x++) { const d = Math.max(Math.abs(x), Math.abs(y)); set(cx + x, cy + y, d !== 2 && d !== 4); }
    const at = spots(v), end = at.length - 1;
    at.forEach((cy, i) => at.forEach((cx, k) => { if (!(i === 0 && k === 0 || i === 0 && k === end || i === end && k === 0)) for (let y = -2; y <= 2; y++) for (let x = -2; x <= 2; x++) set(cx + x, cy + y, Math.max(Math.abs(x), Math.abs(y)) !== 1); }));
    const format = mask => {
      const d = 1 << 3 | mask; let r = d; for (let i = 0; i < 10; i++) r = r << 1 ^ (r >> 9) * 0x537;
      const f = (d << 10 | r) ^ 0x5412, bit = i => f >> i & 1;
      for (let i = 0; i < 6; i++) set(8, i, bit(i));
      set(8, 7, bit(6)); set(8, 8, bit(7)); set(7, 8, bit(8));
      for (let i = 9; i < 15; i++) set(14 - i, 8, bit(i));
      for (let i = 0; i < 8; i++) set(n - 1 - i, 8, bit(i));
      for (let i = 8; i < 15; i++) set(8, n - 15 + i, bit(i));
      set(8, n - 8, 1);
    };
    format(0);
    if (v > 6) { let r = v; for (let i = 0; i < 12; i++) r = r << 1 ^ (r >> 11) * 0x1f25; const f = v << 12 | r; for (let i = 0; i < 18; i++) { const a = n - 11 + i % 3, b = i / 3 | 0; set(a, b, f >> i & 1); set(b, a, f >> i & 1); } }
    let i = 0;
    for (let right = n - 1; right > 0; right -= 2) {
      if (right === 6) right = 5;
      for (let k = 0; k < n; k++) for (let j = 0; j < 2; j++) {
        const x = right - j, y = (right + 1 & 2) === 0 ? n - 1 - k : k;
        if (!fixed[y][x]) { m[y][x] = i < words.length * 8 && !!(words[i >> 3] >> 7 - (i & 7) & 1); i++; }
      }
    }
    let best = null, least = Infinity;
    for (let mask = 0; mask < 8; mask++) {
      format(mask);
      const t = m.map((r, y) => r.map((c, x) => fixed[y][x] ? c : c !== (MASKS[mask](x, y) === 0)));
      const s = ugly(t); if (s < least) { least = s; best = t; }
    }
    return best;
  };
})();
if (typeof module !== 'undefined') module.exports = qr;
