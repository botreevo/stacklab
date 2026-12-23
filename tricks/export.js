'use strict';
// Every game played here as one file, for the player to keep. The same game is always written the same way, however often it is saved and
// whatever is played in between. Nothing about the page is in here: also loaded by src/rules-test.js.
const Export=(()=>{
 const whole=n=>Number.isSafeInteger(n)&&n>=0,round=n=>Number.isFinite(n)&&n>0?Math.round(n):0,LETTERS='IOJLSZT';
 // Those with everything a record needs. The rest are part of the balance.
 const complete=e=>/^[\w-]{8,64}$/.test(e.id)&&whole(e.at)&&whole(e.seed)&&e.placed>0&&e.moves.length===2*e.placed&&e.pieces.length>=e.placed&&e.variant.length<=200;
 // ended is 0 for a game that was left, as it can be gone on with. closed: but not any more, because its pieces have been played again.
 const record=(e,closed)=>({id:e.id,variant:e.variant,seed:e.seed,pieces:e.pieces,moves:e.moves,times:Array.isArray(e.times)?e.times.map(round):[],ms:round(e.ms),began:whole(e.began)?e.began:Math.max(0,e.at-round(e.ms)),ended:e.abandoned?0:e.at,practice:!!e.practice,rules:1,luck:e.model||'',closed:!!closed});
 // What was played before games were kept, or has been lost from them since: the totals and the bests, less the games there are. It is worked out
 // once and then kept, as later games would change it. hand: the game in hand, which will be a record of its own, so its pieces are left out,
 // but for those that are in what was kept of it when it was left.
 function balance(log,best,tally,hand,id){
  const out={},games=log.filter(complete),of=v=>out[v]=out[v]||{},was=hand&&games.find(e=>e.id===hand.id),count=e=>[...e.pieces.slice(e===hand&&was?was.placed:0,e.placed)];
  for(const[v,t]of Object.entries(tally)){
   const n={play:[...t.play],practice:[...t.practice]};for(const e of[...games,...hand?[hand]:[]])if(e.variant===v)for(const c of count(e))n[e.practice?'practice':'play'][LETTERS.indexOf(c)]--;
   // A game can have been found to be practice only as it ended, with its pieces counted already as the other kind.
   for(const[a,b]of[['play','practice'],['practice','play']])n[a].forEach((x,p)=>{if(x<0){n[b][p]=Math.max(0,n[b][p]+x);n[a][p]=0}});
   if([...n.play,...n.practice].some(x=>x))of(v).pieces=n}
  for(const[v,b]of Object.entries(best)){
   const made=games.filter(e=>e.variant===v&&!e.practice&&(e.tricks||!e.abandoned)&&e.tricks===b.tricks).length,extra=(b.count||1)-made;
   if(extra>0)of(v).best={tricks:b.tricks,count:extra,ms:round(b.ms),times:(b.times||[]).map(round)}}
  return{id:'balance-'+id,balance:out}}
 // What a game came to, under its own id, for when there is no more room for the game itself.
 const standIn=e=>({id:e.id,balance:{[e.variant]:{...!e.practice&&(e.tricks||!e.abandoned)&&{best:{tricks:e.tricks,count:1,ms:round(e.ms),times:Array.isArray(e.times)?e.times.map(round):[]}},
  pieces:Object.fromEntries(['play','practice'].map(k=>[k,Array.from(LETTERS,c=>!!e.practice===(k==='practice')?e.pieces.slice(0,e.placed).split(c).length-1:0)]))}}});
 // gone: the stand-ins. One isn't needed while the game itself is here.
 const file=(log,before,at,gone=[])=>{const games=log.filter(complete),here=new Set(games.map(e=>e.id)),of=e=>e.seed+' '+e.variant,times={};for(const e of log)if(e.placed)times[of(e)]=(times[of(e)]||0)+1;
  return{app:'stackery',v:2,at,records:[...Object.keys(before.balance).length?[before]:[],...gone.filter(b=>!here.has(b.id)),...games.map(e=>record(e,e.abandoned&&(e.closed||e.practice||times[of(e)]>1)))]}};
 return{complete,record,balance,standIn,file}})();
if(typeof module!=='undefined')module.exports=Export;
