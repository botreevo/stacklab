// node ten-check.js : ten-luck.js against ten-examples.json
const fs = require('fs'), ten = require('./ten-luck.js')(fs.readFileSync(__dirname + '/ten-value.weights')), all = JSON.parse(fs.readFileSync(__dirname + '/ten-examples.json', 'utf8'));
let worst = 0, shown = 0; for (const x of all) ten.odds(x, x.level).forEach((v, i) => { worst = Math.max(worst, Math.abs(v - x.odds[i])); });
for (const x of all) shown = Math.max(shown, Math.abs(ten.chance(x) - x.chance));
console.log(`${all.length} boards: odds off by at most ${worst}, the chance to show by ${shown}`); process.exitCode = worst > 1e-5 || shown > 1e-6 ? 1 : 0;
