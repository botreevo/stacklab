// node tools/tensahead.js WEIGHTS BOARDS.json > OUT.txt: each board's chance as the average over the seven next pieces of the network's chance after the best landing, the game's ending in. For tools/tensearched.py
// COUNT=20000: the exact chance instead where counting it takes no more boards than that, and a second column that says so (1). One Tetris to make with 9 or 10 to come gives the network's own chance and 2, as `chance` does
const fs=require('fs'),ten=require(__dirname+'/../app-luck/ten-luck.js')(fs.readFileSync(process.argv[2]));
const most=+process.env.COUNT||0;
for(const l of fs.readFileSync(process.argv[3],'utf8').trim().split('\n')){
  const at=JSON.parse(l);if(most&&at.left<=9){const v=ten.look(at,most);if(v.exact){console.log(v.chance.toPrecision(6),1);continue;}}
  if(most&&at.left<=10&&at.tetrises===9){console.log(ten.chance(at).toPrecision(6),2);continue;}
  const v=Math.min(1,12.25*ten.chances(at).reduce((a,b)=>a+b)/7).toPrecision(6);console.log(most?v+' 0':v);
}
