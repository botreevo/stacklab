'use strict';
// The rules of the game, with nothing about the page: also loaded by src/rules-test.js.
const Rules=(()=>{
 // Every variant is a change to these. The address can override each: ?pieces=50&last=off&guarantees=off&finish=on
 const DEFAULTS={pieces:100,last:true,guarantees:true,finish:false}; // last: the last piece is long. guarantees: enough long pieces for every trick, and an even number of Ts. finish: see below
 const LONG=0,T=6; // pieces are in the order I O J L S Z T
 function settings(query){const q=new URLSearchParams(query),s={...DEFAULTS},n=parseInt(q.get('pieces'),10);if(n>=1&&n<=1000)s.pieces=n;
  for(const k of['last','guarantees','finish'])if(q.has(k))s[k]=!['off','0','false','no'].includes(q.get(k));return s}
 // Four lines are ten pieces.
 const most=s=>Math.floor(s.pieces/10);

 // ---------------------------------------------------------------- dealing
 // The generator the app uses, so a seed is one number.
 function mulberry32(a){return()=>{a=a+0x6D2B79F5|0;let t=Math.imul(a^a>>>15,1|a);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296}}
 // chance(n,k,t): that n pieces dealt at random include at least k long ones and make the Ts even, where t is 1 if they are odd now.
 const table=[];
 function chance(n,k,t){
  for(let i=table.length;i<=n;i++){const row=[];table.push(row);
   for(let j=0;j<=100;j++)for(let p=0;p<2;p++)row.push(i?(table[i-1][Math.max(0,j-1)*2+p]+table[i-1][j*2+1-p]+5*table[i-1][j*2+p])/7:j||p?0:1)}
  return table[n][k*2+t]}
 // Every piece comes from here. The game says what has been dealt so far (pieces, longs, ts) and holds the board. Each piece is
 // as likely as it would be among random games that end up keeping the guarantees, so nothing is patched in late.
 function deal(game,s,random){
  const free=s.pieces-game.dealt-(s.last?1:0),u=random();
  if(s.last&&free===0)return LONG;
  if(s.finish){const types=finishers(game,s);if(types.length)return pickFinisher(types,u)}
  if(!s.guarantees)return Math.floor(u*7);
  const need=Math.max(0,most(s)-(s.last?1:0)-game.longs),odd=game.ts&1,weights=[];
  for(let p=0;p<7;p++)weights.push(chance(free-1,Math.max(0,need-(p===LONG)),p===T?1-odd:odd));
  let at=u*weights.reduce((a,b)=>a+b),pick=-1;
  for(let p=0;p<7;p++)if(weights[p]>0){pick=p;if((at-=weights[p])<0)break}
  return pick}

 // ---------------------------------------------------------------- the board: 200 cells from the top, 0 or 1 + the piece
 const TOP=5; // a stack that reaches above this row ends the game
 const GRIDS=[[0x00F0,0x2222],[0x0660],[0x0E20,0x44C0,0x8E00,0x6440],[0x0E80,0xC440,0x2E00,0x4460],[0x06C0,0x4620],[0x0C60,0x2640],[0x0E40,0x4C40,0x4E00,0x4640]];
 const CELLS=GRIDS.map(turns=>turns.map(g=>{const c=[];for(let k=0;k<16;k++)if(g>>15-k&1)c.push([k>>2,k&3]);return c}));
 const cellsOf=(piece,m)=>CELLS[piece][m.turn].map(([y,x])=>[m.row+y,m.col+x]);
 // Every resting place a piece can get to. It comes in anywhere above the stack, and can then fall a row, slide a column or turn a
 // quarter in place, as often as it likes.
 function placements(board,piece){
  const turns=CELLS[piece].length,fits=(t,r,c)=>CELLS[piece][t].every(([y,x])=>{const i=r+y,j=c+x;return j>=0&&j<10&&i<20&&(i<0||!board[i*10+j])});
  const seen=new Set(),queue=[],visit=(t,r,c)=>{const k=t*1000+(r+4)*20+c+3;if(r>=-4&&!seen.has(k)&&fits(t,r,c)){seen.add(k);queue.push([t,r,c])}},out=[];
  for(let t=0;t<turns;t++)for(let c=-2;c<10;c++)visit(t,-4,c);
  for(let q=0;q<queue.length;q++){const[t,r,c]=queue[q];if(!fits(t,r+1,c))out.push({turn:t,row:r,col:c});
   visit(t,r+1,c);visit(t,r,c-1);visit(t,r,c+1);visit((t+1)%turns,r,c);visit((t+turns-1)%turns,r,c)}
  return out.sort((a,b)=>a.turn-b.turn||a.col-b.col||a.row-b.row)}
 function after(board,piece,m){
  const b=board.slice(),full=[];for(const[i,j]of cellsOf(piece,m))if(i>=0)b[i*10+j]=1+piece;
  for(let i=0;i<20;i++)if(b.subarray(i*10,i*10+10).every(v=>v)){full.push(i);b.copyWithin(10,0,i*10);b.fill(0,0,10)}
  return{board:b,full,topped:b.subarray(0,TOP*10).some(v=>v)}}

 // ---------------------------------------------------------------- the finish (?finish=on)
 // With 3 pieces left, and again with 2, if a myth is still possible then the piece dealt is one that keeps it possible.
 // need is how many tricks are still wanted, left how many pieces are to come. The last of them is long.
 function canFinish(board,need,left){
  if(board.reduce((n,v)=>n+!!v,0)!==need*40-left*4)return false; // every cell has to go, four full rows at a time
  if(left>1)return GRIDS.some((_,p)=>finishes(board,p,need,left));
  const well=board.subarray(160,170).indexOf(0);return need===1&&board.every((v,k)=>!v===(k<160||k%10===well))}
 // Whether this piece has a placement that keeps the myth possible: inside the rows that will be cleared, clearing none or four.
 const keeps=(board,piece,m,need,left)=>{if(cellsOf(piece,m).some(([i])=>i<20-4*need))return false;
  const r=after(board,piece,m);return(!r.full.length||r.full.length===4)&&canFinish(r.board,need-(r.full.length===4),left-1)};
 const finishes=(board,piece,need,left)=>placements(board,piece).some(m=>keeps(board,piece,m,need,left));
 const finishing=(s,left)=>s.finish&&s.last&&s.pieces%10===0&&left<=3;
 function finishers(game,s){const left=s.pieces-game.dealt,need=most(s)-game.tricks;return finishing(s,left)?[0,1,2,3,4,5,6].filter(p=>finishes(game.board,p,need,left)):[]}
 // Which of the types that work to deal, given a random number from 0 to 1. A placeholder: each is as likely as the others.
 // Only the third-last piece has a choice. With 2 left there is never more than one type.
 const pickFinisher=(types,u)=>types[Math.floor(u*types.length)];
 // Whether the piece in hand can still lead to a myth, for the page to say so.
 function hope(g){const s=g.settings,left=s.pieces-g.placed,need=most(s)-g.tricks;return!g.over&&finishing(s,left)&&(left===1?canFinish(g.board,need,1):finishes(g.board,g.piece,need,left))}

 // ---------------------------------------------------------------- a game
 // dealt counts the piece in hand; placed does not.
 function start(seed,s){const g={seed,settings:s,random:mulberry32(seed),board:new Uint8Array(200),piece:-1,dealt:0,placed:0,longs:0,ts:0,tricks:0,moves:[],over:false,topped:false,myth:false,hope:false};next(g);return g}
 function next(g){g.piece=deal(g,g.settings,g.random);g.dealt++;g.longs+=g.piece===LONG;g.ts+=g.piece===T;g.hope=hope(g)}
 function place(g,m){
  const r=after(g.board,g.piece,m);g.board=r.board;g.placed++;g.moves.push([m.turn,m.row,m.col]);g.tricks+=r.full.length===4;g.topped=r.topped;
  g.over=r.topped||g.placed===g.settings.pieces;
  // As many tricks as the pieces could make, with none left over, is an empty board.
  g.myth=g.over&&!r.topped&&g.tricks*10===g.settings.pieces;
  g.hope=false;if(!g.over)next(g);return r}
 return{DEFAULTS,LONG,T,TOP,GRIDS,settings,most,mulberry32,chance,deal,cellsOf,placements,after,canFinish,finishes,keeps,finishers,start,next,place}})();
if(typeof module!=='undefined')module.exports=Rules;
