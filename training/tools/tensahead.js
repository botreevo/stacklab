// node tools/tensahead.js WEIGHTS BOARDS.json > OUT.txt: each board's chance as the average over the seven next pieces of the network's chance after the best landing, the game's ending in. For tools/tensearched.py
const fs=require('fs'),ten=require(__dirname+'/../app-luck/ten-luck.js')(fs.readFileSync(process.argv[2]));
for(const l of fs.readFileSync(process.argv[3],'utf8').trim().split('\n'))console.log(Math.min(1,12.25*ten.chances(JSON.parse(l)).reduce((a,b)=>a+b)/7).toPrecision(6));
