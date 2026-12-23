// browser/luck.js's chances of each final count on a file of boards from tools/luckpack.py honest: node tools/luckhonest.js BOARDS LEVEL OUT   (11 float32 a board)
// LEVEL is an average, or a file with lists of final counts: a board of game g then goes with the player that list g mod their number describes. VARYING=1 for players who vary
const fs = require('fs'), dir = __dirname + '/../browser', load = f => { const b = fs.readFileSync(f); return b.buffer.slice(b.byteOffset, b.byteOffset + b.length); };
const luck = require(dir + '/luck.js')(load(dir + '/luck.bin')), v = new DataView(load(process.argv[2])), n = v.byteLength / 52, out = new Float32Array(n * 11);
const file = isNaN(process.argv[3]), players = file ? JSON.parse(fs.readFileSync(process.argv[3])).map(l => luck.level(l.map(tetrises => ({ finished: true, tetrises })), { varying: !!process.env.VARYING, half: 1e9 })) : [+process.argv[3]];
for (let i = 0; i < n; i++) {
  const board = []; for (let y = 0; y < 20; y++) { const r = v.getUint16(i * 52 + 2 * y, true); for (let x = 0; x < 10; x++) board.push(r >> 9 - x & 1); }
  out.set(luck.chances({ board, left: v.getUint8(i * 52 + 40), tetrises: v.getUint8(i * 52 + 41) }, players[v.getUint32(i * 52 + 48, true) % players.length]), i * 11);
}
fs.writeFileSync(process.argv[4], Buffer.from(out.buffer));
