// node check.mjs WASM MOVES WANT.csv LATE EARLY FROM N: landings and times against the C build's
import fs from 'fs';const [,,wasm,moves,want,late,early,from,n,D]=process.argv;
const mod=new WebAssembly.Module(fs.readFileSync(wasm)),im={};for(const i of WebAssembly.Module.imports(mod))(im[i.module]??={})[i.name]=i.kind=='function'?()=>{throw Error(i.name)}:0;
const e=new WebAssembly.Instance(mod,im).exports,t=e.create();
const f=(p,s=0)=>{const b=fs.readFileSync(D+p).subarray(s);return new Float32Array(b.buffer.slice(b.byteOffset,b.byteOffset+b.length))};
let a=performance.now();f('ten-ending-4.bin').forEach((x,i)=>e.setNet(t,i,x));f('ten-ending-4-by-chance-1.net',12).forEach((x,i)=>e.setPrune(t,i,x));e.ready(t);console.log('setup',performance.now()-a);
export function use(e,t,k,s){const w=s.split(' ');e.setTop(t,k,+w[0],+w[1]||0,w[3]?+w[3]:-1,w[5]?+w[5]:-1);for(let d=0;d<(w.length-1)/2;d++){const p=w[2+2*d]?.split(',').map(Number);if(!p)break;e.setShape(t,k,d,0,p[0],0,0);for(let i=1;i<=d+1;i++)e.setShape(t,k,d,i,p[3*i-1],p[3*i-2],p[3*i])}}
use(e,t,0,late);use(e,t,1,early);
const b=fs.readFileSync(moves),q=new Uint16Array(b.buffer.slice(b.byteOffset,b.byteOffset+b.length)),w=fs.readFileSync(want,'utf8').trim().split('\n').map(l=>l.split(',').map(Number));
let bad=0,badb=0,T=0,B=0;const ms=[];for(let i=+from;i<+from+ +n;i++){for(let y=0;y<20;y++)e.setRow(t,y,q[24*i+y]);const s=performance.now(),j=e.move(t,q[24*i+21]>50?1:0,q[24*i+20],q[24*i+21],0),d=performance.now()-s;ms.push(d);T+=d;const l=e.looked(t);B+=l;
 if(j!==w[i][0]){if(bad++<5)console.log('move',i,'left',q[24*i+21],'got',j,'want',w[i][0],'boards',l,w[i][1])}if(l!==w[i][1])badb++}
ms.sort((x,y)=>x-y);console.log(n,'moves, other landings',bad,', other board counts',badb,', mean',(T/n).toFixed(3),'median',ms[n>>1].toFixed(2),'p99',ms[Math.floor(.99*n)].toFixed(1),'max',ms[n-1].toFixed(1),'us a board',(1e3*T/B).toFixed(2));
