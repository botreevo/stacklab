'use strict';
// Games set up near their end, for trying the ending without playing up to it.
const Demos=(()=>{
 const board=()=>new Uint8Array(200);
 const at=(seed,b,s,state)=>Object.assign(Rules.start(seed,s),{board:b,over:false},state);
 // ?demo=myth: the last piece of a myth.
 function myth(s){const b=board();for(let i=16;i<20;i++)[...'OOLLJJOOI'].forEach((c,j)=>b[i*10+j]=1+'IOJLSZT'.indexOf(c));return at(1,b,s,{piece:0,dealt:100,placed:99,longs:10,ts:12,tricks:9})}
 // ?demo=finish: four full rows, less a column for the last piece and some others taken out at random, until a board turns up that shows
 // what the rule is about. Under ?finish=3, three pieces left and at least two types that keep a myth possible. Under ?finish=2, four
 // left, and at least two placements for the piece in hand that keep it possible with different numbers of types for the next.
 const choices=(b,p)=>new Set(Rules.placements(b,p).filter(m=>Rules.cellsOf(p,m).every(([i])=>i>=16)).map(m=>Rules.after(b,p,m)).filter(r=>!r.full.length).map(r=>Rules.working(r.board,1,3).length).filter(n=>n)).size;
 function finish(seed,s){
  const random=Rules.mulberry32(seed^0x2c1b3c6d),any=n=>Math.floor(random()*n);
  const shape=()=>{const p=any(7);return[p,Rules.cellsOf(p,{turn:any(Rules.GRIDS[p].length),row:16+any(4)-1,col:any(12)-2})]};
  const four=s.finish===2;
  for(;;){
   const b=board().fill(1,160),well=any(10),out=[];for(let i=16;i<20;i++)b[i*10+well]=0;
   while(out.length<(four?3:2)){const[p,cells]=shape();if(cells.every(([i,j])=>i>=16&&i<20&&j>=0&&j<10&&b[i*10+j])){for(const[i,j]of cells)b[i*10+j]=0;out.push(p)}}
   if(four?choices(b,out[0])<2:Rules.working(b,1,3).length<2)continue;
   // Colours: whole pieces where they fit, and what is left over like the cell beside it.
   const todo=b.slice();b.fill(0);
   for(let n=0;n<600;n++){const[p,cells]=shape();if(cells.every(([i,j])=>i>=16&&i<20&&j>=0&&j<10&&todo[i*10+j]))for(const[i,j]of cells){todo[i*10+j]=0;b[i*10+j]=1+p}}
   for(let k=160;k<200;k++)if(todo[k])b[k]=k%10&&b[k-1]||1+any(7);
   // The Ts so far leave an even number in all: every way of filling the same cells takes an odd number of them, or every way an even one.
   const placed=s.pieces-1-out.length,game=at(seed,b,s,{dealt:placed,placed,longs:14,ts:12+out.filter(p=>p===Rules.T).length%2,tricks:Rules.most(s)-1});
   if(four)Object.assign(game,{piece:out[0],dealt:placed+1,longs:14+(out[0]===Rules.LONG),ts:game.ts+(out[0]===Rules.T),hope:false});else Rules.next(game);return game}}
 return{myth,finish}})();
if(typeof module!=='undefined')module.exports=Demos;
