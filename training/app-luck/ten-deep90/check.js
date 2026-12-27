// node check.js : ten-luck.js here against boards.json, and how far a board and its mirror image are apart. They're the same but near the end, where a slide or turn under a roof can work on one side only.
// rough: true, for the app's page counts from 8 to come and ten-luck.js from 9
const fs = require('fs'), read = name => fs.readFileSync(__dirname + '/' + name), ten = require('./ten-luck.js')(read('../ten-ending-4/ten-value-16.weights'), undefined, read('ten-careless-1-16.weights')), all = JSON.parse(read('boards.json')); let off = 0, both = 0;
const see = (a, b) => { off = Math.max(off, Math.abs(a - b) / Math.max(Math.abs(b), 1e-9)); };
for (const x of all) {
  const at = { board: x.board, left: x.left, tetrises: x.tetrises, rough: true }, m = { ...at, board: ten.mirrored(x.board) };
  see(ten.network(x.board, x.left), x.raw); see(ten.network(m.board, x.left), x.raw_mirrored); see(ten.network2(x.board, x.left), x.raw2); see(ten.network2(m.board, x.left), x.raw2_mirrored); see(ten.said(x.board, x.left), x.claim); see(ten.chance(at), x.shown); ten.chances(at).forEach((v, q) => see(v, x.chances[q]));
  const a = ten.chance(at), b = ten.chance(m); both = Math.max(both, Math.abs(a - b) / Math.max(a, 1e-9));
}
console.log(all.length, 'boards, off by at most', off.toExponential(1), 'of themselves; a board and its mirror image by', both.toExponential(1)); if (off > 1e-4 || both > 0.3) process.exitCode = 1;
