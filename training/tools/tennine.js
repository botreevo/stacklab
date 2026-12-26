// node count9.js BOARDS.json OUT : exact chance of each board with 9 to come (-1 if over the limit), Tetrises to make, ms
const fs=require('fs'),ten=require(process.cwd()+'/app-luck/ten-luck.js')(fs.readFileSync('app-luck/ten-value.weights'));
const out=[];fs.readFileSync(process.argv[2],'utf8').trim().split('\n').forEach((l,i)=>{const a=JSON.parse(l);if(a.left!==9)return;const t=performance.now();const m=10-a.tetrises;
 let c=-1;if(m===1){c=ten.exact?ten.exact(a):-2}else{const r=ten.look(a,20000);c=r.exact?r.chance:-1}
 out.push([i,m,c,(performance.now()-t).toFixed(2)].join(' '));});fs.writeFileSync(process.argv[3],out.join('\n')+'\n');
