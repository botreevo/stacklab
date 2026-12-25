// node ten-check.js : ten-luck.js against ten-examples.json and ten-parts.json, with both files of weights
const fs = require('fs'), read = name => fs.readFileSync(__dirname + '/' + name), make = require('./ten-luck.js'), all = JSON.parse(read('ten-examples.json')), p = JSON.parse(read('ten-parts.json'));
const gap = (a, b) => Math.max(...[].concat(a).map((v, i) => Math.abs(v - [].concat(b)[i])));
for (const [file, most] of [['ten-value.weights', 1e-5], ['ten-value-16.weights', 2e-3]]) {
  const ten = make(read(file), read('ten-pruner-16.weights')), off = { odds: 0, chance: 0, z: 0, ending: 0, rule: 0, best: 0, searched: 0, lost: 0, look: 0, rate: 0, exact: 0 }, see = (k, v) => { off[k] = Math.max(off[k], v); };
  for (const x of all.concat(p.odds)) see('odds', gap(ten.odds(x, x.level), x.odds));
  for (const x of all.concat(p.chance)) see('chance', gap(ten.chance(x), x.chance));
  for (const x of p.network) see('z', gap(ten.network(x.board, x.n), x.z));
  for (const x of p.ending) { see('ending', gap(ten.chance({ board: x.board, left: x.n, tetrises: 9 }), x.V)); see('rule', +(ten.hope(x.board) !== x.rule_of_four)); }
  for (const x of p.best) { const b = ten.best(x, x.piece); see('best', +((b && b.rows.join()) !== (x.best && x.best.join()))); }
  for (const x of p.searched) { const b = ten.best(x, x.piece, x.limit, x.near), c = ten.play(x, x.piece, x.limit, x.near); see('searched', +(b.rows.join() !== x.best.join() || c.rows.join() !== x.best.join())); if (c.rows.join() === x.best.join()) see('chance', Math.abs(c.chance - x.chance)); }
  // With a time limit a pick depends on the machine, but it never loses a ten that another landing keeps
  for (const x of p.searched) if (x.left <= 10) { const c = ten.play(x, x.piece, x.limit, x.near, 30); see('lost', +!(c && ten.chance({ board: c.rows, left: x.left - 1, tetrises: x.tetrises + (c.lines === 4) }) > 0)); }
  for (const x of p.look) { const v = ten.look(x, x.limit); see(v.exact ? 'exact' : 'look', Math.abs(v.chance - x.chance)); see('exact', +(v.exact !== x.exact)); }
  for (const x of p.rate) { const v = ten.rate(x, x.piece, x.limit), by = new Map(v.landings.map(a => [a.rows.join(), a.chance])); see('exact', +(v.exact !== x.exact || v.landings.length !== x.landings.length)); for (const a of x.landings) see(v.exact ? 'exact' : 'rate', Math.abs(by.get(a.rows.join()) - a.chance)); }
  console.log(file, 'off by at most', JSON.stringify(off)); if (off.odds > most || off.chance > most || off.look > most || off.rate > most || off.exact > 1e-7 || off.ending > 1e-7 || off.rule || file === 'ten-value.weights' && (off.best || off.searched || off.lost || off.z > 1e-5)) process.exitCode = 1;
}
