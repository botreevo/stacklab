// Plays the same games as ./native in WebAssembly, and prints the same lines. The arguments are native's.
const fs=require('fs'),[,,network,pruner,judge,price,low,high,discount,reborn,keep,twoAbove,next,odds,allAbove,first,most,strength]=process.argv;
(async()=>{
 const w=(await WebAssembly.instantiate(fs.readFileSync(__dirname+'/../player-two.wasm'))).instance.exports;
 for(const[file,at,size]of[[network,w.network(),w.networkSize()],[pruner,w.pruneNetwork(),w.pruneSize()],[judge,w.judgeNetwork(),w.judgeSize()]]){const b=fs.readFileSync(file);if(b.length!==size)throw 'wrong size';new Uint8Array(w.memory.buffer).set(b,at)}
 w.ready(+low,+high,+discount,+reborn);w.think(+keep,+twoAbove,+next,+odds,+allAbove);w.setPrice(+price);
 let seed=+first,deep=0,lines=0,quads=0,over=0;const view=new DataView(w.memory.buffer),check=w.state()+208,moves=w.played();w.begin(seed);
 for(let n=0;n<+most;){
  const k=w.play(Math.min(1000,most-n),+strength),c=view.getUint32(check,true);
  for(let i=0;i<k;i++){const m=moves+i*12;deep+=view.getInt32(m+4,true)&1;const l=view.getInt8(m+3);lines+=l;quads+=l===4}
  n+=k;if(view.getInt32(moves+(k-1)*12+4,true)&2){over++;console.log(`over ${seed} ${n}`);w.begin(++seed);view.setUint32(check,c,true)}
  if(n%100000<k)console.log(n,seed,view.getUint32(check,true).toString(16).padStart(8,'0'),deep,lines,quads,over)}
})();
