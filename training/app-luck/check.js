// node check.js zen.bin : luck.js against examples.json. zen.bin is what src/zenweights.wac decodes to, the same bytes as ../models/38.bin
const fs = require('fs'), luck = require('./luck.js')(fs.readFileSync(process.argv[2] || __dirname + '/../models/38.bin'));
let worst = 0, far = 0; const all = JSON.parse(fs.readFileSync(__dirname + '/examples.json', 'utf8'));
for (const x of all) { luck.odds(x.rows, x.linesLeft, x.level).forEach((p, i) => { worst = Math.max(worst, Math.abs(p - x.odds[i])); }); luck.worths(x.rows).forEach((v, i) => { far = Math.max(far, Math.abs(v - x.worths[i])); }); }
console.log(`${all.length} boards: odds off by at most ${worst}, worths by ${far} points`); process.exitCode = worst > 1e-6 ? 1 : 0;
