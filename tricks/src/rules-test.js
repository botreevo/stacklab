// Checks the dealing and the moves. usage: node rules-test.js [deal|moves|myth|drag|finish|ending|tail|luck|trail|lean|model|forecast|left] [games]. With no part named, all of them.
const R=global.Rules=require('../rules.js'),Demos=require('../demos.js'),Aim=require('../aim.js'),assert=require('assert'),part=process.argv[2]||'',games=+process.argv[3]||200000,parts={};
const S=R.settings('finish=off');assert(Math.abs(R.chance(99,9,0)-.4774)<5e-5,'chance '+R.chance(99,9,0));
const sequence=(seed,s)=>{const r=R.mulberry32(seed),g={dealt:0,longs:0,ts:0},out=[];while(g.dealt<s.pieces){const p=R.deal(g,s,r);g.dealt++;g.longs+=p===0;g.ts+=p===6;out.push(p)}return out};
const count=(a,p)=>a.reduce((n,x)=>n+(x===p),0);
function sample(deals){const longs={},ts={},where=Array.from({length:10},()=>Array(7).fill(0));let n=0,sum=0,sumT=0;for(const a of deals){n++;const l=count(a,0),t=count(a,6);longs[l]=(longs[l]||0)+1;ts[t]=(ts[t]||0)+1;sum+=l;sumT+=t;a.forEach((p,i)=>i<a.length-1&&where[Math.floor(i/10)][p]++)}return{n,longs,mean:sum/n,meanT:sumT/n,ts,where}}
function*dealt(n,s){for(let i=0;i<n;i++)yield sequence(i,s)}
// Whole random games thrown away unless they keep the guarantees: what the dealing must match.
function*rejected(n){const r=Math.random;while(n){const a=Array.from({length:99},()=>Math.floor(r()*7));a.push(0);if(count(a,0)>=10&&count(a,6)%2===0){n--;yield a}}}
// Games left part way: which can be gone on with, for what, and in what order.
parts.left=()=>{
 const Left=require('../left.js'),V=x=>JSON.stringify({pieces:100,last:true,...x}),e=(id,x)=>({id,at:+id,variant:V(),seed:+id,placed:2,left:98,tricks:0,pieces:'IOJ',abandoned:true,...x}),ids=(kept,hand)=>Left.list(kept,V(),'new',hand).map(e=>e.id+(e.stale?'!':'')).join();
 assert.equal(ids([e('1'),e('3'),e('2')]),'3,2,1');assert.equal(ids([e('1'),e('2')],'2'),'1','not the one in hand');
 for(const x of[{abandoned:false},{practice:true},{closed:true},{placed:0},{pieces:'IO'},{variant:V({finish:2})}])assert.equal(ids([e('1',x)]),'',JSON.stringify(x));
 assert.equal(ids([e('1',{seed:7}),e('2',{seed:7,practice:true,abandoned:false})]),'','its pieces have been played again');assert.equal(ids([e('1',{seed:7}),e('2',{seed:7,variant:V({luck:1}),model:'new'})]),'2,1','with other luck they are other pieces');
 assert.equal(ids([e('1',{variant:V({luck:1}),model:'old'}),e('2',{variant:V({luck:1}),model:'old+new'}),e('3',{stale:true}),e('4',{model:'old'})]),'4,3!,2,1!');
 assert.deepEqual([[0,3],[2,3],[3,3],[5,3],[9,10],[10,10]].map(([t,b])=>Left.goal(t,b,10)),[3,3,4,6,10,10]);
 const rows=Left.list(['1','2','3','4','5'].map(i=>e(i)),V(),'new'),o=Left.order(rows,{1:{chance:.5,better:true},2:{chance:.9,better:true},3:{chance:.1,better:false},5:{chance:0,better:false}});assert.deepEqual([o.worth,o.rest].map(a=>a.map(e=>e.id).join()),['2,1','5,4,3']);const hint=(was,chance,out)=>Left.suggest(was,{chance,goOnFrom:.1,restart:chance<.1},out);assert.deepEqual([hint(false,.11),hint(false,.09),hint(true,.11),hint(true,.14),hint(true,.16),hint(false,.5,true)],[false,true,true,true,false,true]);{const many=['1','2','3','4','5','6','7'],o=Left.order(Left.list(many.map(i=>e(i)),V(),'new'),Object.fromEntries(many.map(i=>[i,{chance:i/10,better:true}])));assert.deepEqual([o.worth,o.rest].map(a=>a.map(e=>e.id).join()),['7,6,5,4,3','2,1'],'five at most')}console.log('left ok')};
parts.deal=()=>{
for(const s of['','pieces=50','pieces=10','pieces=37','last=off','pieces=1','pieces=10&last=off']){const v=R.settings('finish=off&'+s);for(const a of dealt(s?20000:games,v)){assert(count(a,0)>=R.most(v)&&count(a,6)%2===0&&(!v.last||a[a.length-1]===0),s+' '+a)}}
const a=sample(dealt(games,S)),b=sample(rejected(games));
console.log('long pieces, mean:',a.mean.toFixed(3),'by rejection',b.mean.toFixed(3),'| Ts:',a.meanT.toFixed(3),b.meanT.toFixed(3));
for(let l=10;l<=22;l+=2)console.log(' ',l,'long:',(100*(a.longs[l]||0)/a.n).toFixed(2)+'%',(100*(b.longs[l]||0)/b.n).toFixed(2)+'%');
assert(Math.abs(a.mean-b.mean)<.05&&Math.abs(a.meanT-b.meanT)<.08);
for(let d=0;d<10;d++)for(let p=0;p<7;p++){const n=games*(d===9?9:10);assert(Math.abs(a.where[d][p]-b.where[d][p])/n<.004,`piece ${p} in tens ${d}`)}
const u=sample(dealt(20000,R.settings('guarantees=off&last=off')));assert(Math.abs(u.mean-100/7)<.1);
// Each guarantee on its own, against whole random games thrown away unless they keep it.
for(const[q,keep]of[['evens=off',a=>count(a,0)>=10],['longs=off',a=>count(a,6)%2===0]]){const v=R.settings(q),m=30000,x=sample(dealt(m,v)),y=sample(function*(){for(let n=0;n<m;){const a=Array.from({length:99},()=>Math.floor(Math.random()*7));a.push(0);if(keep(a)){n++;yield a}}}());
 for(const a of dealt(5000,v))assert(keep(a));assert(Math.abs(x.mean-y.mean)<.12&&Math.abs(x.meanT-y.meanT)<.12,q);if(q==='evens=off')assert(Object.keys(x.ts).some(t=>t%2));console.log(q,x.mean.toFixed(2),y.mean.toFixed(2),x.meanT.toFixed(2),y.meanT.toFixed(2))}
assert.deepEqual([R.settings('guarantees=off'),R.settings('finish=on').finish,R.settings('finish=3').finish,R.settings('finish=off').finish],[{pieces:100,last:true,longs:false,evens:false,finish:0,luck:0},2,3,0]);
assert.deepEqual(['','finish=off','finish=2','finish=2&evens=on','finish=2&longs=on','finish=3','finish=2&guarantees=on'].map(q=>[+R.settings(q).longs,+R.settings(q).evens].join('')),['00','11','00','01','10','11','11']);
// The usual game: any address that says nothing about the deal has it, and one that does means what it did before it was the usual one.
const usual={pieces:100,last:true,longs:false,evens:false,finish:2,luck:0},first={...usual,longs:true,evens:true,finish:0};
for(const[q,s]of[['',usual],['seed=7',usual],['finish=2',usual],['pieces=50',{...usual,pieces:50}],['last=off',{...usual,last:false}],['finish=off',first],['finish=off&guarantees=on',first],['guarantees=on',first],['evens=off',{...first,evens:false}],['pieces=50&longs=off',{...first,pieces:50,longs:false}],['finish=3',{...first,finish:3}]])assert.deepEqual(R.settings(q),s,q);
// Where no myth is possible its pieces are even odds throughout, but for the last.
{const at=[0,96,97,98].map(i=>[i,Array(7).fill(0)]);let few=0,n=12000;for(let i=0;i<n;i++){const r=R.mulberry32(i),g={dealt:0,longs:0,ts:0,tricks:0,board:new Uint8Array(200),order:R.shuffled(i)},a=[];while(g.dealt<100){const p=R.deal(g,usual,r);g.dealt++;a.push(p)}assert.equal(a[99],0);few+=count(a,0)<10;for(const[k,c]of at)c[a[k]]++}
 for(const[k,c]of at)for(const x of c)assert(Math.abs(x/n-1/7)<.016,k+' '+c);assert(Math.abs(few/n-.0454)<.008,few/n);console.log('usual deal: fewer than ten long in',(100*few/n).toFixed(2)+'%')}
console.log('deal ok:',games,'games')};
// Moves: counts on an empty board, and legality and clears over random games.
parts.moves=()=>{
assert.deepEqual([0,1,2,3,4,5,6].map(p=>R.placements(new Uint8Array(200),p).length),[17,9,34,34,17,17,34]);
let seen=0,tops=0;for(let seed=0;seed<300;seed++){const g=R.start(seed,S),r=R.mulberry32(seed+1e6);while(!g.over){const ps=R.placements(g.board,g.piece),piece=g.piece;assert(ps.length);
  for(const m of ps){const c=R.cellsOf(piece,m);assert(c.every(([i,j])=>i<20&&j>=0&&j<10&&(i<0||!g.board[i*10+j]))&&c.some(([i,j])=>i===19||i>=-1&&g.board[(i+1)*10+j]));seen++}
  const filled=g.board.reduce((n,v)=>n+!!v,0),x=R.place(g,ps[Math.floor(r()*ps.length)]);assert.equal(g.board.reduce((n,v)=>n+!!v,0),filled+4-10*x.full.length)}tops+=g.topped}
console.log('moves ok:',seen,'moves,',tops,'of 300 random games topped out')};
// Real myths with ten pieces, found by search, so the whole path to one is legal.
parts.myth=()=>{const s=R.settings('finish=off&pieces=10');let myths=0;for(let seed=0;seed<40;seed++){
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
// The finish. Every board within four rows that can still end in a myth, built backwards from the full rows, and checked forwards.
parts.finish=()=>{
 const key=b=>b.subarray(160).map(v=>+!!v).join(''),of=k=>{const b=new Uint8Array(200);[...k].forEach((c,i)=>b[160+i]=+c);return b},shapes=[];
 for(let p=0;p<7;p++)R.GRIDS[p].forEach((_,turn)=>{for(let row=14;row<20;row++)for(let col=-2;col<10;col++){const c=R.cellsOf(p,{turn,row,col});if(c.every(([i,j])=>i>=16&&i<20&&j>=0&&j<10))shapes.push([p,c.map(([i,j])=>(i-16)*10+j)])}});
 // From the boards that work with one piece fewer to come: each board a piece can be put on to make one of them, with the types that do.
 const back=ends=>{const tried=new Set(),found=new Map();for(const e of ends.keys())for(const[p,c]of shapes){if(!c.every(k=>e[k]==='1'))continue;const a=[...e];for(const k of c)a[k]='0';const k=a.join('');if(tried.has(k+p))continue;tried.add(k+p);const b=of(k);
  if(R.placements(b,p).some(m=>{const r=R.after(b,p,m);return!r.full.length&&!r.board.subarray(0,160).some(v=>v)&&ends.has(key(r.board))}))found.set(k,[...found.get(k)||[],p])}return found};
 const one=new Map(Array.from({length:10},(_,w)=>[Array.from({length:40},(_,k)=>k%10===w?'0':'1').join(''),[0]])),two=back(one),three=back(two),tally={};
 for(const t of three.values())tally[t.length]=(tally[t.length]||0)+1;
 assert([...two.values()].every(t=>t.length===1&&t[0]!==4&&t[0]!==5));
 assert.equal(Math.max(...Object.keys(tally)),R.ROOM);
 console.log('boards that can finish: with 2 left',two.size,'| with 3 left',three.size,'| types that work',JSON.stringify(tally));
 const s=R.settings('finish=3'),game=(b,dealt,tricks,seed)=>({board:b,settings:s,random:R.mulberry32(seed),dealt,placed:dealt,longs:14,ts:0,tricks,pieces:[],moves:[]});
 for(const[k,t]of two)assert.deepEqual(R.finishers(game(of(k),98,9,0),s),t);
 // Plays from there with random choices among the placements that work.
 const r=R.mulberry32(5),finish=g=>{while(!g.over){assert(g.hope);const left=100-g.placed,need=10-g.tricks,ways=R.placements(g.board,g.piece).filter(m=>left===1?R.after(g.board,g.piece,m).full.length===4:R.keeps(g.board,g.piece,m,need,left));assert(ways.length);R.place(g,ways[Math.floor(r()*ways.length)])}assert(g.myth)};
 const all=[...three],some=Array.from({length:700},()=>all[Math.floor(r()*all.length)]),dealt=Array(7).fill(0);
 for(const[k,t]of some){const g=game(of(k),97,9,Math.floor(r()*1e9));assert.deepEqual(R.finishers(g,s),t.slice().sort());R.next(g);assert(t.includes(g.piece));dealt[g.piece]++;finish(g)}
 // The slowest deal, since it happens between two moves.
 let worst=0;for(const[k]of some.slice(0,200)){const t=performance.now();R.next(game(of(k),97,9,1));worst=Math.max(worst,performance.now()-t)}
 console.log('finish ok:',some.length,'boards played to a myth; third-last dealt',dealt.join(' '),'; slowest deal',worst.toFixed(0),'ms')};
// Plays from a 3-left or 2-left position with random choices among the placements that work.
const playOut=(g,r)=>{while(!g.over){assert(g.hope);const left=100-g.placed,need=10-g.tricks,ways=R.placements(g.board,g.piece).filter(m=>left===1?R.after(g.board,g.piece,m).full.length===4:R.keeps(g.board,g.piece,m,need,left));assert(ways.length);R.place(g,ways[Math.floor(r()*ways.length)])}assert(g.myth)};
parts.ending=()=>{const s=R.settings('finish=3'),r=R.mulberry32(6),shapes=[];
 for(let p=0;p<7;p++)R.GRIDS[p].forEach((_,turn)=>{for(let row=14;row<20;row++)for(let col=-2;col<10;col++){const c=R.cellsOf(p,{turn,row,col});if(c.every(([i,j])=>i>=16&&i<20&&j>=0&&j<10))shapes.push([p,c.map(([i,j])=>(i-16)*10+j)])}});
 const finish=g=>playOut(g,r),game=(b,dealt,tricks,seed)=>({board:b,settings:s,random:R.mulberry32(seed),dealt,placed:dealt,longs:14,ts:0,tricks,pieces:[],moves:[]});
 // Two tricks still waiting: eight full rows less two long pieces and one other.
 let tall=0;for(let n=0;n<4000;n++){const b=new Uint8Array(200).fill(1,120),[p,c]=shapes[Math.floor(r()*shapes.length)],up=4*Math.floor(r()*2),w=[Math.floor(r()*10),Math.floor(r()*10)];for(const k of c)b[160-up*10+k]=0;let ok=true;w.forEach((j,q)=>{for(let i=0;i<4;i++){const k=(12+4*q+i)*10+j;ok=ok&&b[k];b[k]=0}});if(!ok)continue;const g=game(b,97,8,n);if(!R.finishers(g,s).length)continue;R.next(g);finish(g);tall++}assert(tall>20);
 // Missing: the next piece is dealt as it would be without the option. And the demo's boards.
 let missed=0;const types={};for(let seed=0;seed<200;seed++){const g=Demos.finish(seed,s),again=Demos.finish(seed,s);assert.equal(g.board.join()+g.piece,again.board.join()+again.piece);assert(R.finishers({...g,dealt:97},s).length>1&&g.hope&&g.board.filter(v=>v).length===28);types[g.piece]=1+(types[g.piece]||0);
  const bad=R.placements(g.board,g.piece).find(m=>!R.keeps(g.board,g.piece,m,1,3));if(bad){const u=again.random();R.place(g,bad);assert(!g.hope);assert.equal(g.piece,R.deal({...g,dealt:98,longs:g.longs-(g.piece===0),ts:g.ts-(g.piece===6)},S,()=>u));missed++;while(!g.over)R.place(g,R.placements(g.board,g.piece)[0]);assert(!g.myth&&(g.topped||g.ts%2===0))}else finish(g)}
 // The rest of the game is dealt as without it, whatever the finish.
 for(let seed=0;seed<40;seed++){const a=R.start(seed,s),b=R.start(seed,S);while(!a.over){assert.equal(a.piece,b.piece);if(a.dealt>97)break;const m=R.placements(a.board,a.piece)[0];R.place(a,m);R.place(b,m)}}
console.log('ending ok:',tall,'with two tricks waiting played to a myth,',missed,'missed')};
// ?finish=2: the third-last piece by luck settled in advance, the next one works if any does.
parts.tail=()=>{const s=R.settings('finish=2'),r=R.mulberry32(7);let myths=0,unlucky=0,missed=0,worst=0;const more=Array(7).fill(0);
 for(let seed=0;seed<120;seed++){const t=performance.now(),g=Demos.finish(seed,s);worst=Math.max(worst,performance.now()-t);assert(g.placed===96&&g.dealt===97&&g.tricks===9&&!g.hope&&g.board.filter(v=>v).length===24);
  const ways=R.placements(g.board,g.piece).filter(m=>R.keeps(g.board,g.piece,m,1,4)),counts=ways.map(m=>R.working(R.after(g.board,g.piece,m).board,1,3).length);assert(new Set(counts).size>1&&Math.min(...counts)>0);
  R.place(g,ways[counts.indexOf(Math.max(...counts))]);
  const types=R.working(g.board,1,3);more[types.length]++;assert.equal(g.hope,types.includes(g.piece));
  if(!g.hope){unlucky++;continue}
  const bad=seed%3===0&&R.placements(g.board,g.piece).find(m=>!R.keeps(g.board,g.piece,m,1,3));if(bad){const copy={...g,pieces:[],moves:[]};let v;const next=g.random;g.random=()=>v=next();R.place(g,bad);assert(!g.hope);assert.equal(g.piece,R.deal({...g,dealt:98,longs:g.longs-(g.piece===0),ts:g.ts-(g.piece===6)},{...S,longs:false,evens:false},()=>v));missed++;continue}
  playOut(g,r);myths++}
 assert(myths>10&&missed>5&&unlucky>10);console.log('tail ok:',myths,'myths,',unlucky,'where the third-last piece did not fit,',missed,'missed; slowest demo board',worst.toFixed(0),'ms')};
// The third-last piece under ?finish=2: a quarter for each type that works, ordinary odds if none does, and the same luck whatever the board.
parts.luck=()=>{
 const r=R.mulberry32(8),plain=R.settings('finish=2'),kept=R.settings('finish=2&evens=on'),boards={};
 for(let seed=0;Object.keys(boards).length<4;seed++){const g=Demos.finish(seed,R.settings(seed%2?'finish=3':'finish=2')),b=seed%2?null:R.after(g.board,g.piece,R.placements(g.board,g.piece).find(m=>R.keeps(g.board,g.piece,m,1,4))).board;if(b&&b.subarray(0,160).some(v=>v))continue;
  // finish=3 boards have had their third-last piece dealt but not placed, so the board is still the one it was dealt for
  const board=b||g.board,n=R.working(board,1,3).length;boards[n]=boards[n]||board}
 const none=new Uint8Array(200);for(let k=0;k<28;k++)none[60+k*5]=1;boards[0]=none;
 const game=(board,s,seed,ts=0)=>({board,settings:s,dealt:97,placed:97,longs:14,ts,tricks:9,order:R.shuffled(seed)}),N=7000;
 for(const c in boards){const seen=Array(7).fill(0),works=R.working(boards[c],1,3);assert.equal(works.length,+c);
  for(let seed=0;seed<N;seed++){const u=R.mulberry32(seed)(),p=R.deal(game(boards[c],plain,seed),plain,()=>u);seen[p]++;assert.equal(works.includes(p),Math.floor(4*u)<c,'a working piece exactly when the draw is low enough')}
  const near=(n,q)=>Math.abs(n/N-q)<=4*Math.sqrt(q*(1-q)/N)+1e-9,hit=works.reduce((a,p)=>a+seen[p],0);assert(near(hit,c/4));seen.forEach((n,p)=>assert(near(n,+c===0?1/7:works.includes(p)?1/4:(1-c/4)/(7-c)),c+': '+seen));
  console.log(' ',c,'types work; got one',(100*hit/N).toFixed(1)+'%','| dealt',seen.join(' '))}
 // Two tricks waiting and one long piece still owed: the same rule, and the guarantee holds whatever is placed. Two owed: a long piece.
 {const b=new Uint8Array(200).fill(1,120);for(let i=12;i<20;i++)b[i*10+9]=0;for(const k of[120,121,130,131])b[k]=0;const s=R.settings('finish=2&longs=on'),works=R.working(b,2,3);assert(works.includes(0)&&works.includes(1));
  for(let k=0;k<3000;k++){const g={...game(b,s,k),tricks:8,longs:8,pieces:[],moves:[],random:R.mulberry32(k)},u=R.mulberry32(k)();R.next(g);assert.equal(works.includes(g.piece),Math.floor(4*u)<works.length);while(!g.over){const ps=R.placements(g.board,g.piece);R.place(g,ps[k%ps.length])}assert(g.topped||g.longs>=10)}
  for(let k=0;k<200;k++)assert.equal(R.deal({...game(b,s,k),tricks:8,longs:7},s,()=>k/200),0)}
 // With the count guarantees on, the odds are the first deal's, here with a T due.
 for(const ts of[0,1]){const N=4000,seen=Array(7).fill(0),want=Array(7).fill(0);for(let seed=0;seed<N;seed++)seen[R.deal(game(boards[2],kept,seed,ts),kept,R.mulberry32(seed))]++;for(let k=0;k<70000;k++)want[R.deal(game(boards[2],S,0,ts),S,()=>(k+.5)/70000)]++;
  seen.forEach((n,p)=>{const q=want[p]/70000;assert(Math.abs(n/N-q)<=4*Math.sqrt(q*(1-q)/N)+1e-9,`ts ${ts} piece ${p}: ${n/N} ${q}`)})}
 console.log('luck ok')};
// Practice: a kept game, played again along its own trail, is the same game to the last piece, and forks show every way taken.
parts.trail=()=>{const T=require('../trail.js'),r=R.mulberry32(9),keep=(g,seed)=>({...T.pack(g),tricks:g.tricks,seed}),code=m=>[m.turn,m.row,m.col].join();let steps=0,ended=0,myths=0;
 // The same one as in test.js.
 const good=g=>{let best,most=-Infinity;for(const m of R.placements(g.board,g.piece)){const r=R.after(g.board,g.piece,m),h=[];let holes=0,rough=0,wells=0; for(let j=0;j<10;j++){let t=0;for(let i=0;i<20;i++){if(r.board[i*10+j]){if(!t)t=20-i}else if(t)holes++}h.push(t)} for(let j=0;j<8;j++)rough+=Math.abs(h[j]-h[j+1]);for(let j=0;j<9;j++){const d=Math.min(j?h[j-1]:99,j<8?h[j+1]:99)-h[j];if(d>2)wells+=d-2} const top=Math.max(...h),high=top>9,v=(r.full.length===4?400:(high?20:-25)*r.full.length)-60*holes-4*rough-15*wells-(high?15*(top-9):0)-(h[9]?high?10:70:0)-(r.topped?1e6:0)-h.reduce((a,x)=>a+x,0)*.5;if(v>most){most=v;best=m}}return best};
 const play=(seed,s,choose)=>{const g=R.start(seed,s);while(!g.over)R.place(g,choose(g));return g};
 for(const[q,seeds]of[['',[...Array(120).keys(),1921]],['finish=off',[1,2,3,4]],['finish=3',[1,2,3,4]],['pieces=20&last=off',[1,2]]])for(const seed of seeds){const s=R.settings(q),a=play(seed,s,good),kept=keep(a,seed);
  assert.deepEqual(T.unpack(kept.moves).map(code),a.moves.map(m=>m.join()));
  const trail=T.build([kept]),b=play(seed,s,g=>{const w=T.from(trail,g);assert.equal(w.length,1);assert.equal(g.tricks+w[0].more,a.tricks);steps++;return w[0]});
  assert.deepEqual([b.pieces,b.moves,b.tricks,b.myth,b.topped,b.board.join()],[a.pieces,a.moves,a.tricks,a.myth,a.topped,a.board.join()]);ended+=a.placed===s.pieces;myths+=a.myth;
  // Three more games that leave it at the same piece, then the trail from there: one way for each, best first or not, and nothing on a new way.
  const at=6,all=[kept];let other;for(let n=0;n<3;n++){const c=play(seed,s,g=>{const ps=R.placements(g.board,g.piece);return g.placed<at?T.from(trail,g)[0]:ps[Math.floor(r()*ps.length)]});all.push(keep(c,seed));other=c}
  const forks=T.build(all),g=R.start(seed,s);while(g.placed<at)R.place(g,T.from(forks,g)[0]);
  const ways=T.from(forks,g),want=new Map();for(const e of all){const m=code(T.unpack(e.moves)[at]);want.set(m,Math.max(want.get(m)||0,e.tricks))}assert.deepEqual(new Map(ways.map(w=>[code(w),g.tricks+w.more])),want);
  const fresh=R.placements(g.board,g.piece).find(m=>!want.has(code(m)));R.place(g,fresh);assert.equal(T.from(forks,g).length,0)}
 assert(ended>40&&myths);console.log('trail ok:',steps,'moves followed,',ended,'games to the last piece,',myths,'to a myth')};
// Luck: nothing at 0, the odds asked for otherwise, never in the last three, and all of it settled by the seed. By the network the page has.
const Luck=require('../luck.js'),fs=require('fs'),path=require('path'),weights=()=>new Uint8Array(fs.readFileSync(path.join(__dirname,'../luck.bin'))).buffer;
parts.lean=()=>{const work=Luck.open(require('../luck-model.js'),weights()),seen=new Map(),L={odds(x,l){const k=[l,x.left,x.tricks,x.board.map(v=>v?1:0).join('')].join();if(!seen.has(k))seen.set(k,work(x,l));return seen.get(k)}},r=R.mulberry32(11);let asked=0;R.useLuck((x,l)=>{asked++;return L.odds(x,l)});
 assert.deepEqual(['','luck=1','luck=-2','luck=9','luck=-9','luck=.6','luck=x','luck=-0.1'].map(q=>R.settings(q).luck),[0,1,-2,2,-2,.5,0,0]);
 const random=g=>{const ps=R.placements(g.board,g.piece);let best=ps[0],low=-99;for(const m of ps){const x=R.after(g.board,g.piece,m),t=x.board.findIndex(v=>v),v=(t<0?200:t)+r()*25;if(v>low){low=v;best=m}}return best};
 const zero=R.settings('luck=0');for(let seed=0;seed<30;seed++){const g=R.start(seed,zero),pieces=[];while(!g.over){assert(g.odds.every((o,p)=>Math.abs(o-(g.placed===99?+(p===0):1/7))<1e-12||g.placed>96));R.place(g,random(g))}}assert.equal(asked,0);
 for(const l of[-2,-.5,1,2]){const s=R.settings('luck='+l),got=Array(7).fill(0),want=Array(7).fill(0);let n=0,var_=Array(7).fill(0);
  for(let seed=0;seed<8;seed++){seen.clear();const g=R.start(seed,s);while(!g.over){assert(Math.abs(g.odds.reduce((a,b)=>a+b)-1)<1e-9);const left=100-g.placed;if(left>3){const o=L.odds(R.stateOf(g.board,s,g.placed,g.tricks),l);o.forEach((x,p)=>{assert(Math.abs(x-g.odds[p])<1e-12);want[p]+=x;var_[p]+=x*(1-x)});got[g.piece]++;n++}R.place(g,random(g))}
   if(seed<2){const h=R.start(seed,s);for(const[turn,row,col]of g.moves)R.place(h,{turn,row,col});assert.deepEqual([h.pieces,h.board.join()],[g.pieces,g.board.join()]);
    const k=R.start(seed,s);g.moves.forEach(([turn,row,col],i)=>R.place(k,{turn,row,col},i+2<g.moves.length?g.pieces[i+1]:undefined));assert.deepEqual([k.pieces,k.board.join(),k.random()],[g.pieces,g.board.join(),h.random()],'gone through with its pieces known');
    // Dealt again from its pieces: the same while luck had a say, wherever they go, and then as the ending has it.
    const q=R.start(seed,s,g.pieces);while(!q.over)R.place(q,random(q));const both=Math.min(97,q.pieces.length,g.pieces.length);assert.deepEqual(q.pieces.slice(0,both),g.pieces.slice(0,both));const same=R.start(seed,s,g.pieces);for(const[turn,row,col]of g.moves)R.place(same,{turn,row,col});assert.deepEqual([same.pieces,(same.random(),same.random())],[g.pieces,h.random()])}}
  got.forEach((x,p)=>assert(Math.abs(x-want[p])<=4.5*Math.sqrt(var_[p])+1,`luck ${l} piece ${p}: ${x} ${want[p]}`))}
 // The last three: no luck, whatever the setting.
 {const s=R.settings('luck=2');for(let seed=0;seed<20;seed++){const b=new Uint8Array(200).fill(1,170,199),a={...R.start(seed,s),board:b,dealt:97,placed:97,tricks:9},c={...a,settings:zero},was=asked;for(const left of[3,2,1]){a.dealt=c.dealt=100-left;for(let k=0;k<20;k++)assert.equal(R.deal(a,s,()=>k/20),R.deal(c,zero,()=>k/20))}assert.equal(asked,was)}}
 console.log('lean ok:',asked,'odds asked for')};
// The network's files: the worked examples to the last digit, the checksum of 300 boards, and the first odds that luck.js has written down.
parts.model=()=>{const make=require('../luck-model.js'),model=make(weights()),{luckCheck,LUCK_CHECK}=require('../luck-check.js'),examples=require('./luck-examples.json');
 for(const e of examples)assert.deepEqual(model.odds(e,e.z),e.odds,e.note);
 for(const l in Luck.FIRST)assert.deepEqual(model.odds({board:new Uint8Array(200),left:100,tetrises:0},+l),Luck.FIRST[l]);assert.equal(Object.keys(Luck.FIRST).length,8);
 assert.equal(luckCheck(model,300),LUCK_CHECK[300]);assert.equal(Luck.VERSION,LUCK_CHECK[300]);const bad=weights();new DataView(bad).setFloat32(4000,9,true);assert.throws(()=>Luck.open(make,bad));console.log('model ok:',examples.length,'examples, checksum',Luck.VERSION)};
// The forecast's sums, and that it rules out only what the board does.
parts.forecast=()=>{const F=require('../forecast.js'),r=R.mulberry32(12),flat=Array(11).fill(1/11),near=(a,b)=>assert(Math.abs(a-b)<1e-9,a+' '+b),S0=R.settings('');
 const empty=new Uint8Array(200),e=F.honest(flat,{board:empty,left:100,tricks:0});e.forEach(x=>near(x,1/11));
 const g=(level,tricks,p=flat)=>F.goals(p,level,tricks).map(([n,x])=>n+' '+F.percent(x));
 assert.deepEqual(g(null,0),[]);assert.deepEqual(g(5,2),['Match 55%','Level up 45%']);assert.deepEqual(g(5,5),['Match ✓','Level up 45%']);assert.deepEqual(g(5,7),['Level up ✓','One more 27%']);assert.deepEqual(g(5,10),['Level up ✓']);
 assert.deepEqual(g(10,3),['Match 9%']);assert.deepEqual(g(9,3),['Match 18%','Level up 9%']);assert.deepEqual(g(0,0),['Match ✓','Level up 91%']);
 assert.deepEqual([0,1e-9,.0099,.01,.049,.374,.5,.99,.9901,1-1e-12,1,true].map(F.percent),['0%','<1%','<1%','1%','5%','37%','50%','99%','>99%','>99%','100%','✓']);
 // Nothing that can still happen is said to be impossible, and nothing that can still fail is said to be certain.
 assert.deepEqual(g(3,2,F.honest([0,0,0,1,0,0,0,0,0,0,0],{board:empty,left:80,tricks:2})),['Match >99%','Level up <1%']);assert.deepEqual(g(8,2,F.honest(flat,{board:empty,left:50,tricks:2})),['Match 0%','Level up 0%']);
 {const V='{"pieces":100,"last":true,"guarantees":false,"finish":2',board='01'.repeat(100),e=(variant,x)=>({variant,seed:7,tricks:1,placed:50,...x});
  assert.deepEqual(F.games([e(V+'}'),e(V+'}',{practice:true}),e(V+',"luck":1}',{abandoned:true,tricks:0,left:50,board}),e(V+'}',{abandoned:true}),e(V+'}',{placed:0}),e('{"pieces":50,"last":true,"guarantees":false,"finish":2}')],V+'}'),[
   {finished:true,tetrises:1,left:undefined,board:undefined,luck:0,practice:false,seed:7},{finished:true,tetrises:1,left:undefined,board:undefined,luck:0,practice:true,seed:7},{finished:false,tetrises:0,left:50,board:Array.from(board,Number),luck:1,practice:false,seed:7}])}
 // The network takes them as they are: more good games raise the chance of a good one, and one given up counts as how it could have ended.
 {const model=require('../luck-model.js')(weights()),play=(n,tricks,x)=>Array.from({length:n},(_,k)=>({variant:V0,seed:k,tricks,placed:100,...x})),V0='{"pieces":100,"last":true,"guarantees":false,"finish":2}',from=kept=>model.level(F.games(kept,V0)),four=l=>model.chances({board:empty,left:100,tetrises:0},l,0).slice(4).reduce((a,b)=>a+b,0);
  const none=from([]),weak=from(play(30,1)),good=from(play(30,5)),quit=from(play(30,0,{abandoned:true,placed:1,left:99,board:'0'.repeat(196)+'1111'})),luck=from(play(30,9).map(e=>({...e,variant:V0.replace('}',',"luck":2}')})));
  assert(four(weak)<four(none)&&four(none)<four(good),[weak,none,good].map(four).join());assert(quit.average>weak.average);assert.equal(luck.games,0)}
 // However a game goes, what it ends with was never ruled out on the way, and ten is ruled out exactly when lines have been cleared other than by four.
 let seen=0,ten=0;for(let seed=0;seed<150;seed++){const s=R.start(seed,S0),tops=[],ways=[];let small=false;while(!s.over){const top=F.most({board:s.board,left:100-s.placed,tricks:s.tricks});assert.equal(top>=10,!small);ten+=!small;tops.push(top);ways.push(F.honest(flat,{board:s.board,left:100-s.placed,tricks:s.tricks}));near(ways.at(-1).reduce((a,b)=>a+b),1);
   const ps=R.placements(s.board,s.piece);let pick=ps[0],low=-99;for(const m of ps){const x=R.after(s.board,s.piece,m),t=x.board.findIndex(v=>v),v=(t<0?200:t)+r()*25+x.full.length*30;if(v>low){low=v;pick=m}}const x=R.place(s,pick);small=small||x.full.length%4>0;seen++}
  assert(tops.every(t=>t>=s.tricks)&&ways.every(w=>w[s.tricks]>0))}
 console.log('forecast ok:',seen,'boards, ten still possible on',ten)};
for(const k in parts)if(!part||part===k)parts[k]();
