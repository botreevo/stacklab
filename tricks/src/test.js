// Plays the page in a browser with real touches and mouse. usage: node test.js SHOTS_DIR [phone|small|desktop|myth|variants|rotate|best|finish|tail|levels|practice|luck|count|record|tabs|damaged|page|quit|model|forecast|file|resume|hint|numbers|settings]. Needs Playwright.
const {chromium}=require('playwright'),http=require('http'),fs=require('fs'),path=require('path'),assert=require('assert'),out=process.argv[2],site=path.join(__dirname,'../..');
const types={'.html':'text/html','.js':'text/javascript','.css':'text/css','.svg':'image/svg+xml','.woff':'font/woff','.bin':'application/octet-stream'};
let meddle=null; // (path, response) => true if it has answered instead, for a file that is slow or missing
(async()=>{
 const server=http.createServer((q,r)=>{const u=q.url.split('?')[0],f=path.join(site,u.endsWith('/')?u+'index.html':u);if(meddle&&meddle(u,r))return;if(!fs.existsSync(f)){r.writeHead(404);return r.end()}r.writeHead(200,{'content-type':types[path.extname(f)]});r.end(fs.readFileSync(f))}).listen(0);
 const root=`http://localhost:${server.address().port}/`,b=await chromium.launch();
 const open=async(o,q='')=>{const c=await b.newContext(o),p=await c.newPage();p.errors=[];p.on('pageerror',e=>p.errors.push(e.message));p.on('console',m=>m.type()==='error'&&p.errors.push(m.text()));p.on('request',r=>{if(!r.url().startsWith(root))p.errors.push('request '+r.url())});await p.goto(root+'tricks/'+q);await p.evaluate(()=>document.fonts.ready);return p};
 // With luck a placement may wait for its odds.
 const dealt=p=>p.waitForFunction(()=>!waiting);
 // Luck is set in the settings.
 const luck=async(p,id)=>{await p.tap('#settingsOpen');await p.tap(id);await p.tap('#settingsClose')};
 const shot=(p,n)=>p.screenshot({path:`${out}/tricks-${n}.png`}),near=p=>p.evaluate(()=>new Promise(r=>requestAnimationFrame(()=>requestAnimationFrame(r))));
 // A plain player: keeps the last column open for long pieces while the stack is low, and otherwise avoids holes and height.
 const choose=p=>p.evaluate(()=>{let best=-1,most=-Infinity;ps.forEach((m,k)=>{const r=Rules.after(game.board,game.piece,m),h=[];let holes=0,rough=0,wells=0;
  for(let j=0;j<10;j++){let t=0;for(let i=0;i<20;i++){if(r.board[i*10+j]){if(!t)t=20-i}else if(t)holes++}h.push(t)}
  for(let j=0;j<8;j++)rough+=Math.abs(h[j]-h[j+1]);for(let j=0;j<9;j++){const d=Math.min(j?h[j-1]:99,j<8?h[j+1]:99)-h[j];if(d>2)wells+=d-2}
  const top=Math.max(...h),high=top>9,v=(r.full.length===4?400:(high?20:-25)*r.full.length)-60*holes-4*rough-15*wells-(high?15*(top-9):0)-(h[9]?high?10:70:0)-(r.topped?1e6:0)-h.reduce((a,x)=>a+x,0)*.5;if(v>most){most=v;best=k}});
  return{k:best,turn:ps[best].turn,point:targets[best],centre:centres[best]}});
 const box=async p=>{const r=await p.locator('#board').boundingBox();return{...r,cell:r.width/10}};
 // Fingers, through the browser's own input, so the page sees what a phone would send.
 const finger=async p=>{const c=await p.context().newCDPSession(p),send=(type,pts)=>c.send('Input.dispatchTouchEvent',{type,touchPoints:pts.map(([x,y])=>({x,y}))});return{down:(x,y)=>send('touchStart',[[x,y]]),move:(x,y)=>send('touchMove',[[x,y]]),up:()=>send('touchEnd',[])}};
 const tap=async(p,f)=>{const r=await box(p),n=await p.evaluate(()=>game.placed);await f.down(r.x+r.width*.3,r.y+r.height*.4);await f.up();assert.equal(await p.evaluate(()=>game.placed),n+1,'a tap places one piece')};
 // Drags as a person does: looks at where the aim is, moves the finger, looks again, until the wanted placement shows.
 async function dragTo(p,f,want){
  const r=await box(p);let x=r.x+r.width/2,y=r.y+r.height/2;await f.down(x,y);await p.waitForTimeout(170);
  for(let n=0;n<60;n++){await near(p);const s=await p.evaluate(()=>({i:aimI,j:aimJ,k:hovered()})),di=want.point[0]-s.i,dj=want.point[1]-s.j;if(s.k===want.k&&Math.hypot(di,dj)<.35)break;
   const d=Math.hypot(di,dj),go=Math.min(d*.45,2.5);x+=dj/d*go*r.cell;y+=di/d*go*r.cell;x=Math.min(r.x+r.width+20,Math.max(2,x));await f.move(x,y);}
  await f.up();return p.evaluate(()=>hovered())}
 async function phone(o,name,q,seed){
  const p=await open({...o,isMobile:true,hasTouch:true},q+'seed='+seed),f=await finger(p);
  const fit=await p.evaluate(()=>({side:document.documentElement.scrollWidth<=innerWidth,buttons:document.getElementById('rotate').getBoundingClientRect().bottom<=innerHeight}));assert(fit.side&&fit.buttons,JSON.stringify(fit));
  assert(await p.isVisible('#hint'));await shot(p,name+'-start');
  let hit=0,turned=0,shots={};
  while(!await p.evaluate(()=>game.over)){
   const want=await choose(p),k=await dragTo(p,f,want);
   if(k===want.k)hit++;else{ // turn it instead, as a person would when the aim keeps giving another turn
    for(let n=0;n<4&&await p.evaluate(()=>ps[hovered()].turn)!==want.turn;n++){await p.tap('#rotate');await near(p)}
    want.point=want.centre;turned++;await dragTo(p,f,want)}
   await near(p);
   const placed=await p.evaluate(()=>game.placed);if([40,95,99].includes(placed)&&!shots[placed]){shots[placed]=1;await shot(p,`${name}-${placed}`)}
   const before=await p.evaluate(()=>({t:game.tricks,h:hovered(),m:ps[hovered()]}));await tap(p,f);
   assert.deepEqual(await p.evaluate(()=>game.moves[game.moves.length-1]),[before.m.turn,before.m.row,before.m.col],'the piece goes where the ghost was');
   if(!shots.trick&&await p.evaluate(()=>game.tricks)>before.t){shots.trick=1;await near(p);await shot(p,name+'-trick')}
   if(placed===30){const s=await p.evaluate(()=>[game.board.join(''),game.piece,game.placed,times]);await p.reload();assert.deepEqual(await p.evaluate(()=>[game.board.join(''),game.piece,game.placed,times]),s,'a reload carries on')}}
  if(await p.isVisible('#myth')){await p.waitForTimeout(2400);await shot(p,name+'-myth');await p.tap('#mythOn')}
  const e=await p.evaluate(()=>({level:document.getElementById('result').textContent,placed:game.placed,tricks:game.tricks,longs:game.longs,ts:game.ts,topped:game.topped,best:read().best,times,text:document.getElementById('end').innerText}));
  await p.waitForTimeout(800);await shot(p,name+'-end');console.log(name,'aimed straight',hit,'turned',turned,JSON.stringify(e));
  assert(e.topped||!q.includes('finish=off')||e.longs>=3&&e.ts%2===0);assert(Object.keys(e.best).length===1&&e.times.length===e.tricks&&e.times.every((t,i)=>t>(e.times[i-1]||0))&&e.text.includes('last trick at'));
  await p.tap('#same');assert.equal(await p.evaluate(()=>game.seed),seed);await p.tap('#restart');assert.equal(await p.evaluate(()=>game.placed),0);assert(!p.url().includes('seed'));assert.deepEqual(p.errors,[]);return e}
 const parts={
  phone:async()=>{const e=await phone({viewport:{width:390,height:664}},'phone','?',1921);assert.deepEqual([e.placed,e.tricks,e.level],[100,10,'Myth'])}, // with these pieces the plain player gets there,
  small:async()=>{await phone({viewport:{width:320,height:568}},'small','?pieces=30&finish=off&',13)},
  desktop:async()=>{
   const p=await open({viewport:{width:1280,height:800},colorScheme:'dark'},'?seed=13');const r=await box(p),to=([i,j])=>[r.x+j*r.cell,r.y+(i-4)*r.cell];let wheels=0;
   while(!await p.evaluate(()=>game.over)){const want=await choose(p);await p.mouse.move(...to(want.point));
    if(await p.evaluate(()=>hovered())!==want.k){await p.mouse.move(...to(want.centre));for(let n=0;n<4&&await p.evaluate(()=>ps[hovered()].turn)!==want.turn;n++){if(n%2)await p.keyboard.press('Shift');else await p.mouse.wheel(0,100);await near(p);wheels++}}
    assert.equal(await p.evaluate(()=>hovered()),want.k,'the mouse reaches it');await near(p);const n=await p.evaluate(()=>game.placed);if([50,99].includes(n))await shot(p,'desktop-'+n);await p.mouse.down();await p.mouse.up();assert.equal(await p.evaluate(()=>game.placed),n+1)}
   await p.waitForTimeout(800);await shot(p,'desktop-end');console.log('desktop turned',wheels,await p.evaluate(()=>JSON.stringify({placed:game.placed,tricks:game.tricks,longs:game.longs,ts:game.ts,topped:game.topped})));
   await p.click('#again');assert.equal(await p.evaluate(()=>game.placed),0);assert.deepEqual(p.errors,[])},
  myth:async()=>{for(const[name,o]of[['phone',{viewport:{width:390,height:664},isMobile:true,hasTouch:true}],['desktop',{viewport:{width:1280,height:800}}]]){
   const p=await open(o,'?demo=myth');await shot(p,`myth-${name}-before`);const want=await p.evaluate(()=>{const k=ps.findIndex(m=>Rules.after(game.board,game.piece,m).full.length===4);return{k,point:targets[k]}});
   if(o.hasTouch){const f=await finger(p);assert.equal(await dragTo(p,f,want),want.k);await tap(p,f)}else{const r=await box(p);await p.mouse.click(r.x+want.point[1]*r.cell,r.y+(want.point[0]-4)*r.cell)}
   assert(await p.isVisible('#myth'));await p.waitForTimeout(3000);await shot(p,`myth-${name}`);await p.click('#mythOn');assert(await p.isHidden('#myth'));await shot(p,`myth-${name}-end`);
   assert.equal(await p.evaluate(()=>localStorage.getItem(key)&&read().best),o.hasTouch?undefined:null);await p.click('#again');await p.waitForURL(u=>!u.search);assert.equal(await p.evaluate(()=>game.placed),0);assert.deepEqual(p.errors,[])}},
  best:async()=>{const p=await open({viewport:{width:1280,height:800}});
   const wins=(a,b)=>p.evaluate(([a,b])=>[better(a,b),better(b,a)],[a,b]),g=(times,ms=0)=>({tricks:times.length,times,ms});
   for(const[a,b,why]of[[g([50,90]),g([10]),'more tricks'],[g([50,80],999),g([10,90],100),'the last trick, whatever the total time'],[g([10,90]),g([20,90]),'the trick before'],[g([1,60]),{tricks:2,topped:0,ms:70},'a best kept before times were']])assert.deepEqual(await wins(a,b),[true,false],why);
   assert.deepEqual(await wins(g([]),g([])),[false,false]);assert.equal(await p.evaluate(()=>better({tricks:0,times:[]},undefined)),true);assert.equal(await p.evaluate(()=>fine(59960)+' '+fine(125340)),'0:59.9 2:05.3');assert.deepEqual(p.errors,[])},
  finish:async()=>{
   const p=await open({viewport:{width:390,height:664},isMobile:true,hasTouch:true},'?demo=finish&finish=3'),f=await finger(p),say=()=>near(p).then(()=>p.textContent('#say')),board=()=>p.evaluate(()=>game.board.join(''));
   const aimFor=good=>p.evaluate(good=>{const left=100-game.placed,k=ps.findIndex(m=>(left===1?Rules.after(game.board,game.piece,m).full.length===4:Rules.keeps(game.board,game.piece,m,1,left))===good);return k<0?null:{k,turn:ps[k].turn,point:targets[k],centre:centres[k]}},good);
   assert.equal(await say(),'A myth is still possible');await shot(p,'finish-3');
   for(const n of[2,1,0]){const want=await aimFor(true);assert.equal(await dragTo(p,f,want),want.k);if(n<2){await near(p);await shot(p,'finish-'+(n+1))}await tap(p,f)}
   assert(await p.isVisible('#myth'));await p.waitForTimeout(2400);await p.tap('#mythOn');await shot(p,'finish-end');
   const seen=new Set([await board()]);await p.tap('#again');seen.add(await board());assert.equal(seen.size,2);
   let want;while(!(want=await aimFor(false))){await p.evaluate(()=>begin(newSeed()))}await dragTo(p,f,want);await tap(p,f);assert.notEqual(await say(),'A myth is still possible');await shot(p,'finish-missed');
   while(!await p.evaluate(()=>game.over))await tap(p,f);await p.waitForTimeout(800);await shot(p,'finish-missed-end');assert(await p.isHidden('#myth'));assert.equal(await p.evaluate(()=>read().best),undefined);
   await p.tap('#link');await p.waitForURL(u=>u.search==='?finish=3');assert.equal(await p.evaluate(()=>game.placed+' '+settings.finish),'0 3');
   assert.equal(await (await open({},'')).evaluate(()=>variant),'{"pieces":100,"last":true,"guarantees":false,"finish":2}');assert.deepEqual(p.errors,[])},
  tail:async()=>{
   const p=await open({viewport:{width:390,height:664},isMobile:true,hasTouch:true},'?demo=finish'),f=await finger(p);
   assert.equal(await p.evaluate(()=>settings.finish+' '+(100-game.placed)),'2 4');await near(p);await shot(p,'tail-4');
   // Takes the placement that leaves the most types, until the third-last piece fits, then finishes.
   let tries=0;for(;;tries++){assert(tries<30);
    const want=await p.evaluate(()=>{let k=-1,n=0;ps.forEach((m,q)=>{if(!Rules.keeps(game.board,game.piece,m,1,4))return;const w=Rules.working(Rules.after(game.board,game.piece,m).board,1,3).length;if(w>n){n=w;k=q}});return{k,point:targets[k]}});
    assert.equal(await dragTo(p,f,want),want.k);await tap(p,f);await near(p);const hope=await p.evaluate(()=>game.hope);assert.equal(await p.textContent('#say')==='A myth is still possible',hope);if(hope)break;await shot(p,'tail-unlucky');await p.evaluate(()=>begin(newSeed()))}
   await shot(p,'tail-3');
   for(const left of[3,2,1]){const want=await p.evaluate(left=>{const k=ps.findIndex(m=>left===1?Rules.after(game.board,game.piece,m).full.length===4:Rules.keeps(game.board,game.piece,m,1,left));return{k,point:targets[k]}},left);assert.equal(await dragTo(p,f,want),want.k);await tap(p,f)}
   assert(await p.isVisible('#myth'));await p.waitForTimeout(2400);await p.tap('#mythOn');await p.tap('#link');await p.waitForURL(u=>u.search==='?finish=2');await near(p);await p.evaluate(()=>scrollTo(0,999));await shot(p,'tail-game');
   const v=await Promise.all(['','?finish=2','?finish=off','?finish=off&guarantees=on','?finish=3','?finish=on','?evens=off','?guarantees=off'].map(async q=>(await open({},q)).evaluate(()=>variant.slice(26)+'|'+document.getElementById('rules').textContent.trim())));
   assert(v.every(x=>x.split('|')[1]==='Clear four lines at once: that’s a trick, and nothing else scores.'));assert.deepEqual(v.map(x=>x.split('|')[0]),['"guarantees":false,"finish":2}','"guarantees":false,"finish":2}','"guarantees":true}','"guarantees":true}','"guarantees":true,"finish":true}','"guarantees":false,"finish":2}','"longs":true,"evens":false}','"guarantees":false}']); assert.deepEqual(p.errors,[]);console.log('boards tried',tries+1)},
  levels:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true},V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',FIRST='{"pieces":100,"last":true,"guarantees":true}',text=(p,id)=>p.evaluate(id=>document.getElementById(id).textContent,id);
   const p=await open(phone);assert.equal(await text(p,'say'),'');
   // Ends the game in hand with a number of tricks, through the page's own finish.
   const end=async(p,tricks,last)=>{await p.evaluate(([tricks,last])=>{begin(newSeed());game.tricks=tricks;game.placed=100;game.over=true;times=Array.from({length:tricks},(_,i)=>last-1000*(tricks-1-i));spent=last+500;ready();finish()},[tricks,last]);await p.waitForTimeout(20);return p.evaluate(()=>[document.getElementById('up').hidden?'':document.getElementById('up').textContent,...['result','level','detail'].map(i=>document.getElementById(i).textContent)])};
   assert.deepEqual((await end(p,0,0)).slice(0,3),['','Newbie','Your level: Newbie']);
   assert.deepEqual((await end(p,5,60000)).slice(0,3),['Level up','Trickster','5 tricks. You were at Newbie.']);await p.waitForTimeout(1500);await shot(p,'level-up');
   let e=await end(p,5,70000);assert.deepEqual(e.slice(0,3),['','Trickster','Matched your level: Trickster ×2']);assert(e[3].endsWith('Your quickest: 1:00.0.'),e[3]);await p.waitForTimeout(800);await shot(p,'level-matched');
   e=await end(p,5,50000);assert(e[2].endsWith('×3')&&e[3].endsWith('Your quickest yet.'));
   assert.deepEqual((await end(p,3,40000)).slice(0,3),['','Apprentice','Your level: Trickster ×3']);await p.waitForTimeout(800);await shot(p,'level-below');
   await p.tap('#again');await near(p);assert.equal(await text(p,'say'),'Trickster ×3');await shot(p,'level-quiet');
   assert.deepEqual((await end(p,8,80000)).slice(0,3),['Level up','Rumour','8 tricks. You were at Trickster ×3.']);assert.deepEqual((await end(p,8,80000))[2],'Matched your level: Rumour ×2');
   const log=()=>p.evaluate(()=>JSON.parse(localStorage.getItem('tricks-games')));assert.equal((await log()).length,7);
   // One left part way, by asking for a new game, then one by opening another variant.
   await p.waitForTimeout(800);await p.tap('#again');const f=await finger(p);for(let n=0;n<4;n++)await tap(p,f);const was=await p.evaluate(()=>[game.board.map(v=>+!!v).join(''),game.pieces.map(k=>'IOJLSZT'[k]).join('')]);
   await p.tap('#restart');assert.equal((await log()).length,7);await p.waitForTimeout(550);await p.tap('#restart');let l=(await log()).at(-1);assert(l.abandoned&&l.left===96&&l.placed===4&&l.tricks===0&&l.board===was[0]&&l.pieces===was[1]&&l.moves.length===8);
   for(let n=0;n<3;n++)await tap(p,f);await p.reload();assert.equal((await log()).length,8,'a reload is not leaving');
   await p.goto(root+'tricks/?pieces=20&finish=3');l=(await log()).at(-1);assert(l.abandoned&&l.left===97&&l.variant===V&&(await log()).length===9);
   // Other piece counts: tricks only.
   assert.deepEqual((await end(p,1,9000)).slice(0,3),['New best','1 trick','']);assert.equal((await end(p,1,9000))[2],'Matched your best: 1 trick');await p.waitForTimeout(800);await shot(p,'level-plain');
   // A best kept before there were levels is that level, once.
   const q=await open(phone);await q.evaluate(V=>localStorage.setItem('tricks',JSON.stringify({best:{[V]:{tricks:7,topped:0,ms:61000}}})),V);await q.reload();await near(q);assert.equal(await text(q,'say'),'Sorcerer');assert.equal((await end(q,7,50000))[2],'Matched your level: Sorcerer ×2');
   // What was reached under the first deal carries over to the usual one, once, and stays where it was too.
   const old=(tricks,count,last)=>({tricks,times:Array.from({length:tricks},(_,i)=>last-1000*(tricks-1-i)),ms:last+500,...count&&{count}});
   for(const[first,now,say,last]of[[old(6,3,60000),null,'Conjurer ×3',60000],[old(6,3,60000),old(5,9,40000),'Conjurer ×3',60000],[old(4,3,60000),old(5,2,40000),'Trickster ×2',40000],[old(5,3,60000),old(5,2,40000),'Trickster ×5',40000],[old(5,0,30000),old(5,2,40000),'Trickster ×3',30000]]){
    const c=await open(phone);await c.evaluate(b=>localStorage.setItem('tricks',JSON.stringify({best:b})),{[FIRST]:first,...now&&{[V]:now}});
    for(let n=0;n<2;n++){await c.reload();await near(c);assert.equal(await text(c,'say'),say)}
    assert.deepEqual(await c.evaluate(([V,F])=>[read().best[V].times.at(-1),read().best[F]],[V,FIRST]),[last,first]);
    if(first.tricks===4){await end(c,3,9000);await c.goto(root+'tricks/?finish=off');await end(c,8,9000);await c.goto(root+'tricks/');await near(c);assert.equal(await text(c,'say'),say,'only once')}assert.deepEqual(c.errors,[])}
   {const c=await open(phone);await c.evaluate(()=>localStorage.setItem('tricks',JSON.stringify({best:{'{"pieces":50,"last":true,"guarantees":true}':{tricks:2,times:[1,2],ms:3}}})));await c.goto(root+'tricks/?pieces=50');await near(c);assert.equal(await text(c,'say'),'Best: 2 tricks')}
   assert.deepEqual([...p.errors,...q.errors],[])},
  practice:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},p=await open(phone,'?seed=1921'),f=await finger(p),say=async()=>{await near(p);return p.textContent('#say')},ghosts=()=>p.evaluate(()=>ghosts.map(g=>[g.k,g.tricks]));
   // Places through the page's own aim and drop, without the finger, to get through whole games quickly.
   const put=(p,k)=>p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);if(hovered()!==k)throw Error('aim');drop()},k),plain=async(p,until)=>{while(!await p.evaluate(()=>game.over)&&!await p.evaluate(until))await put(p,(await choose(p)).k)};
   const best=p=>p.evaluate(()=>{const b=read().best&&read().best[variant];return b?[b.tricks,b.count]:null}),log=p=>p.evaluate(()=>kept());
   assert.deepEqual([await p.evaluate(()=>practice),await ghosts()],[false,[]],'a link counts the first time');
   await p.evaluate(()=>{dragged=true;write({dragged})});await plain(p,()=>false);assert(await p.isVisible('#myth'));await p.tap('#mythOn');assert.deepEqual(await best(p),[10,1]);const first=await p.evaluate(()=>[game.pieces.join(),game.moves.join()]);
   await p.waitForTimeout(800);assert.equal(await p.textContent('#same'),'Practice same pieces');await p.tap('#same');
   // The same game again along the ghosts, the first and last pieces by finger.
   const point=(k)=>p.evaluate(k=>({k,point:targets[k],turn:ps[k].turn,centre:centres[k]}),k);
   for(let n=0;n<100;n++){const g=await ghosts();assert.equal(g.length,1);assert.equal(g[0][1],10);if(n<90)assert.equal(await say(),'Practice · dashed: where you played before');
    if(n===30){await p.reload();assert.deepEqual(await ghosts(),g)}
    if(n===12){assert.notEqual(await p.evaluate(()=>hovered()),g[0][0],'the aim stays where it was');await shot(p,'practice-apart')}
    if(n<16||n>96){const k=await dragTo(p,f,await point(g[0][0]));if(k!==g[0][0]){await put(p,g[0][0]);continue}await near(p);if(n===12)await shot(p,'practice-on');await tap(p,f)}else await put(p,g[0][0])}
   assert.deepEqual(await p.evaluate(()=>[game.pieces.join(),game.moves.join()]),first,'the same game');assert(await p.isHidden('#myth'));assert(await p.isHidden('#up'));assert.equal(await p.textContent('#level'),'Still a perfect game, in practice. Your level: Myth');assert(await p.evaluate(()=>document.getElementById('end').className.includes('perfect')&&getComputedStyle(document.getElementById('end')).boxShadow===getComputedStyle(document.querySelector('.stats .card')).boxShadow),'marked, without the glow');assert.deepEqual(await best(p),[10,1]);
   assert.deepEqual((await log(p)).map(e=>!!e.practice),[false,true]);await p.waitForTimeout(800);await shot(p,'practice-end');
   // Forks: each new way is remembered, given up or not, and shows from the piece it left at.
   const at=13;for(const forks of[1,2,3]){
    if(forks===1)await p.tap('#same');else{await p.goto(root+'tricks/?seed=1921');assert(await p.evaluate(()=>practice),'a link is practice after that')}
    for(let n=0;n<at;n++)await put(p,(await ghosts()).sort((a,b)=>b[1]-a[1])[0][0]);const g=await ghosts();assert.equal(g.length,forks);
    if(forks>1)assert.equal(await say(),'Practice · numbers: tricks made that way');if(forks===2)await shot(p,'practice-fork2');
    if(forks===3){await p.reload();assert.deepEqual(await ghosts(),g);await shot(p,'practice-fork3');await put(p,g.find(x=>x[1]===10)[0]);assert.equal((await ghosts()).length,1);break}
    // Somewhere new, as near to a ghost as can be, so that they overlap.
    const k=await p.evaluate(()=>{const c=k=>Rules.cellsOf(game.piece,ps[k]).join('|').split('|'),old=ghosts.map(g=>c(g.k));let best=-1,most=-1;ps.forEach((m,k)=>{if(ghosts.some(g=>g.k===k))return;const n=Math.min(...old.map(o=>c(k).filter(x=>o.includes(x)).length))+m.row/100;if(n>most){most=n;best=k}});return best});
    await put(p,k);assert.equal((await ghosts()).length,0);assert.equal(await say(),'Practice');await plain(p,()=>game.placed>=40);await p.tap('#restart');await p.waitForTimeout(550);await p.tap('#restart');
    assert(await p.isHidden('#end'),'giving up practice says nothing');assert(!await p.evaluate(()=>practice));assert.deepEqual(await best(p),[10,1])}
   // Giving up a game counts what it had made, once, and says so.
   const q=await open(phone,'?seed=347');await plain(q,()=>game.tricks===2);const had=2;
   await q.tap('#restart');await q.waitForTimeout(550);await q.tap('#askYes');assert(await q.isHidden('#end'));await near(q);assert.equal(await q.textContent('#say'),'Level up: '+await q.evaluate(()=>title(2))+' · Go back');assert.deepEqual(await best(q),[had,1]);await shot(q,'gave-up');
   await q.reload();assert.deepEqual(await best(q),[had,1]);assert.equal((await log(q)).length,1);
   // The same through a link to other pieces, or to another variant.
   await plain(q,()=>false);const now=await best(q),n=(await log(q)).length;await q.goto(root+'tricks/?seed=1921');await plain(q,()=>game.tricks===1);await q.goto(root+'tricks/?seed=8');assert.deepEqual(await best(q),now[0]===1?[1,now[1]+1]:now);assert.equal((await log(q)).length,n+1);
   const c=await open(phone,'?seed=1921');await plain(c,()=>game.tricks===2);await c.goto(root+'tricks/?seed=8');await near(c);assert.equal(await c.textContent('#say'),'Level up from the game you left: Dabbler');await shot(c,'left');assert.deepEqual(await best(c),[2,1]);
   await c.reload();assert.deepEqual(await best(c),[2,1]);assert.equal((await log(c)).length,1);
   // Two pages with the same game half played: it counts once.
   const d=await open(phone,'?seed=1921');await plain(d,()=>game.placed>=50);const e=await d.context().newPage();await e.goto(root+'tricks/?seed=1921');assert.equal(await e.evaluate(()=>game.placed),50);
   await plain(d,()=>false);await plain(e,()=>false);assert.deepEqual(await best(d),[10,1]);assert.deepEqual([...p.errors,...q.errors,...c.errors,...d.errors],[])},
  // One game in hand between tabs: whichever played last has it, and none is lost.
  tabs:async()=>{
   const c=await b.newContext({viewport:{width:1280,height:800}}),tab=async(q='')=>{const p=await c.newPage();p.errors=[];p.on('pageerror',e=>p.errors.push(e.message));await p.goto(root+'tricks/'+q);return p},put=(p,n)=>p.evaluate(n=>{for(let i=0;i<n;i++){let k=0;ps.forEach((m,q)=>{if(m.row+(m.col%3)/9>ps[k].row+(ps[k].col%3)/9)k=q});lock=ps[k].turn;aim(...centres[k]);drop()}},n),at=p=>p.evaluate(()=>game.seed+' '+game.placed),hide=p=>p.evaluate(()=>dispatchEvent(new Event('pagehide'))),log=p=>p.evaluate(()=>kept().map(e=>[e.seed,e.placed]));
   // An older tab closing doesn't put the game back.
   let A=await tab('?seed=347');await put(A,5);let B=await tab();assert.equal(await at(B),'347 5');await put(B,15);await A.waitForTimeout(150);assert.equal(await at(A),'347 20','the other tab follows');await hide(A);await A.close();await hide(B);await B.close();
   A=await tab();assert.equal(await at(A),'347 20');assert.equal(await A.evaluate(()=>life.all),20);
   // With no word between them, as when a phone has put one to sleep: it neither saves over the other nor plays on from where it was.
   B=await tab();await A.evaluate(()=>{window.deaf=e=>e.stopImmediatePropagation();for(const t of['storage','focus','pageshow'])window.addEventListener(t,deaf,true)});
   await B.evaluate(()=>window.dispatchEvent(new Event('focus')));const say=await A.evaluate(()=>{const s=JSON.parse(localStorage.getItem('tricks'));return s.game.moves.length});assert.equal(say,20);
   const text=await A.evaluate(()=>seen);await put(B,3);await A.waitForTimeout(100);await A.evaluate(t=>{const s=JSON.parse(t);game=replay(s,settings);seen=t;ready()},text);assert.equal(await at(A),'347 20');await hide(A);assert.equal(await A.evaluate(()=>read().game.moves.length),23,'closing it saves nothing');
   await A.evaluate(()=>drop());assert.equal(await at(A),'347 23','the first press catches up');
   // The same, when the other has ended the game: it isn't brought back, whether the sleeping one closes or is hidden, and a press there begins another.
   {const c2=await b.newContext({viewport:{width:1280,height:800}}),open2=async()=>{const p=await c2.newPage();await p.goto(root+'tricks/');return p},X=await open2();await put(X,7);await X.evaluate(()=>{for(const t of['storage','focus','pageshow'])window.addEventListener(t,e=>e.stopImmediatePropagation(),true);catchUp=(was=>asked=>asked?was(asked):false)(catchUp)});
    const Y=await open2(),was=await at(Y);assert.equal(was,await at(X));await Y.evaluate(()=>{while(!game.over){lock=ps[0].turn;aim(...centres[0]);drop()}});assert.equal(await at(X),was,'it has slept through that');
    await hide(X);await X.evaluate(()=>{Object.defineProperty(document,'hidden',{value:true,configurable:true});document.dispatchEvent(new Event('visibilitychange'))});assert.equal(await Y.evaluate(()=>read().game),null,'the ended game stays ended');assert.equal((await log(Y)).length,1);
    await X.evaluate(()=>{delete document.hidden;drop()});assert.notEqual((await at(X)).split(' ')[0],was.split(' ')[0]);assert.equal((await at(X)).split(' ')[1],'0');assert.equal((await log(Y)).length,1);await c2.close()}
   // A finished tab closing doesn't take away the other's game.
   await put(A,1);await A.evaluate(()=>{while(!game.over){lock=ps[0].turn;aim(...centres[0]);drop()}});assert(await A.isVisible('#end'));await B.waitForTimeout(150);assert.equal(await B.evaluate(()=>game.placed),0,'its copy of the finished game is gone');const n=(await log(B)).length;assert.equal(n,1);
   await put(B,12);const b1=await at(B);await A.waitForTimeout(150);assert(await A.isVisible('#end'),'the card stays up');await hide(A);await A.close();await B.close();A=await tab();assert.equal(await at(A),b1);
   // Play again there takes up the game in hand.
   await A.evaluate(()=>{while(!game.over){lock=ps[0].turn;aim(...centres[0]);drop()}});B=await tab();await put(B,4);await A.waitForTimeout(900);await A.click('#again');assert.equal(await at(A),await at(B));assert.equal((await log(A)).length,2);
   // Pieces dealt here, and played in another tab while this one slept: this one is dealt others. If it's found out only later, they are taken
   // off the play count, once, and the game is no result.
   {const c3=await b.newContext({viewport:{width:1280,height:800}}),op=async(q='')=>{const p=await c3.newPage();p.errors=[];p.on('pageerror',e=>p.errors.push(e.message));await p.goto(root+'tricks/'+q);return p},sum=p=>p.evaluate(()=>{const t=Object.values(tally()||{})[0];return t?[t.play,t.practice].map(a=>a.reduce((x,y)=>x+y,0)):[0,0]}),X=await op();
    await X.evaluate(()=>{for(const t of['storage','focus','pageshow'])window.addEventListener(t,e=>e.stopImmediatePropagation(),true);catchUp=(was=>asked=>asked?was(asked):false)(catchUp)});const seed=await X.evaluate(()=>game.seed),Y=await op('?seed='+seed);await Y.evaluate(()=>{while(!game.over)drop()});const n=await Y.evaluate(()=>game.placed);assert.deepEqual(await sum(Y),[n,0]);
    assert.equal(await X.evaluate(()=>game.seed),seed,'it slept through that');await X.evaluate(()=>{seen=stored();drop()});assert.notEqual(await X.evaluate(()=>game.seed),seed);assert.equal(await X.evaluate(()=>practice),false);await X.evaluate(()=>drop());assert.deepEqual(await sum(X),[n+1,0]);
    for(const again of[false,true]){await X.evaluate(()=>{fresh();for(let i=0;i<6;i++)drop();const e=kept()[0];localStorage.setItem(LOG,JSON.stringify([...logged(),{...e,id:randomId(),seed:game.seed}]))});const[play,before]=await sum(X);
     if(again){await X.reload();assert.equal(await X.evaluate(()=>practice),true);assert.deepEqual(await sum(X),[play-6,before+6]);await X.reload()}
     const best=await X.evaluate(()=>JSON.stringify(read().best));await X.evaluate(()=>{fresh()});assert.deepEqual(await sum(X),[play-6,before+6]);assert.equal(await X.evaluate(()=>JSON.stringify(read().best)),best);assert.equal(await X.evaluate(()=>kept().at(-1).practice),true)}
    assert.deepEqual([...X.errors,...Y.errors],[]);await c3.close()}
   // Another variant in another tab: a press here opens the page afresh, and that game is kept as given up.
   const D=await tab('?pieces=20');await put(D,2);const d=await D.evaluate(()=>game.seed);assert.equal((await log(D)).length,3);await A.waitForTimeout(150);await hide(A);assert.equal(await D.evaluate(()=>read().game.seed),d);
   await Promise.all([A.waitForNavigation(),A.evaluate(()=>{drop()})]);assert.deepEqual((await log(A)).at(-1),[d,2]);assert.equal((await log(A)).length,4);assert.deepEqual([...A.errors,...B.errors,...D.errors],[]);await c.close()},
  // Stored things that make no sense are passed over, and the rest is kept.
  damaged:async()=>{
   const V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',best={tricks:4,times:[1,2,3,4],ms:5,count:2},tally={play:[1,1,1,1,1,1,1],practice:[0,0,0,0,0,0,0]},p=await open({viewport:{width:1280,height:800}});
   await p.evaluate(()=>{for(let n=0;n<3;n++)drop();giveUp()});const good=await p.evaluate(()=>kept()[0]);
   const bad=[{'tricks-games':'{}'},{'tricks-games':'[{}]'},{'tricks-games':'[null,5,"x",{"variant":"{"}]'},{'tricks-games':'nonsense'},{'tricks-games':JSON.stringify([{},good,{...good,moves:7},{...good,pieces:'Q??'}])},
    {'tricks-pieces':JSON.stringify({[V]:{}})},{'tricks-pieces':'5'},{'tricks-pieces':JSON.stringify({[V]:tally,x:{},y:{play:[1],practice:null}})},{'tricks-pieces':'[1]'},
    ...['{"game":{}}','5','null','[]','{"best":7}','{"game":7,"best":{"x":{}}}',JSON.stringify({game:{seed:1,variant:V,moves:[[0]]}}),JSON.stringify({game:{seed:1,variant:'{}',moves:[]}}),JSON.stringify({game:{seed:1,variant:V,moves:[[0,18,0]],times:'x',spent:null,pieces:4}}),JSON.stringify({best:{[V]:{tricks:'4'}}})].map(t=>({tricks:t}))];
   for(const x of bad){await p.evaluate(x=>{localStorage.clear();for(const k in x)localStorage.setItem(k,x[k])},x);await p.goto(root+'icon.svg');await p.evaluate(x=>{localStorage.clear();for(const k in x)localStorage.setItem(k,x[k])},x);await p.goto(root+'tricks/');
    await p.evaluate(()=>{drop();drop()});assert.deepEqual(p.errors,[],JSON.stringify(x));await p.reload();assert(await p.evaluate(()=>game.placed)>=2,JSON.stringify(x));await p.evaluate(()=>giveUp());assert(await p.evaluate(()=>kept().length>=1));assert.deepEqual(p.errors,[],JSON.stringify(x))}
   // Good beside bad.
   await p.goto(root+'icon.svg');await p.evaluate(([V,best,tally,good])=>{localStorage.clear();localStorage.setItem('tricks',JSON.stringify({game:{},carried:true,best:{[V]:best,junk:{},'{"pieces":50,"last":true,"guarantees":false,"finish":2}':5}}));localStorage.setItem('tricks-pieces',JSON.stringify({[V]:tally,junk:4}));localStorage.setItem('tricks-games',JSON.stringify([{},good]))},[V,best,tally,good]);await p.goto(root+'tricks/');await near(p);
   assert.equal(await p.textContent('#say'),'Adept ×2 · 7 pieces');assert.deepEqual(await p.evaluate(()=>kept()),[good]);assert.deepEqual(p.errors,[])},
  // The page round the game.
  page:async()=>{
   const shown=(p,q)=>p.evaluate(q=>[...document.querySelectorAll(q)].some(e=>{const r=e.getBoundingClientRect();return r.height>0&&r.top>=0&&r.bottom<=innerHeight}),q);
   for(const[width,height]of[[320,568],[360,640],[375,667],[390,664],[390,844],[430,820],[768,1024],[1280,720],[1280,800],[750,342],[844,390],[568,320]]){const p=await open({viewport:{width,height},isMobile:width<800,hasTouch:width<800}),at=width+'x'+height;
    assert(await shown(p,'.opening p.opening,#rules'),'the rules are in sight at '+at);assert(await shown(p,'#rotate')&&await shown(p,'#board'),at);assert(await p.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),at);
    await p.evaluate(()=>drop());assert(await p.evaluate(()=>getComputedStyle(document.querySelector('p.opening')).display==='none'));
    await p.evaluate(()=>{for(const v of[0,1])count(variant,v,Array.from({length:7e4},(_,i)=>i%7));addUp();stats(true)});assert(await p.evaluate(()=>Math.max(...[...document.querySelectorAll('#types canvas,#types b,#statsNote')].map(e=>e.getBoundingClientRect().bottom))<=document.getElementById('statsClose').getBoundingClientRect().top-3),'Close is clear at '+at);if(height===342)await shot(p,'sideways-card');assert(await shown(p,'#toFile'),at);assert(await shown(p,'.stats .card'),at);await p.evaluate(()=>stats(false));
    await p.evaluate(()=>{game.tricks=3;times=[1,2,3];game.over=true;finish()});await p.waitForTimeout(50);assert(await shown(p,'#end'),'the end card is in sight at '+at);assert.deepEqual(p.errors,[]);await p.context().close()}
   // A double click on New game asks, and doesn't answer.
   const p=await open({viewport:{width:1280,height:800}});await p.evaluate(()=>{drop();drop();game.tricks=1;times=[1]});await p.dblclick('#restart');assert.equal(await p.evaluate(()=>game.placed),2);assert(await p.isVisible('#ask'));await p.waitForTimeout(550);await p.click('#askYes');assert(await p.isHidden('#ask'));assert.equal(await p.evaluate(()=>game.placed),0);await p.waitForTimeout(550);
   // An address with a seed that isn't one.
   await p.goto(root+'tricks/?seed=abc');await p.evaluate(()=>{drop();drop()});const seed=await p.evaluate(()=>game.seed);await p.reload();assert.equal(await p.evaluate(()=>game.seed+' '+game.placed),seed+' 2');
   // The clock waits after a reload.
   const spent=await p.evaluate(()=>elapsed());await p.waitForTimeout(300);assert.equal(await p.evaluate(()=>elapsed()),spent);await p.mouse.move(640,400);await p.mouse.move(650,420);await p.waitForTimeout(100);assert(await p.evaluate(()=>elapsed())>spent+50);
   // Turning: a wheel's notches one each, however fast, and a flick on a trackpad once.
   const turns=(steps,mode=0)=>p.evaluate(async([steps,mode])=>{game.piece=6;ready();aim(18,5);let n=0;const was=rotate;rotate=()=>{n++;was()};for(const[d,wait]of steps){document.getElementById('board').dispatchEvent(new WheelEvent('wheel',{deltaY:d,deltaMode:mode,cancelable:true}));await new Promise(r=>setTimeout(r,wait))}rotate=was;await new Promise(r=>setTimeout(r,200));return n},[steps,mode]);
   assert.equal(await turns([[100,30],[100,30],[100,30]]),3);assert.equal(await turns([[-120,200],[-120,200]]),2);assert.equal(await turns([[3,20],[3,20],[3,20]],1),3);
   const flick=[1,4,11,26,48,71,90,104,96,83,70,55,41,30,19,11,5,2].map(d=>[d,14]);assert.equal(await turns(flick),1);assert.equal(await turns([...flick.slice(0,-1),[2,220],...flick]),2);assert.equal(await turns(flick.map(([d,w])=>[-3*d,w])),1);
   // The link is copied, and the card stays.
   await p.context().grantPermissions(['clipboard-read','clipboard-write']);await p.evaluate(()=>{ready();game.tricks=5;times=[1,2,3,4,5];game.over=true;finish()});await p.waitForTimeout(800);const s=await p.evaluate(()=>game.seed);assert.equal(await p.textContent('#link'),'Copy a link to these pieces');await p.click('#link');await p.waitForTimeout(100);assert.equal(await p.textContent('#link'),'Link copied');assert.equal(await p.evaluate(()=>navigator.clipboard.readText()),root+'tricks/?seed='+s);assert(await p.isVisible('#end'));
   assert.deepEqual(p.errors,[])},
  // Every game with a piece placed is kept, however it ends. Those given up are marked, with what they had come to, and practice is marked too.
  record:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true},p=await open(phone,'?seed=347'),log=()=>p.evaluate(()=>kept().map(e=>({seed:e.seed,tricks:e.tricks,placed:e.placed,left:e.left,gone:!!e.abandoned,practice:!!e.practice,moves:e.moves.length/2,cells:e.board&&[...e.board].filter(c=>c==='1').length})));
   const put=k=>p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k),plain=async until=>{while(!await p.evaluate(()=>game.over)&&!await p.evaluate(until))await put((await choose(p)).k)},quit=async()=>{await p.tap('#restart');await p.waitForTimeout(550);await p.tap('#restart')},saved=()=>p.evaluate(()=>read().game);
   // Nothing placed is no game. One piece and no tricks is.
   await p.tap('#restart');assert.deepEqual(await log(),[]);await p.waitForTimeout(550);await plain(()=>game.placed>=1);let seed=await p.evaluate(()=>game.seed);await quit();
   const gone=(seed,placed,tricks,practice=false)=>({seed,tricks,placed,left:100-placed,gone:true,practice,moves:placed,cells:4*placed-40*tricks});assert.deepEqual(await log(),[gone(seed,1,0)]);assert.equal(await p.evaluate(()=>read().best[variant]),undefined,'and no level');
   // Left and come back to: still the same game, kept once it is given up.
   await plain(()=>game.placed>=7);seed=await p.evaluate(()=>game.seed);await p.goto('about:blank');await p.goto(root+'tricks/');assert.equal(await p.evaluate(()=>game.seed+' '+game.placed),seed+' 7');assert.equal((await log()).length,1);await quit();assert.equal((await log()).at(-1).seed,seed);assert((await log()).at(-1).gone);
   // Left for other pieces, with tricks made.
   await p.goto(root+'tricks/?seed=1921');await plain(()=>game.tricks>=2);const at=await p.evaluate(()=>game.placed);await p.goto(root+'tricks/?seed=8');assert.deepEqual((await log()).at(-1),gone(1921,at,2));
   // One that can't be gone on with, as when the dealing has changed since: with the pieces it was saved with, and from before they were saved.
   for(const old of[false,true]){await p.goto(root+'tricks/?seed='+(old?347:1003));await plain(()=>game.tricks>=1);const placed=await p.evaluate(()=>game.placed),n=(await log()).length,cells=await p.evaluate(()=>game.board.filter(v=>v).length);
    const text=await p.evaluate(old=>{save();const s=read().game;s.seed+=5000;if(old)delete s.pieces;return JSON.stringify({...read(),game:s})},old);await p.goto('about:blank');await p.goto(root+'icon.svg');await p.evaluate(t=>localStorage.setItem('tricks',t),text);await p.goto(root+'tricks/');
    const e=(await log()).at(-1);assert.equal((await log()).length,n+1);assert.deepEqual([e.seed,e.placed,e.tricks,e.gone,e.moves],[(old?347:1003)+5000,placed,1,true,placed]);if(!old)assert.equal(e.cells,cells);assert.equal(await p.evaluate(()=>game.placed),0)}
   // Practice, given up and finished.
   await p.goto(root+'tricks/?seed=1921');await p.tap('#knownOn');await plain(()=>game.placed>=5);await quit();assert.deepEqual((await log()).at(-1),gone(1921,5,0,true));
   await p.goto(root+'tricks/?seed=1921');await plain(()=>false);let e=(await log()).at(-1);assert(e.practice&&!e.gone&&e.placed===100);
   await p.goto(root+'tricks/?seed=380');await plain(()=>false);e=(await log()).at(-1);assert(!e.practice&&!e.gone&&e.seed===380);assert.equal(new Set((await log()).filter(e=>!e.practice).map(e=>e.seed)).size,(await log()).filter(e=>!e.practice).length,'none twice');assert.deepEqual(p.errors,[])},
  count:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},p=await open(phone,'?seed=347'),line=async p=>{await near(p);return p.textContent('#say')},sum=a=>a.reduce((x,y)=>x+y,0);
   const put=(p,k)=>p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k),plain=async(p,n)=>{while(!await p.evaluate(()=>game.over)&&await p.evaluate(()=>game.placed)<n)await put(p,(await choose(p)).k)},tallies=p=>p.evaluate(()=>tally());
   const V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',by=a=>[0,1,2,3,4,5,6].map(k=>a.filter(x=>x===k).length);
   assert.equal(await line(p),'');await plain(p,1);assert.equal(await line(p),'1 piece');await plain(p,30);assert.equal(await line(p),'30 pieces');const pieces=await p.evaluate(()=>game.pieces.slice(0,30));
   assert.deepEqual(await tallies(p),{[V]:{play:by(pieces),practice:Array(7).fill(0)}});await p.reload();assert.equal(await line(p),'30 pieces','a reload neither loses nor adds any');
   // Finish, practise a little, give up, then another variant: all in one total, kept apart underneath.
   await plain(p,100);const level=await p.evaluate(()=>LEVELS[game.tricks]);assert.equal(await p.textContent('#lifetime'),'100 pieces so far');await p.waitForTimeout(1600);await shot(p,'count-end');
   await p.tap('#lifetime');assert(await p.isVisible('#stats'));await p.tap('#statsClose');await p.tap('#same');await plain(p,12);await p.tap('#restart');await p.waitForTimeout(550);await p.tap('#restart');await near(p);assert.equal(await line(p),level+' · 112 pieces');
   await plain(p,5);await p.goto(root+'tricks/?pieces=20');await plain(p,3);assert.match(await line(p),/120 pieces$/);let t=await tallies(p);assert.deepEqual(Object.values(t).map(x=>[sum(x.play),sum(x.practice)]),[[105,12],[3,0]]);
   // The card. The clock stands still while it is open, and it can't be played through.
   await p.goto(root+'tricks/');await plain(p,2);await p.waitForTimeout(400);await p.tap('#say');assert(await p.isVisible('#stats'));const at=await p.evaluate(()=>[elapsed(),game.placed]);await p.touchscreen.tap(195,540);await p.waitForTimeout(200);assert.deepEqual(await p.evaluate(()=>[elapsed(),game.placed]),at);
   assert.equal(await p.textContent('#statsAll'),'122 pieces');assert.equal(await p.textContent('#statsNote'),'12 in practice');assert.equal(await p.textContent('#statsLevel'),level);
   t=await tallies(p);const all=[0,1,2,3,4,5,6].map(k=>sum(Object.values(t).map(x=>x.play[k]+x.practice[k])));assert.deepEqual(await p.$$eval('#types b',e=>e.map(x=>+x.textContent)),all);assert(Math.abs(sum(await p.$$eval('#types span',e=>e.map(x=>parseFloat(x.textContent))))-100)<.5);await shot(p,'count-card');
   await p.tap('#statsClose');assert(await p.isHidden('#stats'));await p.waitForTimeout(100);assert((await p.evaluate(()=>elapsed()))>at[0]);
   // Big numbers, and a small phone.
   const small=await open({viewport:{width:320,height:568},isMobile:true,hasTouch:true,deviceScaleFactor:2});await small.evaluate(V=>{localStorage.setItem('tricks-pieces',JSON.stringify({[V]:{play:[18000,17000,17500,17200,17900,17100,16800],practice:[1200,900,1000,1100,900,1000,950]}}));localStorage.setItem('tricks',JSON.stringify({carried:true,best:{[V]:{tricks:3,times:[1,2,3],ms:4,count:1000}}}))},V);await small.reload();
   assert.equal(await line(small),'Apprentice ×1000 · 128,550 pieces');assert(await small.evaluate(()=>document.documentElement.scrollWidth<=innerWidth&&document.getElementById('rotate').getBoundingClientRect().bottom<=innerHeight));await small.tap('#say');await shot(small,'count-small');
   assert(await small.evaluate(()=>{const a=document.querySelector('.stats .card').getBoundingClientRect(),b=document.getElementById('wrap').getBoundingClientRect();return a.top>=b.top-8&&a.bottom<=b.bottom+8}),'the card fits the board');
   // From games kept before there was a total, the one in hand included.
   const old=await p.evaluate(()=>{const was=tally();localStorage.removeItem('tricks-pieces');return was});await p.reload();assert.deepEqual(await tallies(p),old);
   assert.deepEqual([...p.errors,...small.errors],[])},
  luck:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true};
   // Only for the deal the network knows. And nothing is fetched, or worked out, until luck is wanted.
   {const p=await open(phone,'?luck=1&pieces=50');assert(await p.isHidden('#settingsOpen'));assert.equal(await p.evaluate(()=>settings.luck),0);const asked=[];p.on('request',r=>asked.push(r.url()));await p.goto(root+'tricks/?forecast=off');await tap(p,await finger(p));await p.waitForTimeout(500);assert(asked.length>5&&!asked.some(u=>/model|worker|bin/.test(u)),asked.join());assert.equal(await p.evaluate(()=>worker),null)}
   const p=await open(phone,'?odds=on'),f=await finger(p),state=()=>p.evaluate(()=>({board:game.board.join(''),pieces:game.pieces.join(),luck:settings.luck,variant,odds:game.odds})),say=async()=>{await near(p);return p.textContent('#say')};
   const put=async k=>{await p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k);await dealt(p)},V='{"pieces":100,"last":true,"guarantees":false,"finish":2';
   assert.deepEqual((await state()).odds.map(o=>Math.round(o*1000)),Array(7).fill(143));await p.evaluate(()=>scrollTo(0,9999));await shot(p,'luck-off');
   // Before anything is placed a change is at once; after that it waits for the next game.
   await luck(p,'#more');await luck(p,'#more');assert.equal(await p.textContent('#luck'),'+1');assert.equal(await p.textContent('#luckNote'),'');let s=await state();assert.equal(s.luck,1);assert.equal(s.variant,V+',"luck":1}');assert(!p.url().includes('luck'));
   await p.waitForFunction(()=>able);await p.evaluate(()=>scrollTo(0,0));for(let n=0;n<14;n++){const w=await choose(p);await dragTo(p,f,w);await p.waitForTimeout(60);await tap(p,f)}
   assert((await state()).odds.some(o=>Math.abs(o-1/7)>1e-9));await luck(p,'#less');assert.equal(await p.textContent('#luckNote'),'from the next game');assert.equal((await state()).luck,1);await near(p);await p.evaluate(()=>scrollTo(0,0));assert(await p.evaluate(()=>document.getElementById('rotate').getBoundingClientRect().bottom<=innerHeight&&document.documentElement.scrollWidth<=innerWidth));await shot(p,'luck-on');await luck(p,'#more');
   s={...await state(),odds:null};await p.reload();assert.deepEqual(await state(),s,'a reload carries on');await p.goto(root+'tricks/?odds=on');assert.deepEqual(await state(),s,'so does the plain address');assert(!p.url().includes('luck'));
   // Its own level.
   while(!await p.evaluate(()=>game.over))await put((await choose(p)).k);await p.evaluate(()=>document.getElementById('myth').hidden=true);const b=await p.evaluate(()=>read().best),t=await p.evaluate(()=>game.tricks);assert.deepEqual(Object.keys(b),[V+',"luck":1}']);assert((await p.textContent('#level')).length);await p.waitForTimeout(800);await shot(p,'luck-end');
   // Practice: the same moves give the same pieces, whatever luck is set for the next game.
   s=await state();await luck(p,'#less');await p.tap('#same');assert.equal((await state()).luck,1);while(!await p.evaluate(()=>game.over)){const g=await p.evaluate(()=>ghosts.map(g=>g.k));assert.equal(g.length,1);await put(g[0])}assert.deepEqual([(await state()).pieces,(await state()).board],[s.pieces,s.board]);
   assert.equal(await p.evaluate(()=>game.tricks),t);await p.evaluate(()=>document.getElementById('myth').hidden=true);await p.waitForTimeout(800);await p.tap('#again');assert.equal((await state()).luck,.5);assert.match(await say(),/^[\d]+ pieces$/,'the setting says it already');assert.equal(await p.evaluate(()=>getComputedStyle(document.getElementById('rules')).visibility),'hidden','and the rules are on the board');
   await p.goto(root+'tricks/?luck=0');s=await state();assert.equal(s.variant,V+'}');assert.match(await say(),/^\d+ pieces$/);assert(await p.isHidden('#odds'));assert(await p.isVisible('#settingsOpen'));
   for(let n=0;n<9;n++)if(await p.evaluate(()=>!document.getElementById('less').disabled))await luck(p,'#less');assert.equal(await p.textContent('#luck'),'−2');assert.equal((await state()).luck,-2);assert.deepEqual(p.errors,[]);
   {const c=await open(phone,'?luck=1');await c.waitForFunction(()=>able);await c.tap('#board');await c.waitForFunction(()=>game.placed===1&&!waiting);await near(c);assert.match(await c.textContent('#say'),/^Luck \+1 · 1 piece$/,'once a piece is down');assert.equal(await c.evaluate(()=>getComputedStyle(document.getElementById('rules')).visibility),'visible')}
   // Every game carries its luck: finished, given up, practice and in hand. One that says nothing has none.
   const lucks=()=>p.evaluate(()=>[...kept(),read().game].filter(x=>x).map(e=>settingsOf(e.variant).luck)),h=await p.evaluate(()=>kept().length),drops=n=>p.evaluate(async n=>{for(let i=0;i<n&&!game.over;i++){drop();while(waiting)await new Promise(r=>setTimeout(r,2))}},n);
   await p.goto(root+'tricks/?luck=1');await p.waitForFunction(()=>agrees()===true,null,{timeout:60000});for(const[q,l]of[['',0],['&luck=1.5',1.5],['&luck=-0.5',-.5]]){await p.goto(root+'tricks/?seed=77'+q);await drops(3);assert.equal((await lucks()).at(-1),l,'in hand');await p.evaluate(()=>{giveUp();again(game.seed,true,true)});assert.equal((await lucks()).at(-1),l,'given up');
    await drops(200);assert.equal((await lucks()).at(-1),l,'practice');assert(await p.evaluate(()=>kept().at(-1).practice&&!kept().at(-1).abandoned));await p.evaluate(l=>{write({luck:l});document.getElementById('again').click()},l);await drops(200);assert.equal((await lucks()).at(-1),l,'finished');assert(await p.evaluate(()=>!kept().at(-1).practice&&!kept().at(-1).abandoned))}
   assert.deepEqual((await lucks()).slice(h),[0,0,0,1.5,1.5,1.5,-.5,-.5,-.5]);
   },
  // The network as the page has it: the same odds as everywhere, the same game from a link, waiting when it has to, and never even odds instead.
  model:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true},text=async(p,id)=>{await near(p);return p.textContent('#'+id)};
   const play=(p,n,pick=0)=>p.evaluate(async([n,pick])=>{for(let i=0;i<n&&!game.over;i++){const low=ps.map((m,k)=>[Rules.after(game.board,game.piece,m).board.findIndex(v=>v),k]).sort((a,b)=>b[0]-a[0]||a[1]-b[1]);const k=low[Math.min(pick,low.length-1)][1];lock=ps[k].turn;aim(...centres[k]);drop();while(waiting)await new Promise(r=>setTimeout(r,2))}},[n,pick]);
   const all=p=>p.evaluate(()=>[game.pieces.join(''),game.moves.join()]),stored=p=>p.evaluate(()=>({game:read().game,log:kept()}));
   // In the page's own worker, the examples that came with it, to the last digit.
   const p=await open(phone,'?luck=1.5');await p.waitForFunction(()=>able);
   // The device is compared with the others once, by itself, while the game goes on. Until then there is no link.
   assert.equal(await p.evaluate(()=>agrees()),undefined);await play(p,3);await p.evaluate(()=>{game.tricks=1;times=[1];game.over=true;finish()});assert(await p.isVisible('#end')&&await p.isHidden('#link'));await p.waitForFunction(()=>agrees()===true,null,{timeout:60000});assert(await p.isVisible('#link'),'and then there is');
   await p.goto(root+'tricks/?seed=11&luck=1.5');assert(await p.isHidden('#bar'));await p.waitForFunction(()=>able);assert.equal(await p.evaluate(()=>comparing),null);
   const off=await p.evaluate(async examples=>{const w=new Worker('luck-worker.js?v='+Luck.VERSION),said=[];w.onmessage=e=>said.push(e.data);examples.forEach((e,n)=>w.postMessage({key:n,luck:e.z,state:{board:e.board,left:e.left,tricks:e.tetrises}}));while(said.length<=examples.length)await new Promise(r=>setTimeout(r,10));return examples.filter((e,n)=>{const got=said.find(s=>s.key===n).odds;return e.odds.some((o,q)=>o!==got[q])}).length},require('./luck-examples.json'));assert.equal(off,0);
   // Two browsers with the same link and the same moves.
   await play(p,30);const half=await all(p);await p.reload();assert.deepEqual(await all(p),half);assert.equal((await stored(p)).game.model,'4eb08e9e');await play(p,100);const whole=await all(p);
   const url=await p.evaluate(()=>document.getElementById('link').href);assert.equal(url,root+'tricks/?seed=11&luck=1.5&model=4eb08e9e');assert.equal(await text(p,'link'),'Copy a link to this deal');
   const link=url.slice((root+'tricks/').length),passed=JSON.stringify(await p.evaluate(()=>read().check));
   // Opened somewhere new, with a game in hand there: the link waits for the check, and the game in hand is given up only then.
   const q=await open(phone,'?seed=5');await play(q,4);const mine=await q.evaluate(()=>JSON.stringify({...read().game,spent:0}));await q.goto(root+'tricks/'+link);assert(await q.isVisible('#bar'));await near(q);await shot(q,'luck-link-checks');assert(await q.isDisabled('#restart'));await q.touchscreen.tap(195,600);await q.keyboard.press('Shift');
   assert.equal(await q.evaluate(()=>JSON.stringify({...read().game,spent:0})),mine);assert.equal((await stored(q)).log.length,0);await q.waitForFunction(()=>!barred,null,{timeout:60000});assert(await q.isHidden('#bar')&&await q.isEnabled('#restart'));assert.deepEqual((await stored(q)).log.map(e=>[e.seed,e.abandoned]),[[5,true]]);await play(q,100);assert.deepEqual(await all(q),whole,'the same game from the link');assert.equal((await stored(q)).log[1].model,'4eb08e9e');
   // Practice with other moves: the pieces that came before, for as long as luck had a say, though the odds would now be others.
   await q.evaluate(()=>{again(game.seed,true,true)});await play(q,100,1);const other=await all(q),n=Math.min(97,other[0].length);assert.notEqual(other[1],whole[1]);assert.equal(other[0].slice(0,n),whole[0].slice(0,n));
   // A game given up early: its pieces, then new ones. After that, the ones from the game that went further.
   // A device that differs, a link from another model, and luck that can't be had: said plainly, nothing given up, and play goes on without the link.
   for(const[check,at,says]of[[{...JSON.parse(passed),same:false},link,/^This link can’t be played on this device/],[JSON.parse(passed),link.replace(/model=.*/,'model=0'),/^This link is from another version/],[null,link,/^Luck couldn’t load/]]){
    const c=await open(phone,'?seed=5');await play(c,4);await c.evaluate(check=>{if(check)write({check})},check);const had=await c.evaluate(()=>JSON.stringify({...read().game,spent:0}));if(!check)meddle=(u,r)=>u.endsWith('.bin')&&(r.writeHead(404),r.end(),true);
    await c.goto(root+'tricks/'+at);await c.waitForFunction(()=>!document.getElementById('barText').textContent.startsWith('Checking'));assert.match(await c.textContent('#barText'),says);if(at===link&&check)await shot(c,'luck-link-refused');await c.reload();assert.equal(await c.evaluate(()=>JSON.stringify({...read().game,spent:0})),had);await c.waitForFunction(()=>!document.getElementById('bar').hidden&&!document.getElementById('barText').textContent.startsWith('Checking'));await c.tap('#barOn');await c.waitForFunction(()=>typeof barred!=='undefined'&&!barred&&game.placed===4);assert.equal(c.url(),root+'tricks/');assert.equal((await stored(c)).log.length,0);meddle=null;
    if(check&&!check.same){await c.goto(root+'tricks/?luck=1');await play(c,8);assert.equal(await c.evaluate(()=>game.placed),8,'luck itself still plays there');await c.evaluate(()=>{game.tricks=1;times=[1];game.over=true;finish()});assert(await c.isVisible('#end')&&await c.isHidden('#link'))}}
   const trusts=async at=>{const c=await open(phone);await c.evaluate(c=>write({check:JSON.parse(c)}),passed);await c.goto(root+'tricks/'+at);return c};
   const r=await trusts('?seed=12&luck=-2');await play(r,20);const some=(await all(r))[0];await r.evaluate(()=>fresh());await r.goto(root+'tricks/?seed=12&luck=-2');await r.tap('#knownOn');assert(await r.evaluate(()=>practice));assert.equal(await r.evaluate(()=>game.placed),0);await play(r,24);const more=(await all(r))[0];assert.equal(some.length,21);assert.equal(more.slice(0,21),some);await r.reload();assert.equal((await all(r))[0],more);await r.evaluate(()=>{const seed=game.seed;fresh();adopt(-2);again(seed,true,true)});await play(r,10);await play(r,14,1);const last=await all(r);assert(last[0].length>21);assert.equal(last[0],more.slice(0,last[0].length));
   // A game in hand from before the model changed goes on with its own pieces, and is kept as from both.
   const t=await trusts('?seed=13&luck=2');await play(t,10);const old=await t.evaluate(()=>{const s=read().game,swap=[...s.pieces];swap[10]=swap[10]==='I'?'O':'I';s.pieces=swap.join('');s.model='older';return JSON.stringify({...read(),game:s})});await t.goto(root+'icon.svg');await t.evaluate(o=>localStorage.setItem('tricks',o),old);await t.goto(root+'tricks/?seed=13&luck=2');
   assert.equal(await t.evaluate(()=>game.pieces.map(k=>'IOJLSZT'[k]).join('')),JSON.parse(old).game.pieces);await play(t,1);assert.equal((await stored(t)).game.model,'older+4eb08e9e');
   for(const x of[p,q,r,t])assert.deepEqual(x.errors,[]);
   // Slow to come: the first piece is there, its placement waits, the clock too, and the page says why. A new game without luck needs none of it.
   let go;const until=new Promise(r=>go=r);meddle=(u,r)=>{if(!u.endsWith('.bin'))return false;until.then(()=>{r.writeHead(200);r.end(fs.readFileSync(path.join(site,u)))});return true};
   const s=await trusts('?seed=11&luck=1.5'),f=await finger(s);assert.equal((await all(s))[0],whole[0][0]);const spot=await box(s);for(let n=0;n<3;n++){await f.down(spot.x+90,spot.y+150);await f.up()}await s.waitForTimeout(500);assert.deepEqual(await s.evaluate(()=>[game.placed,elapsed()]),[0,0]);assert.equal(await text(s,'say'),'Getting luck ready…');await shot(s,'luck-waits');go();await dealt(s);assert.equal(await s.evaluate(()=>game.placed),1,'once, however often it was tapped');assert.notEqual(await text(s,'say'),'Getting luck ready…');
   // Not there at all, or damaged: nothing is dealt, and the next try is a new one.
   for(const how of['missing','short','damaged']){meddle=(u,r)=>{if(!u.endsWith('.bin'))return false;const file=Buffer.from(fs.readFileSync(path.join(site,u)));if(how==='damaged')file.writeFloatLE(file.readFloatLE(4000)+.01,4000);r.writeHead(how==='missing'?404:200);r.end(how==='short'?file.subarray(0,1e5):file);return true};
    const c=await trusts('?seed=11&luck=1.5');await c.waitForFunction(()=>trouble);assert.equal(await text(c,'say'),'Luck couldn’t load. Place a piece to try again');if(how==='missing')await shot(c,'luck-failed');await play(c,1);assert.equal(await c.evaluate(()=>game.placed),0,how);await c.waitForFunction(()=>trouble&&!waiting);
    if(how==='short'){await c.goto(root+'tricks/?luck=0');await play(c,3);assert.equal(await c.evaluate(()=>game.placed),3,'without luck it plays');assert.equal(await text(c,'say'),'3 pieces');continue}
    meddle=null;await play(c,3);assert.equal(await c.evaluate(()=>game.placed),3);assert.equal((await all(c))[0],whole[0].slice(0,4));assert.notEqual(await text(c,'say'),'Luck couldn’t load. Place a piece to try again')}
   meddle=null;
   // A processor six times slower, the worker too: how long a frame takes at worst while playing, and how long a placement waits.
   const w=await b.newContext(phone),d=await w.newPage();await d.addInitScript(()=>{const W=window.Worker;window.Worker=function(u){const real=new W(u),me={postMessage:m=>{const t=performance.now();me.sent=t;real.postMessage(m)},terminate:()=>real.terminate()};real.onmessage=e=>setTimeout(()=>me.onmessage(e),e.data.key!==undefined?5*(performance.now()-me.sent):0);return me}});
   await d.goto(root+'tricks/');await d.evaluate(c=>write({check:JSON.parse(c)}),passed);await d.goto(root+'tricks/?seed=11&luck=1.5');await d.waitForFunction(()=>able);await (await w.newCDPSession(d)).send('Emulation.setCPUThrottlingRate',{rate:6});
   const time=()=>d.evaluate(async()=>{const frames=[],waits=[];let last=0,on=true;const tick=t=>{if(last)frames.push(t-last);last=t;if(on)requestAnimationFrame(tick)};requestAnimationFrame(tick);
    for(let i=0;i<40&&!game.over;i++){const low=ps.map((m,k)=>[Rules.after(game.board,game.piece,m).board.findIndex(v=>v),k]).sort((a,b)=>b[0]-a[0]);aim(...targets[low[0][1]]);await new Promise(r=>setTimeout(r,i%2?0:600));const t=performance.now();drop();while(waiting)await new Promise(r=>setTimeout(r,2));waits.push([i%2,performance.now()-t])}
    on=false;const top=a=>Math.round(Math.max(...a)),mid=a=>Math.round(a.sort((x,y)=>x-y)[a.length>>1]);return{worstFrame:top(frames),aimedFor600ms:[mid(waits.filter(x=>!x[0]).map(x=>x[1])),top(waits.filter(x=>!x[0]).map(x=>x[1]))],atOnce:[mid(waits.filter(x=>x[0]).map(x=>x[1])),top(waits.filter(x=>x[0]).map(x=>x[1]))]}});
   const slow=await time();await d.goto(root+'tricks/?seed=5&luck=0');const none=await time();console.log('slowed six times, in ms: with luck',JSON.stringify(slow),'without',JSON.stringify(none))},
  forecast:async()=>{
   const at=(width,height)=>({viewport:{width,height},isMobile:true,hasTouch:true,deviceScaleFactor:2}),V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',put=(p,k)=>p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k),plain=async(p,until)=>{while(!await p.evaluate(()=>game.over)&&!await p.evaluate(until))await put(p,(await choose(p)).k)};
   const ready=p=>p.waitForFunction(()=>outlook&&!wonder&&!busy),goals=async p=>{await ready(p);return p.evaluate(()=>[...document.querySelectorAll('#goals dt')].map(e=>[e.textContent,e.nextSibling.textContent]))},level=async(p,tricks)=>{await p.evaluate(([V,tricks])=>localStorage.setItem('tricks',JSON.stringify({carried:true,dragged:true,best:{[V]:{tricks,times:Array(tricks).fill(5),ms:9,count:3}}})),[V,tricks]);await p.reload()};
   const fits=p=>p.evaluate(()=>[...document.querySelectorAll('#forecast *')].every(e=>{const a=e.getBoundingClientRect(),b=document.getElementById('forecast').getBoundingClientRect();return !a.width||a.top>=b.top-1&&a.bottom<=b.bottom+1&&a.right<=b.right+1})&&document.documentElement.scrollWidth<=innerWidth&&document.getElementById('rotate').getBoundingClientRect().bottom<=innerHeight),off=p=>p.evaluate(()=>!outlook&&document.getElementById('forecast').classList.contains('off'));
   // It comes after the page is up, which can be played before. With ?forecast=off nothing is fetched.
   {const p=await open(at(390,664),'?forecast=off');await p.waitForTimeout(500);assert(await p.isHidden('#forecast'));assert(!await p.evaluate(()=>worker||document.body.classList.contains('foreseeing')));
    let let1=null;meddle=(u,r)=>{if(!u.endsWith('luck.bin')||let1)return false;let1=()=>{r.writeHead(200);r.end(fs.readFileSync(path.join(site,'tricks/luck.bin')))};return true};await p.goto(root+'tricks/');await tap(p,await finger(p));await p.waitForTimeout(400);assert(await off(p));assert.equal(await p.evaluate(()=>game.placed),1);let1();await ready(p);assert(!await off(p));meddle=null;
    // The check that links with luck need isn't made for it, but it is once there is luck.
    assert(!await p.evaluate(()=>comparing||agrees()!==undefined));await p.evaluate(()=>{again(newSeed())});await p.evaluate(()=>change(1));assert(await p.evaluate(()=>!!comparing));assert(await p.isHidden('#forecast'));assert.deepEqual(p.errors,[])}
   const p=await open(at(390,664),'?seed=347');
   // What the worker is told: the board, the piece in hand, the pieces left and the tricks, and once a game the games before it. Not the pieces to come.
   await ready(p);await p.evaluate(()=>{window.sent=[];const post=worker.postMessage.bind(worker);worker.postMessage=m=>{sent.push([Object.keys(m).sort().join(),Object.keys(m.state).sort().join(),m.state.left===100-game.placed&&m.piece===game.piece]);post(m)}});
   assert.deepEqual(await goals(p),[],'no level yet');await p.waitForTimeout(400);await shot(p,'forecast-new');await plain(p,()=>game.placed>=30);await ready(p);assert(await p.evaluate(()=>sent.length>5&&sent.every(([m,s,same])=>m==='key,piece,state'&&s==='board,left,pieces,tricks'&&same)));
   assert(await p.evaluate(()=>Math.abs(outlook.reduce((a,b)=>a+b)-1)<1e-9&&outlook.slice(0,game.tricks).every(x=>!x)));assert(await fits(p));
   // The numbers are the network's own, worked out apart from the page.
   {const[x,shown]=await p.evaluate(()=>[{board:[...game.board],left:100-game.placed,tetrises:game.tricks,piece:game.piece,games:Forecast.games(kept(),USUAL)},outlook]),m=require('../luck-model.js')(new Uint8Array(fs.readFileSync(path.join(site,'tricks/luck.bin'))).buffer),y=m.chances(x,m.level(x.games),x.piece);y.forEach((v,n)=>assert(Math.abs(v-shown[n])<1e-9,n+''))}
   // Against a level: before it, at it and past it.
   await level(p,2);await p.goto(root+'tricks/?seed=1921');let g=await goals(p);assert.deepEqual(g.map(x=>x[0]),['Match','Level up']);assert(g.every(x=>/^(<1|>99|\d+)%$/.test(x[1])));await plain(p,()=>game.tricks===1);await ready(p);await p.waitForTimeout(400);assert(await fits(p));await shot(p,'forecast');
   await plain(p,()=>game.tricks===2);g=await goals(p);assert.deepEqual(g[0],['Match','✓']);assert.equal(g[1][0],'Level up');await plain(p,()=>game.tricks===3);g=await goals(p);assert.deepEqual(g[0],['Level up','✓']);assert.equal(g[1][0],'One more');await p.waitForTimeout(400);assert(await fits(p));await shot(p,'forecast-up');
   // None in the last pieces, where nobody has shown that it is sound, nor once it is over, nor in practice.
   await plain(p,()=>game.placed===90);await ready(p);await plain(p,()=>game.placed===91);assert(await off(p),'none in the last pieces');await plain(p,()=>false);await p.tap('#mythOn');assert(await off(p));
   await p.waitForTimeout(800);await p.tap('#same');await plain(p,()=>game.placed>=9);await p.waitForTimeout(200);assert(await p.evaluate(()=>practice)&&await off(p)&&await p.isHidden('#forecast'));
   // Nor with luck, and it comes back without.
   await p.goto(root+'tricks/?seed=5');await ready(p);await luck(p,'#more');assert(await off(p));await luck(p,'#less');await ready(p);assert.equal(await p.evaluate(()=>settings.luck),0);
   // The myth: nothing above it.
   await level(p,10);await p.goto(root+'tricks/?seed=8');assert.deepEqual((await goals(p)).map(x=>x[0]),['Match']);
   for(const q of['finish=off','pieces=50','demo=finish']){await p.goto(root+'tricks/?'+q);assert(await p.isHidden('#forecast'),q)}
   // Nothing beside it moves or wraps as the numbers change, whatever they are.
   {const c=await open(at(320,568));await level(c,2);await c.goto(root+'tricks/?seed=1921');await ready(c);const where=()=>c.evaluate(()=>['forecast','chances','goals'].flatMap(i=>{const r=document.getElementById(i).getBoundingClientRect();return[r.left,r.top,r.width,r.height].map(Math.round)}).join()),first=await where(),texts=new Set();
    for(let n=0;n<60;n++){await plain(c,()=>true);await put(c,(await choose(c)).k);await ready(c);assert.equal(await where(),first,'after '+(n+1));for(const[,x]of await goals(c)){assert.match(x,/^(✓|<1%|>99%|\d+%)$/);texts.add(x)}}
    for(const x of['0%','<1%','37%','>99%','100%','✓'])for(const name of['Match','Level up','One more']){const one=await c.evaluate(([name,x])=>{const d=document.querySelector('#goals'),[a,b]=d.children;a.textContent=name;b.textContent=x;return[a,b].every(e=>e.getClientRects().length===1&&e.getBoundingClientRect().height<=17&&e.scrollWidth<=e.clientWidth+1)&&a.getBoundingClientRect().right<=b.getBoundingClientRect().left},[name,x]);assert(one,name+x);assert.equal(await where(),first)}
    console.log('chances shown',[...texts].join(' '));assert.deepEqual(c.errors,[])}
   for(const[w,h]of[[320,568],[430,820],[360,640],[740,360]]){const c=await open(at(w,h));await level(c,8);await ready(c);await plain(c,()=>game.placed>=8);await ready(c);await c.waitForTimeout(400);assert(await fits(c),w+'');await shot(c,'forecast-'+w);assert.deepEqual(c.errors,[])}
   const d=await open({viewport:{width:1280,height:800},colorScheme:'dark'});await level(d,4);await ready(d);await d.waitForTimeout(400);await shot(d,'forecast-desktop');
   // Without the network there is none, and the game plays on.
   meddle=(u,r)=>u.endsWith('luck.bin')&&(r.writeHead(500),r.end(),true);const c=await open(at(390,664));await tap(c,await finger(c));await c.waitForTimeout(300);meddle=null;assert(await off(c)&&!(await c.textContent('#say')).includes('Luck'));assert.deepEqual([...p.errors,...d.errors],[])},
  // Saving the games to a file. Whatever is played in between, what was in one file is the same in the next, and nothing is in it twice.
  file:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',L=V.replace('}',',"luck":1}'),sum=a=>a.reduce((x,y)=>x+y,0);
   const p=await open(phone,'?seed=1921'),plain=async n=>{while(!await p.evaluate(()=>game.over)&&await p.evaluate(()=>game.placed)<n){const k=(await choose(p)).k;await p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k);await dealt(p)}},next=async()=>{await p.evaluate(seed=>{document.getElementById('myth').hidden=true;if(game.placed&&!game.over)giveUp();again(seed,true)},++seed)};
   let seed=20,files=0;const save=async()=>{await p.evaluate(()=>{for(const id of['end','myth'])document.getElementById(id).hidden=true;stats(true)});const[d]=await Promise.all([p.waitForEvent('download'),p.tap('#toFile')]);assert.equal(d.suggestedFilename(),'my-games.json');const to=`${out}/my-games-${++files}.json`;await d.saveAs(to);await p.tap('#statsClose');return JSON.parse(fs.readFileSync(to))};
   // Pieces and bests by variant, from the records alone.
   const adds=f=>{const n={};for(const r of f.records)for(const[v,play,practice]of r.balance?Object.entries(r.balance).filter(([,b])=>b.pieces).map(([v,b])=>[v,sum(b.pieces.play),sum(b.pieces.practice)]):[[r.variant,r.practice?0:r.moves.length/2,r.practice?r.moves.length/2:0]]){n[v]=n[v]||[0,0];n[v][0]+=play;n[v][1]+=practice}return n},totals=()=>p.evaluate(()=>{const s=read().game;return Object.fromEntries(Object.entries(tally()).map(([v,t])=>{const n=[t.play,t.practice].map(a=>a.reduce((x,y)=>x+y,0));if(s&&s.variant===v)n[+!!s.practice]-=s.moves.length;return[v,n]}).filter(([,n])=>n[0]+n[1]))});
   // A myth, twice practised in part, one given up, then a game in hand. All as the first versions kept them: without times, and with some games gone.
   await plain(100);await p.evaluate(()=>{document.getElementById('myth').hidden=true;again(game.seed,true,true)});await plain(9);await next();await plain(30);await next();await plain(25);await next();await plain(12);
   await p.evaluate(()=>{const all=logged();all.forEach(e=>delete e.times);localStorage.setItem('tricks-games',JSON.stringify(all));write({timed:undefined})});await p.goto(root+'tricks/');
   assert.equal(await p.evaluate(()=>kept().filter(e=>e.times).length),1,'the best has its times back');assert.equal(await p.evaluate(()=>kept()[0].times.length),10);
   await p.evaluate(([V])=>{const t=tally();t[V].play=t[V].play.map(n=>n+100);localStorage.setItem('tricks-pieces',JSON.stringify(t));const b=read().best;b[V].count+=2;b['{"pieces":50,"last":true,"guarantees":true}']={tricks:3,ms:70000.4};write({best:b})},[V]);
   const a=await save(),id=a.records[0].id.slice(8);assert.deepEqual([a.app,a.v],['stackery',2]);assert.match(id,/^[0-9a-f]{16}$/);assert(a.records.every(r=>/^[\w-]{8,64}$/.test(r.id)));assert.equal(a.records.length,5,'the game in hand is not there');
   assert.deepEqual(adds(a),await totals());assert.deepEqual(a.records[0].balance['{"pieces":50,"last":true,"guarantees":true}'],{best:{tricks:3,count:1,ms:70000,times:[]}});assert.deepEqual([a.records[0].balance[V].best.tricks,a.records[0].balance[V].best.count],[10,2]);assert.deepEqual(a.records[0].balance[V].pieces.play,Array(7).fill(100));
   assert.deepEqual(a.records.slice(1).map(r=>[r.moves.length/2,r.practice,r.times.length,r.luck,r.rules]),[[100,false,10,'',1],[9,true,0,'',1],[30,false,0,'',1],[25,false,0,'',1]]);assert.deepEqual(a.records.slice(1).map(r=>[r.ended>0,r.closed]),[[true,false],[false,true],[false,false],[false,false]],'only what is over has ended');for(const r of a.records.slice(1)){assert(r.began>1e12&&typeof r.closed==='boolean');assert(r.pieces.length>=r.moves.length/2)}
   // Go on with it, then a game with luck and another variant, with a visit in between.
   const same=(old,now)=>old.records.forEach((r,n)=>assert.deepEqual(now.records[n],r));await plain(16);await next();await plain(5);const b=await save();same(a,b);assert.equal(b.records.length,6);assert.equal(b.records[5].moves.length,32);assert.deepEqual(adds(b),await totals());
   await p.goto(root+'tricks/?luck=1');await plain(20);await next();await p.goto(root+'tricks/?pieces=20&seed=3');await plain(20);const c=await save();same(b,c);assert.deepEqual(adds(c),await totals());assert.deepEqual(c.records.slice(6).map(r=>[r.variant,r.luck,r.moves.length/2]),[[V,'',5],[L,'4eb08e9e',20],['{"pieces":20,"last":true,"guarantees":false,"finish":2}','',20]]);assert.equal(c.records.at(-1).times.length,await p.evaluate(()=>game.tricks));
   assert.equal(new Set(c.records.map(r=>r.id)).size,c.records.length);const again=await save();assert.deepEqual(again.records,c.records);
   // With no more room the oldest games go, and what each came to takes its place, so nothing is lost from the totals.
   {const o=await p.context().browser().newContext({...phone,storageState:await p.context().storageState()}),q=await o.newPage();await q.goto(root+'tricks/?seed=77');await q.waitForFunction(()=>!!game);const records=()=>q.evaluate(()=>JSON.parse(games()).records),before=await records();
    await q.evaluate(()=>{const set=Storage.prototype.setItem;Storage.prototype.setItem=function(k,v){if(k===LOG&&JSON.parse(v).length>2)throw Error('full');set.call(this,k,v)}});
    for(let n=0;n<3;n++)await q.evaluate(()=>drop());await q.evaluate(()=>giveUp());const after=await records();assert.equal(await q.evaluate(()=>logged().length),1);assert.deepEqual(await records(),after);
    assert.equal(after.length,before.length+1);assert.deepEqual(after.map(r=>r.id).sort().filter(x=>!before.some(r=>r.id===x)),[after.at(-1).id]);const was=adds({records:before});was[V][0]+=3;assert.deepEqual(adds({records:after}),was);
    const first=after.find(r=>r.id===a.records[1].id).balance[V],tried=after.find(r=>r.id===a.records[2].id).balance[V];assert.deepEqual([first.best.tricks,first.best.count,sum(first.pieces.play)],[10,1,100]);assert.deepEqual([tried.best,sum(tried.pieces.practice)],[undefined,9]);await o.close()}
   // A game has one id from its first piece to the file. Those from before there were ids get the one that files gave them then, once and for all.
   await p.goto(root+'tricks/');await p.evaluate(()=>again(newSeed()));await plain(3);const own=await p.evaluate(()=>game.id);assert.match(own,/^[0-9a-f]{24}$/);await p.reload();assert.equal(await p.evaluate(()=>game.id),own);await p.goto(root+'tricks/?seed=31');assert.equal(await p.evaluate(()=>kept().at(-1).id),own);await p.goto(root+'tricks/');
   const early=await p.evaluate(()=>{const all=logged();all.forEach(e=>{delete e.id});all[1].at=all[0].at;localStorage.setItem('tricks-games',JSON.stringify(all));return all.map(e=>e.at)});await p.reload();
   const ids=await p.evaluate(()=>kept().map(e=>e.id));ids.forEach((x,n)=>n===1||assert.equal(x,id+'-'+early[n].toString(36)));assert.equal(new Set(ids).size,ids.length);await p.reload();assert.deepEqual(await p.evaluate(()=>kept().map(e=>e.id)),ids);
   await p.goto(root+'tricks/');await p.evaluate(()=>stats(true));await shot(p,'file');
   // Nothing yet, nothing to save. And a browser with no room says so.
   const q=await open(phone);await q.evaluate(()=>stats(true));assert(await q.isHidden('#toFile'));await q.evaluate(()=>stats(false));await tap(q,await finger(q));await q.evaluate(()=>{stats(true);Storage.prototype.setItem=()=>{throw Error('full')}});await q.tap('#toFile');assert.equal(await q.textContent('#toFile'),'No room to do that in this browser');assert.deepEqual([...p.errors,...q.errors],[])},
  rotate:async()=>{const p=await open({viewport:{width:1280,height:800}},'?seed=1');
   // A piece with four turns: each way of rotating steps once through them, holds the turn while aiming, and lets go for the next piece.
   await p.evaluate(()=>{game.piece=6;ready()});const r=await box(p),turn=()=>near(p).then(()=>p.evaluate(()=>ps[hovered()].turn));await p.mouse.move(r.x+r.width/2,r.y+r.height*.9);
   let was=await turn();for(const go of[()=>p.keyboard.press('Shift'),()=>p.mouse.wheel(0,100),()=>p.evaluate(()=>document.getElementById('rotate').click()),()=>p.keyboard.press('Shift')]){await go();await p.waitForTimeout(60);const now=await turn();assert.equal(now,(was+1)%4);was=now}
   for(const x of[.1,.35,.8]){await p.mouse.move(r.x+r.width*x,r.y+r.height*.9);assert.equal(await turn(),was)}
   await p.mouse.down();await p.mouse.up();assert.equal(await p.evaluate(()=>game.moves[0][0]),was);assert.equal(await p.evaluate(()=>lock),-1);
   const q=await open({viewport:{width:390,height:664},isMobile:true,hasTouch:true});await q.evaluate(()=>{game.piece=6;ready()});await near(q);const a=await q.evaluate(()=>ps[hovered()].turn);await q.tap('#rotate');assert.equal(await q.evaluate(()=>ps[hovered()].turn),(a+1)%4);assert.deepEqual([...p.errors,...q.errors],[])},
  variants:async()=>{const p=await open({viewport:{width:900,height:700}},'?pieces=20&last=off&guarantees=off&seed=3');assert.deepEqual(await p.evaluate(()=>settings),{pieces:20,last:false,longs:false,evens:false,finish:0,luck:0});await shot(p,'variant');
   const first=await p.evaluate(()=>game.piece);await p.goto(root+'tricks/?pieces=20&last=off&guarantees=off&seed=3');assert.equal(await p.evaluate(()=>game.piece),first);
   await p.goto(root);await shot(p,'index');assert.deepEqual(p.errors,[])},
  // New game goes at once, but for the first time ever, which says that the game is kept.
  quit:async()=>{
   const names=[...fs.readFileSync(path.join(site,'tricks/app.js'),'utf8').matchAll(/^(?:async )?function (\w+)/gm)].map(m=>m[1]);assert.deepEqual(names.filter((n,i)=>names.indexOf(n)<i),[],'no function takes another one’s name');
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},p=await open(phone,'?seed=347'),state=()=>p.evaluate(()=>[game.seed,game.placed]),log=()=>p.evaluate(()=>kept().map(e=>[e.seed,e.placed,!!e.abandoned])),drops=n=>p.evaluate(n=>{for(let i=0;i<n;i++)drop()},n),wait=()=>p.waitForTimeout(550),text=()=>p.textContent('#restart');
   // With nothing placed there is nothing to say.
   await p.tap('#restart');assert(await p.isHidden('#ask'));await wait();const a=(await state())[0];await drops(3);
   await p.tap('#restart');await p.tap('#restart');assert(await p.isVisible('#ask'),'a double tap does not answer');assert.equal(await text(),'New game');assert.equal(await p.textContent('#askText'),'This game is kept. You can come back to it.');assert.deepEqual(await state(),[a,3]);await p.waitForTimeout(100);await shot(p,'quit-first');
   const spent=await p.evaluate(()=>elapsed());await p.waitForTimeout(200);assert.equal(await p.evaluate(()=>elapsed()),spent,'the clock stands still');
   // Either answer, tapped twice, does nothing to the board under it.
   const twice=async id=>{const r=await p.locator(id).boundingBox(),x=r.x+r.width/2,y=r.y+r.height/2;await p.touchscreen.tap(x,y);await p.touchscreen.tap(x,y);await near(p)};
   await twice('#askNo');assert(await p.isHidden('#ask'));assert.deepEqual(await state(),[a,3]);assert.deepEqual(await log(),[]);await wait();
   // From then on it goes at once, and a second tap does nothing to the new game.
   await p.tap('#restart');const b=(await state())[0];assert.notEqual(b,a);assert(await p.isHidden('#ask'));await p.tap('#restart');assert.deepEqual(await state(),[b,0]);assert.deepEqual(await log(),[[a,3,true]]);assert.equal(await p.evaluate(()=>read().best[variant]),undefined);
   const f=await finger(p);await tap(p,f);await p.reload();await wait();await p.tap('#restart');assert(await p.isHidden('#ask'),'not after a reload either');assert.deepEqual((await log()).at(-1),[b,1,true]);
   // With tricks too.
   await p.goto(root+'tricks/?seed=347');while(!await p.evaluate(()=>game.tricks))await p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},(await choose(p)).k);const s=await state();await wait();await p.tap('#restart');assert.equal(await text(),'New game');assert(await p.isHidden('#ask')&&await p.isHidden('#end'));assert.equal((await state())[1],0);assert.deepEqual((await log()).at(-1),[...s,true]);
   // Yes the first time, tapped twice. And Escape is no.
   const q=await open(phone,'?seed=5');await q.evaluate(()=>drop());await q.tap('#restart');const r=await q.locator('#askYes').boundingBox();for(let n=0;n<2;n++)await q.touchscreen.tap(r.x+r.width/2,r.y+r.height/2);await near(q);assert(await q.isHidden('#ask'));assert.deepEqual(await q.evaluate(()=>[game.placed,kept().length,kept()[0].seed]),[0,1,5]);
   await wait();await tap(q,await finger(q));
   const k=await open({viewport:{width:844,height:390}},'?seed=5&pieces=20');await k.evaluate(()=>drop());await k.click('#restart');assert.equal(await k.textContent('#askText'),'This game is kept. You can come back to it.');const c=await k.locator('#ask .card').boundingBox(),w=await box(k);assert(c.y>=w.y&&c.y+c.height<=w.y+w.height&&c.x>=w.x&&c.x+c.width<=w.x+w.width,JSON.stringify([c,w]));await shot(k,'quit-landscape');await k.keyboard.press('Escape');assert(await k.isHidden('#ask'));assert.equal(await k.evaluate(()=>game.placed),1);
   assert.deepEqual([...p.errors,...q.errors,...k.errors],[])},
  // New game is marked once it is the better bet: as the network says, for matching the level, and then for beating it.
  hint:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',p=await open(phone),on=()=>p.evaluate(()=>document.getElementById('restart').classList.contains('better')),level=async tricks=>{await p.evaluate(([V,tricks])=>{localStorage.clear();localStorage.setItem('tricks',JSON.stringify({carried:true,dragged:true,told:true,best:{[V]:{tricks,times:Array(tricks).fill(5),ms:9,count:3}}}))},[V,tricks])};
   const m=require('../luck-model.js')(new Uint8Array(fs.readFileSync(path.join(site,'tricks/luck.bin'))).buffer),known=()=>p.waitForFunction(()=>outlook&&!wonder&&!busy),play=async k=>{await p.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k)},good=async()=>play((await choose(p)).k),poor=()=>play(0),is=()=>p.evaluate(()=>({board:[...game.board],left:100-game.placed,tetrises:game.tricks}));
   await level(4);await p.goto(root+'tricks/?seed=1921');let seen=[],was=false,shot1=false,by=m.level([]);
   while(await p.evaluate(()=>game.placed)<90&&!await p.evaluate(()=>game.over)){const n=await p.evaluate(()=>game.placed);await(n>=20&&n<30?poor():good());if(await p.evaluate(()=>game.over))break;await known();const s=await is(),x=m.restart(s,by,s.tetrises>=4?s.tetrises+1:4),want=was?x.restart||x.chance<1.5*x.goOnFrom:x.restart;const now=await on();assert.equal(now,want||4*s.left+s.board.filter(v=>v).length<40*((s.tetrises>=4?s.tetrises+1:4)-s.tetrises),JSON.stringify([n,x]));if(now!==was)seen.push([n+1,now]);was=now;if(now&&!shot1){shot1=true;await p.waitForTimeout(900);await shot(p,'hint')}}
   console.log('marked',JSON.stringify(seen));assert(seen.length&&seen[0][0]>20&&seen[0][1]);assert.equal(await p.textContent('#restart'),'New game');
   if(!await on()){while(!await on()&&!await p.evaluate(()=>game.over))await poor()}await p.waitForTimeout(550);await p.tap('#restart');assert(!await on(),'a new game starts without');
   // None without a level, in practice, or with luck.
   await p.evaluate(()=>localStorage.clear());await p.goto(root+'tricks/?seed=3');for(let i=0;i<6;i++)await poor();await known();assert(!await on());
   for(const[q,out]of[['?seed=3&luck=1',0],['?seed=3&pieces=50',0]]){await level(9);await p.evaluate(()=>write({check:{model:Luck.VERSION,browser:navigator.userAgent,same:true}}));await p.goto(root+'tricks/'+q);for(let i=0;i<6;i++){await poor();await dealt(p)}await p.waitForTimeout(300);assert(!await on(),q)}
   assert.deepEqual(p.errors,[])},
  // The best result, the times it was made and the pieces placed are exact, whatever is done in whatever order: against a count kept apart from
  // the page's own. And the file comes to the same, with what was played before games were kept, and before it was first made.
  numbers:async()=>{
   const V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',L=V.replace('}',',"luck":1}'),r=((s=11)=>()=>(s=s*48271%2147483647)/2147483647)(),any=n=>Math.floor(r()*n),did={};
   for(let round=0;round<3;round++){
    const p=await open({viewport:{width:390,height:664},isMobile:true,hasTouch:true}),mine={[V]:[0,0],[L]:[0,0]},games=new Map(),old=round===1;await p.evaluate(()=>write({told:true}));
    if(old)await p.evaluate(V=>{localStorage.setItem(TALLY,JSON.stringify({[V]:{play:[9,8,7,6,5,4,3],practice:Array(7).fill(2)}}));write({best:{[V]:{tricks:2,times:[5,9],ms:9,count:3}}})},V);if(old)mine[V]=[42,14];
    await p.evaluate(()=>{window.play=async n=>{for(let i=0;i<n&&!game.over;i++){let best=0,most=-1e9;ps.forEach((m,k)=>{const x=Rules.after(game.board,game.piece,m),h=[];let holes=0,rough=0;for(let j=0;j<10;j++){let t=0;for(let i=0;i<20;i++){if(x.board[i*10+j]){t=t||20-i}else if(t)holes++}h.push(t)}for(let j=0;j<8;j++)rough+=Math.abs(h[j]-h[j+1]);const high=Math.max(...h)>8,v=(x.full.length===4?400:(high?20:-25)*x.full.length)-60*holes-4*rough-(h[9]&&!high?70:0)-(x.topped?1e6:0)-h.reduce((a,b)=>a+b)/2;if(v>most){most=v;best=k}});lock=ps[best].turn;aim(...centres[best]);drop();while(waiting)await new Promise(r=>setTimeout(r,2))}document.getElementById('myth').hidden=true}});
    const again=async f=>{const play=await p.evaluate(()=>play.toString());await f();await p.evaluate(f=>{window.play=eval(f)},play)};
    for(let step=0;step<45;step++){
     const now=await p.evaluate(()=>({id:game.id,over:game.over,placed:game.placed,left:leftGames().filter(e=>!e.stale).map(e=>e.id)})),what=['play','play','play','finish','leave','resume','resume','practise','luck','reload','link','save'][any(12)];did[what]=(did[what]||0)+1;
     if(what==='play'||what==='finish'){const n=what==='play'?1+any(45):100,g=await p.evaluate(async n=>{const was=game.placed;await play(n);return{id:game.id,placed:game.placed-was,tricks:game.tricks,over:game.over,practice,variant}},n);mine[g.variant][+g.practice]+=g.placed;if(!g.practice&&g.placed)games.set(g.id,{...games.get(g.id),...g})}
     else if(what==='leave')await p.evaluate(()=>fresh());else if(what==='resume'){if(now.left.length)assert(await p.evaluate(id=>{const ok=goOn(id);document.getElementById('end').hidden=true;return ok},now.left[any(now.left.length)]))}
     else if(what==='practise'){if(now.over)await p.evaluate(()=>again(game.seed,true,true))}else if(what==='luck')await p.evaluate(()=>{write({luck:read().luck?0:1});recall();load()});else if(what==='reload')await again(()=>p.goto(root+'tricks/?luck='+any(2)));
     else if(what==='link'){const seeds=await p.evaluate(()=>kept().filter(e=>!settingsOf(e.variant).luck).map(e=>e.seed));if(seeds.length)await again(async()=>{await p.goto(root+'tricks/?seed='+seeds[any(seeds.length)]);if(await p.isVisible('#known'))await p.tap(any(2)?'#knownBack':'#knownOn')})}
     else await p.evaluate(()=>window.games());
     // What has been left or finished counts, the game in hand only as it was when it was left.
     const s=await p.evaluate(()=>({id:game.id,over:game.over,log:kept(),best:read().best||{},tally:tally(),file:JSON.parse(window.games()),hand:read().game&&{v:read().game.variant,n:read().game.moves.length,practice:read().game.practice}}));
     for(const g of games.values()){if(g.id===s.id&&!s.over)continue;g.counted=true;g.done=g.tricks;g.end=g.over}
     for(const v of[V,L]){
      const all=[...games.values()].filter(g=>g.variant===v&&g.counted&&g.done!==undefined&&(g.done||g.end)).map(g=>g.done),had=old&&v===V?[2,3]:[-1,0],top=Math.max(had[0],...all),want=top<0?null:[top,all.filter(x=>x===top).length+(had[0]===top?had[1]:0)],b=s.best[v],at=`round ${round} step ${step} ${what} ${v===L?'luck':''}`;
      assert.deepEqual(b?[b.tricks,b.count||1]:null,want,at);const t=s.tally&&s.tally[v],sum=a=>a.reduce((x,y)=>x+y,0);assert.deepEqual(t?[sum(t.play),sum(t.practice)]:[0,0],mine[v],at);
      // From the file alone.
      const n=[0,0],results=[];for(const r of s.file.records){if(r.balance){const b=r.balance[v];if(b&&b.pieces){n[0]+=sum(b.pieces.play);n[1]+=sum(b.pieces.practice)}if(b&&b.best)for(let k=0;k<b.best.count;k++)results.push(b.best.tricks);continue}if(r.variant!==v)continue;n[+r.practice]+=r.moves.length/2;const e=s.log.find(e=>e.id===r.id);if(!r.practice&&(e.tricks||r.ended))results.push(e.tricks)}
      const e=s.hand&&s.log.find(e=>e.id===s.id);if(s.hand&&s.hand.v===v)n[+s.hand.practice]+=s.hand.n-(e?e.placed:0);assert.deepEqual(n,mine[v],'file, '+at);const high=Math.max(-1,...results);assert.deepEqual(high<0?null:[high,results.filter(x=>x===high).length],want,'file, '+at)}
     assert.equal(new Set(s.file.records.map(r=>r.id)).size,s.file.records.length)}
    assert.deepEqual(p.errors,[]);await p.context().close()}
   console.log('done',JSON.stringify(did))},
  // Luck and the forecast, and behind seven taps on the heading, the player's record as it stands.
  settings:async()=>{
   const phone=(w=390,h=664)=>({viewport:{width:w,height:h},isMobile:true,hasTouch:true,deviceScaleFactor:2}),V='{"pieces":100,"last":true,"guarantees":false,"finish":2}',OLD='{"pieces":100,"last":true,"guarantees":true}';
   const known=p=>p.waitForFunction(()=>outlook&&!wonder&&!busy),play=(p,n)=>p.evaluate(n=>{for(let i=0;i<n;i++)drop()},n),taps=async(p,n)=>{for(let i=0;i<n;i++)await p.tap('#settingsTitle')},dev=p=>p.textContent('#devPlayer');
   const p=await open(phone(320,568));await p.evaluate(V=>write({best:{[V]:{tricks:2,times:[5,5],ms:9,count:3}},told:true}),V);await p.reload();await play(p,5);await known(p);assert.equal(await p.textContent('#settingsOpen'),'Settings');await p.tap('#settingsOpen');assert(await p.isHidden('#dev'));const clock=await p.evaluate(()=>elapsed()),was=await p.evaluate(()=>JSON.stringify([game.board,game.moves,kept(),tally(),read().best]));
   // Six taps don't show it, nor two goes that come to seven. Seven do, and put it away again, and it's remembered.
   assert.equal(await p.evaluate(()=>document.activeElement.id),'settingsTitle');await shot(p,'settings');await taps(p,6);assert(await p.isHidden('#dev'));await p.waitForTimeout(900);await taps(p,6);assert(await p.isHidden('#dev'),'not two goes together');await taps(p,1);assert(await p.isVisible('#dev'));
   assert.equal(await p.evaluate(()=>String(getSelection())+visualViewport.scale),'1');assert.equal(await dev(p),'Best 2, 3 times · 0 pieces','not the game in hand');await shot(p,'dev-320');
   assert.equal(await p.evaluate(()=>elapsed()),clock,'the clock stands still');assert.equal(await p.evaluate(()=>JSON.stringify([game.board,game.moves,kept(),tally(),read().best])),was);
   await p.tap('#settingsClose');await p.evaluate(()=>fresh());await p.tap('#settingsOpen');assert.equal(await dev(p),'Best 2, 3 times · 5 pieces');
   // Gone on with: the five stay in, and the rest once it's left again.
   await p.tap('#settingsClose');await p.evaluate(()=>{goOn(kept()[0].id)});await play(p,4);await p.tap('#settingsOpen');assert.equal(await dev(p),'Best 2, 3 times · 5 pieces');await p.tap('#settingsClose');await p.evaluate(()=>fresh());await p.tap('#settingsOpen');assert.equal(await dev(p),'Best 2, 3 times · 9 pieces');
   await p.reload();await p.tap('#settingsOpen');assert(await p.isVisible('#dev'));await taps(p,7);assert(await p.isHidden('#dev'));
   // The forecast, off and on, and kept.
   await p.tap('#forecastOn');assert.equal(await p.getAttribute('#forecastOn','aria-checked'),'false');assert(await p.isHidden('#forecast'));await p.reload();await near(p);assert(await p.isHidden('#forecast'));await p.tap('#settingsOpen');await p.tap('#forecastOn');await known(p);assert(await p.isVisible('#forecast'));await p.reload();await known(p);
   await p.goto(root+'tricks/?forecast=off');assert(await p.isHidden('#forecast'));await p.tap('#settingsOpen');await p.tap('#forecastOn');assert(!p.url().includes('forecast'));await known(p);
   // The page says when there is luck, now or next.
   await p.tap('#settingsClose');await play(p,1);await p.tap('#settingsOpen');await p.tap('#more');assert.equal(await p.textContent('#settingsOpen'),'Settings · Luck 0, then +0.5');await p.tap('#settingsClose');await p.evaluate(()=>fresh());assert.equal(await p.textContent('#settingsOpen'),'Settings · Luck +0.5');assert.deepEqual(p.errors,[]);
   // The luck chosen last is kept for every game after, also when the page is opened again, whatever the game in hand has.
   {const q=await open(phone(),'?seed=5'),is=()=>q.evaluate(()=>[settings.luck,game.placed]),says=()=>q.textContent('#settingsOpen'),go=async a=>{await q.goto(root+'tricks/'+a);await q.waitForFunction(()=>!settings.luck||able)},put=async n=>{for(let i=0;i<n;i++){await q.evaluate(()=>drop());await q.waitForFunction(()=>!waiting)}};
    await play(q,3);await luck(q,'#more');await luck(q,'#more');assert.deepEqual(await is(),[0,3]);await go('');assert.deepEqual(await is(),[0,3]);assert.equal(await says(),'Settings · Luck 0, then +1');
    await q.evaluate(()=>fresh());assert.deepEqual(await is(),[1,0]);await q.waitForFunction(()=>able);await put(2);await go('');assert.deepEqual(await is(),[1,2]);assert.equal(await says(),'Settings · Luck +1');
    await q.evaluate(()=>write({game:null}));await go('');assert.deepEqual(await is(),[1,0],'a new game when the page is opened');
    // A link is for its own game, with or without pieces, and so is one that was left. Nor does either change what was chosen.
    await go('?luck=-0.5');assert.deepEqual(await is(),[-.5,0]);assert.equal(await says(),'Settings · Luck −0.5, then +1');await put(1);assert(!q.url().includes('luck'));await go('');assert.deepEqual(await is(),[-.5,1]);await q.evaluate(()=>fresh());assert.deepEqual(await is(),[1,0]);
    await go('?seed=8');assert.deepEqual(await is(),[0,0],'pieces without luck have none');await put(1);await q.reload();assert.deepEqual(await is(),[0,1]);await q.evaluate(()=>fresh());assert.deepEqual(await is(),[1,0]);assert(!/seed|luck/.test(q.url()));
    await q.evaluate(()=>goOn(kept().find(e=>e.variant.includes('-0.5')).id));assert.equal((await is())[0],-.5);assert.equal(await says(),'Settings · Luck −0.5, then +1');
    // In another tab too. And a variant it isn't for goes without.
    const t=await q.context().newPage();await t.goto(root+'tricks/');await t.evaluate(()=>change(-.5));await q.waitForFunction(()=>wanted===.5);await t.close();assert.equal(await says(),'Settings · Luck −0.5, then +0.5');await q.goto(root+'tricks/?pieces=50');assert.deepEqual(await is(),[0,0]);
    for(const bad of['1',7,.3,null]){await q.evaluate(l=>write({luck:l,game:null}),bad);await q.goto(root+'tricks/');assert.deepEqual(await is(),[0,0],'nonsense is none')}assert.deepEqual(q.errors,[])}
   for(const[w,h]of[[320,568],[390,664],[740,360]]){
    const q=await open(phone(w,h));await q.evaluate(()=>write({dev:true}));await q.reload();await q.tap('#settingsOpen');assert.equal(await dev(q),'No best yet · 0 pieces');
    assert(await q.evaluate(()=>{const c=document.querySelector('#settings .card'),r=c.getBoundingClientRect();return r.left>=0&&r.right<=innerWidth&&r.top>=0&&r.bottom<=innerHeight&&c.scrollWidth<=c.clientWidth&&c.scrollHeight<=c.clientHeight+1}),w+'');
    if(w===390){await q.keyboard.press('Escape');assert(await q.isHidden('#settings'));await q.focus('#settingsOpen');await q.keyboard.press('Enter');for(let i=0;i<7;i++)await q.keyboard.press('Enter');assert(await q.isHidden('#dev'));await q.keyboard.press('Tab');assert.notEqual(await q.evaluate(()=>document.activeElement.id),'settingsTitle')}
    assert.deepEqual(q.errors,[]);await q.context().close()}
   // The pieces placed under the first deal go with the results that came from it, once, and stay where they are in the counts by type.
   const f=await open(phone()),seven=n=>[n,1,1,1,1,1,1],start=(best,t)=>f.evaluate(([best,t])=>{localStorage.setItem('tricks',JSON.stringify({best,dev:true}));localStorage.setItem('tricks-pieces',JSON.stringify(t))},[best,t]),b={tricks:3,ms:9,times:[1,2,3],count:2},P=(a,c)=>({play:seven(a),practice:seven(c)});
   await f.goto(root+'icon.svg');await start({[OLD]:b,[V]:{...b,count:1}},{[OLD]:P(100,40),[V]:P(10,70)});await f.goto(root+'tricks/');for(let i=0;i<2;i++){await f.tap('#settingsOpen');assert.equal(await dev(f),'Best 3, 3 times · 122 pieces');assert.equal(await f.evaluate(()=>life.all),244);await f.reload()}
   await f.goto(root+'icon.svg');await start({[V]:b},{[OLD]:P(100,40),[V]:P(10,70)});await f.goto(root+'tricks/');await f.tap('#settingsOpen');assert.equal(await dev(f),'Best 3, 2 times · 16 pieces','nothing carried over');
   const d=await open({viewport:{width:900,height:700}},'?pieces=50');assert(await d.isHidden('#settingsOpen'));assert.deepEqual([...f.errors,...d.errors],[])},
  // A game that was left is gone on with exactly as it was, and stays one game. Practising its pieces closes it.
  resume:async()=>{
   const phone={viewport:{width:390,height:664},isMobile:true,hasTouch:true,deviceScaleFactor:2},p=await open(phone,'?seed=347'),wait=(q=p)=>q.waitForTimeout(520);
   const play=async(q,n)=>{for(let i=0;i<n&&!await q.evaluate(()=>game.over);i++){const k=(await choose(q)).k;await q.evaluate(k=>{lock=ps[k].turn;aim(...centres[k]);drop()},k);await dealt(q)}},all=q=>q.evaluate(()=>({id:game.id,seed:game.seed,board:Array.from(game.board).join(''),pieces:Trail.pack(game).pieces,moves:game.moves.join(),tricks:game.tricks,times:times.map(Math.round),practice,luck:settings.luck,spent:Math.round(elapsed())}));
   const log=(q=p)=>q.evaluate(()=>kept()),life=(q=p)=>q.evaluate(()=>{addUp();return life.all}),best=(q=p)=>q.evaluate(()=>{const b=read().best&&read().best[variant];return b&&[b.tricks,b.count||1]}),leave=async(q=p)=>{await wait(q);await q.tap('#restart');if(await q.isVisible('#ask')){await wait(q);await q.tap('#askYes')}await near(q)};
   const settle=q=>q.waitForFunction(()=>!document.getElementById('leftRows').classList.contains('waits')),list=async(q=p)=>{await q.evaluate(()=>leftList(true));await settle(q)},same=(a,b,m)=>{const near=Math.abs(a.spent-b.spent);try{assert.deepEqual({...a,spent:0},{...b,spent:0})}catch(e){console.log(m);throw e};assert(near<=1500,m+' clock '+near)};
   assert(await p.isHidden('#leftOpen'));await play(p,40);const a=await all(p);await leave();assert.equal(await p.textContent('#leftOpen'),'1 unfinished game');const was=(await log())[0];
   // Back at once, from the line under the board, which stays for two pieces.
   assert((await p.textContent('#say')).endsWith('Go back'));await shot(p,'resume-back');await p.tap('#say');same(await all(p),a,'back at once');assert.equal((await all(p)).spent,was.ms,'the clock too, and it waits');assert.equal((await log()).length,1);assert.deepEqual((await log())[0],was,'nothing is written until it is left again');assert(await p.isHidden('#leftOpen'),'the one in hand is not in the list');
   // A reload carries it on, still not as practice. Left again with nothing placed, all is as it was.
   await p.reload();same(await all(p),{...a,spent:(await all(p)).spent},'after a reload');let n=[await life(),await best()];await leave();assert.deepEqual([await life(),await best()],n);assert.deepEqual((await log())[0],was);
   await play(p,1);assert((await near(p),await p.textContent('#say')).endsWith('Back to that game'));await play(p,1);await near(p);assert(!(await p.textContent('#say')).includes('ack'));const b=await all(p);
   // From the list: the one in hand goes into it.
   await list();await shot(p,'resume-list');const spent=await p.evaluate(()=>elapsed());await p.waitForTimeout(200);assert.equal(await p.evaluate(()=>elapsed()),spent,'the clock stands still');await p.tap(`.left[data-id="${a.id}"]`);assert(await p.isHidden('#leftList'));same(await all(p),{...a,spent:(await all(p)).spent},'from the list');
   assert.deepEqual((await log()).map(e=>[e.id,e.placed]).sort(),[[a.id,40],[b.id,2]].sort());
   // Its pieces go on as they would have. Only the new ones are counted, and its result takes the place of the earlier one.
   const other=await open(phone,'?seed=347');await play(other,55);const straight=await all(other),had=await life();await play(p,15);const on=await all(p);assert.deepEqual([on.board,on.pieces,on.moves],[straight.board,straight.pieces,straight.moves]);assert.equal(await life(),had+15);
   await leave();let l=await log();assert.equal(l.length,2);let e=l.find(e=>e.id===a.id);assert.deepEqual([e.placed,e.tricks,e.began],[55,on.tricks,was.at-was.ms]);assert.deepEqual(await best(),[on.tricks,1]);
   await p.tap('#say');await play(p,99);await p.waitForTimeout(800);if(await p.isVisible('#myth'))await p.tap('#mythOn');l=await log();e=l.find(e=>e.id===a.id);assert.equal(l.length,2);assert(!e.abandoned&&!e.practice&&e.board===undefined);assert.deepEqual(await best(),[e.tricks,1]);assert.equal(await life(),e.placed+2);assert.equal((await p.evaluate(()=>leftGames().map(e=>e.id))).join(),b.id,'a finished one is not in the list');await shot(p,'resume-end');
   // The file has it once, and what came before the games is nothing.
   const file=JSON.parse(await p.evaluate(()=>games()));assert.deepEqual(file.records.map(r=>r.id).sort(),[a.id,b.id].sort());
   // The pieces of a game in hand that was left before are not taken off twice when the file is first made.
   {const q=await open(phone,'?seed=9');await play(q,10);await leave(q);await q.tap('#say');await play(q,5);const r=JSON.parse(await q.evaluate(()=>games())).records;assert.deepEqual(r.map(x=>x.moves.length),[20],'no balance');await q.evaluate(()=>{localStorage.removeItem(TALLY);countKept()});assert.equal(await life(q),15);assert.deepEqual(q.errors,[]);await q.context().close()}
   // Opening a link to one asks first. Nothing is touched until it is answered.
   const q=await open(phone,'?seed=21');await play(q,12);const c=await all(q);await leave(q);await play(q,3);const d=await all(q);await q.goto(root);const raw=()=>q.evaluate(()=>JSON.stringify(localStorage)),before=await raw();
   const link=root+'tricks/?seed=21';await q.goto(link);assert(await q.isVisible('#known'));await near(q);await shot(q,'resume-link');assert.equal(await q.textContent('#knownText'),'You left this game with 88 pieces to go.');await q.goto(root);assert.equal(await raw(),before);
   await q.goto(link);await q.tap('#knownBack');same(await all(q),c,'by the link');assert(!q.url().includes('seed'));assert.deepEqual(await q.evaluate(()=>leftGames().map(e=>[e.id,e.placed])),[[d.id,3]]);await q.reload();assert.equal((await all(q)).id,c.id);
   await leave(q);await q.goto(link);await q.tap('#knownOn');assert.deepEqual(await q.evaluate(()=>[game.seed,game.placed,practice,ghosts.length]),[21,0,true,1]);assert(!(await q.evaluate(()=>leftGames().map(e=>e.id))).includes(c.id));await q.goto(link);assert(await q.isHidden('#known'),'it asks no more');{const r=JSON.parse(await q.evaluate(()=>games())).records;assert.deepEqual(r.filter(r=>r.id===c.id).map(r=>[r.closed,r.ended]),[[true,0]]);assert(r.some(r=>r.id===d.id&&!r.closed));fs.writeFileSync(out+'/closed.json',JSON.stringify(r))}
   // With luck: the same pieces, the same luck, whatever is set now. One of another version is shown, and can't be pressed.
   const w=await open(phone,'?luck=1');await play(w,9);const x=await all(w);await leave(w);await w.evaluate(()=>again(newSeed()));assert.equal(await w.evaluate(()=>settings.luck),0);await play(w,2);
   await list(w);assert((await w.textContent('.left small')).includes('luck +1'),await w.textContent('.left small'));await w.tap('.left');same(await all(w),x,'with luck');assert.equal(await w.evaluate(()=>game.model),await w.evaluate(()=>Luck.VERSION));await play(w,3);await leave(w);
   await w.evaluate(id=>mark(id,{model:'00000000'}),x.id);await list(w);await shot(w,'resume-stale');assert(await w.isDisabled(`.left[data-id="${x.id}"]`));assert((await w.textContent(`.left[data-id="${x.id}"]`)).includes('can’t be resumed'));await w.tap('#leftClose');
   // Hundreds. Those worth it come first by chance, the rest newest first, and nothing can be pressed before the order is settled.
   const m=await open(phone);await m.evaluate(()=>{const V=variant,one=(n,seed)=>{const g=Rules.start(seed,settings);for(let i=0;i<n&&!g.over;i++){const all=Rules.placements(g.board,g.piece);let best=all[0],v=-1e9;for(const x of all){const b=Rules.after(g.board,g.piece,x).board;let s=0;for(let j=0;j<10;j++){let t=0;for(let i=0;i<20;i++){if(b[i*10+j]){t=t||20-i}else if(t)s-=9}s-=t*t/9}if(s>v){v=s;best=x}}Rules.place(g,best)}return g};
    const log=[];for(let i=0;i<300;i++){const n=i%5===0?100:3+i*7%60,g=one(n,i),t=Array(g.tricks).fill(1);log.push({id:'game-'+String(i).padStart(4,'0'),at:Date.now()-(300-i)*36e5,variant:V,of:100,seed:i,tricks:g.tricks,placed:g.placed,topped:g.topped,ms:1000,times:t,...Trail.pack(g),...!g.over&&{abandoned:true,left:100-g.placed,board:Array.from(g.board,v=>v?1:0).join('')}})}
    localStorage.setItem(LOG,JSON.stringify(log));write({best:{[V]:{tricks:1,ms:1,times:[1],count:1}},told:true})});await m.reload();
   const count=await m.evaluate(()=>leftGames().length);assert(count>200);await m.waitForFunction(()=>able);await m.evaluate(()=>{const was=Left.order;Left.order=(rows,marks)=>{window.marks=marks;return was(rows,marks)}});const at=Date.now();const first=await m.evaluate(()=>{leftList(true);return[document.getElementById('leftRows').classList.contains('waits'),document.querySelectorAll('.left').length,document.querySelector('.left').dataset.id,leftGames()[0].id]});assert(first[0]&&first[1]===40&&first[2]===first[3],JSON.stringify(first));const up=Date.now()-at;
   await settle(m);const took=Date.now()-at;await shot(m,'resume-many');while(await m.isVisible('.more'))await m.click('.more');const rows=await m.evaluate(()=>[...document.querySelectorAll('.left')].map(e=>[e.classList.contains('worth'),e.dataset.id]));assert.equal(new Set(rows.map(r=>r[1])).size,count,'every one is there');const worth=rows.filter(r=>r[0]).length;assert(worth<=5);console.log(await m.evaluate(()=>[Object.keys(marks).length,Object.values(marks).filter(x=>x.better).length]),'weighed, better than a new game');assert(worth>0&&rows.slice(0,worth).every(r=>r[0]));const rest=rows.slice(worth).map(r=>r[1]);assert.deepEqual(rest,[...rest].sort().reverse());console.log('list of',count,'up in',up,'ms, in order after',took,'ms,',worth,'worth it');
   // If they can't be weighed they are all there, newest first.
   meddle=(u,r)=>u.endsWith('luck.bin')&&(r.writeHead(404),r.end(),true);await m.reload();await list(m);meddle=null;assert(await m.isHidden('.worth'));assert.equal(await m.locator('.left').count(),40);m.errors.length=0;await m.keyboard.press('Escape');assert(await m.isHidden('#leftList'));
   assert.deepEqual([...p.errors,...other.errors,...q.errors,...w.errors],[])}};
 for(const k in parts)if(!process.argv[3]||process.argv[3]===k){await parts[k]();console.log(k,'ok')}
 await b.close();server.close()})().catch(e=>{console.error(e);process.exit(1)});
