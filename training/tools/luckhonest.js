// browser/luck.js's chances of each final count on a file of boards from tools/luckpack.py honest: node tools/luckhonest.js BOARDS LEVEL OUT   (11 float32 a board)
const fs = require('fs'), dir = __dirname + '/../browser', load = f => { const b = fs.readFileSync(f); return b.buffer.slice(b.byteOffset, b.byteOffset + b.length); };
const luck = require(dir + '/luck.js')(load(dir + '/luck.bin')), v = new DataView(load(process.argv[2])), n = v.byteLength / 52, out = new Float32Array(n * 11);
for (let i = 0; i < n; i++) {
  const board = []; for (let y = 0; y < 20; y++) { const r = v.getUint16(i * 52 + 2 * y, true); for (let x = 0; x < 10; x++) board.push(r >> 9 - x & 1); }
  out.set(luck.chances({ board, left: v.getUint8(i * 52 + 40), tetrises: v.getUint8(i * 52 + 41) }, +process.argv[3]), i * 11);
}
fs.writeFileSync(process.argv[4], Buffer.from(out.buffer));
