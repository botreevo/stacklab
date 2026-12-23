// Goes over the sample tree.cpp prints with the page's own rules. usage: node tree-check.js sample.jsonl [part of parts]
// The landings of every piece, which types work, and the number of ways to a myth must all agree, and so must the odds of the deal the page has now.
const R=global.Rules=require('../rules.js'),assert=require('assert'),fs=require('fs'),[part,parts]=[+process.argv[3]||0,+process.argv[4]||1];
const all=fs.readFileSync(process.argv[2],'utf8').trim().split('\n').map(l=>JSON.parse(l)).filter((_,i)=>i%parts===part),ways=new Map();
const band=(b,need)=>{let s='';for(let k=200-40*need;k<200;k++)s+=b[k]?'X':'.';return s};
const board=t=>{const b=new Uint8Array(200);[...t].forEach((c,i)=>b[200-t.length+i]=+(c==='X'));return b};
// What tree.cpp counts, done the slow way: placements inside the rows to be cleared, clearing none or four.
function count(b,need,left){const k=band(b,need)+left;if(ways.has(k))return ways.get(k);let n=0;
 for(let p=0;p<(left===1?1:7);p++)n+=best(b,p,need,left);ways.set(k,n);return n}
function best(b,p,need,left){let most=0;for(const m of R.placements(b,p)){if(R.cellsOf(p,m).some(([i])=>i<20-4*need))continue;const r=R.after(b,p,m),w=need-(r.full.length===4);if(r.full.length%4)continue;
  most=Math.max(most,left===1?+(w===0):w?count(r.board,w,left-1):0)}return most}
let landings=0,counted=0,deals=0;const worst={};
for(const x of all){const b=board(x.board),n=x.need;
 for(let p=0;p<7;p++){const mine=R.placements(b,p).map(m=>R.cellsOf(p,m)).filter(c=>c.every(([i])=>i>=20-4*n)).map(c=>{const a=new Uint8Array(200);for(const[i,j]of c)a[i*10+j]=1;return band(a,n)}).sort();assert.deepEqual(x.landings[p].slice().sort(),mine);landings+=mine.length}
 if(x.left<=4){assert.equal(count(b,n,x.left),x.ways);for(let p=0;p<(x.left===1?1:7);p++)assert.equal(best(b,p,n,x.left)>0,!!(x.works>>p&1));counted++}
 if(!x.works||x.left<2)continue;
 // The page's deal, over every draw and many shuffles, against the odds the policy was checked with. Long pieces owed: as many as can be.
 if(process.argv[5]==='no-deal')continue;
 for(const[q,name]of[[2,''],[4,'finish=2&evens=on'],[9,'finish=2&longs=on'],[3,'finish=3&guarantees=off'],[8,'finish=off']]){const s=R.settings(name),seen=Array(7).fill(0),pruned=x.left===3&&s.finish===2&&!s.evens&&!(s.longs&&n>2),shuffles=pruned?84:1,draws=pruned?4:s.finish&&x.left<4?84:1000;if(s.finish&&x.left===3&&all.indexOf(x)%4)continue; // where types are taken out only the shuffle and which quarter the draw is in matter
  const g={board:b,settings:s,dealt:100-x.left,tricks:10-n,longs:10-n,ts:x.odd};
  for(let o=0;o<shuffles;o++){g.order=R.shuffled(o*7919+1);for(let k=0;k<draws;k++)seen[R.deal(g,s,()=>(k+.5)/draws)]++}
  seen.forEach((c,p)=>{const off=Math.abs(c/shuffles/draws-x.odds[q][p]);assert(off<(pruned?.16:.013),`${name}: ${x.board} ${p} ${off}`);worst[name]=Math.max(worst[name]||0,off)});deals++}}
console.log('part',part,'ok:',all.length,'boards,',landings,'landings,',counted,'boards counted again,',deals,'deals; largest gap in the odds',JSON.stringify(worst));
