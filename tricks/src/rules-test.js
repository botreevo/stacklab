// Checks the dealing and the moves. usage: node rules-test.js [deal|moves|myth|drag] [games]. With no part named, all of them.
const R=require('../rules.js'),Aim=require('../aim.js'),assert=require('assert'),part=process.argv[2]||'',games=+process.argv[3]||200000,parts={};
const S=R.settings('');assert(Math.abs(R.chance(99,9,0)-.4774)<5e-5,'chance '+R.chance(99,9,0));
const sequence=(seed,s)=>{const r=R.mulberry32(seed),g={dealt:0,longs:0,ts:0},out=[];while(g.dealt<s.pieces){const p=R.deal(g,s,r);g.dealt++;g.longs+=p===0;g.ts+=p===6;out.push(p)}return out};
const count=(a,p)=>a.reduce((n,x)=>n+(x===p),0);
function sample(deals){const longs={},ts={},where=Array.from({length:10},()=>Array(7).fill(0));let n=0,sum=0,sumT=0;for(const a of deals){n++;const l=count(a,0),t=count(a,6);longs[l]=(longs[l]||0)+1;ts[t]=(ts[t]||0)+1;sum+=l;sumT+=t;a.forEach((p,i)=>i<a.length-1&&where[Math.floor(i/10)][p]++)}return{n,longs,mean:sum/n,meanT:sumT/n,ts,where}}
function*dealt(n,s){for(let i=0;i<n;i++)yield sequence(i,s)}
// Whole random games thrown away unless they keep the guarantees: what the dealing must match.
function*rejected(n){const r=Math.random;while(n){const a=Array.from({length:99},()=>Math.floor(r()*7));a.push(0);if(count(a,0)>=10&&count(a,6)%2===0){n--;yield a}}}
parts.deal=()=>{
for(const s of['','pieces=50','pieces=10','pieces=37','last=off','pieces=1','pieces=10&last=off']){const v=R.settings(s);for(const a of dealt(s?20000:games,v)){assert(count(a,0)>=R.most(v)&&count(a,6)%2===0&&(!v.last||a[a.length-1]===0),s+' '+a)}}
const a=sample(dealt(games,S)),b=sample(rejected(games));
console.log('long pieces, mean:',a.mean.toFixed(3),'by rejection',b.mean.toFixed(3),'| Ts:',a.meanT.toFixed(3),b.meanT.toFixed(3));
for(let l=10;l<=22;l+=2)console.log(' ',l,'long:',(100*(a.longs[l]||0)/a.n).toFixed(2)+'%',(100*(b.longs[l]||0)/b.n).toFixed(2)+'%');
assert(Math.abs(a.mean-b.mean)<.05&&Math.abs(a.meanT-b.meanT)<.08);
for(let d=0;d<10;d++)for(let p=0;p<7;p++){const n=games*(d===9?9:10);assert(Math.abs(a.where[d][p]-b.where[d][p])/n<.004,`piece ${p} in tens ${d}`)}
const u=sample(dealt(20000,R.settings('guarantees=off&last=off')));assert(Math.abs(u.mean-100/7)<.1);console.log('deal ok:',games,'games')};
// Moves: counts on an empty board, and legality and clears over random games.
parts.moves=()=>{
assert.deepEqual([0,1,2,3,4,5,6].map(p=>R.placements(new Uint8Array(200),p).length),[17,9,34,34,17,17,34]);
let seen=0,tops=0;for(let seed=0;seed<300;seed++){const g=R.start(seed,S),r=R.mulberry32(seed+1e6);while(!g.over){const ps=R.placements(g.board,g.piece),piece=g.piece;assert(ps.length);
  for(const m of ps){const c=R.cellsOf(piece,m);assert(c.every(([i,j])=>i<20&&j>=0&&j<10&&(i<0||!g.board[i*10+j]))&&c.some(([i,j])=>i===19||i>=-1&&g.board[(i+1)*10+j]));seen++}
  const filled=g.board.reduce((n,v)=>n+!!v,0),x=R.place(g,ps[Math.floor(r()*ps.length)]);assert.equal(g.board.reduce((n,v)=>n+!!v,0),filled+4-10*x.full.length)}tops+=g.topped}
console.log('moves ok:',seen,'moves,',tops,'of 300 random games topped out')};
// Real myths with ten pieces, found by search, so the whole path to one is legal.
parts.myth=()=>{const s=R.settings('pieces=10');let myths=0;for(let seed=0;seed<40;seed++){
 const pieces=sequence(seed,s);let budget=4000;
 const walk=(board,moves)=>{if(moves.length===9)return moves;if(--budget<0)return null;
  for(const m of R.placements(board,pieces[moves.length]).sort((a,b)=>b.row-a.row)){if(!R.cellsOf(pieces[moves.length],m).every(([i,j])=>i>=16&&j<9))continue;const f=walk(R.after(board,pieces[moves.length],m).board,[...moves,m]);if(f)return f}return null};
 const way=walk(new Uint8Array(200),[]);if(!way)continue;
 const g=R.start(seed,s);for(const m of way)R.place(g,m);const last=R.placements(g.board,g.piece).find(m=>R.after(g.board,g.piece,m).full.length===4);R.place(g,last);
 assert(g.myth&&g.over&&g.tricks===1&&g.board.every(v=>!v));myths++}
assert(myths);console.log('myth ok:',myths,'of 40 ten-piece games')};
// The drag, as in the app's own test.
parts.drag=()=>{let d=Aim.drag(0);assert.equal(d.advance(.09,.09,5),0);assert.equal(d.advance(.09,0,10),0);assert(Math.abs(d.advance(1.1,1.1,50)-1)<.001);
d=Aim.drag(0);assert.equal(d.advance(2.6,2.6,2600),1);d=Aim.drag(0);assert.equal(d.advance(2.6,2.6,100),4);
console.log('drag ok')};
for(const k in parts)if(!part||part===k)parts[k]();
