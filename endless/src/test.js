// Plays the page in a browser. usage: node test.js SHOTS_DIR [wide|phone|dial|pick|target|pace|preview|layout|fetch]
const {chromium}=require('playwright'),http=require('http'),fs=require('fs'),path=require('path'),assert=require('assert'),out=process.argv[2],dir=path.join(__dirname,'..'),site=path.join(dir,'..');
const types={'.html':'text/html','.js':'text/javascript','.css':'text/css','.json':'application/json','.wasm':'application/wasm','.bin':'application/octet-stream','.svg':'image/svg+xml','.woff2':'font/woff2'};
(async()=>{
 const server=http.createServer((q,r)=>{const f=path.join(site,q.url.endsWith('/')?q.url+'index.html':q.url);if(!fs.existsSync(f)){r.writeHead(404);return r.end()}r.writeHead(200,{'content-type':types[path.extname(f)]});r.end(fs.readFileSync(f))}).listen(0);
 const root=`http://localhost:${server.address().port}/`,url=root+'endless/',b=await chromium.launch();
 const open=async(o)=>{const c=await b.newContext({deviceScaleFactor:2,...o});const p=await c.newPage();p.errors=[];watch(p);await p.goto(url);await ready(p);await p.evaluate(()=>{$('kinds').open=true});return p};
 const watch=p=>{p.on('pageerror',e=>p.errors.push(e.message));p.on('console',m=>m.type()==='error'&&p.errors.push(m.text()));p.on('request',r=>{if(!r.url().startsWith(root)&&!r.url().startsWith('data:'))p.errors.push('request '+r.url())})};
 const reload=async p=>{await p.reload();await ready(p);await p.evaluate(()=>{$('kinds').open=true})};
 const ready=p=>p.waitForFunction(()=>!document.getElementById('play').disabled),count=p=>p.evaluate(()=>game.pieces),stored=p=>p.evaluate(()=>JSON.parse(localStorage.getItem(key)));
 // Where another network takes over: a move already on show was chosen by the one before, and stays.
 const standing=p=>p.evaluate(()=>{const r=turn?.result;return{random:r?r.random:random,board:Array.from(r?r.color:board).join(''),pieces:game.pieces+(r?1:0)}});
 const shot=(p,n,o)=>p.evaluate(()=>scrollTo(0,0)).then(()=>p.screenshot({path:`${out}/live-${n}.png`,...o}));
 const config=JSON.parse(fs.readFileSync(dir+'/player.json')),unpack=require('../unpack.js'),players=[];let w;
 for(const n of config.networks){const p=(await WebAssembly.instantiate(fs.readFileSync(dir+'/player-two.wasm'))).instance.exports,read=f=>{const b=fs.readFileSync(dir+'/'+f);return b.buffer.slice(b.byteOffset,b.byteOffset+b.length)},put=(b,at)=>new Uint8Array(p.memory.buffer).set(new Uint8Array(b),at);
  put(unpack(read(n.network)).buffer,p.network());put(unpack(read(n.pruner)).buffer,p.pruneNetwork());put(read(config.judge),p.judgeNetwork());p.ready(n.low,n.high,n.discount,n.reborn);players.push(p)}
 const hand=config.networks[0].rates[1],use=t=>{const k=config.networks.findIndex(n=>t<=n.rates[1]),n=config.networks[k],[price,two,all]=n.settings[t-n.rates[0]];w=players[k];w.think(config.keep,two,config.next,config.odds,all);w.setPrice(price)};
 use(config.start);
 const takeUp=(from,n)=>{new Uint8Array(w.memory.buffer,w.state()+8,200).set(Uint8Array.from(from.board,Number));new DataView(w.memory.buffer).setBigUint64(w.state(),BigInt(from.random),true);w.resume();for(let k=0;k<n;)k+=w.play(Math.min(1024,n-k),0);return Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join('')};
 function again(s){use(s.game.target);w.begin(s.game.seed);for(let n=0;n<s.game.pieces;)n+=w.play(Math.min(1024,s.game.pieces-n),s.game.strength);const v=new DataView(w.memory.buffer),a=w.state();return[v.getBigUint64(a,true).toString(),Array.from(new Uint8Array(w.memory.buffer,a+8,200)).join('')]}
 const wide=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'light'});
  await p.keyboard.press('ArrowRight');await p.waitForFunction(()=>game.pieces===1);
  await p.keyboard.press(' ');await p.waitForTimeout(1500);await p.keyboard.press(' ');await p.waitForFunction(()=>!busy);const slow=await count(p);assert(slow>=2&&slow<=5,'slow '+slow);
  await p.fill('#speed','60');await p.click('#play');await p.waitForTimeout(1000);const mid=await count(p);assert(mid>slow+20,'mid '+mid);
  await p.click('#flat');await p.waitForTimeout(5000);const flat=await count(p);console.log('flat out in the page:',await p.textContent('#speedOut'));assert(flat>mid+3000,'flat '+flat);assert(await p.evaluate(()=>game.wells.reduce((a,b)=>a+b)===game.quads&&game.quads>100));await shot(p,'wide-flat');
  await p.click('#play');await p.waitForFunction(()=>!busy);let s=await stored(p);assert.deepEqual(again(s),[s.random,s.board]);
  s=await stored(p);
  await reload(p);assert.equal(await count(p),s.game.pieces,'reload');assert.equal(await p.textContent('#problem'),'');
  // a second tab must not touch the tally
  const q=await p.context().newPage();q.errors=[];watch(q);await q.goto(url);await ready(q);assert((await q.textContent('#problem')).includes('another tab'));await q.keyboard.press('ArrowRight');await q.close();
  await p.click('#flat');await p.waitForTimeout(1500);await reload(p); // interrupted while playing
  s=await stored(p);assert.deepEqual(again(s),[s.random,s.board],'after an interruption');
  await p.click('#risks summary');await p.click('#whole');await shot(p,'wide-whole',{fullPage:true});await p.click('#recent');
  // a hopeless board must end the game, count it and start another
  await p.evaluate(()=>{saving=false;const s=JSON.parse(localStorage.getItem(key));s.board=Array.from({length:200},(_,i)=>i>=60&&(i+(i/10|0))%2?3:0).join('');localStorage.setItem(key,JSON.stringify(s))});await reload(p);
  await p.fill('#speed','30');await p.click('#play');await p.waitForFunction(()=>over);await shot(p,'wide-over');await p.waitForFunction(()=>!over&&game.pieces>3,null,{timeout:15000});
  s=await p.evaluate(()=>({done,past,pieces:game.pieces}));assert.equal(s.done['40|0'].games,1);assert.equal(s.past.length,1);assert(s.pieces<100);assert.deepEqual(p.errors,[]);console.log('wide ok')};
 const phone=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'dark',isMobile:true,hasTouch:true});
  assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'sideways scroll');assert(await p.evaluate(()=>document.getElementById('play').getBoundingClientRect().bottom<=innerHeight),'Play is off the first screen');
  await p.tap('#flat');await p.waitForTimeout(1500);await p.tap('#flat');await p.fill('#speed','10');await p.waitForTimeout(600);
  await p.waitForFunction(()=>turn&&turn.move.deep&&turn.phase>.3&&turn.phase<.6,null,{timeout:200,polling:10}).catch(()=>{});await shot(p,'phone');
  // find a move that searches, and stop in it
  await p.evaluate(async()=>{playing=false;while(busy)await frame();busy=true;for(;;){const r=turn?turn.result:await get(1);if(over||r.over){await newGame();continue}if(r.moves[0].deep){begin(r);turn.phase=.45;break}commit(r)}busy=false;speed=2;flat=false;draw()});await shot(p,'phone-search',{fullPage:true});
  assert.deepEqual(p.errors,[]);console.log('phone ok')};
 // The dial: a game played at two strengths counts nowhere, and whole games at one strength are counted there and replay exactly.
 const dial=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'dark'}),turn=v=>p.evaluate(v=>{$('dial').value=STRENGTHS.indexOf(v);$('dial').oninput()},v),odds=()=>p.$$eval('#odds span',a=>a.map(x=>parseFloat(x.textContent)));
  assert.deepEqual(await odds(),Array(7).fill(14));await turn(.5);const o=await odds();assert(Math.abs(o.reduce((a,b)=>a+b)-100)<2&&Math.max(...o)>19&&Math.min(...o)<8.1,'odds '+o);
  await p.click('#flat');await p.waitForFunction(()=>(done['40|0.5']||none).games>=1,null,{timeout:300000});await p.click('#play');await p.waitForFunction(()=>!busy);
  for(let i=0;i<2;i++)if(await p.evaluate(()=>over||!game.pieces)){await p.evaluate(()=>step());await p.waitForFunction(()=>!busy)}
  let s=await stored(p);assert.equal(s.game.mixed,false);assert.equal(s.game.strength,.5);assert.deepEqual(again(s),[s.random,s.board],'replay at .5');
  await shot(p,'dial',{fullPage:true});const n=s.done['40|0.5'].games;await turn(.99);await p.evaluate(()=>step());await p.waitForFunction(()=>game.mixed);await p.click('#play');await p.waitForFunction(()=>(done['40|0.99']||none).games>=1,null,{timeout:40000});
  await p.click('#play');await p.waitForFunction(()=>!busy);s=await stored(p);assert.equal(s.done['40|0.5'].games,n,'the mixed game was counted');assert(s.past.some(x=>x.mixed));
  await reload(p);assert.equal(await p.evaluate(()=>strength),.99);console.log('at .5:',JSON.stringify(s.done['40|0.5']),'at .99:',JSON.stringify(s.done['40|0.99']));assert.deepEqual(p.errors,[]);
  const q=await p.context().newPage();q.errors=[];watch(q);await q.setViewportSize({width:390,height:844});await q.goto(root);await q.screenshot({path:out+'/live-index.png'});await q.click('.choice');await ready(q);assert.deepEqual(q.errors,[]);console.log('dial ok')};
 // The pace: one steady beat, the default for games saved before it too. The estimate says how long a game would last at the speed it is set to.
 const pace=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),says=()=>p.textContent('#estimate');assert.equal(await p.textContent('#speedOut'),'1.9 pieces a second');
  assert(await p.evaluate(()=>measured(40)&&!measured(45)&&estimate(45)[0]<estimate(40)[0]));console.log(await says());assert(/^About \d+ million tricks a game, which takes about [\d,]+ years on this speed. That’s an estimate.$/.test(await says()));const slowest=await says();
  // what is drawn, against the clock: the dot sets out from where it was, moves smoothly, and the outline ends on the landing that is played
  const r=await p.evaluate(async()=>{const seen=[],was=Aim.at;let now=null;Aim.at=(a,b)=>now=was(a,b);toggle();while(game.pieces<3)await frame();
   const t0=performance.now(),n=game.pieces;let mine=null,wrong=0,jump=0,moved=0,outlines=0,prev=null,shown='',end=null;
   while(game.pieces<n+30){await frame();if(!turn)continue;if(turn!==mine){if(end&&Math.hypot(turn.path.from[0]-end[0],turn.path.from[1]-end[1])>1e-6)jump++;mine=turn;end=turn.path.points[turn.path.k];prev=null}
    draw();const k=cellsOf(now.landing).join();if(k!==shown){outlines++;shown=k}if(turn.phase>.85&&k!==cellsOf(turn.move).join())wrong++;if(prev)moved=Math.max(moved,Math.hypot(now.dot[0]-prev[0],now.dot[1]-prev[1]));prev=now.dot}
   const took=(performance.now()-t0)/1000;toggle();while(busy)await frame();Aim.at=was;return{took,wrong,jump,moved,outlines}});
  console.log('30 pieces took',r.took.toFixed(2),'s, due',(30/1.89).toFixed(2),JSON.stringify(r));assert(Math.abs(r.took*1.89/30-1)<.05&&!r.wrong&&!r.jump&&r.outlines>40);
  // a game saved by the page's previous version, with its speed below 0
  await p.evaluate(()=>{saving=false;const s=JSON.parse(localStorage.getItem(key));s.pace='-4';localStorage.setItem(key,JSON.stringify(s))});const had=await count(p);await reload(p);assert.equal(await p.evaluate(()=>speed),1.89);assert(await count(p)>=had-1);
  await p.fill('#speed','40');await reload(p);assert(await p.evaluate(()=>speed>15));assert((await says()).includes('on this speed')&&(await says())!==slowest);
  await p.evaluate(()=>{$('speed').value=0;setSpeed()});await p.tap('#play');await p.waitForFunction(()=>turn&&turn.phase>.3&&turn.phase<.5,null,{polling:10});await shot(p,'pace');await p.tap('#play');assert.deepEqual(p.errors,[]);console.log('pace ok')};
 // You pick: the network places the pieces tapped, in order, and the game stays out of the tally.
 const pick=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),idle=()=>p.waitForFunction(()=>!busy&&!wanted.length),one=k=>p.tap(`#picker button:nth-child(${k+1})`),tap=async k=>{await idle();await one(k);assert.equal(await p.evaluate(()=>aim),k);await one(k)};
  await p.tap('#flat');await p.waitForTimeout(1200);await p.tap('#pick');await idle();const from=await p.evaluate(()=>({n:game.pieces,random,board:Array.from(board).join('')}));
  assert(await p.evaluate(()=>document.querySelector('#picker').getBoundingClientRect().bottom<=innerHeight&&document.documentElement.scrollWidth<=innerWidth),'the pieces are off the first screen');
  // a tap shows it and deals nothing, another piece moves it, a tap elsewhere clears it, and the same again deals it
  await one(3);assert.equal(await p.evaluate(()=>aim),3);await one(2);assert.equal(await p.evaluate(()=>aim),2);assert((await p.textContent('#change')).includes('Tap again'));await shot(p,'pick-preview');
  await p.tap('h1');assert.equal(await p.evaluate(()=>aim),-1);assert.equal(await count(p),from.n);
  await tap(0);await idle();assert.equal(await count(p),from.n+1);assert.equal(await p.evaluate(()=>last.slot>>2),0);assert.equal(await p.evaluate(()=>random),from.random,'the random pieces moved on');
  for(const k of[5,4])await tap(k);await idle();assert.equal(await count(p),from.n+3);await shot(p,'pick-after');
  // the same picks from the same board, asked of the player directly
  new Uint8Array(w.memory.buffer,w.state()+8,200).set(Uint8Array.from(from.board,Number));w.resume();for(const k of[0,5,4])w.playPicked(k);assert.equal(await p.evaluate(()=>Array.from(board).join('')),Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join(''));
  let s=await stored(p);assert(s.game.mixed&&s.game.picked);await reload(p);assert.equal(await count(p),from.n+3);
  // only S and Z must kill it, and the next pick starts a new game
  await p.tap('#pick');const n=await p.evaluate(async()=>{const was=game.pieces;for(let i=0;!over&&i<3000;i++){if(wanted.length<9)pick(4+i%2);if(turn)turn.phase=1;await frame()}while(busy)await frame();return game.pieces-was});assert(await p.evaluate(()=>over),'S and Z never killed it');await shot(p,'pick-over');
  s=await stored(p);assert.deepEqual(s.done,{});assert.equal(s.past.length,1);await one(1);await p.waitForFunction(()=>!over&&aim===1&&shownPlan());assert.equal(await count(p),0);await one(1);await idle();await p.waitForFunction(()=>game.pieces===1);
  await p.tap('#play');await p.waitForTimeout(900);assert(await p.evaluate(()=>playing&&!picking&&game.pieces>1&&document.querySelector('#picker').hidden));assert.deepEqual(p.errors,[]);console.log('pick ok, S and Z lasted about',n)};
 // The rate slider: it moves mid-game, its rate starts again, a mixed game counts nowhere, and whole games replay exactly at their own setting.
 const target=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),to=v=>p.evaluate(v=>{$('target').value=v;$('target').oninput()},v),stop=async()=>{if(await p.evaluate(()=>playing))await p.tap('#play');await p.waitForFunction(()=>!busy)};
  assert(await p.evaluate(()=>document.getElementById('play').getBoundingClientRect().bottom<=innerHeight&&document.documentElement.scrollWidth<=innerWidth),'Play is off the first screen');
  assert.deepEqual(await p.evaluate(()=>[target,$('target').min,$('target').max,$('targetOut').textContent]),[config.start,'15','64',config.start+'%']);
  await p.tap('#flat');await p.waitForTimeout(5000);await stop();let s=await stored(p);assert(!s.game.mixed);assert.deepEqual(again(s),[s.random,s.board],'at the first rate');assert.deepEqual(s.game.since.pieces,s.game.pieces);const high=s.game.quads*4/s.game.lines;assert(Math.abs(high-.4)<.05,'rate '+high);
  // to 20 while it plays: the rate starts again, and settles lower
  await p.tap('#play');await p.waitForTimeout(300);await to(20);await p.waitForTimeout(5000);await stop();s=await stored(p);assert(s.game.mixed&&s.game.target===20&&s.game.since.pieces<s.game.pieces);const slow=s.game.since.quads*4/s.game.since.lines;assert(Math.abs(slow-.2)<.05,'rate '+slow);console.log('rates in the page:',high.toFixed(3),slow.toFixed(3),'over',s.game.since.pieces);
  assert.equal(await p.textContent('#rate'),(100*slow).toFixed(1)+'%');assert.deepEqual(s.done,{});assert((await p.textContent('#thisHead')).includes('20%'));await shot(p,'target',{fullPage:true});
  // the moves since are those of a player told 20 all along
  const from=await p.evaluate(()=>({random,board:Array.from(board).join('')}));await p.tap('#play');await p.waitForTimeout(500);await stop();const n=(await count(p))-s.game.pieces;s=await stored(p);
  use(20);assert.equal(s.board,takeUp(from,n),'after the slider moved');
  await reload(p);assert.deepEqual(await p.evaluate(()=>[target,$('target').value,game.pieces]),[20,'20',s.game.pieces]);
  // across to the other network and back in the middle of a game: each takes over the board and the pieces to come
  for(const v of[60,20]){const was=await standing(p);await to(v);await p.tap('#flat');await p.waitForTimeout(1200);await p.tap('#flat');await stop();const s=await stored(p),n=s.game.pieces-was.pieces;assert(n>0&&s.game.mixed);
   use(v);assert.equal(s.board,takeUp(was,n),'handed over to '+v);console.log('handed over to',v+'%, then',n,'pieces')}
  // to 60, another network, and back: the moves are the player's own
  for(const v of[60,20]){await to(v);await p.evaluate(()=>restart());await p.waitForFunction(()=>!busy);await p.tap('#flat');await p.waitForTimeout(6000);await p.tap('#flat');await stop();const h=await stored(p),g=h.game;assert(!g.mixed&&g.target===v&&g.pieces>300);assert.deepEqual(again(h),[h.random,h.board],'at '+v);
   console.log(v+'%:',(400*g.quads/g.lines).toFixed(1)+'% over',g.pieces);if(v===60){assert(Math.abs(4*g.quads/g.lines-.6)<.12);await shot(p,'target-high')}}
  // the estimate: equal to the measurements where there are any, and past 30%, no longer for a higher rate within a network, but for the measurements' own error
  const e=await p.evaluate(()=>Array.from({length:50},(_,i)=>estimate(15+i)[0]));for(const n of config.networks)for(let t=n.rates[0]+1;t<=n.rates[1];t++)if(t>31)assert(e[t-15]<=e[t-16]*1.1,'estimate at '+t);
  for(const n of config.networks)for(const l of n.lives)if(l[0]>=n.rates[0]&&l[0]<=n.rates[1])assert(Math.abs(await p.evaluate(r=>estimate(r)[0],l[0])/l[1]-1)<.001);console.log('estimates:',[15,20,30,40,50,hand,hand+1,60,64].map(t=>t+'% '+e[t-15].toPrecision(3)).join(', '));
  // while picking, the slider changes where the pieces would go, and what is shown is what is played
  await p.evaluate(()=>restart());await p.waitForFunction(()=>!busy&&!game.pieces);await to(15);await p.tap('#flat');await p.waitForTimeout(700);await p.tap('#flat');await stop();await p.tap('#pick');await p.waitForFunction(()=>plans&&!busy);
  const moved=await p.evaluate(async hand=>{let differ=0,wrong=0;for(let n=0;n<60;n++){const was=JSON.stringify(plans),k=n%7;$('target').value=[15,hand,60][n%3];$('target').oninput();while(busy||!plans)await frame();differ+=was!==JSON.stringify(plans);const plan=JSON.stringify(plans[k]);pick(k);while(busy||wanted.length||turn){if(turn)turn.phase=1;await frame()}wrong+=plan!==JSON.stringify(last);while(!over&&!plans)await frame();if(over)break}return{differ,wrong}},hand);console.log('picking while the slider moves:',JSON.stringify(moved));assert(moved.differ>5&&!moved.wrong);
  // a slider moved in the middle of a dealt piece
  if(!await p.evaluate(()=>over)){await p.evaluate(async()=>{pick(3);while(!turn)await frame();$('target').value=30;$('target').oninput()});await p.waitForFunction(()=>!busy&&!turn&&plans&&target===30)}
  await p.tap('#pick');
  // whole games at one rate with unkind pieces are counted there, and nowhere else
  await to(40);await p.evaluate(()=>{$('dial').value=STRENGTHS.indexOf(.99);$('dial').oninput()});await p.evaluate(()=>restart());await p.waitForFunction(()=>!busy&&!game.pieces);await p.tap('#flat');await p.waitForFunction(()=>(done['40|0.99']||none).games>=2,null,{timeout:60000});await stop();s=await stored(p);assert.deepEqual(Object.keys(s.done),['40|0.99']);
  await p.evaluate(()=>{$('dial').value=0;$('dial').oninput()});await p.tap('#flat');await p.waitForTimeout(300);await stop();if(await p.evaluate(()=>flat))await p.tap('#flat');await stop();await p.fill('#speed','12');await p.tap('#play');await p.waitForFunction(()=>playing&&turn&&turn.phase>.35&&turn.phase<.6,null,{polling:20});await shot(p,'target-phone');await stop();
  await p.setViewportSize({width:320,height:568});await p.waitForTimeout(200);assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));await shot(p,'target-small');assert.deepEqual(p.errors,[]);console.log('target ok')};
 // What the preview shows is what is then played, whichever player it is, thinking or not. The last 500 pieces are all S and Z, so that games end.
 const preview=async()=>{
  const p=await open({viewport:{width:1280,height:720},colorScheme:'light'});
  let ended=0;
  for(const i of[0,1]){
   if(i)await p.evaluate(()=>{$('target').value=20;$('target').oninput()});
   await p.click('#pick');await p.waitForFunction(()=>plans);
   const r=await p.evaluate(async()=>{busy=true;let wrong=0,thought=0,ends=0,lines=0;for(let n=0;n<1500;n++){if(over){await newGame()}
     const k=n%3||n>=1000?4+n%2:Math.floor(Math.random()*7),was=JSON.stringify(plans[k]),r=await ask({pick:k,peek:true});r.moves=unpack(r.moves);r.picked=true;r.strength=game.pieces?game.strength:strength;wrong+=was!==JSON.stringify(r.moves[0]);thought+=r.moves[0].deep;ends+=r.over;lines+=r.moves[0].lines>0;commit(r)}busy=false;if(over)await newGame();draw();return{wrong,thought,ends,lines}});
   console.log((i?20:40)+'%, 1500 previews:',JSON.stringify(r));assert.equal(r.wrong,0);ended+=r.ends;
   // through the mouse and the keyboard
   for(let n=0;n<25;n++){const k=n*3%7,b=`#picker button:nth-child(${k+1})`;await p.hover(b);const plan=await p.waitForFunction(()=>shownPlan()&&JSON.stringify(shownPlan())).then(x=>x.jsonValue());
    if(n===20)await shot(p,'preview-'+i);if(n%2)await p.click(b);else await p.keyboard.press('IOJLSZT'[k]);await p.waitForFunction(()=>!busy&&!turn);assert.equal(await p.evaluate(()=>JSON.stringify(last)),plan)}
   await p.mouse.move(5,5);assert.equal(await p.evaluate(()=>aim),-1);
   const n=await count(p);await p.focus('nav.top a:last-child');await p.keyboard.press('Tab');assert.equal(await p.evaluate(()=>aim),0);await p.keyboard.press('Tab');assert.equal(await p.evaluate(()=>aim),1);assert.equal(await count(p),n);await p.keyboard.press('Enter');await p.waitForFunction(n=>game.pieces===n+1&&!busy,n);
   await p.click('#pick');assert.equal(await p.evaluate(()=>picking),false)}
  assert(ended>0);assert.deepEqual(p.errors,[]);console.log('preview ok')};
 // On a desktop everything needed to play fits beside the board, with no scrolling.
 const layout=async()=>{
  const p=await open({viewport:{width:1280,height:720},colorScheme:'light'});await p.fill('#speed','55');await p.click('#play');await p.waitForTimeout(2500);await p.click('#play');await p.waitForFunction(()=>!busy);
  for(const[width,height]of[[1280,720],[1440,900],[1920,1080],[1000,768]])for(const on of[false,true]){
   await p.setViewportSize({width,height});if(await p.evaluate(()=>picking)!==on)await p.click('#pick');if(on){await p.hover('#picker button:nth-child(7)');await p.waitForFunction(()=>shownPlan())}await p.waitForTimeout(150);
   const r=await p.evaluate(()=>{const box=s=>document.querySelector(s).getBoundingClientRect(),b=box('#board');scrollTo(0,0);return{board:[b.width,b.height].map(Math.round),low:Object.fromEntries(['.boardwrap','#play','#estimate'].map(s=>[s,Math.round(box(s).bottom)])),side:document.documentElement.scrollWidth>innerWidth,over:b.right>box('.side').left}});
   console.log(width,height,on?'picking':'',JSON.stringify(r));await shot(p,`layout-${width}${on?'-pick':''}`);
   assert(!r.side&&!r.over);for(const[k,v]of Object.entries(r.low))if(k!=='#estimate'||!on)assert(v<=height,k+' is off the screen')}
  assert.deepEqual(p.errors,[]);console.log('layout ok')};
 // What the second player needs and the first doesn't have is fetched when the slider first goes there, and once. The game goes on meanwhile, and a failure leaves the slider where it was.
 const fetch=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),asked=[],to=v=>p.evaluate(v=>{$('target').value=v;$('target').oninput()},v),stop=async()=>{if(await p.evaluate(()=>playing))await p.tap('#play');await p.waitForFunction(()=>!busy)},second=[config.networks[1].network,config.networks[1].pruner].filter(f=>f!==config.networks[0].network);
  p.on('request',r=>asked.push(r.url().split('/').pop()));const got=()=>asked.filter(f=>second.includes(f)).length;
  await p.fill('#speed','60');await p.tap('#play');for(const t of[15,hand,40])await to(t);await p.waitForTimeout(300);assert.equal(got(),0);
  // it can't be had: the old rate stays, and it says so
  let mode='fail';await p.route(u=>second.some(f=>u.pathname.endsWith(f)),async r=>{if(mode==='fail')return r.fulfill({status:404});await new Promise(f=>setTimeout(f,1500));await r.continue()});
  await to(hand+1);await p.waitForFunction(()=>$('problem').textContent);assert.deepEqual(await p.evaluate(()=>[target,$('target').value,$('targetOut').textContent]),[40,'40','40%']);console.log(await p.textContent('#problem'));p.errors.length=0;asked.length=0;
  // slow: it goes on at the old rate, and across several more rates the files are still fetched once
  mode='slow';const n0=await count(p);await to(60);await to(62);await to(58);await p.waitForTimeout(700);assert.equal(await p.evaluate(()=>target),40);assert(await count(p)>n0+5);console.log(await p.textContent('#estimate'));await shot(p,'fetching');
  await p.waitForFunction(()=>target===58);assert.equal(got(),second.length);assert.equal(await p.textContent('#problem'),'');assert((await p.textContent('#estimate')).startsWith('About'));
  await to(hand+1);assert.equal(await p.textContent('#targetOut'),(config.networks[1].plays?.[hand+1]??hand+1)+'%');await to(58);await stop();const was=await standing(p);await p.tap('#play');await p.waitForTimeout(800);await stop();let s=await stored(p);use(58);assert.equal(s.board,takeUp(was,s.game.pieces-was.pieces),'not the second player’s own moves');
  // back before it's here: it stays, and nothing is said
  await p.unroute(()=>true).catch(()=>{});await reload(p);assert.deepEqual(await p.evaluate(()=>[target,game.pieces]),[58,s.game.pieces]);assert.equal(await p.evaluate(()=>!!known[0]),false);
  await to(40);await p.waitForFunction(()=>target===40);await to(64);await p.waitForFunction(()=>target===64);assert.deepEqual(p.errors,[]);
  const q=await open({viewport:{width:1280,height:800},colorScheme:'light'});await q.route(u=>second.some(f=>u.pathname.endsWith(f)),async r=>{await new Promise(f=>setTimeout(f,800));await r.continue()});
  await q.evaluate(()=>{for(const v of[60,40]){$('target').value=v;$('target').oninput()}});assert.equal(await q.evaluate(()=>target),40);assert((await q.textContent('#estimate')).startsWith('About'));await q.waitForTimeout(1200);assert.deepEqual(await q.evaluate(()=>[target,$('target').value,$('estimate').textContent.startsWith('About')]),[40,'40',true]);
  await q.evaluate(()=>{for(const d of document.querySelectorAll('details'))d.open=true});await q.waitForTimeout(200);await shot(q,'about',{fullPage:true});assert.deepEqual(q.errors,[]);console.log('fetch ok')};
 const only=process.argv[3];if(only){await({wide,phone,dial,pick,target,pace,preview,layout,fetch})[only]();await b.close();return server.close()}
 await dial();await wide();await phone();await pick();await target();await pace();await preview();await layout();await fetch();await b.close();server.close()})().catch(e=>{console.error(e);process.exit(1)});
