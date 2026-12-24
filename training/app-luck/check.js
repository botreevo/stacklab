// node check.js zen.bin : luck.js against the three files of examples, and the odds of the shared draw by counting. zen.bin is what src/zenweights.wac decodes to, the same bytes as ../models/38.bin
const fs = require('fs'), luck = require('./luck.js')(fs.readFileSync(process.argv[2] || __dirname + '/../models/38.bin')), read = f => JSON.parse(fs.readFileSync(__dirname + '/' + f, 'utf8'));
let worst = 0, far = 0, bad = 0; const all = read('examples.json'), room = read('room-examples.json');
const compare = (p, q) => p.forEach((x, i) => { worst = Math.max(worst, Math.abs(x - q[i])); });
for (const x of all) { compare(luck.odds(x.rows, x.linesLeft, x.level), x.odds); luck.worths(x.rows).forEach((v, i) => { far = Math.max(far, Math.abs(v - x.worths[i])); }); }
for (const x of room) for (const p of x.players) { if (p.rows) compare(luck.odds(p.rows, 130, p.level), p.odds); bad += luck.shared(x.today, p.odds, x.seed, x.turn) !== p.piece; }
const past = read('far-examples.json');
for (const x of past.boards) compare(luck.odds(x.rows, 130, x.level), x.odds);
for (const x of past.races) { bad += luck.race(x.words, x.odds) !== x.piece; for (let i = 0; i < 7; i++) bad += luck.fair(x.words, x.odds, i) !== x.fair.includes(i); }
console.log(`${past.boards.length} boards past 2 and ${past.races.length} races from sent numbers`);
console.log(`${all.length} boards and ${room.length} turns in rooms: odds off by at most ${worst}, worths by ${far} points, ${bad} pieces wrong`);
// today's pieces for many seeds, and what the shared draw makes of them at fixed odds: by itself, after each piece, and against a second player
const mulberry = a => () => { a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
const even = Array(7).fill(1 / 7), A = [.4, .25, .15, .1, .06, .03, .01], B = [.02, .05, .1, .13, .2, .2, .3], one = Array(7).fill(0), pair = Array(49).fill(0); let n = 0, moved = 0, same = 0;
for (let seed = 1; seed <= 4000; seed++) { const u = mulberry(seed * 77777 | 0); let last = -1;
  for (let turn = 0; turn < 200; turn++) { const today = Math.floor(u() * 7), a = luck.shared(today, A, seed * 77777 | 0, turn), b = luck.shared(today, B, seed * 77777 | 0, turn);
    moved += luck.shared(today, even, seed * 77777 | 0, turn) !== today; one[a]++; if (last >= 0) pair[last * 7 + a]++; last = a; same += a === b; n++; } }
const chi = (seen, p, total) => seen.reduce((s, x, i) => s + (x - p[i] * total) ** 2 / (p[i] * total), 0), pairs = pair.reduce((a, b) => a + b), expect = A.reduce((s, _, i) => s + 1 / A.reduce((t, _, j) => t + Math.max(A[j] / A[i], B[j] / B[i]), 0), 0);
const c1 = chi(one, A, n), c2 = chi(pair, A.flatMap(x => A.map(y => x * y)), pairs), off = (same / n - expect) / Math.sqrt(expect * (1 - expect) / n);
console.log(`${n} draws: ${moved} differ from today's at even odds; odds chi-square ${c1.toFixed(1)} on 6 (22.5 is 1 in 1,000), with the piece before ${c2.toFixed(1)} on 48 (84.0); same piece ${(100 * same / n).toFixed(2)}%, ${(100 * expect).toFixed(2)}% by the formula (${off.toFixed(1)} errors)`);
process.exitCode = worst > 1e-6 || bad || moved || c1 > 22.5 || c2 > 84 || Math.abs(off) > 3.3 ? 1 : 0;
