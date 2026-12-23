// Measures what player.json's settings do on the page's own player: the Tetris rate, the share of moves that think, and pieces a second at NES level 29.
// usage: node rates.js PIECES SEED RATE...
const fs=require('fs'),dir=__dirname+'/../',[,,most,seed,...rates]=process.argv,config=JSON.parse(fs.readFileSync(dir+'player.json'));
// As in app.js: the row a landing's rotation centre stops at gives its fall and its wait.
const src=fs.readFileSync(dir+'app.js','utf8'),line=s=>src.split('\n').find(l=>l.includes(s)),frames=new Function(['GRIDS=','CELLS=','const lands=','CLEAR=','const frames='].map(line).filter((l,i,a)=>l&&a.indexOf(l)===i).join('\n')+'\nreturn frames')();
(async()=>{
 const w=(await WebAssembly.instantiate(fs.readFileSync(dir+'player.wasm'))).instance.exports;new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+config.judge),w.judgeNetwork());
 for(const t of rates.map(Number)){
  const n=config.networks.find(n=>t<=n.rates[1]);new Uint8Array(w.memory.buffer).set(fs.readFileSync(dir+n.network),w.network());w.ready(n.searchAbove??config.searchAbove,config.searchTop,n.low,n.high,n.discount||.99,n.reborn||0);w.setPrice(n.prices[t-n.rates[0]]);
  const v=new DataView(w.memory.buffer),at=w.played();let s=+seed,over=0,lines=0,quads=0,thought=0,time=0;w.begin(s);
  for(let done=0;done<+most;){const k=w.play(Math.min(1000,most-done),0);
   for(let i=0;i<k;i++){const p=at+i*12,m={slot:v.getInt8(p),row:v.getInt8(p+1),col:v.getInt8(p+2),lines:v.getInt8(p+3)};lines+=m.lines;quads+=m.lines===4;thought+=v.getInt32(p+4,true)&1;time+=frames(m)}
   done+=k;if(v.getInt32(at+(k-1)*12+4,true)&2){over++;w.begin(++s)}}
  console.log(`${t}%: plays ${(400*quads/lines).toFixed(1)}%, thinks on ${(100*thought/most).toFixed(1)}% of moves, ${(most/(time/60.0988)).toFixed(3)} pieces/s, ${over} games over`)}
})();
