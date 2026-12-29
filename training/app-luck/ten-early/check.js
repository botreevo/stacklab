// node check.js : ten-luck.js here against boards.json, 21 to 85 to come. The networks are ../ten-mended's
const fs = require('fs'), path = require('path'), net = n => fs.readFileSync(path.join(__dirname, '../ten-mended', n)), ten = require('./ten-luck.js')(net('ten-mended-ending-16.weights'), undefined, net('ten-mended-careless-16.weights')), all = JSON.parse(fs.readFileSync(path.join(__dirname, 'boards.json')));
let off = 0, wrong = 0, close = 0; const see = (a, b) => { off = Math.max(off, Math.abs(a - b) / Math.max(Math.abs(b), 1e-9)); };
for (const x of all) {
  const at = { board: x.board, left: x.left, tetrises: x.tetrises }; see(ten.said(x.board, x.left) * 12.25, x.at_once); see(ten.average(at), x.searched); see(ten.chance(at), x.shown);
  if (x.left < 22 || !x.landings.length) continue; const got = ten.hint(at, 'IOJLSZT'.indexOf(x.piece)), want = x.landings[x.pick]; see(got[0].ahead, want.searched);
  if (got[0].rows.join() !== want.board.join()) { wrong++; if (x.landings.length > 1 && Math.abs(x.landings[0].searched / x.landings[1].searched - 1) < .01) close++; }
}
console.log(all.length, 'boards, off by at most', off.toExponential(1), 'of themselves;', wrong, 'other landings picked,', close, 'of them where the two are within 1%'); if (off > 1e-4 || wrong > close) process.exitCode = 1;
