// Plays the page in a browser. usage: node test.js SHOTS_DIR [wide|phone|dial|pick|players]
const {chromium}=require('playwright'),http=require('http'),fs=require('fs'),path=require('path'),assert=require('assert'),out=process.argv[2],dir=path.join(__dirname,'..'),site=path.join(dir,'..');
const types={'.html':'text/html','.js':'text/javascript','.css':'text/css','.json':'application/json','.wasm':'application/wasm','.bin':'application/octet-stream','.svg':'image/svg+xml','.woff':'font/woff'};
(async()=>{
 const server=http.createServer((q,r)=>{const f=path.join(site,q.url.endsWith('/')?q.url+'index.html':q.url);if(!fs.existsSync(f)){r.writeHead(404);return r.end()}r.writeHead(200,{'content-type':types[path.extname(f)]});r.end(fs.readFileSync(f))}).listen(0);
 const root=`http://localhost:${server.address().port}/`,url=root+'endless/',b=await chromium.launch();
 const open=async(o)=>{const c=await b.newContext({deviceScaleFactor:2,...o});const p=await c.newPage();p.errors=[];watch(p);await p.goto(url);await ready(p);return p};
 const watch=p=>{p.on('pageerror',e=>p.errors.push(e.message));p.on('console',m=>m.type()==='error'&&p.errors.push(m.text()));p.on('request',r=>{if(!r.url().startsWith(root)&&!r.url().startsWith('data:'))p.errors.push('request '+r.url())})};
 const ready=p=>p.waitForFunction(()=>!document.getElementById('play').disabled),count=p=>p.evaluate(()=>game.pieces),stored=p=>p.evaluate(()=>JSON.parse(localStorage.getItem(key)));
 const shot=(p,n,o)=>p.evaluate(()=>scrollTo(0,0)).then(()=>p.screenshot({path:`${out}/live-${n}.png`,...o}));
 const w=(await WebAssembly.instantiate(fs.readFileSync(dir+'/player.wasm'))).instance.exports,config=JSON.parse(fs.readFileSync(dir+'/player.json'));
 const use=p=>{new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+'/'+p.network),w.network());w.ready(p.priceOfDying,p.searchAbove,p.searchTop,p.onlyTetrises)};
 new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+'/'+config.judge),w.judgeNetwork());use(config.players[0]);
 function again(s){w.begin(s.game.seed);for(let n=0;n<s.game.pieces;)n+=w.play(Math.min(1024,s.game.pieces-n),s.game.strength);const v=new DataView(w.memory.buffer),a=w.state();return[v.getBigUint64(a,true).toString(),Array.from(new Uint8Array(w.memory.buffer,a+8,200)).join('')]}
 const wide=async()=>{
  const p=await open({viewport:{width:1280,height:800},colorScheme:'light'});
  await p.keyboard.press('ArrowRight');await p.waitForFunction(()=>game.pieces===1);
  await p.keyboard.press(' ');await p.waitForTimeout(1500);await p.keyboard.press(' ');await p.waitForFunction(()=>!busy);const slow=await count(p);assert(slow>3&&slow<15,'slow '+slow);
  await p.fill('#speed','60');await p.click('#play');await p.waitForTimeout(1000);const mid=await count(p);assert(mid>slow+20,'mid '+mid);
  await p.click('#flat');await p.waitForTimeout(5000);const flat=await count(p);console.log('flat out in the page:',await p.textContent('#speedOut'));assert(flat>mid+3000,'flat '+flat);await shot(p,'wide-flat');
  await p.click('#play');await p.waitForFunction(()=>!busy);let s=await stored(p);assert.deepEqual(again(s),[s.random,s.board]);
  await p.evaluate(()=>{saving=false;localStorage.setItem(key,localStorage.getItem(key).replaceAll('"searched"','"looked"'))}); // as the first version saved it
  await p.reload();await ready(p);assert.equal(await count(p),s.game.pieces,'reload');assert.equal(await p.evaluate(()=>game.searched),s.game.searched);assert.equal(await p.textContent('#problem'),'');
  // a second tab must not touch the tally
  const q=await p.context().newPage();q.errors=[];watch(q);await q.goto(url);await ready(q);assert((await q.textContent('#problem')).includes('another tab'));await q.keyboard.press('ArrowRight');await q.close();
  await p.click('#flat');await p.waitForTimeout(1500);await p.reload();await ready(p); // interrupted while playing
  s=await stored(p);assert.deepEqual(again(s),[s.random,s.board],'after an interruption');assert(s.game.pieces>flat);
  await p.click('#whole');await shot(p,'wide-whole',{fullPage:true});await p.click('#recent');
  // a hopeless board must end the game, count it and start another
  await p.evaluate(()=>{saving=false;const s=JSON.parse(localStorage.getItem(key));s.board=Array.from({length:200},(_,i)=>i>=60&&(i+(i/10|0))%2?3:0).join('');localStorage.setItem(key,JSON.stringify(s))});await p.reload();await ready(p);
  await p.fill('#speed','30');await p.click('#play');await p.waitForFunction(()=>over);await shot(p,'wide-over');await p.waitForFunction(()=>!over&&game.pieces>3,null,{timeout:15000});
  s=await p.evaluate(()=>({done,past,pieces:game.pieces}));assert.equal(s.done[0].games,1);assert.equal(s.past.length,1);assert(s.pieces<100);assert.deepEqual(p.errors,[]);console.log('wide ok')};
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
  await p.click('#flat');await p.waitForFunction(()=>(done[.5]||none).games>=3,null,{timeout:40000});await p.click('#play');await p.waitForFunction(()=>!busy);
  for(let i=0;i<2;i++)if(await p.evaluate(()=>over||!game.pieces)){await p.click('#step');await p.waitForFunction(()=>!busy)}
  let s=await stored(p);assert.equal(s.game.mixed,false);assert.equal(s.game.strength,.5);assert.deepEqual(again(s),[s.random,s.board],'replay at .5');
  await shot(p,'dial',{fullPage:true});const n=s.done[.5].games;await turn(.99);await p.click('#step');await p.waitForFunction(()=>game.mixed);await p.click('#play');await p.waitForFunction(()=>(done[.99]||none).games>=1,null,{timeout:40000});
  await p.click('#play');await p.waitForFunction(()=>!busy);s=await stored(p);assert.equal(s.done[.5].games,n,'the mixed game was counted');assert(s.past.some(x=>x.mixed));
  await p.reload();await ready(p);assert.equal(await p.evaluate(()=>strength),.99);console.log('at .5:',JSON.stringify(s.done[.5]),'at .99:',JSON.stringify(s.done[.99]));assert.deepEqual(p.errors,[]);
  const q=await p.context().newPage();q.errors=[];watch(q);await q.setViewportSize({width:390,height:844});await q.goto(root);await q.screenshot({path:out+'/live-index.png'});await q.click('.choice');await ready(q);assert.deepEqual(q.errors,[]);console.log('dial ok')};
 // You pick: the network places the pieces tapped, in order, and the game stays out of the tally.
 const pick=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),idle=()=>p.waitForFunction(()=>!busy&&!wanted.length),tap=k=>p.tap(`#picker button:nth-child(${k+1})`);
  await p.tap('#flat');await p.waitForTimeout(1200);await p.tap('#pick');await idle();const from=await p.evaluate(()=>({n:game.pieces,random,board:Array.from(board).join('')}));
  assert(await p.evaluate(()=>document.querySelector('#picker').getBoundingClientRect().bottom<=innerHeight&&document.documentElement.scrollWidth<=innerWidth),'the pieces are off the first screen');
  await tap(0);await idle();assert.equal(await count(p),from.n+1);assert.equal(await p.evaluate(()=>last.slot>>2),0);assert.equal(await p.evaluate(()=>random),from.random,'the random pieces moved on');
  for(const k of[5,4])await tap(k);await p.waitForFunction(()=>falling&&falling.phase>.35);await shot(p,'pick');await idle();assert.equal(await count(p),from.n+3);await shot(p,'pick-after');
  // the same picks from the same board, asked of the player directly
  new Uint8Array(w.memory.buffer,w.state()+8,200).set(Uint8Array.from(from.board,Number));w.resume();for(const k of[0,5,4])w.playPicked(k);assert.equal(await p.evaluate(()=>Array.from(board).join('')),Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join(''));
  let s=await stored(p);assert(s.game.mixed&&s.game.picked);await p.reload();await ready(p);assert.equal(await count(p),from.n+3);
  // only S and Z must kill it, and the next pick starts a new game
  await p.tap('#pick');const n=await p.evaluate(async()=>{const was=game.pieces;for(let i=0;!over&&i<3000;i++){if(wanted.length<9)pick(4+i%2);if(falling)falling.phase=1;await frame()}while(busy)await frame();return game.pieces-was});assert(await p.evaluate(()=>over),'S and Z never killed it');await shot(p,'pick-over');
  s=await stored(p);assert.deepEqual(s.done,{});assert.equal(s.past.length,1);await tap(1);await idle();assert.equal(await count(p),1);
  await p.tap('#play');await p.waitForTimeout(900);assert(await p.evaluate(()=>playing&&!picking&&game.pieces>1&&document.querySelector('#picker').hidden));assert.deepEqual(p.errors,[]);console.log('pick ok, S and Z lasted about',n)};
 // Two players: the second is fetched when chosen, and each has its own game, tally and replay.
 const players=async()=>{
  const p=await open({viewport:{width:390,height:844},colorScheme:'light',isMobile:true,hasTouch:true}),second=config.players[1].network,asked=[];p.on('request',r=>asked.push(r.url().split('/').pop()));
  const choose=k=>p.tap(`#players button:nth-child(${k+1})`),loaded=i=>p.waitForFunction(i=>loading<0&&player===config.players[i],i),stop=async()=>{await p.tap('#play');await p.waitForFunction(()=>!busy)};
  assert(await p.evaluate(()=>document.getElementById('play').getBoundingClientRect().bottom<=innerHeight&&document.documentElement.scrollWidth<=innerWidth),'Play is off the first screen');
  await p.tap('#flat');await p.waitForTimeout(1500);assert(!asked.includes(second),'fetched before it was chosen');
  // a failed download leaves the first player going
  await p.context().route('**/'+second,r=>r.fulfill({status:404,body:''}));await choose(1);await p.waitForFunction(()=>document.getElementById('problem').textContent.includes('could not be loaded'));await p.waitForFunction(()=>loading<0&&playing);
  let n=await count(p);await p.waitForTimeout(800);assert(await count(p)>n);await p.context().unroute('**/'+second);await stop();p.errors=p.errors.filter(e=>!e.includes('404'));
  const first=await stored(p);assert.deepEqual(again(first),[first.random,first.board],'after a failed download');
  let go;const held=new Promise(r=>go=r);await p.context().route('**/'+second,async r=>{await held;await r.continue()});await choose(1);await p.waitForTimeout(200);assert((await p.textContent('#players')).includes('Loading'));assert(await p.isDisabled('#play'));await shot(p,'players-loading');go();await loaded(1);
  assert.equal(await count(p),0);assert.equal(await p.evaluate(()=>Object.keys(done).length),0);assert.equal(await p.textContent('#problem'),'');
  await p.tap('#play');await p.waitForTimeout(3000);await stop();let s=await stored(p);use(config.players[1]);assert(s.game.pieces>1000);assert.deepEqual(again(s),[s.random,s.board],'the second player');console.log('second player:',s.game.pieces,'pieces,',s.game.searched,'searched');
  use(config.players[0]);assert.notDeepEqual(again(s),[s.random,s.board],'both players play alike');use(config.players[1]);
  // it can be handed pieces, and dealt unkind ones, too
  await p.tap('#pick');await p.waitForFunction(()=>!busy);const b=await p.evaluate(()=>Array.from(board));await p.tap('#picker button:nth-child(6)');await p.waitForFunction(()=>!busy&&!wanted.length);
  new Uint8Array(w.memory.buffer,w.state()+8,200).set(b);w.resume();w.playPicked(5);assert.equal(await p.evaluate(()=>Array.from(board).join('')),Array.from(new Uint8Array(w.memory.buffer,w.state()+8,200)).join(''));await shot(p,'players-pick');await p.tap('#pick');
  await p.evaluate(()=>{$('dial').value=STRENGTHS.indexOf(.99);$('dial').oninput()});await p.click('#fresh');await p.waitForFunction(()=>!busy&&!game.pieces);await p.tap('#flat');await p.waitForFunction(()=>(done[.99]||none).games>=2,null,{timeout:60000});await stop();
  await p.tap('#flat');await p.waitForTimeout(400);if(await p.evaluate(()=>playing))await stop();
  s=await stored(p);await p.reload();await ready(p);assert.equal(await p.evaluate(()=>player.id),config.players[1].id);assert.equal(await count(p),s.game.pieces);
  // back to the first: same game, same tally, and the dial where it was
  await choose(0);await loaded(0);const back=await stored(p);assert.deepEqual({...back,speed:0},{...first,speed:0});assert.equal(await p.evaluate(()=>strength),0);
  await choose(1);await loaded(1);assert.deepEqual({...await stored(p),speed:0},{...s,speed:0});assert.equal(asked.filter(x=>x===second).length,3);
  // chosen while playing, it carries on playing
  await choose(0);await loaded(0);await p.fill('#speed','12');await p.tap('#play');await p.waitForTimeout(700);await choose(1);await loaded(1);await p.waitForFunction(()=>playing&&falling&&falling.phase>.35&&falling.phase<.6,null,{polling:20});await shot(p,'players');await p.tap('#play');
  await p.setViewportSize({width:1280,height:800});await p.waitForFunction(()=>!busy);await shot(p,'players-wide',{fullPage:true});await p.setViewportSize({width:320,height:568});await p.waitForTimeout(200);assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));await shot(p,'players-small');
  assert.deepEqual(p.errors,[]);console.log('players ok')};
 const only=process.argv[3];if(only){await({wide,phone,dial,pick,players})[only]();await b.close();return server.close()}
 await dial();await wide();await phone();await pick();await players();await b.close();server.close()})().catch(e=>{console.error(e);process.exit(1)});
