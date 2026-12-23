// Plays the page in a browser. usage: node test.js SHOTS_DIR [wide|phone|dial|pick|target|nes|fall|preview|layout]
const {chromium}=require('playwright'),http=require('http'),fs=require('fs'),path=require('path'),assert=require('assert'),out=process.argv[2],dir=path.join(__dirname,'..'),site=path.join(dir,'..');
const types={'.html':'text/html','.js':'text/javascript','.css':'text/css','.json':'application/json','.wasm':'application/wasm','.bin':'application/octet-stream','.svg':'image/svg+xml','.woff':'font/woff'};
(async()=>{
 const server=http.createServer((q,r)=>{const f=path.join(site,q.url.endsWith('/')?q.url+'index.html':q.url);if(!fs.existsSync(f)){r.writeHead(404);return r.end()}r.writeHead(200,{'content-type':types[path.extname(f)]});r.end(fs.readFileSync(f))}).listen(0);
 const root=`http://localhost:${server.address().port}/`,url=root+'endless/',b=await chromium.launch();
 const open=async(o)=>{const c=await b.newContext({deviceScaleFactor:2,...o});const p=await c.newPage();p.errors=[];watch(p);await p.goto(url);await ready(p);return p};
 const watch=p=>{p.on('pageerror',e=>p.errors.push(e.message));p.on('console',m=>m.type()==='error'&&p.errors.push(m.text()));p.on('request',r=>{if(!r.url().startsWith(root)&&!r.url().startsWith('data:'))p.errors.push('request '+r.url())})};
 const ready=p=>p.waitForFunction(()=>!document.getElementById('play').disabled),count=p=>p.evaluate(()=>game.pieces),stored=p=>p.evaluate(()=>JSON.parse(localStorage.getItem(key)));
 const shot=(p,n,o)=>p.evaluate(()=>scrollTo(0,0)).then(()=>p.screenshot({path:`${out}/live-${n}.png`,...o}));
 const config=JSON.parse(fs.readFileSync(dir+'/player.json')),programs={};let w;
 for(const{program}of config.networks)if(!programs[program]){const p=programs[program]=(await WebAssembly.instantiate(fs.readFileSync(dir+'/'+program))).instance.exports;new Uint8Array(p.memory.buffer).set(fs.readFileSync(dir+'/'+config.judge),p.judgeNetwork())}
 const use=t=>{const n=config.networks.find(n=>t<=n.rates[1]);w=programs[n.program];new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+'/'+n.network),w.network());w.ready(n.searchAbove??config.searchAbove,config.searchTop,n.low,n.high,n.discount||.99,n.reborn||0);w.setPrice(n.prices[t-n.rates[0]])};
 use(config.start);
 function again(s){use(s.game.target);w.begin(s.game.seed);for(let n=0;n<s.game.pieces;)n+=w.play(Math.min(1024,s.game.pieces-n),s.game.strength);const v=new DataView(w.memory.buffer),a=w.state();return[v.getBigUint64(a,true).toString(),Array.from(new Uint8Array(w.memory.buffer,a+8,200)).join('')]}
 const wide=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'light'});
  await p.keyboard.press('ArrowRight');await p.waitForFunction(()=>game.pieces===1);
  await p.keyboard.press(' ');await p.waitForTimeout(1500);await p.keyboard.press(' ');await p.waitForFunction(()=>!busy);const slow=await count(p);assert(slow>=2&&slow<=5,'slow '+slow);
  await p.fill('#speed','60');await p.click('#play');await p.waitForTimeout(1000);const mid=await count(p);assert(mid>slow+20,'mid '+mid);
  await p.click('#flat');await p.waitForTimeout(5000);const flat=await count(p);console.log('flat out in the page:',await p.textContent('#speedOut'));assert(flat>mid+3000,'flat '+flat);assert(await p.evaluate(()=>game.wells.reduce((a,b)=>a+b)===game.quads&&game.quads>100));await shot(p,'wide-flat');
  await p.click('#play');await p.waitForFunction(()=>!busy);let s=await stored(p);assert.deepEqual(again(s),[s.random,s.board]);
  s=await stored(p);
  await p.reload();await ready(p);assert.equal(await count(p),s.game.pieces,'reload');assert.equal(await p.evaluate(()=>game.searched),s.game.searched);assert.equal(await p.textContent('#problem'),'');
  // a second tab must not touch the tally
  const q=await p.context().newPage();q.errors=[];watch(q);await q.goto(url);await ready(q);assert((await q.textContent('#problem')).includes('another tab'));await q.keyboard.press('ArrowRight');await q.close();
  await p.click('#flat');await p.waitForTimeout(1500);await p.reload();await ready(p); // interrupted while playing
  s=await stored(p);assert.deepEqual(again(s),[s.random,s.board],'after an interruption');
  await p.click('#whole');await shot(p,'wide-whole',{fullPage:true});await p.click('#recent');
  // a hopeless board must end the game, count it and start another
  await p.evaluate(()=>{saving=false;const s=JSON.parse(localStorage.getItem(key));s.board=Array.from({length:200},(_,i)=>i>=60&&(i+(i/10|0))%2?3:0).join('');localStorage.setItem(key,JSON.stringify(s))});await p.reload();await ready(p);
  await p.fill('#speed','30');await p.click('#play');await p.waitForFunction(()=>over);await shot(p,'wide-over');await p.waitForFunction(()=>!over&&game.pieces>3,null,{timeout:15000});
  s=await p.evaluate(()=>({done,past,pieces:game.pieces}));assert.equal(s.done['40|0'].games,1);assert.equal(s.past.length,1);assert(s.pieces<100);assert.deepEqual(p.errors,[]);console.log('wide ok')};
 const phone=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'dark',isMobile:true,hasTouch:true});
  assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'sideways scroll');assert(await p.evaluate(()=>document.getElementById('play').getBoundingClientRect().bottom<=innerHeight),'Play is off the first screen');
  await p.tap('#flat');await p.waitForTimeout(1500);await p.tap('#flat');await p.fill('#speed','10');await p.waitForTimeout(600);
  await p.waitForFunction(()=>falling&&falling.move.searched&&falling.phase>.3&&falling.phase<.6,null,{timeout:200,polling:10}).catch(()=>{});await shot(p,'phone');
  // find a move that searches, and stop in it
  await p.evaluate(async()=>{playing=false;while(busy)await frame();busy=true;for(;;){const b=board,r=falling?falling.result:await get(1);if(over||r.over){await newGame();continue}if(r.moves[0].searched){falling={result:r,move:r.moves[0],way:route(b,r.moves[0]),phase:.45};break}commit(r)}busy=false;speed=2;flat=false;draw()});await shot(p,'phone-search',{fullPage:true});
  assert.deepEqual(p.errors,[]);console.log('phone ok')};
 // The dial: a game played at two strengths counts nowhere, and whole games at one strength are counted there and replay exactly.
 const dial=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'dark'}),turn=v=>p.evaluate(v=>{$('dial').value=STRENGTHS.indexOf(v);$('dial').oninput()},v),odds=()=>p.$$eval('#odds span',a=>a.map(x=>parseFloat(x.textContent)));
  assert.deepEqual(await odds(),Array(7).fill(14));await turn(.5);const o=await odds();assert(Math.abs(o.reduce((a,b)=>a+b)-100)<2&&Math.max(...o)>19&&Math.min(...o)<8.1,'odds '+o);
  await p.click('#flat');await p.waitForFunction(()=>(done['40|0.5']||none).games>=3,null,{timeout:40000});await p.click('#play');await p.waitForFunction(()=>!busy);
  for(let i=0;i<2;i++)if(await p.evaluate(()=>over||!game.pieces)){await p.click('#step');await p.waitForFunction(()=>!busy)}
  let s=await stored(p);assert.equal(s.game.mixed,false);assert.equal(s.game.strength,.5);assert.deepEqual(again(s),[s.random,s.board],'replay at .5');
  await shot(p,'dial',{fullPage:true});const n=s.done['40|0.5'].games;await turn(.99);await p.click('#step');await p.waitForFunction(()=>game.mixed);await p.click('#play');await p.waitForFunction(()=>(done['40|0.99']||none).games>=1,null,{timeout:40000});
  await p.click('#play');await p.waitForFunction(()=>!busy);s=await stored(p);assert.equal(s.done['40|0.5'].games,n,'the mixed game was counted');assert(s.past.some(x=>x.mixed));
  await p.reload();await ready(p);assert.equal(await p.evaluate(()=>strength),.99);console.log('at .5:',JSON.stringify(s.done['40|0.5']),'at .99:',JSON.stringify(s.done['40|0.99']));assert.deepEqual(p.errors,[]);
  const q=await p.context().newPage();q.errors=[];watch(q);await q.setViewportSize({width:390,height:844});await q.goto(root);await q.screenshot({path:out+'/live-index.png'});await q.click('.choice');await ready(q);assert.deepEqual(q.errors,[]);console.log('dial ok')};
 // The NES's pace: the default, for games saved before it too, and as fast as its frames say. The estimate says how long a game would last at it.
 const nes=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true});assert.equal(await p.textContent('#speedOut'),'NES level 29');
  assert.equal(await p.textContent('#estimate'),'About 3 million Tetrises a game, about 460 days at NES level 29 speed, estimated');
  const said=await p.evaluate(()=>[20,30,18,21].map(v=>{$('target').value=v;$('target').oninput();return $('estimate').textContent}));console.log(said.join('\n'));assert(said[0].includes('about 5.6 years')&&!said[2].includes('NES')&&said[3].includes('years'));
  const r=await p.evaluate(async()=>{$('target').value=40;$('target').oninput();toggle();while(game.pieces<3)await frame();const t=performance.now(),n=game.pieces;let f=0,seen=n;while(game.pieces<n+20){if(game.pieces>seen){seen=game.pieces;f+=frames(last)}await frame()}f+=frames(last);const took=(performance.now()-t)/1000;toggle();while(busy)await frame();return{took,due:f/FPS}});
  console.log('20 pieces took',r.took.toFixed(2),'s, due',r.due.toFixed(2));assert(Math.abs(r.took/r.due-1)<.06);
  await p.evaluate(()=>{saving=false;const s=JSON.parse(localStorage.getItem(key));delete s.pace;s.speed='70';localStorage.setItem(key,JSON.stringify(s))});await p.reload();await ready(p);assert.equal(await p.textContent('#speedOut'),'NES level 29');
  await p.fill('#speed','40');await p.reload();await ready(p);assert(!await p.evaluate(()=>nes));assert((await p.textContent('#estimate')).includes('at NES level 29'));
  // the score starts again with the slider, as the rate does
  await p.evaluate(()=>{$('target').value=20;$('target').oninput()});await p.tap('#step');await p.waitForFunction(()=>!busy&&game.since.pieces===1);assert(await p.evaluate(()=>game.pieces>20&&game.points>game.since.points&&$('ppp').textContent.startsWith((game.since.points/1.2).toFixed(1)+'%')));
  await p.evaluate(()=>{$('speed').value=-4;setSpeed()});await p.click('#fresh');await p.waitForFunction(()=>!busy);await p.tap('#play');await p.waitForFunction(()=>game.pieces>=8&&falling&&falling.phase>.3&&falling.phase<.5,null,{polling:10});await shot(p,'nes');await p.tap('#play');assert.deepEqual(p.errors,[]);console.log('nes ok')};
 // The fall: whatever the landing, a piece goes down one whole row every NES frame, then locks, clears and waits, each for its own time.
 const fall=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'light'});
  const seen=await p.evaluate(async()=>{ // what is drawn, against the clock, at the default speed
   const out=[],kinds=new Set();let now=null;const was=fallen;fallen=(m,w,n)=>now=was(m,w,n);
   toggle();let piece=null,t0=0;
   while(out.length<260){await frame();if(!falling)continue;if(falling!==piece){piece=falling;t0=performance.now()-piece.phase*frames(piece.move)/FPS*1000;out.push({m:piece.move,tuck:piece.way.length>1,y:lands(piece.move),total:frames(piece.move),rows:[],state:[]})}
    const o=out[out.length-1],n=piece.phase*frames(piece.move);o.rows.push([n,now?centre(now[0],now[1]):null,performance.now()-t0]);
    if(out.length>40&&['clear','quad','tuck','high'].every(k=>kinds.has(k)))break;
    if(piece.phase>.9){if(piece.move.lines)kinds.add('clear');if(piece.move.lines===4)kinds.add('quad');if(piece.way.length>1)kinds.add('tuck');if(lands(piece.move)<14)kinds.add('high')}}
   toggle();while(busy)await frame();fallen=was;return out.slice(0,-1)});
  const speeds={};for(const o of seen){const d=o.rows.filter(r=>r[1]!==null&&r[1]<o.y);if(d.length<3)continue;
   for(const[n,row,ms]of d){assert.equal(row,Math.floor(n));assert(Math.abs(ms/1000*60.0988-n)<4,'off the clock by '+(ms/1000*60.0988-n))} // to within a few screen frames
   assert(o.rows.every(r=>r[1]===null?r[0]>=o.y+1:r[0]<o.y+1));
   const a=d[0],b=d[d.length-1],k=o.tuck?'tuck':o.m.lines===4?'quad':o.m.lines?'clear':o.y<14?'high':'low';(speeds[k]??=[0,0,0]);speeds[k][0]+=b[1]-a[1];speeds[k][1]+=(b[2]-a[2])/1000;speeds[k][2]++}
  for(const[k,[r,t,c]]of Object.entries(speeds)){console.log(k,c,'pieces,',(r/t).toFixed(1),'rows a second');assert(Math.abs(r/t/60.0988-1)<.08,k)}
  for(const k of['clear','low','high','tuck'])assert(speeds[k],'saw no '+k);
  // every kind of landing drawn at each stage: a strip of pictures of one with a clear
  await p.evaluate(async()=>{busy=true;for(;;){const b=board,r=falling?falling.result:await get(1);if(over||r.over){await newGame();falling=null;continue}if(r.moves[0].lines===4){falling={result:r,move:r.moves[0],way:route(b,r.moves[0]),phase:.001};break}commit(r)}busy=false});
  for(const[i,n]of[[0,10],[1,'y'],[2,'y+3'],[3,'y+12'],[4,'end']]){await p.evaluate(n=>{const y=lands(falling.move),t=frames(falling.move);falling.phase=(n==='y'?y+.5:n==='y+3'?y+4:n==='y+12'?y+13:n==='end'?t-3:n)/t;draw()},n);await p.locator('.boardwrap').screenshot({path:`${out}/live-fall-${i}.png`})}
  assert.deepEqual(p.errors,[]);console.log('fall ok')};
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
  let s=await stored(p);assert(s.game.mixed&&s.game.picked);await p.reload();await ready(p);assert.equal(await count(p),from.n+3);
  // only S and Z must kill it, and the next pick starts a new game
  await p.tap('#pick');const n=await p.evaluate(async()=>{const was=game.pieces;for(let i=0;!over&&i<3000;i++){if(wanted.length<9)pick(4+i%2);if(falling)falling.phase=1;await frame()}while(busy)await frame();return game.pieces-was});assert(await p.evaluate(()=>over),'S and Z never killed it');await shot(p,'pick-over');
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
  use(20);new Uint8Array(w.memory.buffer,w.state()+8,200).set(Uint8Array.from(from.board,Number));new DataView(w.memory.buffer).setBigUint64(w.state(),BigInt(from.random),true);w.resume();for(let k=0;k<n;)k+=w.play(Math.min(1024,n-k),0);assert.equal(s.board,Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join(''),'after the slider moved');
  await p.reload();await ready(p);assert.deepEqual(await p.evaluate(()=>[target,$('target').value,game.pieces]),[20,'20',s.game.pieces]);
  // across to the other network and back in the middle of a game: each takes over the board and the pieces to come
  for(const v of[60,20]){const was=await p.evaluate(()=>({random,board:Array.from(board).join(''),pieces:game.pieces}));await to(v);await p.tap('#flat');await p.waitForTimeout(1200);await p.tap('#flat');await stop();const s=await stored(p),n=s.game.pieces-was.pieces;assert(n>0&&s.game.mixed);
   use(v);new Uint8Array(w.memory.buffer,w.state()+8,200).set(Uint8Array.from(was.board,Number));new DataView(w.memory.buffer).setBigUint64(w.state(),BigInt(was.random),true);w.resume();for(let k=0;k<n;)k+=w.play(Math.min(1024,n-k),0);assert.equal(s.board,Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join(''),'handed over to '+v);console.log('handed over to',v+'%, then',n,'pieces')}
  // to 60, another network, and back: it thinks on every move there, and the moves are the player's own
  for(const v of[60,20]){await to(v);await p.evaluate(()=>restart());await p.waitForFunction(()=>!busy);await p.tap('#flat');await p.waitForTimeout(6000);await p.tap('#flat');await stop();const h=await stored(p),g=h.game;assert(!g.mixed&&g.target===v&&g.pieces>500);assert.deepEqual(again(h),[h.random,h.board],'at '+v);
   const all=g.searched===g.pieces;assert(v===60?all:!all);console.log(v+'%:',(400*g.quads/g.lines).toFixed(1)+'% over',g.pieces);if(v===60){assert(Math.abs(4*g.quads/g.lines-.6)<.12);await shot(p,'target-high')}}
  // the estimate: only between the rates it was measured at, and equal to the measurements there
  const e=await p.evaluate(()=>Array.from({length:50},(_,i)=>{const e=estimate(15+i);return e&&{much:e[0],guess:e.guess}})),l=config.networks.flatMap(n=>n.lives);for(let t=15;t<=64;t++)assert.equal(!!e[t-15],t>=l[0][0]&&t<=l[l.length-1][0],'estimate at '+t);
  for(let t=21;t<=64;t++)assert(e[t-15].much<=e[t-16].much*1.0001&&e[t-15].guess===(t>44&&t<48),'estimate at '+t);assert.deepEqual(await p.evaluate(l=>l.map(x=>+estimate(x[0])[0].toPrecision(4)),l.slice(1)),l.slice(1).map(x=>x[1]));await to(46);assert((await p.textContent('#estimate')).includes('guess'));await to(15);assert((await p.textContent('#estimate')).includes('not measured'));
  // while picking, the slider changes where the pieces would go, and what is shown is what is played
  await p.evaluate(()=>restart());await p.waitForFunction(()=>!busy&&!game.pieces);await to(15);await p.tap('#flat');await p.waitForTimeout(700);await p.tap('#flat');await stop();await p.tap('#pick');await p.waitForFunction(()=>plans&&!busy);
  const moved=await p.evaluate(async()=>{let differ=0,wrong=0;for(let n=0;n<60;n++){const was=JSON.stringify(plans),k=n%7;$('target').value=[15,44,60][n%3];$('target').oninput();while(busy||!plans)await frame();differ+=was!==JSON.stringify(plans);const plan=JSON.stringify(plans[k]);pick(k);while(busy||wanted.length||falling){if(falling)falling.phase=1;await frame()}wrong+=plan!==JSON.stringify(last);while(!over&&!plans)await frame();if(over)break}return{differ,wrong}});console.log('picking while the slider moves:',JSON.stringify(moved));assert(moved.differ>5&&!moved.wrong);
  // a slider moved in the middle of a dealt piece
  if(!await p.evaluate(()=>over)){await p.evaluate(async()=>{pick(3);while(!falling)await frame();$('target').value=30;$('target').oninput()});await p.waitForFunction(()=>!busy&&!falling&&plans&&target===30)}
  await p.tap('#pick');
  // whole games at one rate with unkind pieces are counted there, and nowhere else
  await to(40);await p.evaluate(()=>{$('dial').value=STRENGTHS.indexOf(.99);$('dial').oninput()});if(await p.isVisible('#fresh'))await p.click('#fresh');await p.waitForFunction(()=>!busy&&!game.pieces);await p.tap('#flat');await p.waitForFunction(()=>(done['40|0.99']||none).games>=2,null,{timeout:60000});await stop();s=await stored(p);assert.deepEqual(Object.keys(s.done),['40|0.99']);
  await p.evaluate(()=>{$('dial').value=0;$('dial').oninput()});await p.tap('#flat');await p.waitForTimeout(300);await stop();if(await p.evaluate(()=>flat))await p.tap('#flat');await stop();await p.fill('#speed','12');await p.tap('#play');await p.waitForFunction(()=>playing&&falling&&falling.phase>.35&&falling.phase<.6,null,{polling:20});await shot(p,'target-phone');await stop();
  await p.setViewportSize({width:320,height:568});await p.waitForTimeout(200);assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));await shot(p,'target-small');assert.deepEqual(p.errors,[]);console.log('target ok')};
 // What the preview shows is what is then played, whichever player it is, thinking or not.
 const preview=async()=>{
  const p=await open({viewport:{width:1280,height:720},colorScheme:'light'});
  let ended=0;
  for(const i of[0,1]){
   if(i)await p.evaluate(()=>{$('target').value=20;$('target').oninput()});
   await p.click('#pick');await p.waitForFunction(()=>plans);
   const r=await p.evaluate(async()=>{busy=true;let wrong=0,thought=0,ends=0,lines=0;for(let n=0;n<3000;n++){if(over){await newGame()}
     const k=n%3?4+n%2:Math.floor(Math.random()*7),was=JSON.stringify(plans[k]),r=await ask({pick:k,peek:true});r.moves=unpack(r.moves);r.picked=true;r.strength=game.pieces?game.strength:strength;wrong+=was!==JSON.stringify(r.moves[0]);thought+=r.moves[0].searched;ends+=r.over;lines+=r.moves[0].lines>0;commit(r)}busy=false;if(over)await newGame();draw();return{wrong,thought,ends,lines}});
   console.log((i?20:40)+'%, 3000 previews:',JSON.stringify(r));assert.equal(r.wrong,0);assert(r.thought>100);ended+=r.ends;
   // through the mouse and the keyboard
   for(let n=0;n<25;n++){const k=n*3%7,b=`#picker button:nth-child(${k+1})`;await p.hover(b);const plan=await p.waitForFunction(()=>shownPlan()&&JSON.stringify(shownPlan())).then(x=>x.jsonValue());
    if(n===20)await shot(p,'preview-'+i);if(n%2)await p.click(b);else await p.keyboard.press('IOJLSZT'[k]);await p.waitForFunction(()=>!busy&&!falling);assert.equal(await p.evaluate(()=>JSON.stringify(last)),plan)}
   await p.mouse.move(5,5);assert.equal(await p.evaluate(()=>aim),-1);
   const n=await count(p);await p.focus('#pick');await p.keyboard.press('Tab');assert.equal(await p.evaluate(()=>aim),0);await p.keyboard.press('Tab');assert.equal(await p.evaluate(()=>aim),1);assert.equal(await count(p),n);await p.keyboard.press('Enter');await p.waitForFunction(n=>game.pieces===n+1&&!busy,n);
   await p.click('#pick');assert.equal(await p.evaluate(()=>picking),false)}
  assert(ended>0);assert.deepEqual(p.errors,[]);console.log('preview ok')};
 // On a desktop everything needed to play fits beside the board, with no scrolling.
 const layout=async()=>{
  const p=await open({viewport:{width:1280,height:720},colorScheme:'light'});await p.fill('#speed','55');await p.click('#play');await p.waitForTimeout(2500);await p.click('#play');await p.waitForFunction(()=>!busy);
  for(const[width,height]of[[1280,720],[1440,900],[1920,1080],[1000,768]])for(const on of[false,true]){
   await p.setViewportSize({width,height});if(await p.evaluate(()=>picking)!==on)await p.click('#pick');if(on){await p.hover('#picker button:nth-child(7)');await p.waitForFunction(()=>shownPlan())}await p.waitForTimeout(150);
   const r=await p.evaluate(()=>{const box=s=>document.querySelector(s).getBoundingClientRect(),b=box('#board');return{board:[b.width,b.height].map(Math.round),low:Object.fromEntries(['.boardwrap','#pick','#change','#risk','#chart','#speed'].map(s=>[s,Math.round(box(s).bottom)])),side:document.documentElement.scrollWidth>innerWidth,over:b.right>box('.target').left}});
   console.log(width,height,on?'picking':'',JSON.stringify(r));await shot(p,`layout-${width}${on?'-pick':''}`);
   assert(!r.side&&!r.over);for(const[k,v]of Object.entries(r.low))if(k!=='#speed'||width>=1180)assert(v<=height,k+' is off the screen')}
  assert.deepEqual(p.errors,[]);console.log('layout ok')};
 const only=process.argv[3];if(only){await({wide,phone,dial,pick,target,nes,fall,preview,layout})[only]();await b.close();return server.close()}
 await dial();await wide();await phone();await pick();await target();await nes();await fall();await preview();await layout();await b.close();server.close()})().catch(e=>{console.error(e);process.exit(1)});
