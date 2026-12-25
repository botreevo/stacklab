// Measures what player.json's settings do on the page's own player: the trick rate, and the share of moves thought through one piece deeper.
// usage: node rates.js PIECES SEED RATE...
const fs=require('fs'),unpack=require('../unpack.js'),dir=__dirname+'/../',[,,most,seed,...rates]=process.argv,config=JSON.parse(fs.readFileSync(dir+'player.json'));
const read=f=>{const b=fs.readFileSync(dir+f);return b.buffer.slice(b.byteOffset,b.byteOffset+b.length)};
(async()=>{
 for(const t of rates.map(Number)){
  const n=config.networks.find(n=>t<=n.rates[1]),w=(await WebAssembly.instantiate(fs.readFileSync(dir+'player-two.wasm'))).instance.exports,[price,two,all]=n.settings[t-n.rates[0]];
  for(const[b,at]of[[unpack(read(n.network)).buffer,w.network()],[unpack(read(n.pruner)).buffer,w.pruneNetwork()],[read(config.judge),w.judgeNetwork()]])new Uint8Array(w.memory.buffer).set(new Uint8Array(b),at);
  w.ready(n.low,n.high,n.discount,n.reborn);w.think(config.keep,two,config.next,config.odds,all);w.setPrice(price);
  const v=new DataView(w.memory.buffer),at=w.played();let s=+seed,over=0,lines=0,quads=0,deep=0;w.begin(s);const t0=performance.now();
  for(let done=0;done<+most;){const k=w.play(Math.min(1000,most-done),0);
   for(let i=0;i<k;i++){const p=at+i*12,k=v.getInt8(p+3);lines+=k;quads+=k===4;deep+=v.getInt32(p+4,true)&1}
   done+=k;if(v.getInt32(at+(k-1)*12+4,true)&2){over++;w.begin(++s)}}
  console.log(`${t}%: plays ${(400*quads/lines).toFixed(1)}%, ${((performance.now()-t0)*1000/most).toFixed(0)} us a move, deeper on ${(100*deep/most).toFixed(2)}% of moves, ${over} games over`)}
})();
