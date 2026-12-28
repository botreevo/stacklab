'use strict';
const $=id=>document.getElementById(id),fmt=x=>Math.round(x).toLocaleString('en');
const NAMES='IOJLSZT',TOP=4,ROWS=16,RECENT=600,BUCKETS=400,QUICK=12; // rows 4 to 19 are drawn
// The adversary's strengths. Games shorten so fast with strength that the steps near 0 are finer.
const STRENGTHS=[0,.01,.02,.03,.05,.07,.1,.15,.2,.25,.3,.4,.5,.6,.7,.8,.9,.99];
// Pieces a second at the slowest, one every 0.53 seconds, and the most the slider goes to.
const PACE=1.89,MOST=500;
const put=(b,m)=>{const c=b.slice();for(const[i,j]of cellsOf(m))if(i>=0)c[i*10+j]=1+(m.slot>>2);return c};
const fullRows=b=>{const f=[];for(let i=0;i<20;i++)if(b.subarray(i*10,i*10+10).every(v=>v))f.push(i);return f};
// ---------------------------------------------------------------- state
// wells and points are no longer shown. They are kept so that the page's previous version can still read a saved game.
const nothing=()=>({pieces:0,lines:0,quads:0,points:0,deep:0}),WORTH=[0,40,100,300,1200];
// target and strength: what every piece so far was played for and dealt at. mixed: one of them changed during the game, so
// it counts in no total of whole games. since: what was played since the last change.
const fresh=seed=>({seed,target,strength,mixed:false,...nothing(),since:nothing(),wells:Array(10).fill(0),recent:[],whole:[],size:1,part:0,high:-99});
let config,key,saving=false,game,board,pieces,random,last=null,done={},past=[],over=false,ranks=[4,4,4,4,4,4,4],strength=0,target=40;
let picking=false,wanted=[],before=null; // the pieces picked and not yet dealt, and the risk before the last one
let plans=null,aim=-1,armed=false; // where each piece would go, the piece shown on the board, and whether a tap put it there
const none={games:0,longest:0,...nothing()},setting=(t=target,s=strength)=>t+'|'+s,tally=()=>done[setting()]||none;
// turn: the piece being placed, {result, move, path, phase}. Phase is how much of its time has passed. dot: where the aim was left.
// flash: the rows that have just been cleared, fading over the board as it is now.
let playing=false,flat=false,speed=PACE,view='recent',turn=null,rateNow=0,busy=false,dot=[11,5],flash=null;
const begin=r=>{const m=r.moves[0];turn={result:r,move:m,path:Aim.plan(board,m,dot),phase:0}};
// Places the piece in hand, and remembers what was cleared.
function finish(){const{move,path,result}=turn;dot=Aim.at(path,1).dot;if(move.lines)flash={rows:fullRows(put(board,move)),trick:move.lines===4,at:performance.now()};commit(result)}
const worker=new Worker('worker.js');let answer=null,refuse=null;
worker.onmessage=({data})=>{const[a,r]=[answer,refuse];answer=refuse=null;if(data.error)r(new Error(data.error));else a(data)};
worker.onerror=e=>{const r=refuse;answer=refuse=null;if(r)r(new Error(e.message||'The player could not start'))};
const post=m=>new Promise((a,r)=>{answer=a;refuse=r;worker.postMessage(m)});
// The slider's rate decides which of the players in player.json plays, the price of dying it is told, and how it thinks. Answers say which rate they were played for.
const netAt=t=>config.networks.findIndex(n=>t<=n.rates[1]);
const playerAt=t=>{const net=netAt(t),n=config.networks[net],[price,twoAbove,allAbove]=n.settings[t-n.rates[0]];return{net,price,twoAbove,allAbove}};
// What a stop on the slider is called: its rate, unless the network can only come near that (plays in player.json).
const named=t=>(config.networks[netAt(t)].plays?.[t]??t)+'%';
// A player's files are fetched when the slider first asks for it, while the game goes on, and go to it with the first question for it. Players may share a file, which is fetched once.
const files=[],known=[],coming=[],kept={};
function fetchNet(k){
 if(known[k]||files[k])return;
 return coming[k]||(coming[k]=getNet(k).finally(()=>{coming[k]=null}))}
async function getNet(k){
 const n=config.networks[k],get=async f=>{if(kept[f])return kept[f];const r=await fetch(f);if(!r.ok)throw new Error(f+' is missing');return kept[f]=await r.arrayBuffer()},[network,pruner]=await Promise.all([n.network,n.pruner].map(get));files[k]={network,pruner}}
const ask=async m=>{const t=target,at=playerAt(t),give=known[at.net]?null:files[at.net],r=await post({...m,...at,...give&&{files:give}});if(give){known[at.net]=true;files[at.net]=null}r.target=t;return r};
function unpack(buffer){const v=new DataView(buffer),out=[];for(let i=0;i<v.byteLength;i+=12){const f=v.getInt32(i+4,true);out.push({slot:v.getInt8(i),row:v.getInt8(i+1),col:v.getInt8(i+2),lines:v.getInt8(i+3),deep:f&1,over:!!(f&2),risk:Math.max(-7,v.getFloat32(i+8,true)/Math.LN10)})}return out}
// Takes in pieces that have now been shown. Only these are ever saved, so a reload replays the one it interrupted.
function commit(r){
 if(!game.pieces)({target:game.target,strength:game.strength}=r);else if(game.strength!==r.strength||game.target!==r.target){game.mixed=true;game.since=nothing();({target:game.target,strength:game.strength}=r)}
 if(r.picked)game.mixed=game.picked=true;
 before=last&&!over?last.risk:null;
 for(const m of r.moves){pieces.add(cellsOf(m));
  for(const x of[game,game.since]){x.pieces++;x.lines+=m.lines;x.quads+=m.lines===4;x.points+=WORTH[m.lines];x.deep+=m.deep}if(m.lines===4)game.wells[m.col+CELLS[m.slot][0][1]]++;
  game.recent.push(Math.round(m.risk*100)/100+(m.lines===4?100:0));game.high=Math.max(game.high,m.risk);
  if(++game.part===game.size){game.whole.push(Math.round(game.high*100)/100);game.part=0;game.high=-99;
   if(game.whole.length===BUCKETS){const w=[];for(let i=0;i<BUCKETS;i+=2)w.push(Math.max(game.whole[i],game.whole[i+1]));game.whole=w;game.size*=2}}
 }
 if(game.recent.length>RECENT)game.recent.splice(0,game.recent.length-RECENT);
 last=r.moves[r.moves.length-1];board=r.color;pieces.guess(board);random=r.random;ranks=r.ranks;plans=r.next&&r.target===target?unpack(r.next):null;turn=null;over=r.over;
 if(over){past.unshift({seed:game.seed,target:game.target,strength:game.strength,mixed:game.mixed,pieces:game.pieces});past.length=Math.min(past.length,10);
  if(!game.mixed){const k=setting(game.target,game.strength),d=done[k]||(done[k]={...none});d.games++;d.longest=Math.max(d.longest,game.pieces);for(const k in nothing())d[k]+=game[k]}
  save()}}
const same=()=>setting(game.target,game.strength)===setting(),counts=()=>!over&&!game.mixed&&(same()||!game.pieces),total=k=>tally()[k]+(counts()?game[k]:0);
const seed=()=>crypto.getRandomValues(new Uint32Array(1))[0];
async function newGame(){game=fresh(seed());const r=await ask({begin:game.seed,peek:picking});({color:board,random,ranks}=r);pieces=new Paper.Pieces(board);plans=r.next&&r.target===target?unpack(r.next):null;over=false;last=turn=before=flash=null;save()}
function save(){const all=JSON.stringify({game,board:Array.from(board).join(''),ids:Array.from(pieces.ids),random,over,done,past,target,strength,pace:$('speed').value});if(!saving)return;try{localStorage.setItem(key,all)}catch{saving=false;tell('This browser won’t store the tally, so it will be lost when the page closes.')}}
const tell=s=>{$('problem').textContent=s};
// ---------------------------------------------------------------- drawing
const chart=$('chart'),h=chart.getContext('2d'),sheet=Paper.onto($('board'));
const GOLD='#8a5a08',INK='#655539',LINE='#c9b28499',RISK='#30261b';
function size(c,x){const r=c.getBoundingClientRect(),d=devicePixelRatio||1,w=Math.round(r.width*d),t=Math.round(r.height*d);if(c.width!==w||c.height!==t){c.width=w;c.height=t}x.setTransform(d,0,0,d,0,0);return[r.width,r.height]}
const pill=(text,trick)=>{const p=$('pill');if(p.textContent!==text)p.textContent=text;p.classList.toggle('trick',!!trick)};
const shownPlan=()=>picking&&aim>=0&&!over&&!turn&&plans?plans[aim]:null;
function drawBoard(){
 sheet.begin(board,pieces);if(!board)return;
 if(flash){const age=(performance.now()-flash.at)/(flash.trick?900:350);if(age>=1||flat||speed>QUICK)flash=null;else sheet.rows(flash.rows,flash.trick,(1-age)*(flash.trick?.9:.6))}
 const plan=shownPlan(),aimed=turn?Aim.at(turn.path,turn.phase):plan?{landing:plan}:null;
 if(plan)sheet.rows(fullRows(put(board,plan)),true,.45);
 if(aimed)sheet.landing(aimed.landing.slot>>2,cellsOf(aimed.landing),aimed.landing.over);
 if(aimed?.dot)sheet.dot(aimed.dot,aimed.centre);
 if(over)pill('Game over');else if(flash?.trick)pill('Trick!',true);else if(turn&&turn.move.deep&&!flat)pill('Thinking');else pill('')}
const LO=-7,AX=54,PAD=5;
function drawChart(){
 if(!$('risks').open)return;
 const[w,t]=size(chart,h),bottom=t-(view==='recent'?16:8),y=v=>8+(bottom-8)*(1-(Math.max(LO,v)-LO)/-LO);h.clearRect(0,0,w,t);
 h.font='500 11px Text,sans-serif';h.textBaseline='middle';h.textAlign='right';for(const[v,s]of[[0,'100%'],[-2,'1%'],[-4,'1 in 10k'],[-6,'1 in 1M']]){h.fillStyle=LINE;h.fillRect(AX,y(v)-.5,w-AX-PAD,1);h.fillStyle=INK;h.fillText(s,AX-4,y(v))}
 if(!game)return;
 const recent=view==='recent',data=recent?game.recent:game.part?[...game.whole,game.high]:game.whole,n=recent?RECENT:Math.max(data.length,2),x=i=>AX+(w-AX-PAD)*(recent?i+n-data.length:i)/(n-1);
 h.strokeStyle=RISK;h.lineWidth=1.3;h.beginPath();data.forEach((v,i)=>h[i?'lineTo':'moveTo'](x(i),y(v>50?v-100:v)));h.stroke();
 if(recent){h.fillStyle=GOLD;data.forEach((v,i)=>{if(v>50)h.fillRect(x(i)-.6,bottom+3,1.2,10)})}}
const chance=r=>{const p=10**r;return p>=.0995?Math.round(p*100)+'%':p>=.001?(p*100).toPrecision(2)+'%':'1 in '+Number((1/p).toPrecision(2)).toLocaleString('en')};
const percent=(a,b)=>b?(100*a/b).toFixed(1)+'%':'–';
function said(){
 const p=shownPlan();
 if(p)return(p.over?`${NAMES[aim]} would end the game.`:`${NAMES[aim]}${last?`: risk ${chance(last.risk)} to ${chance(p.risk)}`:' would go here'}${p.lines===4?', a trick':p.lines?`, clears ${p.lines} line${p.lines>1?'s':''}`:''}.`)+(armed?' Tap again to place it.':'');
 return over?'The game is over. Pick a piece to start another.':aim>=0&&!turn&&!plans?'Thinking…':before!=null&&last&&!turn?`Its risk went from ${chance(before)} to ${chance(last.risk)}.`:'Pick the piece it has to place next.'}
const text=(id,s)=>{if($(id).textContent!==s)$(id).textContent=s};
function drawNumbers(){
 const now=turn?turn.move:last,since=game.since,all=tally().games;
 text('pieces',fmt(game.pieces));text('quads',fmt(game.quads));text('rate',percent(4*since.quads,since.lines));text('risk',now?chance(now.risk):'–');$('risk').className=now&&now.risk>-2?'hot':'';
 text('search',`The network’s own opinion after each piece. It runs too low, so read the ups and downs. The riskiest moves are thought through one piece deeper${since.pieces?`: ${fmt(since.deep)} so far`:''}.`);
 text('play',playing?'Pause':'Play');$('flat').setAttribute('aria-pressed',flat);$('speed').disabled=flat;
 text('speedOut',(flat?playing&&rateNow?fmt(Number(rateNow.toPrecision(2))):'as many as it can':speed<10?speed.toFixed(1):fmt(speed))+' pieces a second');
 text('games',fmt(all)+(all===1?' game':' games'));sayEstimate();
 const rows=[['Pieces',fmt(since.pieces),fmt(total('pieces'))],['Tricks',fmt(since.quads),fmt(total('quads'))],['Trick rate',percent(4*since.quads,since.lines),percent(4*total('quads'),total('lines'))],['Longest game','',fmt(Math.max(tally().longest,counts()?game.pieces:0))+' pieces'],['Games ended',over?'1':'0',fmt(all)]];
 const html=rows.map(r=>`<tr><th scope="row">${r[0]}</th><td>${r[1]}</td><td>${r[2]}</td></tr>`).join('');if(html!==drawNumbers.was)$('rows').innerHTML=drawNumbers.was=html;
 text('thisHead',game.since.pieces<game.pieces?`Since ${named(game.target)}`:'This game');text('allHead',`Games at ${named(target)}${strength?', unkind '+strength:''}`);
 text('mixed',game.picked?'You picked pieces in this game, so it won’t count in any total.':game.mixed?'A setting changed during this game, so it won’t count as a game at either one. Its trick rate is counted from the last change.':game.pieces&&!same()?'If this game goes on at the new setting, it won’t count as a game at either one.':'Only games played at one setting from start to finish count on the right.');
 $('fresh').hidden=!game.mixed;$('pick').setAttribute('aria-pressed',picking);
 text('change',said());[...$('picker').children].forEach((b,k)=>b.classList.toggle('aimed',k===aim))}
// The odds of the piece after the one in hand.
const bars=NAMES.split('').map((n,k)=>{const d=document.createElement('div'),b=document.createElement('div'),i=document.createElement('i'),t=document.createElement('span');b.className='bar';i.style.background=Paper.INKS[k];b.append(i);d.append(b,Paper.badge(k),t);$('odds').append(d);return[i,t]});
function drawOdds(){const now=turn?turn.result.ranks:ranks;bars.forEach(([i,t],k)=>{const p=(1+strength*(now[k]-4)/3)/7,s=(100*p).toFixed(p<.0995?1:0)+'%';if(t.textContent!==s){t.textContent=s;i.style.height=p*7/2*100+'%'}})}
const draw=()=>{drawBoard();drawOdds();if(game){drawNumbers();drawChart()}};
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
    if(turn)commit(turn.result);else{
     const t0=performance.now();let r=null;
     if(flat)r=await get(1e9,60);else if((owed=Math.min(owed,speed/4))>=1){r=await get(Math.floor(owed));owed-=r.n}
     if(r){commit(r);const s=r.n/(performance.now()-t0)*1000;rateNow=rateNow?rateNow*.9+s*.1:s}}
   }else{
    if(!turn)begin(await get(1));
    else if(turn.phase>=1){const left=turn.phase-1;finish();if(!over){begin(await get(1));turn.phase=Math.min(left,.5)}}
   }
   draw();const t=await frame(),dt=Math.min(.1,(t-then)/1000);then=t;owed+=dt*speed;if(turn)turn.phase+=dt*speed;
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
 busy=true;try{if(turn)commit(turn.result);while(!over&&!plans){const r=await ask({peek:true});if(r.target===target)plans=unpack(r.next)}}catch(e){tell(e.message)}
 busy=false;draw();if(playing)run();else if(wanted.length)deal()}
// The slider: the next piece the network places is played for the new rate.
// Where the slider reaches a network that isn't here yet, the game goes on at the rate it had until the files are in.
let waiting=false,missed='';
async function setTarget(){
 const t=+$('target').value,k=netAt(t);$('targetOut').textContent=named(t);
 if(!known[k]&&!files[k]){
  waiting=true;if(missed&&$('problem').textContent===missed)tell('');if(game)draw();let failed;
  try{await fetchNet(k)}catch(e){failed=e}
  if(+$('target').value!==t)return; // the slider has moved on, and its later place is being seen to
  if(failed){tell(missed=`What the player needs for ${named(t)} could not be fetched: ${failed.message}`);$('target').value=target;$('targetOut').textContent=named(target);waiting=false;if(game)draw();return}}
 waiting=false;target=t;plans=null;if(game&&picking)replan();
 if(game)draw()}
// How long a game lasts, at the speed it is being played.
function sayEstimate(){
 if(waiting)return text('estimate','Fetching what the player needs at this rate. The game goes on at '+named(target)+' until it’s here.');
 const e=estimate(target),pace=flat?rateNow:speed;
 text('estimate',`${strength?'With ordinary pieces, about':'About'} ${million(+e[0].toPrecision(2))} tricks a game${pace?`, which takes ${lasts(e[3]/pace)} on this speed`:''}. That’s an estimate${measured(target)?'':', read between rates that were measured'}.`)}
async function deal(){
 if(busy)return;busy=true;
 try{
  while(picking&&wanted.length){
   if(turn)commit(turn.result);
   if(over)await newGame();
   const r=await ask({pick:wanted.shift(),peek:true});r.moves=unpack(r.moves);r.picked=true;r.strength=game.pieces?game.strength:strength;
   begin(r);let then=await frame();
   while(turn.phase<1){draw();const t=await frame();turn.phase+=Math.min(.1,(t-then)/1000)*Math.min(QUICK,wanted.length?QUICK:speed);then=t}
   finish();if(over)wanted=[]; // so that a run of taps doesn't hurry past the end
   draw()
  }
 }catch(e){tell(e.message)}
 busy=false;save();draw();if(playing)run();else if(picking&&!plans&&!over)replan()}
function pick(k){if(!picking||!game||wanted.length>=20)return;wanted.push(k);deal()}
async function step(){if(busy||playing||!game)return;busy=true;try{if(turn)commit(turn.result);else if(over)await newGame();else commit(await get(1))}catch(e){tell(e.message)}busy=false;save();draw();if(playing)run()}
function setSpeed(){speed=PACE*Math.pow(MOST/PACE,$('speed').value/100);speed=speed<10?Math.round(speed*100)/100:Math.round(speed);if(game)draw()}
function goFlat(){if(!game)return;setPicking(false);flat=!flat;rateNow=0;if(flat&&!playing)toggle();else draw()}
const show=v=>{view=v;$('recent').setAttribute('aria-pressed',v==='recent');$('whole').setAttribute('aria-pressed',v==='whole');drawChart()};
$('play').onclick=toggle;$('pick').onclick=()=>{setPicking(!picking);if(picking)$('board').scrollIntoView({block:'nearest'})};$('risks').ontoggle=()=>drawChart();
NAMES.split('').forEach((n,k)=>{const b=document.createElement('button');b.setAttribute('aria-label','Deal '+n);b.append(Paper.badge(k));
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
 if(old){$('target').value=old.target;$('dial').value=Math.max(0,STRENGTHS.indexOf(old.strength));if(old.pace!=null)$('speed').value=Math.max(0,old.pace)}
 setSpeed();setDial();await setTarget();await fetchNet(netAt(target));
 const at=old||{game:fresh(seed()),done:{},past:[],over:false},r=await ask(old?{restore:{color:Uint8Array.from(old.board,Number),random:old.random}}:{begin:at.game.seed});
 ({game,done,past,over}=at);({color:board,random,ranks}=r);pieces=new Paper.Pieces(board);if(old?.ids?.length===200){pieces.ids.set(old.ids);pieces.last=Math.max(...old.ids);pieces.guess(board)}describe();save()}
const million=x=>{const n=Number(x.toPrecision(3));return n>=1e6?n/1e6+' million':fmt(n)};
// Estimated tricks a game at a rate, with the estimates' 95% range and the pieces, read between the rates its network was measured at.
function estimate(t){
 const n=config.networks[netAt(t)],l=n.lives,r=n.plays?.[t]??t,i=Math.max(1,l.findIndex((x,i)=>i&&r<=x[0])),[a,b]=l[i]&&r<=l[l.length-1][0]?[l[i-1],l[i]]:l.slice(-2),f=Math.min(1,Math.max(0,(r-a[0])/(b[0]-a[0])));return a.slice(1,5).map((x,k)=>x*(b[k+1]/x)**f)}
const measured=t=>{const n=config.networks[netAt(t)],r=n.plays?.[t]??t;return n.lives.some(l=>Math.abs(l[0]-r)<.35)};
const lasts=s=>{const say=(n,one)=>{const v=+n.toPrecision(2);return`about ${fmt(v)} ${one}${v===1?'':'s'}`},d=s/86400;return s<5400?say(s/60,'minute'):d<2?say(s/3600,'hour'):d<600?say(d,'day'):say(d/365.25,'year')};
async function restart(){playing=false;while(busy)await frame();busy=true;try{await newGame()}catch(e){tell(e.message)}busy=false;draw()}
$('fresh').onclick=restart;$('reset').onclick=async()=>{if(!confirm('Clear every game counted in this browser, at every setting?'))return;playing=false;while(busy)await frame();done={};past=[];await restart()};
addEventListener('keydown',e=>{if(e.ctrlKey||e.metaKey||e.altKey)return;const k=e.key,on=e.target;
 if(k===' '){if(on.tagName==='BUTTON')return;toggle()}else if(on.type==='range')return;else if(picking&&NAMES.includes(k.toUpperCase()))pick(NAMES.indexOf(k.toUpperCase()));else if(k==='ArrowRight')step();else if(k==='f'||k==='F')goFlat();
 else if((k==='ArrowUp'||k==='ArrowDown')&&!flat){$('speed').value=+$('speed').value+(k==='ArrowUp'?5:-5);setSpeed()}else return;e.preventDefault()});
addEventListener('visibilitychange',()=>{if(document.hidden)save()});addEventListener('pagehide',save);addEventListener('resize',()=>draw());
// ---------------------------------------------------------------- starting
function describe(){
 const c=config.checked,[a]=config.networks,say=t=>{const e=estimate(t);return`${million(+e[0].toPrecision(2))} at ${named(t)} (${million(+e[1].toPrecision(2))} to ${million(+e[2].toPrecision(2))})`};
 const p=[`<b>The player</b> is one small network that never knows which piece comes next. It was taught at every trick rate at once, and is told what losing costs. On every move it takes its ${config.keep} best landings and works out how well it could play all seven pieces that might follow each. When the board is risky it thinks one piece deeper. Beside it is another network that picks which replies are worth thinking about, or it would take several times as long: one up to ${a.rates[1]}% and another above. A game ends when the stack is above the red line once lines have cleared.`,
  `<b>The trick rate</b> is the share of its lines that the network clears four at a time. It was taught with only tricks worth anything. The slider picks what losing costs: the more it is, the more often it takes the safe landing. It is a long-run average, so a few hundred pieces will wander from it.`,
  `<b>Tricks a game are estimates.</b> Games this long are too rare to count, so they come from replaying risky moments many times: ${[20,40,60].map(say).join(', ')}. The ranges are 95%, and count how well this way of estimating did against real games.`,
  `<b>Unkind pieces</b> come from another network, taught only to survive, which ranks the seven pieces for each board. None is ever ruled out. The player wasn’t taught for them, so it falls short of its trick rate.`,
  `<b>Picking the pieces.</b> Hover over a piece, or tap it once, to see where the network would put it. It never learns that you looked.`,
  `<b>Checked.</b> Over ${million(c.ratePieces)} pieces each the player made ${c.rates.map(([t,r])=>`${r}% when asked for ${t}%`).join(', ')}. This page makes exactly the same moves as the same code built to run outside a browser.`,
  `<b>Your device</b> does all the work. It stops while the tab is hidden, and flat out it uses one processor core and more battery.`,
  `<b>Keys.</b> Space plays and pauses, → places one piece, ↑ and ↓ change the speed, F goes flat out. When you pick, press a piece’s letter: I O J L S Z T.`];
 $('notes').innerHTML=p.map(x=>`<p>${x}</p>`).join('')}
(async()=>{
 setSpeed();draw();document.fonts.ready.then(draw);
 try{
  ({config}=await post({load:true}));key='stacklab-endless:'+config.id;target=config.start;const all=config.networks;$('target').min=all[0].rates[0];$('target').max=all[all.length-1].rates[1];$('target').value=target;
  // One tab at a time keeps the tally, so that two can't overwrite each other.
  // A page being reloaded may take a moment to let go.
  const own=()=>new Promise(ok=>{navigator.locks.request('stacklab-endless',{ifAvailable:true},lock=>{ok(!!lock);return lock?new Promise(()=>{}):undefined}).catch(()=>ok(true))});
  saving=!navigator.locks;for(let i=0;i<6&&!saving;i++)if(!(saving=await own()))await new Promise(r=>setTimeout(r,200));
  if(!saving)tell('This demo is open in another tab, which is keeping the tally. Games here won’t be saved.');
  await take();for(const id of['target','play','flat','pick','reset'])$(id).disabled=false;draw();
 }catch(e){tell('The player could not start: '+e.message+'. It needs a browser from about 2023 or later.')}
})();
