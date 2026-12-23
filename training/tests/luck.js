// browser/luck.js against the C, on the boards of a file from tools/luckpack.py compare, or against its worked examples: node tests/luck.js [FILE]
const fs = require('fs'), path = require('path'), dir = path.join(__dirname, '../browser'), bytes = fs.readFileSync(path.join(dir, 'luck.bin'));
let t = process.hrtime.bigint(); const ms = () => { const n = process.hrtime.bigint(), d = Number(n - t) / 1e6; t = n; return d; };
const luck = require(path.join(dir, 'luck.js'))(bytes.buffer.slice(bytes.byteOffset, bytes.byteOffset + bytes.length)), setUp = ms();
const all = JSON.parse(fs.readFileSync(process.argv[2] || path.join(dir, 'examples.json'))), far = (a, b) => Math.max(...a.map((v, i) => Math.abs(v - b[i])));
let after = [], now = [], odds = [], sums = 0, worst; const cells = e => typeof e.board === 'string' ? [...e.board].map(Number) : e.board;
for (const e of all) {
  const s = { board: cells(e), left: e.left, tetrises: e.tetrises }, o = luck.odds(s, e.z);
  if (e.after) after.push(far(luck.after(s, 4.5).flat(), e.after.flat())); if (e.now) now.push(far(luck.now(s, 4.5), e.now));
  odds.push(far(o, e.odds)); sums = Math.max(sums, Math.abs(o.reduce((a, b) => a + b) - 1));
}
const top = a => a.length ? Math.max(...a).toExponential(1) : '-';
ms(); const N = 500, slow = []; for (let i = 0; i < N; i++) { const e = all[i % all.length], s = { board: cells(e), left: Math.max(4, e.left), tetrises: e.tetrises }; ms(); luck.odds(s, 1); slow.push(ms()); } slow.sort((a, b) => a - b);
console.log(`${all.length} boards. Largest difference in the chances now ${top(now)}, after a piece ${top(after)} (over .0001 on ${after.filter(v => v > 1e-4).length}), in the odds ${top(odds)}; odds add up to 1 within ${sums.toExponential(1)}\nset up in ${setUp.toFixed(0)} ms, then a call takes ${slow[N / 2].toFixed(1)} ms, at most ${slow[N - 1].toFixed(1)}`);
const { luckCheck, LUCK_CHECK } = require(path.join(dir, 'check.js')), kept = {}; // the odds must not lean on anything a browser may round its own way
for (const k of Object.getOwnPropertyNames(Math)) if (typeof Math[k] === 'function' && !['floor', 'min', 'max', 'imul'].includes(k)) { kept[k] = Math[k]; Math[k] = () => { throw new Error('Math.' + k + ' used for the odds'); }; }
const sum = luckCheck(luck, 300); luck.chances({ board: new Array(200).fill(0), left: 50, tetrises: 1 }, 4, 0); Object.assign(Math, kept); console.log('checksum of 300 boards', sum);
if (sum !== LUCK_CHECK[300]) process.exit(1);
const done = t => t.map((tetrises, seed) => ({ finished: true, tetrises, seed })), averages = [[], done([0, 0, 0]), done([4, 4, 4]), done([7, 7, 7])].map(g => luck.level(g).average), same = luck.level([...done([4, 4, 4]), { finished: true, tetrises: 0, seed: 1 }, { finished: true, tetrises: 0, practice: true }, { finished: true, tetrises: 9, luck: 1 }]).average;
console.log('levels from no games, three of 0, of 4 and of 7:', averages.map(v => v.toFixed(2)).join(' '));
for (const { id } of luck.kinds) { // strength from three numbers: sensible for someone new, higher for a better best, and for the same best in fewer pieces or more often
  const a = (best, times, pieces) => luck.player({ kind: id, best, times, pieces }).average, start = { board: new Array(200).fill(0), left: 100, tetrises: 0 }, sum = luck.chances(start, luck.player({ kind: id, best: 7, times: 3, pieces: 5000 })).reduce((x, y) => x + y, 0);
  console.log(`strength (${id}): nothing played ${a(0, 0, 0).toFixed(2)}, none in 500 pieces ${a(0, 0, 500).toFixed(2)}, 4x1 in 500 ${a(4, 1, 500).toFixed(2)}, 7x3 in 5,000 ${a(7, 3, 5000).toFixed(2)}, ${luck.player({ kind: id, best: 7, times: 3, pieces: 5000 }).strengthText}`);
  if (Math.abs(a(0, 0, 0) - 3.5) > 1e-9 || a(0, 0, 500) > 1 || !(a(4, 1, 500) < a(6, 1, 500)) || !(a(7, 3, 5000) > a(7, 1, 5000)) || !(a(7, 3, 5000) > a(7, 3, 50000)) || Math.abs(sum - 1) > 1e-9) process.exit(1);
}
const empty = { board: new Array(200).fill(0), left: 100, tetrises: 0 }, late = luck.restart({ ...empty, left: 30 }, 4, 5), early = luck.restart(empty, 4, 5), made = luck.restart({ ...empty, left: 30, tetrises: 5 }, 4, 5);
if (early.restart || !late.restart || late.chance !== 0 || made.restart || made.chance !== 1 || !(early.chance > .3 && early.chance < .6)) { console.log(early, late, made); process.exit(1); }
if (Math.abs(averages[0] - 3.5) > 1e-9 || !(averages[1] < averages[2] && averages[2] < averages[3]) || same !== averages[2]) process.exit(1);
if (Math.max(...odds, ...now, ...after) > 1e-4 || sums > 1e-12) process.exit(1);
