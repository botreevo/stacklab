'use strict';
// Every game played here is kept, and practising the same pieces again shows where they went. Nothing about the page is in here: also
// loaded by src/rules-test.js.
const Trail=(()=>{
 const LETTERS='IOJLSZT';
 // A game as it is kept: the pieces as letters, and each move as two.
 const pack=g=>({pieces:g.pieces.map(p=>LETTERS[p]).join(''),moves:g.moves.map(([t,r,c])=>((t*24+r+4)*12+c+2).toString(36).padStart(2,'0')).join('')});
 const unpack=moves=>(moves.match(/../g)||[]).map(s=>{const n=parseInt(s,36),k=Math.floor(n/12);return{turn:Math.floor(k/24),row:k%24-4,col:n%12-2}});
 const types=pieces=>[...pieces].map(c=>LETTERS.indexOf(c));
 // Where in a game this is: how many pieces are down, the one in hand, and which cells are filled. Two games that get to the same board
 // by different ways are at the same place, because all that can follow is the same.
 const place=(n,piece,board)=>n+LETTERS[piece]+board.map(v=>v?1:0).join('');
 // From kept games with the same pieces: for each place, every placement made from there, and the most tricks still made after one.
 function build(games){
  const trail=new Map();
  for(const e of games){if(e.pieces.length<e.placed)continue;let board=new Uint8Array(200),made=0;
   unpack(e.moves).forEach((m,n)=>{const piece=LETTERS.indexOf(e.pieces[n]),at=place(n,piece,board),r=Rules.after(board,piece,m),k=[m.turn,m.row,m.col].join();
    if(!trail.has(at))trail.set(at,new Map());const ways=trail.get(at),more=e.tricks-made;ways.set(k,{...m,more:Math.max(more,ways.has(k)?ways.get(k).more:0)});
    board=r.board;made+=r.full.length===4})}
  return trail}
 const from=(trail,g)=>g.over?[]:[...(trail.get(place(g.placed,g.piece,g.board))||new Map()).values()];
 return{pack,unpack,types,build,from}})();
if(typeof module!=='undefined')module.exports=Trail;
