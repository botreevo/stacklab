// node tools/tenavg.js WEIGHTS BOARDS.json > OUT.txt     for tools/tenlive.py, the live % of an app that always counts from 8 pieces to come: the average over the seven next pieces of the network's own word after the best landing, x 12.25, and a second column:
// 1 with 8 or fewer to come, which are counted (the first column is 0 then), 2 with one Tetris to make and 9 or 10 to come, where the network's own word for the board is shown, else 0
const fs=require('fs'),ten=require(__dirname+'/../app-luck/ten-luck.js')(fs.readFileSync(process.argv[2]));
for(const l of fs.readFileSync(process.argv[3],'utf8').trim().split('\n')){const at={...JSON.parse(l),rough:true};if(at.left<=8){console.log(0,1);continue;}
  console.log(Math.min(1,12.25*ten.chances(at).reduce((a,b)=>a+b)/7).toPrecision(6),at.left<=10&&at.tetrises===9?2:0);}
