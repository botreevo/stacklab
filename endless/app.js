'use strict';
const $=id=>document.getElementById(id),fmt=x=>Math.round(x).toLocaleString('en');
// ---------------------------------------------------------------- the board, as the player sees it
const GRIDS=[0x00F0,0x2222,0x00F0,0x2222,0x0660,0x0660,0x0660,0x0660,0x0E20,0x44C0,0x8E00,0x6440,0x0E80,0xC440,0x2E00,0x4460,0x06C0,0x4620,0x06C0,0x4620,0x0C60,0x2640,0x0C60,0x2640,0x0E40,0x4C40,0x4E00,0x4640];
const CELLS=GRIDS.map(g=>{const c=[];for(let k=0;k<16;k++)if(g>>(15-k)&1)c.push([k>>2,k&3]);return c});
const NAMES='IOJLSZT',WORTH=[0,40,100,300,1200],TOP=4,ROWS=16,CELL=24,RECENT=600,BUCKETS=400,QUICK=12; // rows 4 to 19 are drawn, as in the app
// The adversary's strengths. Games shorten so fast with strength that the steps near 0 are finer.
const STRENGTHS=[0,.01,.02,.03,.05,.07,.1,.15,.2,.25,.3,.4,.5,.6,.7,.8,.9,.99];
// How long a piece takes on the NES at level 29, in frames: a row a frame from the top until its rotation centre lands, one
// more to lock, a wait that is longer the higher it landed, and the clearing of lines, 17 to 20 frames there and 18.5 here.
const FPS=60.0988,CLEAR=18.5,centre=(slot,row)=>row+(slot<4?2:1),lands=m=>centre(m.slot,m.row);
const frames=m=>lands(m)+1+(m.lines?CLEAR:0)+10+2*Math.max(0,Math.ceil((18-lands(m))/4));
// The other speeds have the same fall, lock and clear, sped up, but always 40 frames a piece.
const span=m=>nes?frames(m):40;
// Where a piece is a number of frames into its turn, or null once it has locked. It falls a whole row every frame. Any
// sliding or turning under an overhang takes no time of its own: way is its path from the open sky to the landing.
function fallen(m,way,n){
 const y=Math.floor(n);if(y>lands(m))return null;if(y===lands(m))return[m.slot,m.row,m.col];
 const[slot,,col]=way.find(p=>centre(p[0],p[1])>=y),off=centre(slot,0);return[slot,y-off,col]}
const put=(b,m)=>{const c=b.slice();for(const[y,x]of CELLS[m.slot])if(m.row+y>=0)c[(m.row+y)*10+m.col+x]=1+(m.slot>>2);return c};
const fullRows=b=>{const f=[];for(let i=0;i<20;i++)if(b.subarray(i*10,i*10+10).every(v=>v))f.push(i);return f};
const blocked=(b,slot,row,col)=>CELLS[slot].some(([y,x])=>{const i=row+y,j=col+x;return j<0||j>9||i>19||i>=0&&b[i*10+j]});
const open=(b,slot,row,col)=>{for(let r=row;r>-4;r--)if(blocked(b,slot,r,col))return false;return true};
// The shortest way in: straight down if the sky is clear, else back from the landing (up, sideways, turning) to where it is.
function route(b,m){
 const base=m.slot&~3,turns=[2,1,4,4,2,2,4][m.slot>>2],end=[m.slot,m.row,m.col],q=[[end,null]],seen=new Set([end.join()]);
 for(let i=0;i<q.length;i++){const[p]=q[i];if(open(b,...p)){const path=[];for(let n=q[i];n;n=n[1])path.push(n[0]);return path}
  const t=p[0]-base;for(const n of[[p[0],p[1]-1,p[2]],[p[0],p[1],p[2]-1],[p[0],p[1],p[2]+1],[base+(t+1)%turns,p[1],p[2]],[base+(t+turns-1)%turns,p[1],p[2]]]){const k=n.join();if(n[1]>-4&&!seen.has(k)&&!blocked(b,...n)){seen.add(k);q.push([n,q[i]])}}}
 return[end]}
// ---------------------------------------------------------------- state
const nothing=()=>({pieces:0,lines:0,quads:0,points:0,searched:0});
// target and strength: what every piece so far was played for and dealt at. mixed: one of them changed during the game, so
// it counts in no total of whole games. since: what was played since the last change.
const fresh=seed=>({seed,target,strength,mixed:false,...nothing(),since:nothing(),wells:Array(10).fill(0),recent:[],whole:[],size:1,part:0,high:-99});
let config,key,saving=false,game,board,random,last=null,done={},past=[],over=false,ranks=[4,4,4,4,4,4,4],strength=0,target=40;
let picking=false,wanted=[],before=null; // the pieces picked and not yet dealt, and the risk before the last one
let plans=null,aim=-1,armed=false; // where each piece would go, the piece shown on the board, and whether a tap put it there
const none={games:0,longest:0,...nothing()},setting=(t=target,s=strength)=>t+'|'+s,tally=()=>done[setting()]||none;
let playing=false,flat=false,speed=2,nes=true,view='recent',falling=null,rateNow=0,busy=false;
const worker=new Worker('worker.js');let answer=null,refuse=null;
worker.onmessage=({data})=>{const[a,r]=[answer,refuse];answer=refuse=null;if(data.error)r(new Error(data.error));else a(data)};
worker.onerror=e=>{const r=refuse;answer=refuse=null;if(r)r(new Error(e.message||'The player could not start'))};
const post=m=>new Promise((a,r)=>{answer=a;refuse=r;worker.postMessage(m)});
// The slider's rate decides which network plays and the price of dying it is told. Answers say which rate they were played for.
const playerAt=t=>{const net=config.networks.findIndex(n=>t<=n.rates[1]),n=config.networks[net];return{net,price:n.prices[t-n.rates[0]]}};
// A network can have its own level of risk above which it stops to think. At -99 it thinks on every move.
const thinksAbove=()=>config.networks[playerAt(target).net].searchAbove??config.searchAbove,always=()=>thinksAbove()<-90;
const ask=async m=>{const t=target,r=await post({...m,...playerAt(t)});r.target=t;return r};
function unpack(buffer){const v=new DataView(buffer),out=[];for(let i=0;i<v.byteLength;i+=12){const f=v.getInt32(i+4,true);out.push({slot:v.getInt8(i),row:v.getInt8(i+1),col:v.getInt8(i+2),lines:v.getInt8(i+3),searched:f&1,over:!!(f&2),risk:Math.max(-7,v.getFloat32(i+8,true)/Math.LN10)})}return out}
// Takes in pieces that have now been shown. Only these are ever saved, so a reload replays the one it interrupted.
function commit(r){
 if(!game.pieces)({target:game.target,strength:game.strength}=r);else if(game.strength!==r.strength||game.target!==r.target){game.mixed=true;game.since=nothing();({target:game.target,strength:game.strength}=r)}
 if(r.picked)game.mixed=game.picked=true;
 before=last&&!over?last.risk:null;
 for(const m of r.moves){
  for(const x of[game,game.since]){x.pieces++;x.lines+=m.lines;x.quads+=m.lines===4;x.points+=WORTH[m.lines];x.searched+=m.searched}if(m.lines===4)game.wells[m.col+CELLS[m.slot][0][1]]++;
  game.recent.push(Math.round(m.risk*100)/100+(m.lines===4?100:0));game.high=Math.max(game.high,m.risk);
  if(++game.part===game.size){game.whole.push(Math.round(game.high*100)/100);game.part=0;game.high=-99;
   if(game.whole.length===BUCKETS){const w=[];for(let i=0;i<BUCKETS;i+=2)w.push(Math.max(game.whole[i],game.whole[i+1]));game.whole=w;game.size*=2}}
 }
 if(game.recent.length>RECENT)game.recent.splice(0,game.recent.length-RECENT);
 last=r.moves[r.moves.length-1];board=r.color;random=r.random;ranks=r.ranks;plans=r.next&&r.target===target?unpack(r.next):null;falling=null;over=r.over;
 if(over){past.unshift({seed:game.seed,target:game.target,strength:game.strength,mixed:game.mixed,pieces:game.pieces});past.length=Math.min(past.length,10);
  if(!game.mixed){const k=setting(game.target,game.strength),d=done[k]||(done[k]={...none});d.games++;d.longest=Math.max(d.longest,game.pieces);for(const k in nothing())d[k]+=game[k]}
  save()}}
const same=()=>setting(game.target,game.strength)===setting(),counts=()=>!over&&!game.mixed&&(same()||!game.pieces),total=k=>tally()[k]+(counts()?game[k]:0);
const seed=()=>crypto.getRandomValues(new Uint32Array(1))[0];
async function newGame(){game=fresh(seed());const r=await ask({begin:game.seed,peek:picking});({color:board,random,ranks}=r);plans=r.next&&r.target===target?unpack(r.next):null;over=false;last=falling=before=null;save()}
function save(){const all=JSON.stringify({game,board:Array.from(board).join(''),random,over,done,past,target,strength,pace:$('speed').value});if(!saving)return;try{localStorage.setItem(key,all)}catch{saving=false;tell('This browser won’t store the tally, so it will be lost when the page closes.')}}
const tell=s=>{$('problem').textContent=s};
// ---------------------------------------------------------------- drawing
const canvas=$('board'),chart=$('chart'),g=canvas.getContext('2d'),h=chart.getContext('2d'),SOLID=Blocks.solid(CELL),GHOST=Blocks.ghost(CELL),EMPTY=Blocks.empty(CELL),RED=Blocks.empty(CELL,Blocks.RED);
const GOLD='#fec665',INK='#b9bcc4',LINE='rgba(232,236,241,.2)',RISK='#5aa2f0',SEARCH='#5cbf5a'; // the app's graph colours
function size(c,x){const r=c.getBoundingClientRect(),d=devicePixelRatio||1,w=Math.round(r.width*d),t=Math.round(r.height*d);if(c.width!==w||c.height!==t){c.width=w;c.height=t}x.setTransform(d,0,0,d,0,0);return[r.width,r.height]}
const cell=(faces,v,x,y)=>g.drawImage(faces[v-1],Math.round(x*CELL),Math.round((y-TOP)*CELL));
const pill=(text,colour)=>{const p=$('pill');if(p.textContent!==text)p.textContent=text;p.style.color=colour||''};
// falling: {move, way, phase}. Phase is how much of its turn has passed: the fall, the lock, any clearing, then the wait for the next.
const shownPlan=()=>picking&&aim>=0&&!over&&!falling&&plans?plans[aim]:null;
function drawBoard(){
 for(let i=0;i<ROWS;i++)for(let j=0;j<10;j++)g.drawImage(i?EMPTY:RED,j*CELL,i*CELL);
 if(!board)return;
 const f=falling&&falling.phase>0?falling:null,n=f?Math.min(f.phase,1)*span(f.move):0,at=f&&fallen(f.move,f.way,n),since=f?n-lands(f.move)-1:0;
 const landed=f&&!at,clearing=landed&&f.move.lines>0&&since<CLEAR,shown=!landed?board:clearing||!f.move.lines?put(board,f.move):f.result.color,full=clearing?fullRows(shown):[];
 for(let i=TOP;i<20;i++)for(let j=0;j<10;j++){const v=shown[i*10+j];if(v)cell(SOLID,v,j,i)}
 if(at){
  for(const[y,x]of CELLS[f.move.slot])cell(GHOST,1+(f.move.slot>>2),f.move.col+x,f.move.row+y);
  for(const[y,x]of CELLS[at[0]])cell(SOLID,1+(at[0]>>2),at[2]+x,at[1]+y);
 }
 const plan=!f&&shownPlan();
 if(plan){
  for(const i of fullRows(put(board,plan))){g.fillStyle='rgba(254,198,101,.45)';g.fillRect(0,(i-TOP)*CELL,240,CELL)}
  g.strokeStyle='#fff';g.lineWidth=2;for(const[y,x]of CELLS[plan.slot]){cell(GHOST,1+(plan.slot>>2),plan.col+x,plan.row+y);g.globalAlpha=.4;cell(SOLID,1+(plan.slot>>2),plan.col+x,plan.row+y);g.globalAlpha=1;g.strokeRect((plan.col+x)*CELL+2,(plan.row+y-TOP)*CELL+2,CELL-5,CELL-5)}
 }else if(!f&&last&&!last.lines){g.strokeStyle='#fff';g.lineWidth=3;for(const[y,x]of CELLS[last.slot])g.strokeRect((last.col+x)*CELL+2.5,(last.row+y-TOP)*CELL+2.5,CELL-6,CELL-6)}
 const four=landed&&f.move.lines===4;
 // Full rows go two cells at a time, from the middle out.
 const gone=Math.floor(since/CLEAR*5)+1;
 for(const i of full){g.globalAlpha=.6;g.fillStyle=four?GOLD:'#faf3df';g.fillRect(0,(i-TOP)*CELL,240,CELL);g.globalAlpha=1;for(let j=5-gone;j<5+gone;j++)g.drawImage(EMPTY,j*CELL,(i-TOP)*CELL)}
 g.fillStyle=Blocks.css(Blocks.ENDING);g.fillRect(0,CELL,240,2);
 if(four||!f&&!flat&&speed<=QUICK&&last&&last.lines===4)pill(Say.flash,GOLD);else if(over)pill('Game over','#ef6b63');else if(f&&f.move.searched&&!flat&&!always())pill('Thinking','#71c8ce');else pill('')}
const LO=-7,AX=54,PAD=5;
function drawChart(){
 const[w,t]=size(chart,h),bottom=t-(view==='recent'?16:8),y=v=>8+(bottom-8)*(1-(Math.max(LO,v)-LO)/-LO);h.clearRect(0,0,w,t);
 h.font='11px RallyText,sans-serif';h.textBaseline='middle';h.textAlign='right';for(const[v,s]of[[0,'100%'],[-2,'1%'],[-4,'1 in 10k'],[-6,'1 in 1M']]){h.fillStyle=LINE;h.fillRect(AX,y(v)-.5,w-AX-PAD,1);h.fillStyle=INK;h.fillText(s,AX-4,y(v))}
 if(!game)return;
 // it searches above this line
 if(!always()){const mark=y(config.searchAbove/Math.LN10);h.strokeStyle=SEARCH;h.setLineDash([3,4]);h.lineWidth=1;h.beginPath();h.moveTo(AX,mark);h.lineTo(w-PAD,mark);h.stroke();h.setLineDash([])}
 const recent=view==='recent',data=recent?game.recent:game.part?[...game.whole,game.high]:game.whole,n=recent?RECENT:Math.max(data.length,2),x=i=>AX+(w-AX-PAD)*(recent?i+n-data.length:i)/(n-1);
 h.strokeStyle=RISK;h.lineWidth=1.3;h.beginPath();data.forEach((v,i)=>h[i?'lineTo':'moveTo'](x(i),y(v>50?v-100:v)));h.stroke();
 if(recent){h.fillStyle=GOLD;data.forEach((v,i)=>{if(v>50)h.fillRect(x(i)-.6,bottom+3,1.2,10)})}}
const chance=r=>{const p=10**r;return p>=.0995?Math.round(p*100)+'%':p>=.001?(p*100).toPrecision(2)+'%':'1 in '+Number((1/p).toPrecision(2)).toLocaleString('en')};
const percent=(a,b)=>b?(100*a/b).toFixed(1)+'%':'–',ofMax=(points,pieces)=>percent(points,120*pieces); // all Tetrises: 1,200 points for every 10 pieces
function said(){
 const p=shownPlan();
 if(p)return(p.over?`${NAMES[aim]} would end the game.`:`${NAMES[aim]}${last?`: risk ${chance(last.risk)} to ${chance(p.risk)}`:` would go here`}${p.lines===4?`, a ${Say.one}`:p.lines?`, clears ${p.lines} line${p.lines>1?'s':''}`:''}.`)+(armed?' Tap again to place it.':'');
 return over?'It topped out. Pick a piece to start another game.':aim>=0&&!falling&&!plans?'Thinking…':before!=null&&last&&!falling?`Its risk went from ${chance(before)} to ${chance(last.risk)}.`:'Pick the piece it has to place next.'}
function drawNumbers(){
 const now=falling?falling.move:last,since=game.since;
 $('pieces').textContent=fmt(game.pieces);$('quads').textContent=fmt(game.quads);$('rate').textContent=percent(4*since.quads,since.lines);$('ppp').innerHTML=ofMax(since.points,since.pieces)+'<small>of the maximum</small>';
 $('risk').textContent=now?chance(now.risk):'–';$('risk').className=now&&now.risk>-2?'hot':'';
 const searching=now&&now.searched&&!flat&&speed<=QUICK;$('search').innerHTML=percent(since.searched,since.pieces)+`<small>${searching?'yes, this move':'of moves'}</small>`;$('search').className=searching?'on':'';
 $('play').textContent=playing?'Pause':'Play';$('step').disabled=playing||busy;$('flat').setAttribute('aria-pressed',flat);$('speed').disabled=flat;
 $('speedOut').textContent=flat?(playing&&rateNow?fmt(Number(rateNow.toPrecision(2)))+' pieces/s':'flat out'):nes?'NES level 29':speed+' pieces/s';
 const rows=[['Pieces',fmt(since.pieces),fmt(total('pieces'))],['Lines',fmt(since.lines),fmt(total('lines'))],[Say.Many,fmt(since.quads),fmt(total('quads'))],[Say.Rate,percent(4*since.quads,since.lines),percent(4*total('quads'),total('lines'))],
  ['Score, % of maximum',ofMax(since.points,since.pieces),ofMax(total('points'),total('pieces'))],['Games topped out',over?'1':'0',fmt(tally().games)],['Longest game','',fmt(Math.max(tally().longest,counts()?game.pieces:0))]];
 $('rows').innerHTML=rows.map(r=>`<tr><th scope="row">${r[0]}</th><td>${r[1]}</td><td>${r[2]}</td></tr>`).join('');
 $('thisHead').textContent=game.since.pieces<game.pieces?`Since ${game.target}%`:'This game';$('allHead').textContent=`Games at ${target}%${strength?', dial '+strength:''}`;
 $('mixed').textContent=game.picked?'You picked pieces in this game, so it won’t count in any total.':game.mixed?`A setting changed during this game, so it won’t count as a game at either one. Its ${Say.rate} is counted from the last change.`:game.pieces&&!same()?`If this game goes on at the new setting, it won’t count as a game at either one, and its ${Say.rate} starts again from there.`:'Only games played at one setting from start to finish count on the right.';
 $('fresh').hidden=!game.mixed;$('pick').setAttribute('aria-pressed',picking);
 $('change').textContent=said();[...$('picker').children].forEach((b,k)=>b.classList.toggle('aimed',k===aim));
 $('past').textContent=`This game’s seed is ${game.seed}.`+(past.length?' Last to top out: '+past.slice(0,5).map(p=>`${fmt(p.pieces)} pieces (${p.mixed?'not counted':`at ${p.target}%${p.strength?', dial '+p.strength:''}`})`).join(', ')+'.':'')}
// Where this game's Tetrises were made, by the column the I piece went down.
const wells=Array.from({length:10},(_,k)=>{const d=document.createElement('div'),b=document.createElement('div'),i=document.createElement('i'),t=document.createElement('span');b.className='bar';b.append(i);t.textContent=k+1;d.append(b,t);$('wells').append(d);return[d,i]});
function drawWells(){const n=game.wells.reduce((a,b)=>a+b),top=Math.max(...game.wells,1);wells.forEach(([d,i],k)=>{i.style.height=game.wells[k]/top*100+'%';d.title=`Column ${k+1}: ${fmt(game.wells[k])}`});
 const best=game.wells.indexOf(top);$('wellNote').textContent=!n?'None yet.':`Column ${best+1} has the most: ${fmt(top)} of ${fmt(n)}.`+(n<game.quads?` The ${fmt(game.quads-n)} made before this chart was added aren’t counted.`:'');$('wells').setAttribute('aria-label',Say.Many+' in this game by column, left to right: '+game.wells.map(fmt).join(', '))}
// The odds of the piece after the one now falling.
const bars=NAMES.split('').map((n,k)=>{const d=document.createElement('div'),b=document.createElement('div'),i=document.createElement('i'),t=document.createElement('span');b.className='bar';i.style.background=Blocks.css(Blocks.COLOURS[k]);b.append(i);d.append(b,Blocks.badge(k),t);$('odds').append(d);return[i,t]});
function drawOdds(){const now=falling?falling.result.ranks:ranks;bars.forEach(([i,t],k)=>{const p=(1+strength*(now[k]-4)/3)/7,s=(100*p).toFixed(p<.0995?1:0)+'%';if(t.textContent!==s){t.textContent=s;i.style.height=p*7/2*100+'%'}})}
const draw=()=>{drawBoard();drawOdds();if(game){drawNumbers();drawWells();drawChart()}};
// ---------------------------------------------------------------- playing. A hidden tab gets no frames, so it stops by itself.
const frame=()=>new Promise(requestAnimationFrame);
async function get(pieces,ms){const at=strength,r=await ask({run:pieces,ms,strength:at,peek:picking});r.strength=at;r.moves=unpack(r.moves);return r}
async function run(){
 if(busy)return;busy=true;
 try{
  let then=await frame(),owed=0,saved=then;
  while(playing){
   if(over){draw();const until=performance.now()+2500;while(playing&&performance.now()<until)await frame();if(!playing)break;await newGame()}
   if(flat||speed>QUICK){
    if(falling)commit(falling.result);else{
     const t0=performance.now();let r=null;
     if(flat)r=await get(1e9,60);else if((owed=Math.min(owed,speed/4))>=1){r=await get(Math.floor(owed));owed-=r.n}
     if(r){commit(r);const s=r.n/(performance.now()-t0)*1000;rateNow=rateNow?rateNow*.9+s*.1:s}}
   }else{
    if(!falling){const r=await get(1);falling={result:r,move:r.moves[0],way:route(board,r.moves[0]),phase:.001}}
    else if(falling.phase>=1){const left=(falling.phase-1)/pace(falling.move);commit(falling.result);if(!over){const r=await get(1);falling={result:r,move:r.moves[0],way:route(board,r.moves[0]),phase:Math.max(.001,Math.min(left*pace(r.moves[0]),.5))}}}
   }
   draw();const t=await frame(),dt=Math.min(.1,(t-then)/1000);then=t;owed+=dt*speed;if(falling)falling.phase+=dt*pace(falling.move);
   if(t-saved>2000){save();saved=t}
  }
 }catch(e){playing=false;tell(e.message)}
 busy=false;save();draw()}
function toggle(){if(!game)return;setPicking(false);playing=!playing;rateNow=0;if(playing)run();draw()}
function setDial(){strength=STRENGTHS[+$('dial').value];$('dialOut').textContent=strength||'off';
 $('dialNote').textContent=strength?`Another network judges which pieces would hurt this board most. The worst is dealt ${Number(((1+strength)/(1-strength)).toPrecision(3))} times as often as the best.`:'Off: every piece is equally likely. Turn it up to be dealt more of the pieces that hurt.';if(game)draw()}
// You pick: hovering over a piece, or a first tap, shows where the network would put it. A click, a key or a second tap deals it.
function look(k,tapped=false){if(k===aim&&tapped===armed)return;aim=k;armed=tapped;if(game)draw()}
async function setPicking(on){
 if(picking===on)return;
 picking=on;wanted=[];aim=-1;armed=false;if(on)playing=flat=false;document.body.classList.toggle('picking',on);$('picker').hidden=$('change').hidden=!on;draw();
 if(on)replan()}
// Asks where each piece would go, again if the slider moves meanwhile.
async function replan(){
 while(busy)await frame();
 if(!picking||plans)return;
 busy=true;try{if(falling)commit(falling.result);while(!over&&!plans){const r=await ask({peek:true});if(r.target===target)plans=unpack(r.next)}}catch(e){tell(e.message)}
 busy=false;draw();if(playing)run();else if(wanted.length)deal()}
// The slider: the next piece the network places is played for the new rate.
function setTarget(){
 target=+$('target').value;$('targetOut').textContent=target+'%';
 const e=estimate(target);$('estimate').textContent=e?`${strength?'With ordinary pieces, about':'About'} ${million(+e[0].toPrecision(2))} ${Say.many} a game, ${lasts(e[0],target)} at NES level 29 speed, ${e.guess?'a guess between measured rates':'estimated'}`:Say.Many+' a game: not measured at this rate';
 plans=null;if(game&&picking)replan();
 if(game)draw()}
async function deal(){
 if(busy)return;busy=true;
 try{
  while(picking&&wanted.length){
   if(falling)commit(falling.result);
   if(over)await newGame();
   const b=board,r=await ask({pick:wanted.shift(),peek:true});r.moves=unpack(r.moves);r.picked=true;r.strength=game.pieces?game.strength:strength;
   falling={result:r,move:r.moves[0],way:route(b,r.moves[0]),phase:.001};let then=await frame();
   while(falling.phase<1){draw();const t=await frame();falling.phase+=Math.min(.1,(t-then)/1000)*(nes?pace(falling.move):Math.max(2,Math.min(QUICK,wanted.length?QUICK:speed)));then=t}
   commit(r);if(over)wanted=[]; // so that a run of taps doesn't hurry past the end
   draw()
  }
 }catch(e){tell(e.message)}
 busy=false;save();draw();if(playing)run();else if(picking&&!plans&&!over)replan()}
function pick(k){if(!picking||!game||wanted.length>=20)return;wanted.push(k);deal()}
async function step(){if(busy||playing||!game)return;busy=true;try{if(falling)commit(falling.result);else if(over)await newGame();else commit(await get(1))}catch(e){tell(e.message)}busy=false;save();draw();if(playing)run()}
// Below 0 the speed slider is at the NES's pace.
const pace=m=>nes?FPS/frames(m):speed;
function setSpeed(){const v=+$('speed').value;nes=v<0;speed=2*Math.pow(250,Math.max(0,v)/100);speed=speed<10?Math.round(speed*2)/2:Math.round(speed);if(game)draw()}
function goFlat(){if(!game)return;setPicking(false);flat=!flat;rateNow=0;if(flat&&!playing)toggle();else draw()}
const show=v=>{view=v;$('recent').setAttribute('aria-pressed',v==='recent');$('whole').setAttribute('aria-pressed',v==='whole');drawChart()};
$('play').onclick=toggle;$('step').onclick=step;$('pick').onclick=()=>setPicking(!picking);
NAMES.split('').forEach((n,k)=>{const b=document.createElement('button');b.setAttribute('aria-label','Deal '+n);b.append(Blocks.badge(k));
 // How a click was made decides what it does, not the size of the screen. A click with no pointer behind it came from the keyboard.
 let by='';b.onpointerdown=e=>{by=e.pointerType};
 b.onpointerenter=e=>{if(e.pointerType==='mouse')look(k)};b.onpointerleave=e=>{if(e.pointerType==='mouse'&&aim===k)look(-1)};
 b.onfocus=()=>{if(b.matches(':focus-visible'))look(k)};b.onblur=()=>{if(aim===k&&!armed)look(-1)};
 b.onclick=async e=>{
  if(!e.detail||by==='mouse')return pick(k);
  if(busy)return look(k,true); // it can't have been seen yet
  if(over){busy=true;try{await newGame()}catch(e){tell(e.message)}busy=false;save();aim=-1;return look(k,true)}
  if(armed&&aim===k&&plans){look(-1);pick(k)}else look(k,true)};
 $('picker').append(b)});
addEventListener('pointerdown',e=>{if(armed&&!$('picker').contains(e.target))look(-1)});
$('flat').onclick=goFlat;$('speed').oninput=setSpeed;$('dial').max=STRENGTHS.length-1;$('dial').oninput=()=>{setDial();setTarget()};$('target').oninput=setTarget;$('recent').onclick=()=>show('recent');$('whole').onclick=()=>show('whole');
// Carries on with the game this browser kept, or starts one.
async function take(){
 let old=null;try{old=JSON.parse(saving?localStorage.getItem(key):null)}catch{}
 if(old?.board?.length!==200)old=null;
 if(old){$('target').value=old.target;$('dial').value=Math.max(0,STRENGTHS.indexOf(old.strength));if(old.pace!=null)$('speed').value=old.pace}
 setSpeed();setDial();setTarget();
 const at=old||{game:fresh(seed()),done:{},past:[],over:false},r=await ask(old?{restore:{color:Uint8Array.from(old.board,Number),random:old.random}}:{begin:at.game.seed});
 ({game,done,past,over}=at);({color:board,random,ranks}=r);describe();save()}
const million=x=>{const n=Number(x.toPrecision(3));return n>=1e6?n/1e6+' million':fmt(n)};
// Estimated Tetrises a game at a rate, with the estimates' 95% range and the pieces, between the rates it was measured at and never past them.
// Where one network hands over to the next, it reads across the gap between their measured rates and says so.
function estimate(t){
 const l=config.networks.flatMap((n,k)=>n.lives.map(x=>[...x,k])),i=l.findIndex((x,i)=>i&&l[i-1][0]<=t&&t<=x[0]);if(i<0)return null;
 const[a,b]=[l[i-1],l[i]],f=(t-a[0])/(b[0]-a[0]);return Object.assign(a.slice(1,5).map((x,k)=>x*(b[k+1]/x)**f),{guess:a[5]!==b[5]})}
// How long a game with that many Tetrises lasts at the NES's pace. A piece is a tenth of a Tetris's worth of cells.
function lasts(tetrises,t){
 const p=config.networks[playerAt(t).net].nes,i=Math.max(1,p.findIndex(x=>t<=x[0])),[a,b]=[p[i-1],p[i]],perSecond=a[1]+(b[1]-a[1])*(t-a[0])/(b[0]-a[0]),days=tetrises/(t/100*.1)/perSecond/86400;
 return'about '+(days<2?+(days*24).toPrecision(2)+' hours':days<600?+days.toPrecision(2)+' days':+(days/365.25).toPrecision(2)+' years')}
async function restart(){playing=false;while(busy)await frame();busy=true;try{await newGame()}catch(e){tell(e.message)}busy=false;draw()}
$('fresh').onclick=restart;$('reset').onclick=async()=>{if(!confirm('Clear every game counted in this browser, at every setting?'))return;playing=false;while(busy)await frame();done={};past=[];await restart()};
addEventListener('keydown',e=>{if(e.ctrlKey||e.metaKey||e.altKey)return;const k=e.key,on=e.target;
 if(k===' '){if(on.tagName==='BUTTON')return;toggle()}else if(on.type==='range')return;else if(picking&&NAMES.includes(k.toUpperCase()))pick(NAMES.indexOf(k.toUpperCase()));else if(k==='ArrowRight')step();else if(k==='f'||k==='F')goFlat();
 else if((k==='ArrowUp'||k==='ArrowDown')&&!flat){$('speed').value=+$('speed').value+(k==='ArrowUp'?5:-5);setSpeed()}else return;e.preventDefault()});
addEventListener('visibilitychange',()=>{if(document.hidden)save()});addEventListener('pagehide',save);addEventListener('resize',()=>draw());
// ---------------------------------------------------------------- starting
function describe(){
 const c=config.checked,lives=config.networks.flatMap(n=>n.lives);
 const p=[`A small network plays, and it never knows which piece comes next. When a board looks risky it stops to think, and above ${config.networks[0].rates[1]}% it thinks on every move: it takes its ${config.searchTop} best landings and scores each by how well it could play all seven pieces that might follow, treating them as equally likely, whatever the dial says. A game ends when a column is above 15 rows once lines have cleared, and then the next one starts.`,
  `<strong>Target ${Say.rate}</strong> is the share of its cleared lines that it should clear four at a time. A larger network plays up to ${config.networks[0].rates[1]}%, and a smaller one that thinks on every move plays above it. They were trained where only ${Say.many} score, and told how many of them dying would cost, from as few as 3 to as many as ${million(config.networks[0].high/1200)}. The slider picks the cost that gives the rate you ask for: the more dying costs, the more often it takes the safe landing instead. You can move it during a game. The rate is a long-run average, so a few hundred pieces will wander from it.`,
  `<strong>${Say.Many} a game are estimates.</strong> Games this long are too rare to count, so they come from replaying risky moments many times, with the thinking on and ordinary pieces: ${lives.filter((l,i)=>!i||l[1]!==lives[i-1][1]).map(l=>{const m=lives.findLast(x=>x[1]===l[1]);return`${million(+l[1].toPrecision(2))} at ${Math.round(l[0])}${m===l?'':' to '+Math.round(m[0])}% (${million(+l[2].toPrecision(2))} to ${million(+l[3].toPrecision(2))})`}).join(', ')}. The ranges are 95% and a little narrow. The page fills in between those rates and says nothing beyond them. Your own tally won’t settle this: at most rates one average game is millions of pieces or more.`,
  `<strong>NES level 29 speed</strong> is an estimate of the original game’s timing: a piece falls a row a frame, 60 a second, and locks. Any lines clear, and then there is a short wait, longer the higher it landed. That is a little under two pieces a second. It assumes every landing can be reached in time, which a player there often couldn’t do. The NES also deals its pieces with slightly different odds.`,
  `<strong>The risk line is the network’s own opinion</strong> after each piece, and it runs too low, most of all on calm boards. Read the ups and downs, not the exact numbers. Above the green dashed line it stops to think. At rates where it thinks on every move there is no line.`,
  `<strong>Unkind pieces.</strong> Another network, trained only to survive, ranks the seven pieces for each board. No piece is ever blocked: the dial makes the worst up to twice as common as normal and the best as rare as one in 700. The player wasn’t trained for unkind pieces, so it falls short of its target rate with them.`,
  `<strong>You pick.</strong> You can choose the pieces yourself, one at a time, and hand back to chance whenever you like. Hover over a piece, or tap it once, to see exactly where the network would put it. It never learns that you looked: it still finds out what each piece is only when it is dealt.`,
  `<strong>The maximum score</strong> is what clearing every line in a ${Say.one} would earn: 120 points a piece.`,
  `Everything runs on your device. It stops while the tab is hidden, and flat out it uses one processor core and more battery.`];
 if(c.pieces)p.push(`<strong>Checked.</strong> With the thinking on, over ${million(c.ratePieces)} pieces each, it made ${c.rates.map(([t,r])=>`${r}% when asked for ${t}%`).join(', ')}. Above that, over ${fmt(c.highPieces)} pieces each, it made ${c.highs.map(([t,r])=>`${r}% for ${t}%`).join(', ')}. The program on this page made exactly the same moves as a native build of the same code over ${fmt(c.pieces)} pieces, and over ${fmt(c.pieces)} more with the dial at ${c.dial}. The program that trained the larger network adds up its numbers in a different order. Asked about the same ${fmt(c.trainerPieces)} boards, it chose differently on ${c.differ?fmt(c.differ):'none of them'}.`);
 $('marks').textContent='';
 for(const k of config.marks){const e=document.createElement('span');let i=0;while(i<STRENGTHS.length-2&&STRENGTHS[i+1]<k.at)i++;e.style.left=(i+(k.at-STRENGTHS[i])/(STRENGTHS[i+1]-STRENGTHS[i]))/(STRENGTHS.length-1)*100+'%';e.textContent=k.label;$('marks').append(e)}
 $('notes').innerHTML='<h2>About</h2>'+p.map(x=>`<p>${x}</p>`).join('')}
(async()=>{
 setSpeed();draw();document.fonts.ready.then(draw);
 try{
  ({config}=await post({load:true}));key='stacklab-endless:'+config.id;target=config.start;const all=config.networks;$('target').min=all[0].rates[0];$('target').max=all[all.length-1].rates[1];$('target').value=target;
  // One tab at a time keeps the tally, so that two can't overwrite each other.
  // A page being reloaded may take a moment to let go.
  const own=()=>new Promise(ok=>{navigator.locks.request('stacklab-endless',{ifAvailable:true},lock=>{ok(!!lock);return lock?new Promise(()=>{}):undefined}).catch(()=>ok(true))});
  saving=!navigator.locks;for(let i=0;i<6&&!saving;i++)if(!(saving=await own()))await new Promise(r=>setTimeout(r,200));
  if(!saving)tell('This demo is open in another tab, which is keeping the tally. Games here won’t be saved.');
  await take();for(const id of['target','play','step','flat','pick','reset'])$(id).disabled=false;draw();
 }catch(e){tell('The player could not start: '+e.message+'. It needs a browser from about 2023 or later.')}
})();
