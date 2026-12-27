// The boards an app folder's check.js is held to, made again for new networks or curves (PLAN.md, "Handover from Turbo7").   node tools/tenboards.js DIR FIRST.weights SECOND.weights BEFORE     from training/
// DIR has the new ten-luck.js and curves.json, e.g. app-luck/ten-deep90. BEFORE is the folder it replaces: its boards.json gives the boards, and its `shown` becomes `shown_before`. Writes DIR/boards.json. Then: node DIR/check.js
const fs = require('fs'), [dir, first, second, before] = process.argv.slice(2), ten = require(fs.realpathSync(dir) + '/ten-luck.js')(fs.readFileSync(first), undefined, fs.readFileSync(second)), r = x => +x.toPrecision(6);
const out = JSON.parse(fs.readFileSync(before + '/boards.json')).map(x => {
  const at = { board: x.board, left: x.left, tetrises: x.tetrises, rough: true }, m = ten.mirrored(x.board);
  return { kind: x.kind, board: x.board, left: x.left, tetrises: x.tetrises, raw: r(ten.network(x.board, x.left)), raw_mirrored: r(ten.network(m, x.left)), raw2: r(ten.network2(x.board, x.left)), raw2_mirrored: r(ten.network2(m, x.left)), claim: r(ten.said(x.board, x.left)), shown: r(ten.chance(at)), chances: ten.chances(at).map(r), shown_before: x.shown };
});
fs.writeFileSync(dir + '/boards.json', '[\n' + out.map(x => JSON.stringify(x)).join(',\n') + '\n]\n'); console.log(out.length, 'boards');
