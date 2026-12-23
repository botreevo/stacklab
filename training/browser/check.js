// Whether luck.js gives exactly the same odds on this device as everywhere else. luckCheck(luck, 300) makes 300 boards, always the same ones, asks for the
// odds of each and sums up every bit of the answers: it must return LUCK_CHECK[300]. 3,000 is the thorough version.
(function (root) {
  'use strict';
  const LUCK_CHECK = { 300: '4eb08e9e', 3000: 'b1a9dbbb' };
  function luckCheck(luck, count) {
    let seed = 1, hash = 0x811c9dc5; const view = new DataView(new ArrayBuffer(8)); // mulberry32, and FNV-1a
    const next = n => { seed = seed + 0x6D2B79F5 | 0; let t = Math.imul(seed ^ seed >>> 15, 1 | seed); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) % n; };
    for (let i = 0; i < count; i++) {
      const board = new Array(200).fill(0), well = next(11), holes = next(4); let height = next(12);
      for (let x = 0; x < 10; x++) { height = Math.min(14, Math.max(0, height + next(5) - 2)); if (x !== well) for (let y = 0; y < height; y++) if (next(20) >= holes) board[(19 - y) * 10 + x] = 1; }
      for (let y = 0; y < 20; y++) { let full = true; for (let x = 0; x < 10; x++) full = full && board[y * 10 + x]; if (full) board[y * 10 + next(10)] = 0; }
      const z = (next(8) - 4) / 2, odds = luck.odds({ board, left: 4 + next(97), tetrises: next(8) }, z < 0 ? z : z + 0.5);
      for (const v of odds) { view.setFloat64(0, v, true); for (let b = 0; b < 8; b++) hash = Math.imul(hash ^ view.getUint8(b), 0x01000193) >>> 0; }
    }
    return hash.toString(16).padStart(8, '0');
  }
  if (typeof module !== 'undefined' && module.exports) module.exports = { luckCheck, LUCK_CHECK }; else { root.luckCheck = luckCheck; root.LUCK_CHECK = LUCK_CHECK; }
})(typeof globalThis !== 'undefined' ? globalThis : this);
