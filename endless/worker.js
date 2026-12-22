'use strict';
// Runs the player. Messages in: {load} once and {choose: a player's number} before anything else, then {begin: seed}, {restore: {color, random}} or {run: pieces, ms, strength} or {pick: piece} or {peek} alone. Any of them can ask to {peek}.
// Every answer about a board comes with the adversary's ranks for the next piece, 1 the kindest.
let w,view,at,moves,room,config;const networks=[];
// peek asks where each piece would go next, too.
const snapshot=peek=>({next:peek?new Uint8Array(w.memory.buffer,w.foresee(),84).slice().buffer:null,color:new Uint8Array(w.memory.buffer,at+8,200).slice(),random:view.getBigUint64(at,true).toString(),ranks:Array.from(new Float64Array(w.memory.buffer,w.rankPieces(),7))});
const get=async(name,as)=>{const r=await fetch(name);if(!r.ok)throw new Error(name+' is missing');return r[as]()};
async function load(){
 config=await get('player.json','json');const[code,judge]=await Promise.all([get('player.wasm','arrayBuffer'),get(config.judge,'arrayBuffer')]);
 w=(await WebAssembly.instantiate(code)).instance.exports;
 if(judge.byteLength!==w.judgeSize())throw new Error('The network file has the wrong size');
 new Uint8Array(w.memory.buffer).set(new Uint8Array(judge),w.judgeNetwork());
 view=new DataView(w.memory.buffer);at=w.state();moves=w.played();room=w.room();return config}
// A network is fetched the first time it's chosen. If that fails, the one before stays in place.
async function choose(i){
 const p=config.players[i],net=networks[i]||await get(p.network,'arrayBuffer');if(net.byteLength!==w.networkSize())throw new Error('The network file has the wrong size');
 networks[i]=net;new Uint8Array(w.memory.buffer).set(new Uint8Array(net),w.network());w.ready(p.priceOfDying,p.searchAbove,p.searchTop,p.onlyTetrises)}
onmessage=async({data:m})=>{try{
 if(m.load)return postMessage({config:await load()});
 if('choose' in m){await choose(m.choose);return postMessage({})}
 if('begin' in m){w.begin(m.begin);return postMessage(snapshot(m.peek))}
 if(m.restore){new Uint8Array(w.memory.buffer,at+8,200).set(m.restore.color);view.setBigUint64(at,BigInt(m.restore.random),true);w.resume();return postMessage(snapshot(m.peek))}
 if(!('pick' in m||'run' in m))return postMessage(snapshot(true));
 if('pick' in m)m.run=1;
 // Stops after m.run pieces, after m.ms milliseconds, or when the game ends.
 const end=performance.now()+(m.ms||1e9),parts=[];let n=0,over=false;
 while(n<m.run&&!over){const k='pick' in m?w.playPicked(m.pick):w.play(Math.min(m.run-n,m.ms?64:room),m.strength);parts.push(new Uint8Array(w.memory.buffer,moves,k*12).slice());n+=k;over=!!(view.getInt32(moves+(k-1)*12+4,true)&2);if(performance.now()>end)break}
 const all=new Uint8Array(n*12);let o=0;for(const p of parts){all.set(p,o);o+=p.length}
 postMessage({...snapshot(m.peek&&!over),n,over,moves:all.buffer},[all.buffer]);
}catch(e){postMessage({error:String(e.message||e)})}};
