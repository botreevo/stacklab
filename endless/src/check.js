// Plays the same games as ./native in WebAssembly, and prints the same lines. usage: node check.js PROGRAM.wasm NETWORK JUDGE PRICE ABOVE KEEP LOW HIGH DISCOUNT REBORN SEED PIECES STRENGTH
const fs=require('fs'),[,,program,file,judge,price,above,keep,low,high,discount,reborn,first,most,strength]=process.argv;
(async()=>{
 const w=(await WebAssembly.instantiate(fs.readFileSync(__dirname+'/../'+program))).instance.exports,net=fs.readFileSync(file);
 if(net.length!==w.networkSize())throw 'wrong size';
 new Uint8Array(w.memory.buffer).set(net,w.network());new Uint8Array(w.memory.buffer).set(fs.readFileSync(judge),w.judgeNetwork());w.ready(+above,+keep,+low,+high,+discount,+reborn);w.setPrice(+price);
 let seed=+first,searched=0,lines=0,quads=0,over=0;const view=new DataView(w.memory.buffer),check=w.state()+208,moves=w.played();w.begin(seed);
 for(let n=0;n<+most;){
  const k=w.play(Math.min(1000,most-n),+strength),c=view.getUint32(check,true);
  for(let i=0;i<k;i++){const m=moves+i*12;searched+=view.getInt32(m+4,true)&1;const l=view.getInt8(m+3);lines+=l;quads+=l===4}
  n+=k;if(view.getInt32(moves+(k-1)*12+4,true)&2){over++;console.log(`over ${seed} ${n}`);w.begin(++seed);view.setUint32(check,c,true)}
  if(n%100000<k)console.log(n,seed,view.getUint32(check,true).toString(16).padStart(8,'0'),searched,lines,quads,over)}
})();
