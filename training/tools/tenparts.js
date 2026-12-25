// node tools/tenparts.js BOARDS.json: writes app-luck/ten-parts.json, examples for every part of app-luck/PERFECT-TEN.md, and app-luck/ten-examples.json's numbers again
// BOARDS: a list of { board: 20 rows, left, tetrises } from play, some for each part
const fs=require('fs'),D=__dirname+'/../app-luck/',ten=require(D+'ten-luck.js')(fs.readFileSync(D+'ten-value.weights'),fs.readFileSync(D+'ten-pruner-16.weights'));
const all=JSON.parse(fs.readFileSync(process.argv[2])),keep=x=>JSON.parse(JSON.stringify(x)),mirror=b=>b.map(r=>{let m=0;for(let j=0;j<10;j++)if(r>>j&1)m|=512>>j;return m;});
const cells=b=>b.reduce((n,v)=>{for(;v;v&=v-1)n++;return n;},0),m=x=>(cells(x.board)+4*x.left)/40;
const net=all.filter(x=>x.left).map(x=>({board:x.board,n:x.left,z:ten.network(x.board,x.left)}));
const end=all.filter(x=>m(x)===1&&x.left<=8&&x.left);
const one=[0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0].concat(['#######...','#####.....','######..#.','#########.'].map(r=>[...r].reduce((v,c)=>v*2+(c==='#'),0)));
const ending=end.concat([{board:one,left:3,tetrises:9,note:'a Z turns in under the overhang'},{board:mirror(one),left:3,tetrises:9,note:'its mirror image: the S fits, but can\'t be turned in'}]).map(x=>({board:x.board,n:x.left,note:x.note,rule_of_four:ten.hope(x.board),V:ten.chance({...x,tetrises:9})}));
const dealing=[];for(const x of all.filter(x=>x.left>2))for(const level of [0,1,2.5,5,10,12])if(level===5||dealing.length%7===0||x.left<12)dealing.push({board:x.board,left:x.left,tetrises:x.tetrises,level,chances:ten.chances(x),odds:ten.odds(x,level)});
const show=all.map(x=>({board:x.board,left:x.left,tetrises:x.tetrises,chance:ten.chance(x)}));
const landing=all.filter(x=>x.left>1&&x.left<=60).slice(0,12).map((x,i)=>{const b=ten.best(x,i%7);return{board:x.board,left:x.left,tetrises:x.tetrises,piece:i%7,best:b&&b.rows,lines:b&&b.lines};});
// the best player's landing, counting and searching: the positions where it differs from the network's first, then others
const deep=all.filter(x=>x.left>10).flatMap(x=>[0,1,2,3,4,5,6].map(q=>{const a=ten.best(x,q),b=a&&ten.best(x,q,20000,.03);return a&&{board:x.board,left:x.left,tetrises:x.tetrises,piece:q,limit:20000,near:.03,best:b.rows,lines:b.lines,network:a.rows};}).filter(Boolean)),differs=x=>x.best.join()!==x.network.join(),searched=[...deep.filter(differs).slice(0,16),...deep.filter(x=>!differs(x)).filter((x,i)=>i%9===0).slice(0,8)];
// late boards counted exactly, and what a piece's landings keep: three positions to warn about, or not, and boards from play
const at=(t,left,tetrises,piece,note)=>({board:Array(20-t.length).fill(0).concat(t.map(r=>[...r].reduce((v,c)=>v*2+(c==='X'),0))),left,tetrises,piece,note}),four=Array(4).fill('XXXXXXXXX.');
const LIMIT=20000,late=[at(['XXX.......','XXX.......','XXX..X....','XXX.XXX...'],6,9),...all.filter(x=>m(x)>=2&&m(x)<=3&&x.left<=9&&x.left>2)].map(x=>({board:x.board,left:x.left,tetrises:x.tetrises,limit:LIMIT,...ten.look(x,LIMIT)}));
const kept=[at(['XXX..X....','XXXXXX....','XXXXXX....'],96,0,3,'an L on its side at columns 6 to 8 keeps half: a warning'),at(['.....XXX..','....XXXX..','X...XXXX..','XX.XXXXXX.',...four],56,3,0,'an I upright in column 1 keeps about six tenths'),at(['X.........','X.........','XXX.......','XXXXX..XX.',...four],8,8,1,'an O on columns 6 and 7 keeps 0.874: no warning'),...all.filter(x=>x.left>4&&x.left<=20).slice(0,12).map((x,i)=>({...x,piece:i%7}))].map(x=>({board:x.board,left:x.left,tetrises:x.tetrises,piece:x.piece,note:x.note,limit:LIMIT,...ten.rate(x,x.piece,LIMIT)}));
const out={about:'Examples for PERFECT-TEN.md. Boards are 20 rows from the top, the leftmost column in bit 9. Pieces are I O J L S Z T',network:net,ending,odds:dealing,shown:ten.shown,chance:show,best:landing,searched,look:late,rate:kept};
fs.writeFileSync(D+'ten-parts.json','{\n'+Object.entries(out).map(([k,v])=>JSON.stringify(k)+': '+(Array.isArray(v)?'[\n'+v.map(x=>JSON.stringify(x)).join(',\n')+'\n]':JSON.stringify(v))).join(',\n')+'\n}\n');
const old=JSON.parse(fs.readFileSync(D+'ten-examples.json'));fs.writeFileSync(D+'ten-examples.json','[\n'+old.map(x=>{const{late,...y}=x;return JSON.stringify({...y,chances:ten.chances(x),odds:ten.odds(x,x.level),chance:ten.chance(x)});}).join(',\n')+'\n]\n');
console.log(net.length,ending.length,dealing.length,show.length,landing.length,searched.length,deep.length,deep.filter(differs).length);
