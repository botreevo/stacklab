// Compares two copies of a network, plain floats or packed, on the boards the first one meets (python3 pack.py, unpack.js): node packcheck.js NETWORK PRUNER NETWORK2 PRUNER2 JUDGE LOW HIGH DISCOUNT REBORN PRICE TWO_ABOVE ALL_ABOVE BOARDS SEED [STRENGTH]
// With a strength the pieces are unkind, which makes for more risky boards. Every fifth board, and every board where the first one thinks one piece deeper, both place all seven pieces.
const fs=require('fs'),unpack=require('../unpack.js'),[,,n1,p1,n2,p2,judge,low,high,discount,reborn,price,two,all,boards,seed,strength]=process.argv;
const read=f=>{const b=fs.readFileSync(f);return f.endsWith('.f32')?b:Buffer.from(unpack(b.buffer.slice(b.byteOffset,b.byteOffset+b.length)).buffer)};
(async()=>{
 const program=await WebAssembly.compile(fs.readFileSync(__dirname+'/../player-two.wasm')),make=async(n,p)=>{const w=(await WebAssembly.instantiate(program)).exports;for(const[b,at,size]of[[read(n),w.network(),w.networkSize()],[read(p),w.pruneNetwork(),w.pruneSize()],[fs.readFileSync(judge),w.judgeNetwork(),w.judgeSize()]]){if(b.length!==size)throw'wrong size';new Uint8Array(w.memory.buffer).set(b,at)}w.ready(+low,+high,+discount,+reborn);w.think(3,+two,3,.9,+all);w.setPrice(+price);return w};
 const a=await make(n1,p1),b=await make(n2,p2),count={calm:[0,0,0],risky:[0,0,0]};let s=+seed;a.begin(s);
 for(let n=0,met=0;met<+boards;n++){
  a.play(1,+strength||0);const view=new DataView(a.memory.buffer),m=a.played();if(view.getInt32(m+4,true)&2){a.begin(++s);continue}
  const risky=view.getInt32(m+4,true)&1;if(!risky&&n%5)continue;met++;
  new Uint8Array(b.memory.buffer).set(new Uint8Array(a.memory.buffer,a.state(),208),b.state());b.resume();
  const x=new DataView(a.memory.buffer.slice(a.foresee(),a.foresee()+84)),y=new DataView(b.memory.buffer.slice(b.foresee(),b.foresee()+84)),c=count[risky?'risky':'calm'];
  for(let i=0;i<84;i+=12){c[0]++;c[1]+=(x.getInt32(i)>>8)===(y.getInt32(i)>>8);c[2]+=Math.abs(x.getFloat32(i+8,true)-y.getFloat32(i+8,true))}}
 for(const k in count){const[n,same,off]=count[k];console.log(k,n,'moves,',(100*same/n).toFixed(2)+'% the same, risk off by',(off/n).toFixed(4))}
})();
