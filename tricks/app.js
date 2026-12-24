'use strict';
const $=id=>document.getElementById(id),{LONG,most}=Rules,query=new URLSearchParams(location.search),demo=['myth','finish'].find(d=>d===query.get('demo'))||'';
if(!Number.isFinite(parseInt(query.get('seed'),10)))query.delete('seed');
if(demo==='finish'&&!query.has('finish'))query.set('finish','2');
let settings=Rules.settings(query.toString());if(!Luck.fits(settings))settings.luck=0;
if(demo)Object.assign(settings,{luck:0,pieces:100,last:true,finish:demo==='finish'?settings.finish||2:0});
const CELL=24,TOP=4,ROWS=16,NEAR=10; // rows 4 to 19 are drawn. CELL: the size of a cell in the picture of where a piece went before. NEAR: pieces left when the last long one is announced
const key='tricks',variantOf=({pieces,last,longs,evens,finish:f,luck})=>JSON.stringify({pieces,last,...longs===evens?{guarantees:longs}:{longs,evens},finish:f===3||f||undefined,luck:luck||undefined});let variant=variantOf(settings); // written as the first versions did, so bests from then still count
// What is stored is looked over as it is read, and a part that makes no sense is passed over, so that it can't stop the page or take the rest with it.
const isObject=x=>!!x&&typeof x==='object'&&!Array.isArray(x),isCount=n=>Number.isInteger(n)&&n>=0,areTimes=a=>Array.isArray(a)&&a.every(Number.isFinite),fetched=k=>{try{return JSON.parse(localStorage.getItem(k))}catch{return null}};
const isVariant=v=>{try{const s=JSON.parse(v);return isObject(s)&&s.pieces>=1}catch{return false}},areMoves=a=>Array.isArray(a)&&a.every(m=>Array.isArray(m)&&m.length===3&&m.every(Number.isInteger));
const isBest=b=>isObject(b)&&isCount(b.tricks)&&(b.times===undefined?Number.isFinite(b.ms)||!b.tricks:areTimes(b.times)),isGame=g=>isObject(g)&&isCount(g.seed)&&isVariant(g.variant)&&areMoves(g.moves);
const read=()=>{
 const all=fetched(key);if(!isObject(all))return{};
 if(all.best!==undefined)all.best=isObject(all.best)?Object.fromEntries(Object.entries(all.best).filter(([v,b])=>isVariant(v)&&isBest(b))):{};
 if(all.game&&!isGame(all.game))all.game=null;else if(all.game){const g=all.game;if(!areTimes(g.times))delete g.times;if(!Number.isFinite(g.spent))g.spent=0;if(typeof g.pieces!=='string')delete g.pieces;if(!/^[\w-]{8,64}$/.test(g.id))delete g.id}
 return all},write=change=>{try{localStorage.setItem(key,JSON.stringify({...read(),...change}))}catch{}};
// The settings such a string stands for.
const settingsOf=v=>{const{guarantees,finish,...rest}=JSON.parse(v);return{...rest,...guarantees===undefined?{}:{longs:guarantees,evens:guarantees},finish:finish===true?3:finish||0,luck:rest.luck||0}};
const signed=n=>n>0?'+'+n:n<0?'−'+-n:'0',withLuck=n=>n?` at luck ${signed(n)}`:'';
const named=settings.pieces===100; // levels are for the full game: with any other number of pieces a result is only its tricks
// Every game ever played here, for the ghosts in practice and for fitting a forecast to later. One given up has what it was left at too.
const LOG='tricks-games',LOGGED=4000,logged=()=>{const all=fetched(LOG);return Array.isArray(all)?all:[]};
const kept=()=>logged().filter(e=>isObject(e)&&isVariant(e.variant)&&isCount(e.placed)&&isCount(e.tricks)&&typeof e.pieces==='string'&&typeof e.moves==='string'&&/^[IOJLSZT]*$/.test(e.pieces)&&/^([0-9a-z]{2})*$/.test(e.moves));
const playedBefore=(seed,v,but)=>kept().filter(e=>e.seed===seed&&e.variant===v&&e.placed&&e.id!==but); // but: the id of the game that is asking
const randomId=()=>Array.from(crypto.getRandomValues(new Uint8Array(12)),n=>n.toString(16).padStart(2,'0')).join('');
// A game that was left and gone on with is still one game: what it came to takes the place of what it was.
function keep(g,variant,ms,practice,quit,times){
 const now=Date.now(),was=logged().find(e=>isObject(e)&&g.id&&e.id===g.id),all=logged().filter(e=>!isObject(e)||!g.id||e.id!==g.id);
 all.push({id:g.id||randomId(),began:was?was.began||was.at-was.ms:now-Math.round(ms),at:now,variant,of:g.settings.pieces,seed:g.seed,tricks:g.tricks,placed:g.placed,topped:g.topped,ms:Math.round(ms),times:times.map(t=>Math.round(t)),...Trail.pack(g),...practice&&{practice},...g.model&&{model:g.model},
  ...quit&&{abandoned:true,left:g.settings.pieces-g.placed,board:Array.from(g.board,v=>v?1:0).join('')}});
 for(let n=LOGGED;n>=1;n>>=1)try{localStorage.setItem(LOG,JSON.stringify(all.slice(-n)));letGo(all.slice(0,-n));return}catch{}} // if there is no room, the oldest go
// What they came to stays, for the file. Until a file has been saved there is no need, as what came before the games is worked out only then.
const GONE='tricks-gone',gone=()=>{const all=fetched(GONE);return Array.isArray(all)?all.filter(b=>isObject(b)&&isObject(b.balance)):[]};
function letGo(games){
 if(!games.length||!isObject(fetched(BEFORE)))return;const now=games.filter(e=>isObject(e)&&typeof e.pieces==='string'&&typeof e.moves==='string'&&typeof e.variant==='string'&&Export.complete(e)).map(Export.standIn),ids=new Set(now.map(b=>b.id));
 try{localStorage.setItem(GONE,JSON.stringify([...gone().filter(b=>!ids.has(b.id)),...now]))}catch{}}
// Every piece ever placed here, by type, kept apart for each variant and for practice. It goes up as they are placed, and only the first time is
// it counted from the games kept, so it doesn't lose those that drop off the end of them.
const TALLY='tricks-pieces',tally=()=>{const all=fetched(TALLY),seven=a=>Array.isArray(a)&&a.length===7&&a.every(isCount);return isObject(all)?Object.fromEntries(Object.entries(all).filter(([,t])=>isObject(t)&&seven(t.play)&&seven(t.practice))):null};
function count(v,practice,pieces,t=tally()||{}){
 const of=t[v]=t[v]||{play:Array(7).fill(0),practice:Array(7).fill(0)};for(const p of pieces)of[practice?'practice':'play'][p]++;
 try{localStorage.setItem(TALLY,JSON.stringify(t))}catch{}return t}
// Pieces that were counted as play, and turn out to have been practice.
function recount(v,pieces){const t=tally(),of=t&&t[v];if(!of)return;for(const p of pieces)if(of.play[p]){of.play[p]--;of.practice[p]++}try{localStorage.setItem(TALLY,JSON.stringify(t))}catch{}}
function countKept(){
 const hand=read().game;let t={};for(const e of kept())if(!hand||e.id!==hand.id)t=count(e.variant,e.practice,Trail.types(e.pieces.slice(0,e.placed)),t);
 const s=read().game;if(!s)return;const there=settingsOf(s.variant),g=replay(s,there);if(g)count(s.variant,s.practice,g.pieces.slice(0,g.placed),t)}
let life=null; // all of it together: {all, by type, practice}
function addUp(){life={all:0,types:Array(7).fill(0),practice:0};const t=tally()||{};for(const v in t)for(const k of['play','practice'])t[v][k].forEach((n,p)=>{life.all+=n;life.types[p]+=n;if(k==='practice')life.practice+=n})}
// The usual deal changed. What was reached under the first one carries over, once: the better of the two, or both counts if they are level.
function carry(){
 const all={...read().best};
 for(const[v,was]of Object.entries(all)){const s=JSON.parse(v);if(!s.guarantees||s.finish)continue;
  const to=JSON.stringify({...s,guarantees:false,finish:2}),now=all[to],count=b=>b.count||1;
  all[to]=!now||was.tricks>now.tricks?was:was.tricks<now.tricks?now:{...better(was,now)?was:now,count:count(was)+count(now)}}
 write({best:all,carried:true})}
// Its pieces go with those results into the record, once. They stay where they are in the counts by type.
function first(){
 const all=read().best||{},t=tally()||{};let n=0;
 for(const v in all){const s=JSON.parse(v);if(s.guarantees&&!s.finish&&JSON.stringify({...s,guarantees:false,finish:2})===USUAL&&t[v])n+=t[v].play.reduce((x,y)=>x+y,0)}
 write({first:n})}
// Games were kept without the times of their tricks at first, and without an id. The best ones had the times, so they are given back, once. The ids
// are what a saved file called them before they had any of their own: this browser's name, and when they ended.
function christen(){
 const all=logged();if(all.every(e=>!isObject(e)||e.id))return;const taken=new Set(all.map(e=>e&&e.id)),own=ownId();if(!own)return;
 for(const e of all)if(isObject(e)&&!e.id){const id=own+'-'+(isCount(e.at)?e.at:0).toString(36);e.id=taken.has(id)?randomId():id;taken.add(e.id)}
 try{localStorage.setItem(LOG,JSON.stringify(all))}catch{}}
function timed(){
 const all=logged(),bests=read().best||{};let found=false;
 for(const e of all)if(isObject(e)&&!e.times&&!e.practice){const b=bests[e.variant];if(b&&b.times&&b.times.length&&b.tricks===e.tricks&&Math.round(b.ms)===e.ms){e.times=b.times.map(t=>Math.round(t));found=true}}
 if(found)try{localStorage.setItem(LOG,JSON.stringify(all))}catch{return}write({timed:true})}
// Every game as text for a file, or null if this browser has no room for what has to stay the same from one file to the next.
const OWN='tricks-id',BEFORE='tricks-before'; // a random name for this browser, and what came before the games: see export.js
function ownId(){let id=fetched(OWN);if(typeof id!=='string')try{id=randomId().slice(0,16);localStorage.setItem(OWN,JSON.stringify(id))}catch{return null}return id}
function games(){
 const s=read().game,hand=s&&(g=>g&&{id:s.id,variant:s.variant,practice:!!s.practice,placed:g.placed,pieces:Trail.pack(g).pieces})(replay(s,settingsOf(s.variant))),log=kept(),id=ownId();let before=fetched(BEFORE);if(!id)return null;
 try{
  if(!isObject(before)){before=Export.balance(log,read().best||{},tally()||{},hand,id);localStorage.setItem(BEFORE,JSON.stringify(before))}
 }catch{return null}
 return JSON.stringify(Export.file(log,before,Date.now(),gone()))}
// ---------------------------------------------------------------- state
let game,ps=[],centres=[],targets=[],lock=-1,dirty=true,flash=null;
let barred=false; // a link that can't be played here, or not yet
let practice=false,trail=null,ghosts=[],news=''; // practice: these pieces have been played here before. ghosts: where, from this board. news: what a game left by opening this page came to
let spent=0,since=null,times=[]; // times: when each trick came, in ms on the clock. the clock runs from the first piece placed, while the page can be seen
const elapsed=()=>spent+(since===null?0:performance.now()-since);
const run=()=>{if(since===null&&game.placed&&!game.over&&!document.hidden&&['stats','ask','leftList','settings'].every(id=>$(id).hidden)&&!waiting)since=performance.now()},rest=()=>{spent=elapsed();since=null};
// The page may be open in more than one tab, and there is one game in hand between them. seen is how this tab last saw it stored: if that has
// changed, another tab has played on, and this one must follow it before it does anything, and never save over it.
const stored=()=>JSON.stringify(read().game||null);let seen=null;const overtaken=()=>!demo&&stored()!==seen;
const save=()=>{if(demo||barred||overtaken())return;plain();write({game:game.over?null:{id:game.id,seed:game.seed,variant,moves:game.moves,times,spent:elapsed(),practice,pieces:Trail.pack(game).pieces,...game.model&&{model:game.model}}});seen=stored()};
// True if there was something to follow. asked: the player has done something here, so an end card can give way too, and a game of another
// variant is dealt with as it is when the page is opened.
function catchUp(asked){
 recall();showLuck();
 if(barred||!overtaken())return false;const s=read().game;
 if(!s){if(!game.over||asked){seen=stored();adopt(wanted);begin(newSeed())}return true}
 if(game.over&&!asked)return true;const there=settingsOf(s.variant),g=variantOf({...there,luck:0})===variantOf({...settings,luck:0})?replay(s,there):null;
 if(!g){if(asked)location.reload();return true}
 adopt(there.luck);const url=new URL(location);if(url.searchParams.has('seed')&&s.seed!==linked()){unlink(url);query.delete('seed');history.replaceState(null,'',url)}
 carryOn(s,g);seen=stored();return true}
addEventListener('storage',e=>{if(e.key===key||e.key===null)catchUp()});addEventListener('pageshow',()=>catchUp());addEventListener('focus',()=>catchUp());
const newSeed=()=>{for(;;){const seed=crypto.getRandomValues(new Uint32Array(1))[0]%1e6;if(demo||!playedBefore(seed,variant).length)return seed}};
// With luck the pieces depend on the board, so practice deals the ones that came before, from whichever game went furthest, and new ones after.
function rehearse(seed,known,id){const games=demo?[]:playedBefore(seed,variant,id);practice=!!known||games.length>0;trail=practice?Trail.build(games):null;
 return settings.luck&&games.length?Trail.types(games.map(e=>e.pieces).reduce((a,b)=>b.length>a.length?b:a)):undefined}
function begin(seed,known,id){without=false;const script=rehearse(seed,known,id);waiting=null;if(settings.luck)load();game=demo?Demos[demo](...demo==='finish'?[seed,settings]:[settings]):Rules.start(seed,settings,script);if(settings.luck)game.model=Luck.VERSION;game.id=id||randomId();backTo=null;hinted=false;$('restart').classList.remove('better');showLeft();spent=0;since=null;times=[];flash=null;$('end').hidden=$('ask').hidden=true;ready()}
function ready(){lock=foreseen=-1;ps=game.over?[]:Rules.placements(game.board,game.piece);
 ghosts=trail?Trail.from(trail,game).flatMap(m=>{const k=ps.findIndex(p=>p.turn===m.turn&&p.row===m.row&&p.col===m.col);return k<0?[]:[{k,tricks:game.tricks+m.more}]}):[];
 centres=ps.map(m=>Aim.centre(Rules.cellsOf(game.piece,m)));targets=Aim.spread(centres);dirty=true;show()}
// A game left part way through is played again from its moves. Null if they no longer fit, as when the dealing has changed since.
function replay(s,settings){
 if(settings.luck&&!s.pieces)return null;
 const g=Rules.start(s.seed,settings,settings.luck?Trail.types(s.pieces):undefined);if(settings.luck)g.model=s.model||Luck.VERSION;
 for(const[turn,row,col]of s.moves){if(g.over||!Rules.placements(g.board,g.piece).some(m=>m.turn===turn&&m.row===row&&m.col===col))return null;Rules.place(g,{turn,row,col})}
 return g.over||s.pieces&&!s.pieces.startsWith(Trail.pack(g).pieces.slice(0,g.placed))?null:g}
// A game left behind by opening this page: given up, like one ended with New game.
function leave(s,g,there){
 g.id=s.id;
 if(g.placed){const ts=s.times||Array(g.tricks).fill(s.spent),{mine,up,same}=settle(g,s.variant,{tricks:g.tricks,times:ts,ms:s.spent||0},s.practice,true),names=there.pieces===100;
   write({game:null});news=up?`${names?'Level up':'New best'} from the game you left${withLuck(there.luck)}: ${standing(mine,names)}`:same?`The game you left${withLuck(there.luck)} counted: ${standing(mine,names)}`:''}}
// One that can't be played on is still a game that was given up. What it had come to is worked out from the pieces it was saved with, or, for one
// saved before they were, from the times of its tricks.
function salvage(s,settings){
 const g={seed:s.seed,settings,moves:s.moves,placed:s.moves.length,tricks:(s.times||[]).length,pieces:s.pieces?Trail.types(s.pieces):[],board:[],topped:false,model:s.model};
 if(g.pieces.length>=g.placed){g.board=new Uint8Array(200);g.tricks=0;s.moves.forEach(([turn,row,col],n)=>{const r=Rules.after(g.board,g.pieces[n],{turn,row,col});g.board=r.board;g.tricks+=r.full.length===4})}
 return g}
function resume(s){
 if(!s)return false;const there=settingsOf(s.variant);const g=replay(s,there);
 if(!g){leave(s,salvage(s,there),there);return false}
 // An address that says nothing about luck carries on whatever game there is.
 if(!query.has('luck')&&variantOf({...there,luck:0})===variantOf({...settings,luck:0})&&!(query.has('seed')&&s.seed!==linked()))adopt(there.luck);
 if(s.variant!==variant||query.has('seed')&&s.seed!==linked()){leave(s,g,there);return false}
 carryOn(s,g);return true}
// The clock waits for the player to do something.
// With luck it goes on with the pieces it was saved with. If the model has changed since, both are kept with it.
function carryOn(s,g){begin(s.seed,s.practice,s.id);const{script,model,id}=game;game=g;g.script=script;g.id=id;if(model&&!g.model.includes(model))g.model+='+'+model;spent=s.spent;times=s.times||Array(game.tricks).fill(spent);ready();
 // Played in another tab since.
 if(practice&&!s.practice&&stored()===JSON.stringify(s)){recount(s.variant,g.pieces.slice(0,g.placed));write({game:{...s,practice}});seen=stored();dirty=true}}
const unlink=url=>{for(const k of['seed','model','luck'])url.searchParams.delete(k)};
const linked=()=>{const n=parseInt(query.get('seed'),10);return Number.isFinite(n)?n>>>0:newSeed()};
// ---------------------------------------------------------------- luck
// The game in hand keeps the luck it began with: a change waits for the next one, unless nothing has been placed. What the player chose last is
// remembered here, for every new game. A link with luck, or a game gone on with, has its own for that game only.
let wanted=0;
function recall(){const luck=read().luck;if(!demo&&Luck.fits(settings)&&typeof luck==='number'&&Math.abs(luck)<=2&&Number.isInteger(luck*2))wanted=luck}
recall();if(!query.has('luck')&&!query.has('seed')&&wanted){settings.luck=wanted;variant=variantOf(settings)}
// The address has the luck only for as long as it has the pieces: without them it would set it again for the game after.
function adopt(luck){
 if(luck!==settings.luck){settings={...settings,luck};variant=variantOf(settings);const url=new URL(location);if(luck&&url.searchParams.has('seed'))url.searchParams.set('luck',luck);else url.searchParams.delete('luck');history.replaceState(null,'',url)}
 showLuck()}
function plain(){const url=new URL(location);if(!url.searchParams.has('luck')||url.searchParams.has('seed'))return;url.searchParams.delete('luck');history.replaceState(null,'',url)}
function showLuck(){$('luck').textContent=signed(wanted);$('less').disabled=wanted<=-2;$('more').disabled=wanted>=2;$('luckNote').textContent=wanted===settings.luck?'':'from the next game';
 $('settingsOpen').textContent='Settings'+(wanted!==settings.luck?` · Luck ${signed(settings.luck)}, then ${signed(wanted)}`:wanted?` · Luck ${signed(wanted)}`:'')}
function change(by){recall();wanted=Math.max(-2,Math.min(2,wanted+by));write({luck:wanted});if(wanted)load();if(!game.placed&&!game.over&&!overtaken()){const seed=game.seed;adopt(wanted);again(seed,true)}showLuck()}
$('less').onclick=()=>change(-.5);$('more').onclick=()=>change(.5);$('settingsOpen').hidden=!Luck.fits(settings)||!!demo;
// The odds after a placement are worked out by a worker while it is being aimed at. If they aren't there when it is made, the placement is
// held until they are, and the page goes on drawing. No piece is ever dealt at other odds than these: if the network can't be had, the game
// waits, and says so, and the next try to place a piece tries again.
let worker=null,able=false,trouble=false,busy=false,next=null,waiting=null; // waiting: the placement waiting for its odds
const known=new Map(),keyOf=(s,luck)=>luck+'/'+s.left+'/'+s.tricks+'/'+s.board.map(v=>v?1:0).join('');
function load(){
 const checked=()=>{if((settings.luck||wanted)&&agrees()===undefined)compare()};if(worker&&able)checked();if(worker||demo)return;trouble=able=busy=false;dirty=true;const failed=()=>{if(worker!==mine)return;wonder=since0=null;without=true;tell(null);weigh=null;if(sorting)sorting(null);if(mine)mine.terminate();worker=waiting=null;able=busy=false;trouble=dirty=true};let mine=null;
 try{mine=worker=new Worker('luck-worker.js?v='+Luck.FILES)}catch{failed();return}
 mine.onerror=failed;mine.onmessage=({data})=>{if(worker!==mine)return;if(data.failed){failed();return}if(data.ready){able=dirty=true;checked();return}
  if(data.marks){if(sorting)sorting(data);if(!data.more){busy=false;ask()}return}busy=false;if(data.chances){if(data.key===wondered){tell(data.chances);advise(data.bet)}ask();return}known.set(data.key,data.odds);ask();if(waiting&&known.has(waiting.key))drop()}}
// A link to a game with luck is only that game where the odds are the same to the last digit. Each browser finds out once, for each model, apart
// from the play. Until it has, there are no such links here. Whoever plays without them loses nothing if it fails.
const agrees=()=>{const c=read().check;return isObject(c)&&c.model===Luck.VERSION&&c.browser===navigator.userAgent?!!c.same:undefined};
let comparing=null;
function compare(then=()=>{}){
 if(comparing)return;const done=({data})=>{comparing.terminate();comparing=null;if(!data.failed)write({check:{model:Luck.VERSION,browser:navigator.userAgent,same:data.same}});showLink();then(data.same)};
 try{comparing=new Worker('luck-worker.js?v='+Luck.FILES+'&check')}catch{then();return}comparing.onmessage=done;comparing.onerror=()=>done({data:{failed:true}})}
function showLink(){$('link').parentElement.hidden=demo==='myth'||!demo&&!!settings.luck&&!agrees()}
let weigh=null,sorting=null; // the left games to be weighed, and who is waiting for that
function ask(){if(!worker||busy||!next&&!wonder&&!weigh)return;busy=true;if(next){worker.postMessage(next);next=null}else if(weigh){worker.postMessage(weigh);weigh=null}else{worker.postMessage(wonder);wonder=null}} // the odds come first: a piece may be waiting for them
// What has to be worked out before this placement can be made, or null if the next piece doesn't hang on it.
function wish(k){
 if(k<0||game.over||!Rules.lucky(settings,game.dealt)||game.script&&game.dealt<game.script.length)return null;
 const r=Rules.after(game.board,game.piece,ps[k]);if(r.topped)return null;const state=Rules.stateOf(r.board,settings,game.dealt,game.tricks+(r.full.length===4));return{key:keyOf(state,settings.luck),state,luck:settings.luck}}
function foresee(k){const w=wish(k);if(!w||known.has(w.key)){next=null;return}next=w;ask()}
Rules.useLuck((state,luck)=>{if(state.left===state.pieces)return Luck.FIRST[luck];const odds=known.get(keyOf(state,luck));if(!odds)throw Error('a piece was wanted before its odds');known.clear();return odds});
// The forecast: what the game may come to, from the board, the piece in hand, the pieces left, the tricks so far and the player's games before
// this one: nothing the player can't see. Play never waits for it: the last one stays up until the next is there. There is none with luck,
// which it doesn't allow for, nor in practice, where the pieces are known already, nor for other deals than the usual one, which it knows nothing
// about. Its numbers have been found sound up to ten pieces from the end, so there it stops. If it can't be had there is just none.
const USUAL=variantOf(Rules.DEFAULTS),SOUND=10;
let foreseeing=!demo&&variantOf({...settings,luck:0})===USUAL&&(query.has('forecast')?query.get('forecast')!=='off':read().forecast!==false);
let wonder=null,wondered='',outlook=null,since0=null,settled=false,without=false; // since0: the game that the worker has the player's level for. settled: the page is up, and can be played. without: it couldn't be had in this game
document.body.classList.toggle('readout',query.get('odds')==='on');
// How good the player is, for the chances: all the page says about that, wherever the network is asked. The worker makes of it what the model wants.
const strength=()=>Forecast.games(others(),USUAL);
const others=()=>kept().filter(e=>game.over||e.id!==game.id); // the player's games, less an earlier state of the one in hand
const COLUMNS=Array.from({length:11},(_,n)=>{const e=document.createElement('span'),bar=document.createElement('i'),b=document.createElement('b');b.textContent=n;e.append(bar,b);$('chances').append(e);return e});
function foretell(){
 const on=foreseeing&&!barred&&!practice&&!settings.luck;$('forecast').hidden=!on;document.body.classList.toggle('foreseeing',on);
 if(!on||!settled||without||game.over||settings.pieces-game.placed<SOUND){if(wonder&&wonder.games)since0=null;wonder=null;wondered='';tell(null);advise(null);return}
 load();const state=Rules.stateOf(game.board,settings,game.placed,game.tricks),fresh=since0!==game.seed;if(fresh)tell(null);
 wondered=[game.seed,keyOf(state,0)].join();const goal=aimFor();wonder={key:wondered,state,piece:game.piece,...goal&&game.placed&&{goal},...(fresh||wonder&&wonder.games)&&{games:fresh?strength():wonder.games}};since0=game.seed;ask()}
// Once a new game is the better bet for matching the player's best, or for beating it in a game that has matched it, the New game button says so,
// quietly. In the last pieces, where the forecast stops, it stays as it was, unless what is left can't be enough.
let hinted=false;const aimFor=()=>{const mine=demo?null:best();return mine?Left.goal(game.tricks,mine.tricks,10):0};
function advise(bet){
 const on=foreseeing&&!barred&&!practice&&!settings.luck&&!game.over&&game.placed>0,goal=on?aimFor():0,out=goal>Forecast.most({board:game.board,left:settings.pieces-game.placed,tricks:game.tricks});
 hinted=!!goal&&(bet||out?Left.suggest(hinted,bet||{},out):hinted);$('restart').classList.toggle('better',hinted)}
function tell(chances){
 outlook=chances&&Forecast.honest(chances,{board:game.board,left:settings.pieces-game.placed,tricks:game.tricks});$('forecast').classList.toggle('off',!outlook);if(!outlook)return;
 const mine=best(),level=mine?mine.tricks:null,high=Math.max(...outlook),lines=Forecast.goals(outlook,level,game.tricks);
 COLUMNS.forEach((e,n)=>{e.firstChild.style.height=outlook[n]?`max(2px,${100*outlook[n]/high}%)`:'0';e.className=level===null?'':n===level?'level':n>level?'above':''});
 $('goals').replaceChildren(...lines.flatMap(([name,x])=>['dt','dd'].map((t,k)=>{const e=document.createElement(t);e.textContent=k?Forecast.percent(x):name;return e})));
 $('forecast').setAttribute('aria-label','Forecast. '+(lines.map(([name,x])=>`${name}: ${x===true?'done':Forecast.percent(x)}`).join('. ')||`Most likely: ${many(outlook.indexOf(high),'trick')}`))}
// ?odds=on: what the piece in hand was dealt at.
$('odds').hidden=query.get('odds')!=='on';document.querySelector('.top').hidden=!$('odds').hidden; // it takes the place of the page's header, to keep everything on a phone's screen
const ODDS=[0,1,2,3,4,5,6].map(p=>{const e=document.createElement('span'),c=document.createElement('canvas'),b=document.createElement('b');c.width=64;c.height=32;e.append(c,b);$('odds').append(e);return e});
function showOdds(){ODDS.forEach((e,p)=>{e.lastChild.textContent=game.odds&&!game.over?Math.round(100*game.odds[p])+'%':'–';e.className=p===game.piece&&!game.over?'on':''})}
// ---------------------------------------------------------------- choosing a placement
let aimI=19.5,aimJ=5,placeI=19.5,placeJ=5,held=false,finger=null,drag=null,mouse=false,moved=false,dragged=!!read().dragged;
let x0=0,y0=0,x=0,y=0,px=0,py=0,i0=0,j0=0,downAt=0;
const SLOW=400; // how long a placement is held before the page says why
const TAP=160; // a touch shorter than this is a tap, however far it moved
const canvas=$('board'),hovered=()=>waiting?waiting.k:Aim.closest(ps,lock<0?targets:centres,lock,placeI,placeJ);
function aim(i,j){aimI=i;aimJ=j;dirty=true;if(!held){placeI=i;placeJ=j}}
function at(e){const r=canvas.getBoundingClientRect();return[(e.clientX-r.left)/r.width*10,(e.clientY-r.top)/r.height*ROWS]}
function follow(){
 const dy=y-py,dx=x-px,step=Math.hypot(dx,dy),go=drag.advance(step,Math.hypot(x-x0,y-y0),performance.now());px=x;py=y;if(!step)return;
 aim(Math.min(19.99,Math.max(1,aimI+dy*go/step)),Math.min(9.99,Math.max(0,aimJ+dx*go/step)))}
canvas.addEventListener('pointermove',e=>{
 if(e.pointerType==='touch'){if(e.pointerId===finger){[x,y]=at(e);moved=true}return}
 run();const[c,r]=at(e);aim(r+TOP,c)});
canvas.addEventListener('pointerdown',e=>{
 if(game.over||performance.now()-answeredAt<DOUBLE)return;run();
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
// One turn for each notch of a mouse wheel, and one for each flick on a trackpad, which sends many small steps of changing size as it runs down.
// Steps that come close together are one flick, unless they are all of the one large size, or in lines, as a wheel's are.
let wheelAt=-1e9,notch=0;
canvas.addEventListener('wheel',e=>{
 e.preventDefault();const step=Math.abs(e.deltaY),now=e.timeStamp;if(!step)return;
 const fresh=now-wheelAt>150;wheelAt=now;if(fresh)notch=step;
 if(fresh||e.deltaMode||step===notch&&step>=50)rotate();else notch=0},{passive:false});
document.addEventListener('keydown',e=>{if(e.key==='Shift'&&!e.repeat)rotate()});
$('rotate').onclick=()=>rotate();
function rotate(){if(waiting)return;run();const k=hovered();if(k<0)return;lock=(ps[k].turn+1)%Rules.GRIDS[game.piece].length;dirty=true}
// ---------------------------------------------------------------- playing
function drop(){
 if(catchUp(true))return;const k=hovered();if(k<0||game.over)return;
 const w=wish(k);if(w&&!known.has(w.key)){if(waiting)return;rest();waiting={k,key:w.key,at:performance.now()};load();next=w;ask();setTimeout(()=>{dirty=true},SLOW+20);return}waiting=null;
 if(!demo&&!game.placed&&!practice&&playedBefore(game.seed,variant,game.id).length){begin(query.has('seed')?game.seed:newSeed());return} // another tab has played these pieces since they were dealt here
 news='';if(!demo)count(variant,practice,[game.piece]);const r=Rules.place(game,ps[k]);
 if(r.full.length===4)times.push(elapsed());
 if(r.full.length)flash={rows:r.full,trick:r.full.length===4,at:performance.now()};
 if(game.over)rest();else run();
 save();ready();if(game.over)finish()}
// Which of two games is the better: more tricks, then the earlier last trick, then the earlier one before it, and so on. (Bests kept before times were have only the game's.)
const timesOf=g=>g.times||(g.tricks?[g.ms]:[]);
function better(a,b){if(!b||a.tricks!==b.tricks)return!b||a.tricks>b.tricks;const x=timesOf(a),y=timesOf(b);for(let n=1;n<=Math.min(x.length,y.length);n++)if(x.at(-n)!==y.at(-n))return x.at(-n)<y.at(-n);return false}
const clock=ms=>{const s=Math.round(ms/1000);return Math.floor(s/60)+':'+String(s%60).padStart(2,'0')},fine=ms=>{const t=Math.floor(ms/100);return Math.floor(t/600)+':'+String(Math.floor(t/10)%60).padStart(2,'0')+'.'+t%10},many=(n,one)=>`${String(n).replace(/\B(?=(\d{3})+$)/g,',')} ${one}${n===1?'':'s'}`;
// A best is the most tricks, how many times that has been reached (one kept before that was counted is one), and the quickest of those games.
const best=()=>(read().best||{})[variant],title=(n,names=named)=>names?LEVELS[n]:many(n,'trick'),standing=(b,names=named)=>title(b.tricks,names)+(names&&b.count>1?` ×${b.count}`:'');
// Counts a game towards the player's level, finished or given up, and keeps it. Pieces that have been played here before are practice, whatever
// the game was begun as, so none can count twice. One given up with nothing made counts for nothing.
function settle(g,v,now,given,quit){
 const practice=given||playedBefore(g.seed,v,g.id).length>0;
 // If it was left before, what it had come to then has been counted.
 const was=g.id&&kept().find(e=>e.id===g.id),old=(read().best||{})[v];if(was&&quit&&was.placed===g.placed)return{old,mine:old,practice};
 const counts=!practice&&(now.tricks>0||!quit)&&!(was&&!was.practice&&was.tricks===now.tricks&&(was.tricks||!was.abandoned)),up=counts&&(!old||now.tricks>old.tricks),same=counts&&!up&&now.tricks===old.tricks;
 const mine=up?{...now,count:1}:same?{...better(now,old)?now:old,count:(old.count||1)+1}:old;
 if(practice&&!given)recount(v,g.pieces.slice(0,g.placed));
 keep(g,v,now.ms,practice,quit,now.times||[]);if(up||same)write({best:{...read().best,[v]:mine}});
 return{old,mine,up,same,practice}}
const result=()=>({tricks:game.tricks,times,ms:spent});
function finish(done=demo?{}:settle(game,variant,result(),practice)){
 const now=result(),{old,mine,up,same}=done,higher=!!up&&now.tricks>0;
 $('up').hidden=!higher;$('up').textContent=named?'Level up':'New best';$('end').classList.toggle('higher',higher);$('end').classList.toggle('perfect',game.myth&&!!done.practice);
 $('result').textContent=title(game.tricks);
 $('pips').replaceChildren(...Array.from({length:Math.min(100,most(settings))},(_,i)=>{const e=document.createElement('i');e.className=i<game.tricks?'on':'';return e}));
 const what=(named?'level':'best')+withLuck(settings.luck),tricks=many(game.tricks,'trick');
 $('level').textContent=demo?tricks:done.practice?`${game.myth?'Still a perfect game, in practice':'Practice'}${mine?`. Your ${what}: ${standing(mine)}`:''}`:higher?old?`${named?tricks+withLuck(settings.luck)+'. ':''}You were at ${standing(old)}.`:named?tricks+withLuck(settings.luck):'':same?`Matched your ${what}: ${standing(mine)}`:`Your ${what}: ${standing(mine)}`;
 const last=b=>timesOf(b).at(-1),took=game.topped?`Topped out on piece ${game.placed}, after ${clock(spent)}`:`All ${settings.pieces} pieces in ${clock(spent)}`;
 $('detail').textContent=demo?'This ending was set up for you.':`${named&&!higher?tricks+'. ':''}${took}${game.tricks?`, last trick at ${fine(last(now))}`:''}.${same&&game.tricks?better(now,old)?' Your quickest yet.':` Your quickest: ${fine(last(mine))}.`:''}`;
 const url=new URL(location);for(const k of['demo','forecast'])url.searchParams.delete(k);url.searchParams.set('seed',game.seed);
 if(demo){url.searchParams.delete('seed');url.searchParams.set('finish',settings.finish);$('link').textContent='Play a whole game'}else $('link').textContent=settings.luck?'Copy a link to this deal':'Copy a link to these pieces'; // with luck the pieces also depend on the moves
 if(settings.luck){url.searchParams.set('luck',settings.luck);url.searchParams.set('model',Luck.VERSION)}$('link').href=url;showLink();$('lifetime').hidden=!!demo;$('lifetime').textContent=many(life.all,'piece')+' so far';$('same').hidden=!!demo;showLeft();
 // The tap that ended the game may have another right behind it.
 $('end').hidden=false;$('end').classList.add('wait');setTimeout(()=>$('end').classList.remove('wait'),700);
 if(game.myth&&named&&!done.practice)myth()}
// Leaves the game in hand, to be gone on with some other time. What it has come to counts, for as long as it is left. Says what that did.
function giveUp(){
 rest();if(!game.placed||game.over||demo)return'';const done=settle(game,variant,result(),practice,true);
 return done.up?`${named?'Level up':'New best'}: ${title(game.tricks)}`:done.same?`Matched ${title(game.tricks)}`:''}
function again(seed,link,known){if(demo==='myth'){location.search='';return}if(demo){begin(seed);return}if(!known)adopt(wanted);const url=new URL(location);if(!link)unlink(url);query.delete('seed');history.replaceState(null,'',url);news='';begin(seed,known);save()}
$('again').onclick=()=>{if(catchUp(true))return;adopt(wanted);again(newSeed())};
$('same').onclick=()=>catchUp(true)||again(game.seed,true,true);
// Copies it where the browser allows, and otherwise shows it to be copied by hand.
$('link').onclick=async e=>{if(demo)return;e.preventDefault();const url=$('link').href;try{await navigator.clipboard.writeText(url);$('link').textContent='Link copied'}catch{$('link').textContent=url}};
// New game goes at once, as the game is kept and can be gone on with. The first time ever, it says so first.
// The second press of a double click must not answer that, or do anything to a new game: pressedAt is for the button, answeredAt for
// the board, which is under the answers.
const DOUBLE=500;let pressedAt=-1e9,answeredAt=-1e9,told=false,backTo=null; // backTo: the game just left, offered until the next is under way
const offering=()=>backTo&&!game.over&&game.placed<2;
function fresh(){const id=game.id,came=giveUp();again(newSeed());news=came;backTo=!demo&&leftGames().some(e=>e.id===id&&!e.stale)?id:null;dirty=true}
function warn(open){$('ask').hidden=!open;if(!open){run();return}rest();told=true;write({told});$('askText').textContent='This game is kept. You can come back to it.';$('askYes').focus({preventScroll:true})}
$('restart').onclick=()=>{
 const now=performance.now();if(now-pressedAt<DOUBLE)return;pressedAt=now;if(catchUp(true))return;
 if(!game.placed||game.over||practice||told||read().told||demo)fresh();else warn(true)};
$('askYes').onclick=()=>{answeredAt=pressedAt=performance.now();if(catchUp(true))return;fresh()};
$('askNo').onclick=()=>{answeredAt=performance.now();warn(false)};
document.addEventListener('visibilitychange',()=>{if(document.hidden){rest();save()}else if(!catchUp())run()});
addEventListener('pagehide',()=>save());
// ---------------------------------------------------------------- drawing
const sheet=Paper.onto(canvas),BADGES=Paper.INKS.map((_,k)=>Paper.badge(k));ODDS.forEach((e,p)=>e.firstChild.getContext('2d').drawImage(BADGES[p],0,0,64,32));
// Which piece each cell on the board is from, so that pieces are cut out whole. It follows the moves.
let cuts=null;
function pieces(){
 if(!cuts||cuts.game!==game||cuts.n>game.moves.length)cuts={game,n:0,of:new Paper.Pieces(new Uint8Array(200))};
 if(demo&&cuts.n<game.moves.length||demo&&!game.moves.length)cuts={game,n:game.moves.length,of:new Paper.Pieces(game.board)}; // the board was set up, so the moves don't account for it
 while(cuts.n<game.moves.length){const[turn,row,col]=game.moves[cuts.n];cuts.of.add(Rules.cellsOf(game.pieces[cuts.n++],{turn,row,col}))}
 cuts.of.guess(game.board);return cuts.of}
// Where a piece went before: a dashed line round the whole of it, inside its edge, where the one in hand has every cell outlined in its own
// colour. Each has its own colour and depth, so that ones that overlap can be told apart, and turns solid while the aim is on it. Where they
// fork, each has the most tricks a game that went this way has made.
const TRACES=['#30261b','#ab3a24','#006572','#8a5a08'];
function outline(cells,d){
 const has=(i,j)=>cells.some(([a,b])=>a===i&&b===j),next=new Map();
 // Each side with nothing beyond it, clockwise. Its ends go past a corner that turns in, stop short of one that turns out, and meet the next side.
 for(const[i,j]of cells)for(const[di,dj]of[[-1,0],[0,1],[1,0],[0,-1]]){if(has(i+di,j+dj))continue;
  const end=s=>{const a=i+dj*s,b=j-di*s,t=s*(CELL/2+(!has(a,b)?-d:has(a+di,b+dj)?d:0));return[(j+.5)*CELL+dj*(CELL/2-d)-di*t,(i-TOP+.5)*CELL+di*(CELL/2-d)+dj*t].join(' ')};
  next.set(end(-1),end(1))}
 const start=next.keys().next().value,path=[start];for(let at=next.get(start);at!==start;at=next.get(at))path.push(at);
 return'M'+path.join('L')+'Z'}
let traced='',foreseen=-1;
function trace(k){
 const now=ghosts.length?JSON.stringify([game.placed,game.piece,ghosts,ghosts.findIndex(m=>m.k===k)]):'';if(now===traced)return;traced=now;
 const make=(name,at,text)=>{const e=document.createElementNS('http://www.w3.org/2000/svg',name);for(const a in at)e.setAttribute(a,at[a]);if(text!==undefined)e.textContent=text;return e},lines=[],marks=[],all=ghosts.map(m=>Rules.cellsOf(game.piece,ps[m.k]));
 ghosts.forEach((m,n)=>{const colour=TRACES[n%4],d=outline(all[n],2+n%4*3);
  lines.push(make('path',{d,stroke:'#f9f0da','stroke-width':4,opacity:.8}),make('path',{d,stroke:colour,'stroke-width':2,...m.k!==k&&{'stroke-dasharray':'6 3.5'}}));
  if(ghosts.length<2)return;
  // In a cell no other one covers, if there is one.
  const seen=all[n].filter(([i])=>i>=TOP),free=seen.filter(([i,j])=>!all.some((o,q)=>q!==n&&o.some(([a,b])=>a===i&&b===j))),at=free[0]||seen[n%seen.length];if(!at)return;
  const x=(at[1]+.5)*CELL,y=(at[0]-TOP+.5)*CELL;marks.push(make('circle',{cx:x,cy:y,r:8,fill:colour}),make('text',{x,y:y+4.2},m.tricks))});
 $('ghosts').replaceChildren(...lines,...marks)}
function draw(now){
 sheet.begin(game.board,pieces());
 const k=hovered();let ending=false;
 if(k>=0){
  const cells=Rules.cellsOf(game.piece,ps[k]),r=Rules.after(game.board,game.piece,ps[k]);ending=r.topped;
  sheet.landing(game.piece,cells,ending);
  const place=(e,a,b,i,j)=>{e.setAttribute(a,j*10+'%');e.setAttribute(b,(i-TOP)/ROWS*100+'%')};
  place($('aimLine'),'x1','y1',aimI,aimJ);place($('aimLine'),'x2','y2',...centres[k]);place($('aimDot'),'cx','cy',aimI,aimJ)}
 trace(k);if(k!==foreseen){foreseen=k;foresee(k)}
 $('aim').classList.toggle('off',k<0);
 // Where lines were cleared, fading over the board as it is now: the next piece can be placed at once.
 if(flash){const age=(now-flash.at)/(flash.trick?900:350);if(age>=1)flash=null;else sheet.rows(flash.rows,flash.trick,(1-age)*(flash.trick?.9:.6))}
 const trick=!!(flash&&flash.trick),left=settings.pieces-game.placed,pill=trick?'Trick!':'';
 if($('pill').textContent!==pill)$('pill').textContent=pill;$('pill').classList.toggle('trick',trick);
 const mine=demo?null:best(),coming=settings.last&&!game.over&&left<=NEAR,offer=offering()&&!ending&&!trouble&&!(waiting&&now-waiting.at>SLOW),say=offer?news?news+' · Go back':'Back to that game':trouble&&settings.luck&&!game.over?'Luck couldn’t load. Place a piece to try again':waiting&&now-waiting.at>SLOW?'Getting luck ready…':ending?'Red zone · This move ends the game':game.hope&&named?'A myth is still possible':!coming&&news?news:!coming&&practice&&!game.over?'Practice'+(ghosts.length>1?' · numbers: tricks made that way':ghosts.length?' · dashed: where you played before':''):!coming?game.over||demo?'':[settings.luck&&game.placed?'Luck '+signed(settings.luck):'',mine?(named?'':'Best: ')+standing(mine):'',life.all?many(life.all,'piece'):''].filter(x=>x).join(' · '):left===1?'The last piece, and it’s long':`The last long piece is ${left-1} away`;
 if($('say').textContent!==say)$('say').textContent=say;const quiet=offer||!ending&&!waiting&&!trouble&&!(game.hope&&named)&&!coming;$('say').className='say'+(offer?' quiet back':ending?' warn':game.hope&&named?' hope':coming?' near':' quiet');$('say').disabled=!quiet||!!demo||barred;$('sayBox').setAttribute('aria-live',quiet&&!news?'off':'polite');
 $('rotate').setAttribute('aria-pressed',lock>=0);$('hint').hidden=dragged||game.over||game.moves.length>0}
function show(){
 document.body.classList.toggle('empty',$('wrap').classList.toggle('opening',!game.placed&&!game.over));
 addUp();
 showOdds();foretell();
 const left=settings.pieces-game.placed,b=$('piece').getContext('2d');b.clearRect(0,0,128,64);if(!game.over)b.drawImage(BADGES[game.piece],0,0);
 $('tricks').textContent=game.tricks;$('most').textContent='/'+most(settings);$('left').textContent=left;$('longs').textContent=game.longs;
 $('gone').style.width=100*game.placed/settings.pieces+'%';$('track').className='track'+(settings.last?'':' none')+(settings.last&&left<=NEAR&&!game.over?' near':'');
 $('wrap').classList.toggle('final',settings.last&&left===1&&!game.over)}
function frame(now){
 if(moved){moved=false;if(finger!==null)follow()}
 else if(finger!==null&&performance.now()-drag.last>48)drag.advance(0,0,performance.now()); // the speed decays while a finger rests
 if(held&&performance.now()-downAt>=TAP){held=false;aim(aimI,aimJ)}
 if(dirty||flash){dirty=false;draw(now)}
 requestAnimationFrame(frame)}
// ---------------------------------------------------------------- every piece so far
const ROWS7=[0,1,2,3,4,5,6].map(p=>{const e=document.createElement('li'),c=document.createElement('canvas'),bar=document.createElement('i'),n=document.createElement('b'),share=document.createElement('span');c.width=128;c.height=64;c.getContext('2d').drawImage(BADGES[p],0,0);c.setAttribute('role','img');c.setAttribute('aria-label','The '+'IOJLSZT'[p]+' piece');e.append(c,bar,n,share);$('types').append(e);return e});
function stats(open){
 $('stats').hidden=!open;if(!open){run();return}
 rest();const mine=best(),most=Math.max(1,...life.types);
 $('statsLevel').textContent=mine?(named?'':'Best: ')+standing(mine)+withLuck(settings.luck):'';$('statsAll').textContent=many(life.all,'piece');$('statsNote').textContent=life.practice?`${many(life.practice,'piece').split(' ')[0]} in practice`:'';
 ROWS7.forEach((e,p)=>{const[,bar,n,share]=e.children,x=life.types[p];bar.style.setProperty('--w',100*x/most+'%');n.textContent=many(x,'').split(' ')[0];share.textContent=life.all?(100*x/life.all).toFixed(1)+'%':''});
 $('toFile').hidden=!life.all;$('toFile').textContent='Save my games to a file';$('statsClose').focus({preventScroll:true})}
$('lifetime').onclick=()=>stats(true);$('say').onclick=()=>{if(!offering())stats(true);else if(!catchUp()&&!goOn(backTo)){backTo=null;dirty=true}};$('statsClose').onclick=()=>stats(false);
$('toFile').onclick=()=>{
 const text=games();if(!text){$('toFile').textContent='No room to do that in this browser';return}
 const a=document.createElement('a'),url=URL.createObjectURL(new Blob([text],{type:'application/json'}));a.href=url;a.download='my-games.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),60000)};
document.addEventListener('keydown',e=>{if(e.key!=='Escape')return;if(!$('stats').hidden)stats(false);if(!$('ask').hidden)warn(false);if(!$('leftList').hidden)leftList(false);if(!$('settings').hidden)setup(false)});
// ---------------------------------------------------------------- settings
function setup(open){
 $('settings').hidden=!open;if(!open){answeredAt=performance.now();run();return}
 rest();showSwitch();showDev();$('settingsTitle').focus({preventScroll:true})}
function showSwitch(){$('forecastOn').setAttribute('aria-checked',foreseeing);$('forecastOn').textContent=foreseeing?'On':'Off'}
$('settingsOpen').onclick=()=>{if(!catchUp())setup(true)};$('settingsClose').onclick=()=>setup(false);
$('forecastOn').onclick=()=>{foreseeing=!foreseeing;write({forecast:foreseeing});if(query.has('forecast')){query.delete('forecast');const url=new URL(location);url.searchParams.delete('forecast');history.replaceState(null,'',url)}showSwitch();without=false;foretell()};
// Seven taps on the heading, or Enter seven times, show the dev section or put it away.
let taps=0,tappedAt=0;const TAPS=7,APART=800;
function tapped(){const now=performance.now();taps=now-tappedAt<APART?taps+1:1;tappedAt=now;if(taps<TAPS)return;taps=0;write({dev:!read().dev});showDev()}
$('settingsTitle').onclick=tapped;$('settingsTitle').onkeydown=e=>{if(e.key==='Enter'&&!e.repeat)tapped()};
// How the player has done at the usual deal: the best, how many times, and the pieces placed outside practice. The game in hand isn't in it
// until it's over or left, but for what it had come to if it was left before.
function record(){
 const all=read(),b=(all.best||{})[USUAL],t=(tally()||{})[USUAL],s=all.game,was=s&&kept().find(e=>e.id===s.id),hand=s&&s.variant===USUAL&&!s.practice?s.moves.length-(was&&!was.practice?was.placed:0):0;
 return{...b&&{best:b.tricks,times:b.count||1},pieces:Math.max(0,(t?t.play.reduce((x,y)=>x+y,0):0)-hand)+(all.first||0)}}
function showDev(){
 const on=!!read().dev,{best,times,pieces}=on?record():{};$('dev').hidden=!on;if(!on)return;
 $('devPlayer').textContent=(best===undefined?'No best yet':`Best ${best}, ${many(times,'time')}`)+' · '+many(pieces,'piece')}
// ---------------------------------------------------------------- games left part way
const leftGames=()=>Left.list(kept(),variant,Luck.VERSION,game.over?null:game.id);
function showLeft(){const n=demo?0:leftGames().length;for(const e of document.querySelectorAll('.toLeft')){e.hidden=!n;e.textContent=many(n,'unfinished game')}}
const mark=(id,what)=>{try{localStorage.setItem(LOG,JSON.stringify(logged().map(e=>isObject(e)&&e.id===id?{...e,...what}:e)))}catch{}};
// Goes on with one, exactly from where it was, and leaves the one in hand. False if that can't be done any more.
function goOn(id){
 const e=leftGames().find(e=>e.id===id&&!e.stale);if(!e)return false;
 const there=settingsOf(e.variant),s={id,seed:e.seed,moves:Trail.unpack(e.moves).map(m=>[m.turn,m.row,m.col]),times:e.times&&e.times.length===e.tricks?e.times:undefined,spent:e.ms,practice:false,pieces:e.pieces,model:e.model},g=replay(s,there);
 if(!g||!Trail.pack(g).pieces.startsWith(e.pieces)){mark(id,{stale:true});return false}
 news=giveUp();const url=new URL(location);unlink(url);query.delete('seed');history.replaceState(null,'',url);adopt(there.luck);backTo=null;carryOn(s,g);save();return true}
const PICTURE=4,ago=at=>{const day=t=>{const d=new Date(t);return Math.round(Date.UTC(d.getFullYear(),d.getMonth(),d.getDate())/864e5)},n=day(Date.now())-day(at);return n<=0?new Date(at).toLocaleTimeString([],{hour:'numeric',minute:'2-digit'}):n===1?'Yesterday':n<7?n+' days ago':new Date(at).toLocaleDateString([],{day:'numeric',month:'short',...n>300&&{year:'numeric'}})};
function picture(e){
 const c=document.createElement('canvas'),h=c.getContext('2d');c.width=10*PICTURE*2;c.height=ROWS*PICTURE*2;h.scale(PICTURE*2,PICTURE*2);let board=new Uint8Array(200);const types=Trail.types(e.pieces);
 Trail.unpack(e.moves).forEach((m,n)=>{board=Rules.after(board,types[n],m).board});h.fillStyle='#f9f0da';h.fillRect(0,0,10,ROWS);
 board.forEach((v,k)=>{const i=Math.floor(k/10)-TOP;if(v&&i>=0){h.fillStyle=Paper.INKS[v-1];h.fillRect(k%10+.05,i+.05,.9,.9)}});return c}
function row(e,worth){
 const b=document.createElement('button'),text=document.createElement('span'),a=document.createElement('b'),when=document.createElement('small');b.className='left'+(worth?' worth':'');b.dataset.id=e.id;
 a.textContent=many(e.tricks,'trick');when.textContent=`${many(e.left,'piece')} left · ${ago(e.at)}`+withLuck(e.luck).replace(' at',' ·')+(e.stale?' · can’t be resumed'+(e.luck?': luck has changed':''):'');b.disabled=e.stale;text.append(a,when);b.append(picture(e),text);return b}
// The list is up at once, newest first. It can't be pressed until it is known which are worth going back to, and is put in order only once, so
// that nothing moves from under a finger. If that takes too long it goes by those that are known, and if it can't be had it stays as it is.
const PAGE=40,WEIGHED=200,PATIENCE=2000;let weighed=0;
function leftList(open){
 $('leftList').hidden=!open;sorting=weigh=null;if(!open){answeredAt=performance.now();run();return}
 rest();$('stats').hidden=true;const all=leftGames(),mine=(read().best||{})[USUAL],asked=all.filter(e=>!e.luck&&e.variant===USUAL).slice(0,WEIGHED);
 const lay=({worth,rest:others},ready)=>{
  const head=t=>()=>{const h=document.createElement('h3');h.textContent=t;return h},all=[...worth.length?[head('Worth going back to')]:[],...worth.map(e=>()=>row(e,true)),...worth.length&&others.length?[head('Others')]:[],...others.map(e=>()=>row(e))];
  const more=document.createElement('button'),next=()=>{more.before(...all.splice(0,PAGE).map(f=>f()));if(!all.length)more.remove()};more.className='more';more.textContent='Show more';more.onclick=next;$('leftRows').replaceChildren(more);next();
  $('leftRows').classList.toggle('waits',!ready)};
 $('leftTitle').textContent=many(all.length,'unfinished game');$('leftNote').textContent='';const weighs=!!mine&&asked.length>0;lay({worth:[],rest:all},!weighs);$('leftRows').scrollTop=0;$('leftClose').focus({preventScroll:true});if(!weighs)return;
 const marks={},key=++weighed,some=data=>{if(sorting!==some||data&&data.key!==key)return;if(data){Object.assign(marks,data.marks);if(data.more)return}sorting=weigh=null;lay(Left.order(all,marks),true);$('leftRows').scrollTop=0};sorting=some;setTimeout(()=>some(null),PATIENCE);
 weigh={key,games:strength(),left:asked.map(e=>({id:e.id,board:Array.from(e.board,Number),left:e.left,tricks:e.tricks,goal:Left.goal(e.tricks,mine.tricks,10)}))};load();ask()}
$('leftClose').onclick=()=>leftList(false);for(const e of document.querySelectorAll('.toLeft'))e.onclick=()=>{if(!catchUp())leftList(true)};
$('leftRows').onclick=e=>{const b=e.target.closest('.left');if(!b||b.disabled||$('leftRows').classList.contains('waits'))return;if(catchUp()){leftList(false);return}
 if(goOn(b.dataset.id)){leftList(false);scrollTo(0,0)}else{b.disabled=true;$('leftNote').textContent='That game can’t be resumed any more.'}};
// ---------------------------------------------------------------- a myth
let rain=0;
function myth(){
 $('mythText').textContent=`${settings.pieces} pieces, ${game.tricks} tricks, and nothing left on the board.`;$('myth').hidden=false;
 if(matchMedia('(prefers-reduced-motion:reduce)').matches)return;
 const c=$('rain'),h=c.getContext('2d'),w=c.width=innerWidth,t=c.height=innerHeight,some=(a,b)=>a+Math.random()*(b-a);
 const drops=Array.from({length:Math.min(90,Math.round(w*t/9000))},()=>({k:Math.floor(Math.random()*7),x:some(0,w),y:some(-t*1.2,-40),v:some(.09,.26),a:some(0,6.3),s:some(-.002,.002),z:some(.6,1.3)}));let last=performance.now();
 const fall=now=>{const dt=Math.min(50,Math.max(0,now-last));last=now;h.clearRect(0,0,w,t);for(const d of drops){d.y+=d.v*dt;d.a+=d.s*dt;if(d.y>t+50){d.y=-50;d.x=some(0,w)}h.setTransform(Math.cos(d.a)*d.z,Math.sin(d.a)*d.z,-Math.sin(d.a)*d.z,Math.cos(d.a)*d.z,d.x,d.y);h.drawImage(BADGES[d.k],-32,-16,64,32)}h.setTransform(1,0,0,1,0,0);rain=requestAnimationFrame(fall)};
 rain=requestAnimationFrame(fall)}
$('mythOn').onclick=()=>{cancelAnimationFrame(rain);$('myth').hidden=true};
// ----------------------------------------------------------------
if(!demo&&!read().carried)carry();
if(!demo&&!tally())countKept();
if(!demo&&read().first===undefined)first();
if(!demo)christen();if(!demo&&!read().timed)timed();
function enter(){if(demo)begin(newSeed());else if(leftBefore())return;else if(!resume(read().game))begin(linked());seen=stored()}
// Opened from a link to a game with luck that hasn't been played here: it has to be the same game here. Until that is known, and if it isn't,
// nothing is touched: the game in hand stays as it was, behind an empty board.
function close(shut){
 barred=shut;for(const id of['rotate','restart','less','more'])$(id).disabled=shut;if(!shut){showLuck();return}
 game=Rules.start(0,{...settings,luck:0});ready();ps=[];$('piece').getContext('2d').clearRect(0,0,64,32);$('longs').textContent=0}
// Opened from a link to a game that was left part way here. Practising its pieces shows what is coming, so then it can't be gone on with.
function leftBefore(){
 const s=read().game,seed=linked();if(!query.has('seed')||s&&s.seed===seed&&s.variant===variant)return false;
 const e=Left.list(kept(),variant,Luck.VERSION,s&&s.id).find(e=>e.seed===seed&&e.variant===variant&&!e.stale);if(!e)return false;
 close(true);$('knownText').textContent=`You left this game with ${many(e.left,'piece')} to go.`;$('known').hidden=false;
 const on=f=>()=>{answeredAt=performance.now();$('known').hidden=true;close(false);f()};
 $('knownBack').onclick=on(()=>{resume(read().game);seen=stored();const was=news;if(!goOn(e.id))enter();else if(was)news=was});
 $('knownOn').onclick=on(()=>{mark(e.id,{closed:true});enter()});return true}
function bar(text){$('barText').textContent=text;$('bar').hidden=false}
function gate(){
 const s=read().game,own=s&&s.seed===linked()&&s.variant===variant;if(demo||!settings.luck||!query.has('seed')||own||playedBefore(linked(),variant).length)return false;
 const old=query.has('model')&&query.get('model')!==Luck.VERSION,same=agrees();if(!old&&same)return false;
 const no='This link can’t be played on this device: its pieces would come out different here.';close(true);
 if(old)bar('This link is from another version of luck, and can’t be played any more.');else if(same===false)bar(no);
 else{bar('Checking that this link deals the same pieces here. This happens only once.');compare(same=>{if(!same){bar(same===false?no:'Luck couldn’t load, so this link can’t be opened just now.');return}
  close(false);$('bar').hidden=true;enter()})}
 return true}
$('barOn').onclick=()=>{const url=new URL(location);unlink(url);url.searchParams.delete('luck');location.replace(url)};
if(!gate())enter();
requestAnimationFrame(frame);
const whenUp=()=>setTimeout(()=>{settled=true;foretell()},200);if(document.readyState==='complete')whenUp();else addEventListener('load',whenUp);
