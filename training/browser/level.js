// level.js: a player's level from their best, how many times they reached it, and all the pieces they've played. Plain script, no dependencies.
//   const level = makeLevel(table)          table: level.json
//   level(best, times, pieces) -> null before any piece, else {
//     dropped     the level: the share of the network's features dropped at which this record is the middle one, 0 (full strength) to .6 (a beginner)
//     strong, weak  the range: outside it the record would be among the best or the worst 10%
//     next        the next game's chance of 0, 1, ... 10 Tetrises at that level, for a player who goes for the best, then one more
//     match, beat   from next: at least the best (at least 1), and more
//     likely      the same two, with every share counted by how likely it makes the record: {match, beat} }
// How it works: ../tools/level.py, which this follows step by step.
function makeLevel(table) {
  const K = 10, N = 61, share = i => i / 100, at = table.shares, rows = [];
  const sum = (a, from, to) => { let s = 0; for (let i = from; i < to; i++) s += a[i]; return s; };
  const mix = (t, f) => { let j = 0; while (j < at.length - 2 && t >= at[j + 1]) j++; const w = (t - at[j]) / (at[j + 1] - at[j]); return f(j) * (1 - w) + f(j + 1) * w; };
  for (let i = 0; i < N; i++) {
    const c = [], p = [];
    for (let g = 1; g <= K; g++) { c[g] = Array.from({ length: K + 1 }, (_, n) => mix(share(i), j => table.chances[g - 1][j][n])); const whole = sum(c[g], 0, K + 1); c[g] = c[g].map(x => x / whole); p[g] = mix(share(i), j => table.pieces[g - 1][j]); }
    c[0] = c[1]; p[0] = p[1]; rows.push({ c, p });
  }
  // After G games: the chance of a worse record, and of this very one.
  function ranks(c, G, best, times) {
    let here = new Float64Array(best); here[0] = 1;
    const enter = new Float64Array(G + 1), stay = here.map((_, b) => sum(c[b], 0, b + 1)), hit = Math.max(c[best][best], 1e-300), miss = Math.max(sum(c[best], 0, best), 1e-300), r = hit / (hit + miss), all = Math.log(hit + miss);
    for (let k = 1; k <= G; k++) {
      const next = new Float64Array(best);
      for (let b = 0; b < best; b++) { enter[k] += here[b] * c[b][best]; next[b] += here[b] * stay[b]; for (let d = b + 1; d < best; d++) next[d] += here[b] * c[b][d]; }
      here = next;
    }
    // Of the L games since the best was first made: exactly times - 1 more made it, and at most times - 2, none doing better.
    let below = sum(here, 0, best), same = 0; const M = times - 1;
    let lf = M * Math.log(r), lg = (M - 1) * Math.log(r), cdf = 1; // log of the chance of M at L = M, of M - 1 at L = M - 1, and the chance of at most M - 1
    for (let L = 0; L < G; L++) {
      const e = enter[G - L] * Math.exp(L * all);
      if (L > M) lf += Math.log(L / (L - M) * (1 - r));
      if (L >= M) same += e * Math.exp(lf);
      if (M > 0) {
        if (L >= M) { cdf -= r * Math.exp(lg); lg += Math.log(L / (L - M + 1) * (1 - r)); }
        below += e * Math.max(cdf, 0);
      }
    }
    return [below, same];
  }
  function cross(y, to) {
    let i = 0, top = 0; const up = y.map(v => top = Math.max(top, v)); while (i < N && up[i] < to) i++;
    return i === 0 ? 0 : i === N ? share(N - 1) : share(i - 1) + .01 * (to - up[i - 1]) / (up[i] - up[i - 1]);
  }
  const odds = (c, best) => ({ match: sum(c, Math.max(best, 1), K + 1), beat: sum(c, best + 1, K + 1) });
  return function (best, times, pieces) {
    if (!(pieces > 0)) return null;
    const goal = Math.max(best, 1), y = [], like = [];
    for (const { c, p } of rows) {
      let games = pieces / p[goal];
      if (best === 0) { const s = Math.pow(c[1][0], games); y.push(s); like.push(s); continue; }
      games = Math.max(games, times); const lo = Math.floor(games), w = games - lo, a = ranks(c, lo, best, times), b = w > 0 ? ranks(c, lo + 1, best, times) : a;
      const below = a[0] + (b[0] - a[0]) * w, same = a[1] + (b[1] - a[1]) * w; y.push(below + same / 2); like.push(same);
    }
    const dropped = cross(y, .5), total = sum(like, 0, N), i = Math.min(N - 2, Math.floor(dropped * 100)), w = dropped * 100 - i;
    const next = rows[i].c[goal].map((v, n) => v * (1 - w) + rows[i + 1].c[goal][n] * w), mean = next.map((_, n) => sum(rows.map(({ c }, j) => like[j] * c[goal][n]), 0, N) / total);
    return { dropped, strong: cross(y, .1), weak: best === 0 ? share(N - 1) : cross(y, .9), next, ...odds(next, best), likely: odds(mean, best) };
  };
}
if (typeof module !== 'undefined') module.exports = { makeLevel };
