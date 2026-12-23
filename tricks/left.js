'use strict';
// Games that were left part way, and can be gone on with. Nothing about the page is in here: also loaded by src/rules-test.js.
const Left=(()=>{
 const MOST=5,luckOf=e=>JSON.parse(e.variant).luck||0,deal=v=>JSON.stringify({...JSON.parse(v),luck:undefined});
 // Those of this deal, with any luck, newest first. One whose pieces have been played or seen again is closed: the player knows what is coming.
 // stale: its luck is of another version, so that it would go on differently. It is shown, but can't be gone on with. hand: the id of the game in
 // hand, which is kept as it was when it was left until it is left again.
 function list(kept,variant,version,hand){
  const same=deal(variant),of=e=>e.seed+' '+e.variant,times=new Map();for(const e of kept)times.set(of(e),(times.get(of(e))||0)+1);
  return kept.filter(e=>e.abandoned&&!e.practice&&!e.closed&&e.id&&e.id!==hand&&e.placed>0&&e.left>0&&e.pieces.length>e.placed&&times.get(of(e))===1&&deal(e.variant)===same)
   .map(e=>({...e,luck:luckOf(e),stale:!!e.stale||!!luckOf(e)&&!`+${e.model}`.endsWith('+'+version)})).sort((a,b)=>b.at-a.at)}
 // What the player would go on for: to match their best, or to beat it where this game has matched it. At the top it stays there.
 const goal=(tricks,best,top)=>Math.min(top,tricks>=best?tricks+1:best);
 // Whether to suggest a new game instead, from what the network makes of this one, and whether it was suggested already: then it stays, unless
 // the chance has clearly come back, so that it doesn't come and go. out: the goal can't be reached any more, whatever comes.
 const suggest=(was,{chance,goOnFrom,restart},out)=>out||(was?restart||chance<1.5*goOnFrom:restart);
 // With what the network makes of them, by id: {chance, better}. Those with a better chance than a new game come first, the likeliest five of them.
 function order(rows,marks){
  const worth=rows.filter(e=>!e.stale&&marks[e.id]&&marks[e.id].better).sort((a,b)=>marks[b.id].chance-marks[a.id].chance).slice(0,MOST);
  return{worth,rest:rows.filter(e=>!worth.includes(e))}}
 return{list,goal,suggest,order,luckOf}})();
if(typeof module!=='undefined')module.exports=Left;
