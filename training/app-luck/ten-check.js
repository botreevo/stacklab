// node ten-check.js : ten-luck.js against ten-examples.json, without the small network and with it
const fs = require('fs'), read = name => fs.readFileSync(__dirname + '/' + name), make = require('./ten-luck.js'), all = JSON.parse(read('ten-examples.json'));
for (const [name, ten, of] of [['without ten-late.weights', make(read('ten-value.weights')), x => x], ['with it', make(read('ten-value.weights'), read('ten-late.weights')), x => x.late]]) {
  let odds = 0, shown = 0; for (const x of all) { ten.odds(x, x.level).forEach((v, i) => { odds = Math.max(odds, Math.abs(v - of(x).odds[i])); }); shown = Math.max(shown, Math.abs(ten.chance(x) - of(x).chance)); }
  console.log(`${all.length} boards ${name}: odds off by at most ${odds}, the chance to show by ${shown}`); if (odds > 1e-5 || shown > 1e-6) process.exitCode = 1;
}
