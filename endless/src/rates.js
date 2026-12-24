// Measures what player.json's settings do on the page's own player: the trick rate, and the share of moves that think.
// usage: node rates.js PIECES SEED RATE...
const fs=require('fs'),dir=__dirname+'/../',[,,most,seed,...rates]=process.argv,config=JSON.parse(fs.readFileSync(dir+'player.json'));
(async()=>{
 for(const t of rates.map(Number)){
  const n=config.networks.find(n=>t<=n.rates[1]),w=(await WebAssembly.instantiate(fs.readFileSync(dir+n.program))).instance.exports;new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+config.judge),w.judgeNetwork());new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+n.network),w.network());w.ready(n.searchAbove??config.searchAbove,config.searchTop,n.low,n.high,n.discount||.99,n.reborn||0);w.setPrice(n.prices[t-n.rates[0]]);
  const v=new DataView(w.memory.buffer),at=w.played();let s=+seed,over=0,lines=0,quads=0,thought=0;w.begin(s);
  for(let done=0;done<+most;){const k=w.play(Math.min(1000,most-done),0);
   for(let i=0;i<k;i++){const p=at+i*12,k=v.getInt8(p+3);lines+=k;quads+=k===4;thought+=v.getInt32(p+4,true)&1}
   done+=k;if(v.getInt32(at+(k-1)*12+4,true)&2){over++;w.begin(++s)}}
  console.log(`${t}%: plays ${(400*quads/lines).toFixed(1)}%, thinks on ${(100*thought/most).toFixed(1)}% of moves, ${over} games over`)}
})();
