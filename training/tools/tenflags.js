// How far each number can be trusted late in the game: node tools/tenflags.js OUT.csv NAME=WEIGHTS ... < lines from src/tenflags.c. chance: ten.chance; ahead: one piece ahead; rate: what ten.rate says
const fs=require('fs'),mk=require(__dirname+'/../app-luck/ten-luck.js');
const rows=fs.readFileSync(0,'utf8').trim().split('\n').map(x=>{try{return JSON.parse(x)}catch(e){}}).filter(x=>x);
const med=(a,q=.5)=>{a=a.slice().sort((x,y)=>x-y);return a.length?a[Math.min(a.length-1,Math.floor(q*a.length))]:NaN;};
const out=['network,number,pieces_to_come,positions,best_flagged_75,best_flagged_60,good_flagged_75,good_landings,bad_missed_75,bad_landings,kept_by_favourite,boards,typical_error,worst_tenth'];
for(const a of process.argv.slice(3)){const [name,file]=a.split('='),ten=mk(fs.readFileSync(file));
  const f={chance:(r,x,n)=>ten.chance({board:x.rows,left:n,tetrises:x.tetrises}),ahead:(r,x,n)=>ten.look({board:x.rows,left:n,tetrises:x.tetrises},0).chance,rate:(r,x,n)=>{r.m??=new Map(ten.rate(r,r.piece).landings.map(l=>[l.rows.join(),l.chance]));return r.m.get(x.rows.join())??0;}};
 for(const k in f){const by={};
  for(const r of rows){const n=r.left-1,B=n<8?'7':n<9?'8':n<10?'9':n<11?'10':n<12?'11':n<14?'12-13':n<17?'14-16':'17-19',o=by[B]??={p:0,b75:0,b60:0,g75:0,g:0,m75:0,bad:0,kept:0,e:[]};
   const l=r.landings.filter(x=>x.chance>0||1).map(x=>({t:x.chance,se:x.se,e:f[k](r,x,n)}));if(!l.length)continue;
   for(const x of l)if(x.t>0&&x.t>=6*x.se)o.e.push(Math.abs(Math.log(Math.max(x.e,1e-9)/x.t)));
   const best=l.reduce((x,y)=>y.t>x.t?y:x),top=l.reduce((x,y)=>y.e>x.e?y:x);if(best.t<.004||best.t<6*best.se)continue;
   o.p++;o.b75+=best.e<.75*top.e;o.b60+=best.e<.6*top.e;o.kept+=top.t/best.t;
   for(const x of l){if(x.t>=.9*best.t){o.g++;o.g75+=x.e<.75*top.e;}if(x.t<.5*best.t){o.bad++;o.m75+=x.e>=.75*top.e;}}}
  for(const B of['7','8','9','10','11','12-13','14-16','17-19']){const o=by[B];if(o)out.push([name,k,B,o.p,o.b75,o.b60,o.g75,o.g,o.m75,o.bad,(o.kept/o.p).toFixed(3),o.e.length,med(o.e).toFixed(2),med(o.e,.9).toFixed(2)].join());}}}
fs.writeFileSync(process.argv[2],out.join('\n')+'\n');console.log(out.join('\n'));
