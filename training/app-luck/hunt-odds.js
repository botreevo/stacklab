// The first version of the new luck rule for hunts, for +1 to +5: odds in proportion to 1 + K x (the chance of a perfect ten after the piece's best landing).
// ten: from makeTenLuck. at: { board, left, tetrises }, left counting the piece about to be dealt. Gives the odds of the seven pieces in the file's order (I first), and even odds once ten is gone.
const K = [0, 6.3, 16.5, 31, 50, 74]; // by level. See README.md for where each comes from
function huntOdds(ten, at, level, k = K[level]) {
  if (k === undefined) throw new RangeError('this rule is for levels 0 to 5');
  const c = ten.chances(at), works = c.filter(v => v > 0).length, one = q => c.map((_, i) => +(i === q));
  if (!works) return c.map(() => 1 / 7);
  if (at.left === 1) return one(0); // the last piece is always the I
  if (at.left === 2) return c.map(v => v > 0 ? 1 / works : 0); // and the one before keeps the ten
  // Third from last: three types that end the ten are taken out, whichever they are, and the ten is sure if one of the others comes. So a type that works counts 1 + K and one that doesn't 1. The odds of those that don't are shared between all of them, as which three go doesn't matter
  if (at.left === 3) { const all = works * (1 + k) + 4 - works; return c.map(v => v > 0 ? (1 + k) / all : (4 - works) / (7 - works) / all); }
  const w = c.map(v => 1 + k * Math.min(1, 12.25 * v)), sum = w.reduce((a, b) => a + b, 0); // 12.25: chances leaves out the help of the game's last three pieces
  return w.map(v => v / sum);
}
if (typeof module !== 'undefined') module.exports = { huntOdds, K };
