'use strict';
// Runs the player. Messages in: {load} once, then {begin: seed}, {restore: {color, random}} or {run: pieces, ms, strength} or {pick: piece}.
// Every answer about a board comes with the adversary's ranks for the next piece, 1 the kindest.
let w,view,at,moves,room;
const snapshot=()=>({color:new Uint8Array(w.memory.buffer,at+8,200).slice(),random:view.getBigUint64(at,true).toString(),ranks:Array.from(new Float64Array(w.memory.buffer,w.rankPieces(),7))});
async function load(){
 const get=async(name,as)=>{const r=await fetch(name);if(!r.ok)throw new Error(name+' is missing');return r[as]()};
 const config=await get('player.json','json'),[code,net,judge]=await Promise.all([get('player.wasm','arrayBuffer'),get(config.network,'arrayBuffer'),get(config.judge,'arrayBuffer')]);
 w=(await WebAssembly.instantiate(code)).instance.exports;
 if(net.byteLength!==w.networkSize()||judge.byteLength!==w.judgeSize())throw new Error('The network file has the wrong size');
 new Uint8Array(w.memory.buffer).set(new Uint8Array(net),w.network());new Uint8Array(w.memory.buffer).set(new Uint8Array(judge),w.judgeNetwork());w.ready(config.priceOfDying,config.searchAbove,config.searchTop);
 view=new DataView(w.memory.buffer);at=w.state();moves=w.played();room=w.room();return config}
onmessage=async({data:m})=>{try{
 if(m.load)return postMessage({config:await load()});
 if('begin' in m){w.begin(m.begin);return postMessage(snapshot())}
 if(m.restore){new Uint8Array(w.memory.buffer,at+8,200).set(m.restore.color);view.setBigUint64(at,BigInt(m.restore.random),true);w.resume();return postMessage(snapshot())}
 if('pick' in m)m.run=1;
 // Stops after m.run pieces, after m.ms milliseconds, or when the game ends.
 const end=performance.now()+(m.ms||1e9),parts=[];let n=0,over=false;
 while(n<m.run&&!over){const k='pick' in m?w.playPicked(m.pick):w.play(Math.min(m.run-n,m.ms?64:room),m.strength);parts.push(new Uint8Array(w.memory.buffer,moves,k*12).slice());n+=k;over=!!(view.getInt32(moves+(k-1)*12+4,true)&2);if(performance.now()>end)break}
 const all=new Uint8Array(n*12);let o=0;for(const p of parts){all.set(p,o);o+=p.length}
 postMessage({...snapshot(),n,over,moves:all.buffer},[all.buffer]);
}catch(e){postMessage({error:String(e.message||e)})}};
