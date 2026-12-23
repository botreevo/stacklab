'use strict';
// The rules of the game, with nothing about the page: also loaded by src/rules-test.js.
const Rules=(()=>{
 // Every variant is a change to these. The address can override each: ?pieces=50&last=off&longs=on&evens=on&finish=off
 // last: the last piece is long. longs: enough long pieces for every trick. evens: an even number of Ts. finish: see below.
 // luck: from -2 to 2 in halves, how far the odds lean by what the board could use, until the last three pieces. 0 leaves them alone.
 // ?guarantees= sets both longs and evens.
 const DEFAULTS={pieces:100,last:true,longs:false,evens:false,finish:2,luck:0};
 // The first deal: an address that says anything about longs, evens or the finish is a change to this one, so links from then still mean
 // the same. ?finish=off is the whole of it.
 const FIRST={longs:true,evens:true,finish:0};
 const LONG=0,T=6; // pieces are in the order I O J L S Z T
 function settings(query){const q=new URLSearchParams(query),s={...DEFAULTS},n=parseInt(q.get('pieces'),10);if(n>=1&&n<=1000)s.pieces=n;
  s.luck=Math.max(-2,Math.min(2,Math.round((parseFloat(q.get('luck'))||0)*2)/2))||0;
  if(['finish','guarantees','longs','evens'].some(k=>q.has(k)))Object.assign(s,FIRST);
  const on=k=>!['off','0','false','no'].includes(q.get(k));if(q.has('guarantees'))s.longs=s.evens=on('guarantees');
  for(const k of['last','longs','evens'])if(q.has(k))s[k]=on(k);if(q.has('finish'))s.finish=q.get('finish')==='3'?3:on('finish')?2:0;
  if(s.finish===2&&!q.has('guarantees'))for(const k of['longs','evens'])if(!q.has(k))s[k]=false; // with either on it would change perfect play
  return s}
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
 // game.odds is left as the odds the piece was dealt at.
 let lean=null; // what gives the odds with luck: see luck.js
 const evenly=types=>[0,1,2,3,4,5,6].map(p=>types.includes(p)?1/types.length:0);
 const stateOf=(board,s,dealt,tricks)=>({board,left:s.pieces-dealt,tricks,pieces:s.pieces});
 const lucky=(s,dealt)=>s.luck!==0&&s.pieces-dealt>3;
 function deal(game,s,random){
  const free=s.pieces-game.dealt-(s.last?1:0),u=random();
  if(s.last&&free===0){game.odds=evenly([LONG]);return LONG}
  if(s.finish){const types=finishers(game,s);if(types.length){game.odds=evenly(types);return pickFinisher(types,u)}}
  const need=s.longs?Math.max(0,most(s)-(s.last?1:0)-game.longs):0,order=ranks(game,s);
  if(order!==IN_ORDER&&!s.evens&&need<2){const works=working(game.board,most(s)-game.tricks,3),n=works.length;game.odds=IN_ORDER.map(p=>!n?1/7:works.includes(p)?1/ROOM:(1-n/ROOM)/(7-n));return order[Math.floor(u*ROOM)]}
  // The ordinary odds of each type. The type dealt is where their running total passes u, and only the order they are added up in can vary.
  const odd=game.ts&1,weights=[];
  for(let p=0;p<7;p++){const k=Math.max(0,need-(p===LONG)),t=p===T?1-odd:odd;weights.push(!s.longs&&!s.evens?1:chance(free-1,k,t)+(s.evens?0:chance(free-1,k,1-t)))}
  if(lucky(s,game.dealt)){const odds=lean(stateOf(game.board,s,game.dealt,game.tricks),s.luck);for(let p=0;p<7;p++)weights[p]*=odds[p]}
  const sum=weights.reduce((a,b)=>a+b);game.odds=weights.map(w=>w/sum);
  let at=u*sum,pick=-1;
  for(const p of order)if(weights[p]>0){pick=p;if((at-=weights[p])<0)break}
  return pick}

 // ---------------------------------------------------------------- the board: 200 cells from the top, 0 or 1 + the piece
 const TOP=5; // a stack that reaches above this row ends the game
 const GRIDS=[[0x00F0,0x2222],[0x0660],[0x0E20,0x44C0,0x8E00,0x6440],[0x0E80,0xC440,0x2E00,0x4460],[0x06C0,0x4620],[0x0C60,0x2640],[0x0E40,0x4C40,0x4E00,0x4640]];
 const CELLS=GRIDS.map(turns=>turns.map(g=>{const c=[];for(let k=0;k<16;k++)if(g>>15-k&1)c.push([k>>2,k&3]);return c}));
 const cellsOf=(piece,m)=>CELLS[piece][m.turn].map(([y,x])=>[m.row+y,m.col+x]);
 // Which piece four cells are, if any, wherever they lie. The cells are in reading order.
 const shape=cells=>{const y=cells[0][0],x=cells[0][1];return cells.map(([i,j])=>(i-y)*10+j-x).join()},SHAPES=new Map(CELLS.flatMap((turns,p)=>turns.map(c=>[shape(c),p])));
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
  let was=-1;for(const[i]of cellsOf(piece,m)){if(i<0||i===was)continue;was=i;let j=0;while(j<10&&b[i*10+j])j++;if(j===10){full.push(i);b.copyWithin(10,0,i*10);b.fill(0,0,10)}} // only rows the piece is in, from the top
  return{board:b,full,topped:b.findIndex(v=>v)>=0&&b.findIndex(v=>v)<TOP*10}}

 // ---------------------------------------------------------------- the finish
 // If a myth is still possible when there are this many pieces left to deal, or fewer, the piece dealt is one that keeps it possible.
 // finish 2, which is the usual game, has one rule for the whole ending: types that can't lead to a myth are taken out, as many as every board can spare, and the
 // rest are equally likely. With 1 or 2 left no board has more than one type that works, so six go. With 3 left the most is four, so three
 // go, and it pays to leave room for more than one. With more left some boards take all seven. ?finish=3 deals the third-last outright.
 // need is how many tricks are still wanted, left how many pieces are to come. The last of them is long.
 function canFinish(board,need,left){
  if(board.reduce((n,v)=>n+!!v,0)!==need*40-left*4)return false; // every cell has to go, four full rows at a time
  if(need===1&&![0,1,2,3,4,5,6,7,8,9].some(j=>!(board[160+j]||board[170+j]||board[180+j]||board[190+j])))return false; // nowhere for the last piece
  if(need===1&&left===2){ // quicker than trying every piece: the gaps have to be a column and the shape of one piece
   const gaps=[];for(let k=160;k<200;k++)if(!board[k])gaps.push(k);if(gaps.length!==8)return false;
   for(let j=0;j<10;j++){const rest=gaps.filter(k=>k%10!==j),p=rest.length===4?SHAPES.get(shape(rest.map(k=>[Math.floor(k/10),k%10]))):undefined;if(p!==undefined&&finishes(board,p,need,left))return true}
   return false}
  if(left>1)return GRIDS.some((_,p)=>finishes(board,p,need,left));
  const well=board.subarray(160,170).indexOf(0);return need===1&&board.every((v,k)=>!v===(k<160||k%10===well))}
 // Whether this piece has a placement that keeps the myth possible: inside the rows that will be cleared, clearing none or four.
 const keeps=(board,piece,m,need,left)=>{if(cellsOf(piece,m).some(([i])=>i<20-4*need))return false;
  const r=after(board,piece,m);return(!r.full.length||r.full.length===4)&&canFinish(r.board,need-(r.full.length===4),left-1)};
 const finishes=(board,piece,need,left)=>placements(board,piece).some(m=>keeps(board,piece,m,need,left));
 // The types that keep it possible.
 const working=(board,need,left)=>[0,1,2,3,4,5,6].filter(p=>finishes(board,p,need,left));
 const finishing=(s,left,from)=>s.finish>0&&s.last&&s.pieces%10===0&&left<=from;
 function finishers(game,s){const left=s.pieces-game.dealt,need=most(s)-game.tricks;return finishing(s,left,s.finish)?working(game.board,need,left):[]}
 // Which of the types that work to deal, given a random number from 0 to 1. A placeholder: each is as likely as the others.
 // Only the third-last piece has a choice, so this matters only for ?finish=3. With 2 left there is never more than one type.
 const pickFinisher=(types,u)=>types[Math.floor(u*types.length)];
 // The order deal takes the types in. For the third-last piece under ?finish=2, those that keep a myth possible come first, and ties are in
 // an order shuffled at the start of the game. Only the first ROOM are left in, so with 1 to 4 types that work the chance of one is 25 to
 // 100%, and with none every type is as likely as ever. The draw is settled by the seed too, so better play never has worse luck.
 // It leaves perfect play exactly as it was, meaning the placements with the best chance of a myth when every type is equally likely: from
 // every board where a myth is possible that chance is 12.25 times what it was, so none gains on another. src/tree.cpp checks this, and
 // that it isn't so with longs or evens on. Those are for comparing. With evens on, or two long pieces owed, nothing is taken out here.
 const IN_ORDER=[0,1,2,3,4,5,6],ROOM=4;
 function ranks(game,s){const left=s.pieces-game.dealt;if(left!==3||s.finish!==2||!finishing(s,left,3))return IN_ORDER;
  const works=working(game.board,most(s)-game.tricks,left),worth=p=>+works.includes(p);return game.order.slice().sort((a,b)=>worth(b)-worth(a))}
 // Shuffled from numbers of its own, so the pieces before are the same with or without it.
 function shuffled(seed){const random=mulberry32(seed^0x5bd1e995),o=IN_ORDER.slice();for(let i=6;i>0;i--){const j=Math.floor(random()*(i+1));[o[i],o[j]]=[o[j],o[i]]}return o}
 // Whether the piece in hand can still lead to a myth, for the page to say so.
 function hope(g){const s=g.settings,left=s.pieces-g.placed,need=most(s)-g.tricks;return!g.over&&finishing(s,left,3)&&(left===1?canFinish(g.board,need,1):finishes(g.board,g.piece,need,left))}

 // ---------------------------------------------------------------- a game
 // dealt counts the piece in hand; placed does not.
 // script: pieces to deal again as they were, by number, for as long as luck has a say in them: with luck they depend on the board, so the
 // same ones can't come from the seed alone once a game goes differently. After the script, and for the last three, the deal goes on as ever.
 function start(seed,s,script){const g={seed,settings:s,script,random:mulberry32(seed),order:shuffled(seed),board:new Uint8Array(200),piece:-1,dealt:0,placed:0,longs:0,ts:0,tricks:0,pieces:[],moves:[],over:false,topped:false,myth:false,hope:false};next(g);return g}
 function next(g,known){if(known===undefined&&g.script&&g.dealt<g.script.length&&lucky(g.settings,g.dealt))known=g.script[g.dealt];if(known===undefined)g.piece=deal(g,g.settings,g.random);else{g.random();g.piece=known;g.odds=null}g.dealt++;g.pieces.push(g.piece);g.longs+=g.piece===LONG;g.ts+=g.piece===T;g.hope=hope(g)}
 // known: the piece that comes next, when a kept game is gone through again, which saves working out its odds.
 function place(g,m,known){
  const r=after(g.board,g.piece,m);g.board=r.board;g.placed++;g.moves.push([m.turn,m.row,m.col]);g.tricks+=r.full.length===4;g.topped=r.topped;
  g.over=r.topped||g.placed===g.settings.pieces;
  // As many tricks as the pieces could make, with none left over, is an empty board.
  g.myth=g.over&&!r.topped&&g.tricks*10===g.settings.pieces;
  g.hope=false;if(!g.over)next(g,known);return r}
 return{DEFAULTS,LONG,T,TOP,GRIDS,settings,most,mulberry32,chance,deal,cellsOf,placements,after,canFinish,finishes,keeps,working,finishers,shuffled,ROOM,start,next,place,lucky,stateOf,useLuck:f=>{lean=f}}})();
if(typeof module!=='undefined')module.exports=Rules;
