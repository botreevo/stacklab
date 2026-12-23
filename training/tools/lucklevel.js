// browser/luck.js's level for each history of games in a file of lines, [name, truth, half, games]: node tools/lucklevel.js FILE > lines of name,truth,half,games,average
const fs = require('fs'), dir = __dirname + '/../browser', b = fs.readFileSync(dir + '/luck.bin'), luck = require(dir + '/luck.js')(b.buffer.slice(b.byteOffset, b.byteOffset + b.length));
for (const line of fs.readFileSync(process.argv[2], 'utf8').trim().split('\n')) {
  const [name, truth, half, games] = JSON.parse(line), list = games.map(g => typeof g === 'number' ? { finished: true, tetrises: g } : { finished: false, left: g[0], tetrises: g[1], board: [...g[2]].map(Number) });
  console.log([name, truth, half, games.length, luck.level(list, { half, varying: !!process.env.VARYING }).average.toFixed(4)].join(';'));
}
