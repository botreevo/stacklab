'use strict';
importScripts('unpack.js');
// Runs the player. Messages in: {load} once, then {begin: seed}, {restore: {color, random}} or {run: pieces, ms, strength} or {pick: piece} or {peek} alone. Any of them can ask to {peek}, and must say which network plays (net, its number), at what price of dying, and how it thinks (twoAbove, allAbove).
// The first message for a network brings its files along: {files: {network, pruner}}.
// Every answer about a board comes with the adversary's ranks for the next piece, 1 the kindest.
// Each network has its own copy of the player. When the slider crosses to the other, that takes over the game in progress.
let w,view,at,moves,room,config,program,judge,players=[],net=-1,price;
// peek asks where each piece would go next, too.
const snapshot=peek=>({next:peek?new Uint8Array(w.memory.buffer,w.foresee(),84).slice().buffer:null,color:new Uint8Array(w.memory.buffer,at+8,200).slice(),random:view.getBigUint64(at,true).toString(),ranks:Array.from(new Float64Array(w.memory.buffer,w.rankPieces(),7))});
const get=async(name,as)=>{const r=await fetch(name);if(!r.ok)throw new Error(name+' is missing');return r[as]()};
async function load(){
 [config,program,judge]=await Promise.all([get('player.json','json'),get('player-two.wasm','arrayBuffer').then(b=>WebAssembly.compile(b)),get('judge.bin','arrayBuffer')]);return config}
async function build(k,files){
 const n=config.networks[k],p=(await WebAssembly.instantiate(program)).exports;
 for(const[file,to,size]of[[unpackWeights(files.network).buffer,p.network(),p.networkSize()],[unpackWeights(files.pruner).buffer,p.pruneNetwork(),p.pruneSize()],[judge,p.judgeNetwork(),p.judgeSize()]]){if(file.byteLength!==size)throw new Error('The network file has the wrong size');new Uint8Array(p.memory.buffer).set(new Uint8Array(file),to)}
 p.ready(n.low,n.high,n.discount,n.reborn);players[k]=p}
function use(m){
 if(m.net!==net){
  const game=w&&new Uint8Array(w.memory.buffer,at,208).slice();w=players[net=m.net];view=new DataView(w.memory.buffer);at=w.state();moves=w.played();room=w.room();if(game)new Uint8Array(w.memory.buffer).set(game,at);w.resume();price=0}
 if(m.price!==price){w.think(config.keep,m.twoAbove,config.next,config.odds,m.allAbove);w.setPrice(price=m.price)}}
onmessage=async({data:m})=>{try{
 if(m.load)return postMessage({config:await load()});
 if(m.files)await build(m.net,m.files);
 use(m);
 if('begin' in m){w.begin(m.begin);return postMessage(snapshot(m.peek))}
 if(m.restore){new Uint8Array(w.memory.buffer,at+8,200).set(m.restore.color);view.setBigUint64(at,BigInt(m.restore.random),true);w.resume();return postMessage(snapshot(m.peek))}
 if(!('pick' in m||'run' in m))return postMessage(snapshot(true));
 if('pick' in m)m.run=1;
 // Stops after m.run pieces, after m.ms milliseconds, or when the game ends.
 const end=performance.now()+(m.ms||1e9),parts=[];let n=0,over=false;
 while(n<m.run&&!over){const k='pick' in m?w.playPicked(m.pick):w.play(Math.min(m.run-n,m.ms?32:room),m.strength);parts.push(new Uint8Array(w.memory.buffer,moves,k*12).slice());n+=k;over=!!(view.getInt32(moves+(k-1)*12+4,true)&2);if(performance.now()>end)break}
 const all=new Uint8Array(n*12);let o=0;for(const p of parts){all.set(p,o);o+=p.length}
 postMessage({...snapshot(m.peek&&!over),n,over,moves:all.buffer},[all.buffer]);
}catch(e){postMessage({error:String(e.message||e)})}};
