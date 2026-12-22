'use strict';
// Runs the player. Messages in: {load} once, then {begin: seed}, {restore: {color, random}} or {run: pieces, ms, strength} or {pick: piece} or {peek} alone. Any of them can ask to {peek}, and must say which network plays (net, its number) and at what price of dying.
// Every answer about a board comes with the adversary's ranks for the next piece, 1 the kindest.
let w,view,at,moves,room,config,networks,net=-1,price;
// peek asks where each piece would go next, too.
const snapshot=peek=>({next:peek?new Uint8Array(w.memory.buffer,w.foresee(),84).slice().buffer:null,color:new Uint8Array(w.memory.buffer,at+8,200).slice(),random:view.getBigUint64(at,true).toString(),ranks:Array.from(new Float64Array(w.memory.buffer,w.rankPieces(),7))});
const get=async(name,as)=>{const r=await fetch(name);if(!r.ok)throw new Error(name+' is missing');return r[as]()};
async function load(){
 config=await get('player.json','json');const[code,judge,...all]=await Promise.all(['player.wasm',config.judge,...config.networks.map(n=>n.network)].map(n=>get(n,'arrayBuffer')));networks=all;
 w=(await WebAssembly.instantiate(code)).instance.exports;
 if(judge.byteLength!==w.judgeSize()||all.some(n=>n.byteLength!==w.networkSize()))throw new Error('The network file has the wrong size');
 new Uint8Array(w.memory.buffer).set(new Uint8Array(judge),w.judgeNetwork());
 view=new DataView(w.memory.buffer);at=w.state();moves=w.played();room=w.room();return config}
function use(m){
 if(m.net!==net){const n=config.networks[net=m.net];new Uint8Array(w.memory.buffer).set(new Uint8Array(networks[net]),w.network());w.ready(n.searchAbove??config.searchAbove,config.searchTop,n.low,n.high,n.discount||.99,n.reborn||0);price=0}
 if(m.price!==price)w.setPrice(price=m.price)}
onmessage=async({data:m})=>{try{
 if(m.load)return postMessage({config:await load()});
 use(m);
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
