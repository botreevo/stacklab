'use strict';
const $=id=>document.getElementById(id),{LONG,most}=Rules,query=new URLSearchParams(location.search),demo=['myth','finish'].find(d=>d===query.get('demo'))||'';
if(demo==='finish'&&!query.has('finish'))query.set('finish','2');
const settings=Rules.settings(query.toString());
if(demo)Object.assign(settings,{pieces:100,last:true,finish:demo==='finish'?settings.finish||2:0});
const CELL=24,TOP=4,ROWS=16,GOLD='#fec665',NEAR=10; // rows 4 to 19 are drawn, as in the app. NEAR: pieces left when the last long one is announced
const key='tricks',variant=(({pieces,last,longs,evens,finish:f})=>JSON.stringify({pieces,last,...longs===evens?{guarantees:longs}:{longs,evens},finish:f===3||f||undefined}))(settings); // written as the first versions did, so bests from then still count
const read=()=>{try{return JSON.parse(localStorage.getItem(key))||{}}catch{return{}}},write=change=>{try{localStorage.setItem(key,JSON.stringify({...read(),...change}))}catch{}};
// The settings such a string stands for.
const settingsOf=v=>{const{guarantees,finish,...rest}=JSON.parse(v);return{...rest,...guarantees===undefined?{}:{longs:guarantees,evens:guarantees},finish:finish===true?3:finish||0}};
const named=settings.pieces===100; // levels are for the full game: with any other number of pieces a result is only its tricks
// Every game ever played here, for fitting a forecast to later: the pieces, each move as two letters, and for one abandoned what it was left at.
const LOG='tricks-games',LOGGED=4000;
function keep(g,variant,ms,abandoned){
 try{
  const all=JSON.parse(localStorage.getItem(LOG))||[];
  all.push({at:Date.now(),variant,of:g.settings.pieces,seed:g.seed,tricks:g.tricks,placed:g.placed,topped:g.topped,ms:Math.round(ms),pieces:g.pieces.map(p=>'IOJLSZT'[p]).join(''),moves:g.moves.map(([t,r,c])=>((t*24+r+4)*12+c+2).toString(36).padStart(2,'0')).join(''),
   ...abandoned&&{abandoned,left:g.settings.pieces-g.placed,board:Array.from(g.board,v=>v?1:0).join('')}});
  localStorage.setItem(LOG,JSON.stringify(all.slice(-LOGGED)))}catch{}}
// The usual deal changed. What was reached under the first one carries over, once: the better of the two, or both counts if they are level.
function carry(){
 const all={...read().best};
 for(const[v,was]of Object.entries(all)){const s=JSON.parse(v);if(!s.guarantees||s.finish)continue;
  const to=JSON.stringify({...s,guarantees:false,finish:2}),now=all[to],count=b=>b.count||1;
  all[to]=!now||was.tricks>now.tricks?was:was.tricks<now.tricks?now:{...better(was,now)?was:now,count:count(was)+count(now)}}
 write({best:all,carried:true})}
// ---------------------------------------------------------------- state
let game,ps=[],centres=[],targets=[],lock=-1,dirty=true,flash=null,armed=0;
let spent=0,since=null,times=[]; // times: when each trick came, in ms on the clock. the clock runs from the first piece placed, while the page can be seen
const elapsed=()=>spent+(since===null?0:performance.now()-since);
const run=()=>{if(since===null&&game.placed&&!game.over&&!document.hidden)since=performance.now()},rest=()=>{spent=elapsed();since=null};
const save=()=>{if(!demo)write({game:game.over?null:{seed:game.seed,variant,moves:game.moves,times,spent:elapsed()}})};
const newSeed=()=>crypto.getRandomValues(new Uint32Array(1))[0]%1e6;
function begin(seed){game=demo?Demos[demo](...demo==='finish'?[seed,settings]:[settings]):Rules.start(seed,settings);spent=0;since=null;times=[];flash=null;$('end').hidden=true;ready()}
function ready(){lock=-1;ps=game.over?[]:Rules.placements(game.board,game.piece);centres=ps.map(m=>Aim.centre(Rules.cellsOf(game.piece,m)));targets=Aim.spread(centres);disarm();dirty=true;show()}
// A game left part way through is played again from its moves. Null if they no longer fit, as when the dealing has changed since.
function replay(s,settings){
 const g=Rules.start(s.seed,settings);
 for(const[turn,row,col]of s.moves){if(g.over||!Rules.placements(g.board,g.piece).some(m=>m.turn===turn&&m.row===row&&m.col===col))return null;Rules.place(g,{turn,row,col})}
 return g.over?null:g}
function resume(s){
 if(!s)return false;const there=settingsOf(s.variant),g=replay(s,there);if(!g)return false;
 if(s.variant!==variant||query.has('seed')&&s.seed!==linked()){if(g.placed)keep(g,s.variant,s.spent,true);return false}
 begin(s.seed);game=g;spent=s.spent;times=s.times||Array(game.tricks).fill(spent);ready();run();return true}
const linked=()=>{const n=parseInt(query.get('seed'),10);return Number.isFinite(n)?n>>>0:newSeed()};
// ---------------------------------------------------------------- choosing a placement, as in the app
let aimI=19.5,aimJ=5,placeI=19.5,placeJ=5,held=false,finger=null,drag=null,mouse=false,moved=false,dragged=!!read().dragged;
let x0=0,y0=0,x=0,y=0,px=0,py=0,i0=0,j0=0,downAt=0;
const TAP=160; // a touch shorter than this is a tap, however far it moved
const canvas=$('board'),hovered=()=>Aim.closest(ps,lock<0?targets:centres,lock,placeI,placeJ);
function aim(i,j){aimI=i;aimJ=j;dirty=true;if(!held){placeI=i;placeJ=j}}
function at(e){const r=canvas.getBoundingClientRect();return[(e.clientX-r.left)/r.width*10,(e.clientY-r.top)/r.height*ROWS]}
function follow(){
 const dy=y-py,dx=x-px,step=Math.hypot(dx,dy),go=drag.advance(step,Math.hypot(x-x0,y-y0),performance.now());px=x;py=y;if(!step)return;
 aim(Math.min(19.99,Math.max(1,aimI+dy*go/step)),Math.min(9.99,Math.max(0,aimJ+dx*go/step)))}
canvas.addEventListener('pointermove',e=>{
 if(e.pointerType==='touch'){if(e.pointerId===finger){[x,y]=at(e);moved=true}return}
 const[c,r]=at(e);aim(r+TOP,c)});
canvas.addEventListener('pointerdown',e=>{
 if(game.over)return;
 canvas.setPointerCapture(e.pointerId);
 if(e.pointerType!=='touch'){if(e.button===0){mouse=true;const[c,r]=at(e);aim(r+TOP,c)}return}
 // A second finger that lands while the first is still down takes over, so the first one's tap must not be lost.
 if(finger!==null)lift(performance.now()-downAt<TAP);
 finger=e.pointerId;[x0,y0]=[x,y]=[px,py]=at(e);downAt=performance.now();drag=Aim.drag(downAt);moved=false;held=true;i0=aimI;j0=aimJ;dirty=true});
function lift(tapped){
 finger=null;if(moved){moved=false;follow()}held=false;
 if(tapped){aim(i0,j0);drop();return}
 aim(aimI,aimJ);if(!dragged&&Math.hypot(aimI-i0,aimJ-j0)>.2){dragged=true;write({dragged})}}
canvas.addEventListener('pointerup',e=>{
 if(e.pointerId===finger)lift(performance.now()-downAt<TAP);
 else if(e.pointerType!=='touch'&&mouse&&e.button===0){mouse=false;drop()}});
canvas.addEventListener('pointercancel',e=>{if(e.pointerId===finger){finger=null;held=false;moved=false;aim(aimI,aimJ)}mouse=false});
canvas.addEventListener('contextmenu',e=>e.preventDefault());
canvas.addEventListener('wheel',e=>{e.preventDefault();if(e.deltaY)rotate()},{passive:false});
document.addEventListener('keydown',e=>{if(e.key==='Shift'&&!e.repeat)rotate()});
$('rotate').onclick=()=>rotate();
function rotate(){const k=hovered();if(k<0)return;lock=(ps[k].turn+1)%Rules.GRIDS[game.piece].length;dirty=true}
// ---------------------------------------------------------------- playing
function drop(){
 const k=hovered();if(k<0||game.over)return;
 const r=Rules.place(game,ps[k]);
 if(r.full.length===4)times.push(elapsed());
 if(r.full.length)flash={rows:r.full,trick:r.full.length===4,at:performance.now()};
 if(game.over)rest();else run();
 save();ready();if(game.over)finish()}
// Which of two games is the better: more tricks, then the earlier last trick, then the earlier one before it, and so on. (Bests kept before times were have only the game's.)
const timesOf=g=>g.times||(g.tricks?[g.ms]:[]);
function better(a,b){if(!b||a.tricks!==b.tricks)return!b||a.tricks>b.tricks;const x=timesOf(a),y=timesOf(b);for(let n=1;n<=Math.min(x.length,y.length);n++)if(x.at(-n)!==y.at(-n))return x.at(-n)<y.at(-n);return false}
const clock=ms=>{const s=Math.round(ms/1000);return Math.floor(s/60)+':'+String(s%60).padStart(2,'0')},fine=ms=>{const t=Math.floor(ms/100);return Math.floor(t/600)+':'+String(Math.floor(t/10)%60).padStart(2,'0')+'.'+t%10},many=(n,one)=>`${n} ${one}${n===1?'':'s'}`;
// A best is the most tricks, how many times that has been reached (one kept before that was counted is one), and the quickest of those games.
const best=()=>(read().best||{})[variant],title=n=>named?LEVELS[n]:many(n,'trick'),standing=b=>title(b.tricks)+(named&&b.count>1?` ×${b.count}`:'');
function finish(){
 const now={tricks:game.tricks,times,ms:spent},old=best(),up=!old||now.tricks>old.tricks,same=!up&&now.tricks===old.tricks;
 const mine=up?{...now,count:1}:same?{...better(now,old)?now:old,count:(old.count||1)+1}:old;
 if(!demo){keep(game,variant,spent);write({best:{...read().best,[variant]:mine}})}
 const higher=!demo&&up&&now.tricks>0;
 $('up').hidden=!higher;$('up').textContent=named?'Level up':'New best';$('end').classList.toggle('higher',higher);
 $('result').textContent=title(game.tricks);
 $('pips').replaceChildren(...Array.from({length:Math.min(100,most(settings))},(_,i)=>{const e=document.createElement('i');e.className=i<game.tricks?'on':'';return e}));
 const what=named?'level':'best',tricks=many(game.tricks,'trick');
 $('level').textContent=demo?tricks:higher?old?`${named?tricks+'. ':''}You were at ${standing(old)}.`:named?tricks:'':same?`Matched your ${what}: ${standing(mine)}`:`Your ${what}: ${standing(mine)}`;
 const last=b=>timesOf(b).at(-1),took=game.topped?`Topped out on piece ${game.placed}, after ${clock(spent)}`:`All ${settings.pieces} pieces in ${clock(spent)}`;
 $('detail').textContent=demo?'This ending was set up for you.':`${named&&!higher?tricks+'. ':''}${took}${game.tricks?`, last trick at ${fine(last(now))}`:''}.${same&&game.tricks?better(now,old)?' Your quickest yet.':` Your quickest: ${fine(last(mine))}.`:''}`;
 const url=new URL(location);url.searchParams.delete('demo');url.searchParams.set('seed',game.seed);
 if(demo){url.searchParams.delete('seed');url.searchParams.set('finish',settings.finish);$('link').textContent='Play a whole game'}
 $('link').href=url;$('link').parentElement.hidden=demo==='myth';$('same').hidden=!!demo;
 // The tap that ended the game may have another right behind it.
 $('end').hidden=false;$('end').classList.add('wait');setTimeout(()=>$('end').classList.remove('wait'),700);
 if(game.myth&&named)myth()}
function again(seed,link){if(demo==='myth'){location.search='';return}if(demo){begin(seed);return}const url=new URL(location);if(!link)url.searchParams.delete('seed');query.delete('seed');history.replaceState(null,'',url);begin(seed);save()}
$('again').onclick=()=>again(newSeed());
$('same').onclick=()=>again(game.seed,true);
function disarm(){clearTimeout(armed);armed=0;$('restart').textContent='New game'}
$('restart').onclick=()=>{if(armed||game.over||!game.placed){if(game.placed&&!game.over&&!demo)keep(game,variant,elapsed(),true);disarm();again(newSeed())}else{$('restart').textContent='Sure?';armed=setTimeout(disarm,2500)}};
document.addEventListener('visibilitychange',()=>{if(document.hidden){rest();save()}else run()});
addEventListener('pagehide',()=>save());
// ---------------------------------------------------------------- drawing
const g=canvas.getContext('2d'),SOLID=Blocks.solid(CELL),GHOST=Blocks.ghost(CELL),EMPTY=Blocks.empty(CELL),RED=Blocks.empty(CELL,Blocks.RED),BADGES=Blocks.COLOURS.map((_,k)=>Blocks.badge(k));
const put=(face,i,j)=>{if(i>=TOP)g.drawImage(face,j*CELL,(i-TOP)*CELL)};
function draw(now){
 for(let i=TOP;i<20;i++)for(let j=0;j<10;j++){const v=game.board[i*10+j];put(v?SOLID[v-1]:i<Rules.TOP?RED:EMPTY,i,j)}
 const k=hovered();let ending=false;
 if(k>=0){
  const cells=Rules.cellsOf(game.piece,ps[k]),r=Rules.after(game.board,game.piece,ps[k]);ending=r.topped;
  for(const[i,j]of cells){put(GHOST[game.piece],i,j);if(ending&&i>=TOP){g.fillStyle='rgba(229,83,75,.6)';g.fillRect(j*CELL,(i-TOP)*CELL,CELL-1,CELL-1)}}
  const place=(e,a,b,i,j)=>{e.setAttribute(a,j*10+'%');e.setAttribute(b,(i-TOP)/ROWS*100+'%')};
  place($('aimLine'),'x1','y1',aimI,aimJ);place($('aimLine'),'x2','y2',...centres[k]);place($('aimDot'),'cx','cy',aimI,aimJ)}
 $('aim').classList.toggle('off',k<0);
 g.fillStyle=Blocks.css(Blocks.ENDING);g.fillRect(0,CELL,240,2);
 // Where lines were cleared, fading over the board as it is now: the next piece can be placed at once.
 if(flash){const age=(now-flash.at)/(flash.trick?900:350);if(age>=1)flash=null;else{g.globalAlpha=(1-age)*(flash.trick?.9:.45);g.fillStyle=flash.trick?GOLD:'#faf3df';for(const i of flash.rows)g.fillRect(0,(i-TOP)*CELL,240,CELL);g.globalAlpha=1}}
 const trick=!!(flash&&flash.trick),left=settings.pieces-game.placed,pill=trick?'Trick!':'';
 if($('pill').textContent!==pill)$('pill').textContent=pill;$('pill').classList.toggle('trick',trick);
 const mine=demo?null:best(),coming=settings.last&&!game.over&&left<=NEAR,say=ending?'Red zone · This move ends the game':game.hope&&named?'A myth is still possible':!coming?game.over||!mine?'':`Your ${named?'level':'best'}: ${standing(mine)}`:left===1?'The last piece, and it’s long':`The last long piece is ${left-1} away`;
 if($('say').textContent!==say)$('say').textContent=say;$('say').className='say'+(ending?' warn':game.hope&&named?' hope':coming?' near':' quiet');
 $('rotate').setAttribute('aria-pressed',lock>=0);$('hint').hidden=dragged||game.over||game.moves.length>0}
function show(){
 const left=settings.pieces-game.placed,b=$('piece').getContext('2d');b.clearRect(0,0,64,32);if(!game.over)b.drawImage(BADGES[game.piece],0,0);
 $('tricks').textContent=game.tricks;$('most').textContent='/'+most(settings);$('left').textContent=left;$('longs').textContent=game.longs;$('ts').textContent=game.ts&1?'odd':'even';
 $('gone').style.width=100*game.placed/settings.pieces+'%';$('track').className='track'+(settings.last?'':' none')+(settings.last&&left<=NEAR&&!game.over?' near':'');
 $('wrap').classList.toggle('final',settings.last&&left===1&&!game.over)}
function frame(now){
 if(moved){moved=false;if(finger!==null)follow()}
 else if(finger!==null&&performance.now()-drag.last>48)drag.advance(0,0,performance.now()); // the speed decays while a finger rests
 if(held&&performance.now()-downAt>=TAP){held=false;aim(aimI,aimJ)}
 if(dirty||flash){dirty=false;draw(now)}
 requestAnimationFrame(frame)}
// ---------------------------------------------------------------- a myth
let rain=0;
function myth(){
 $('mythText').textContent=`${settings.pieces} pieces, ${game.tricks} tricks, and nothing left on the board.`;$('myth').hidden=false;
 if(matchMedia('(prefers-reduced-motion:reduce)').matches)return;
 const c=$('rain'),h=c.getContext('2d'),w=c.width=innerWidth,t=c.height=innerHeight,some=(a,b)=>a+Math.random()*(b-a);
 const drops=Array.from({length:Math.min(90,Math.round(w*t/9000))},()=>({k:Math.floor(Math.random()*7),x:some(0,w),y:some(-t*1.2,-40),v:some(.09,.26),a:some(0,6.3),s:some(-.002,.002),z:some(.6,1.3)}));let last=performance.now();
 const fall=now=>{const dt=Math.min(50,Math.max(0,now-last));last=now;h.clearRect(0,0,w,t);for(const d of drops){d.y+=d.v*dt;d.a+=d.s*dt;if(d.y>t+50){d.y=-50;d.x=some(0,w)}h.setTransform(Math.cos(d.a)*d.z,Math.sin(d.a)*d.z,-Math.sin(d.a)*d.z,Math.cos(d.a)*d.z,d.x,d.y);h.drawImage(BADGES[d.k],-32,-16)}h.setTransform(1,0,0,1,0,0);rain=requestAnimationFrame(fall)};
 rain=requestAnimationFrame(fall)}
$('mythOn').onclick=()=>{cancelAnimationFrame(rain);$('myth').hidden=true};
// ----------------------------------------------------------------
if(!demo&&!read().carried)carry();
if(demo)begin(newSeed());else if(!resume(read().game))begin(linked());
requestAnimationFrame(frame);
