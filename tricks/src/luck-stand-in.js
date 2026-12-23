'use strict';
// For testing everything about luck but the network: worth is how low and flat a piece can land. Served in place of ../luck.js.
const Luck=(()=>{
 const odds=({board},luck)=>{const top=[];for(let j=0;j<10;j++){let i=0;while(i<20&&!board[i*10+j])i++;top.push(20-i)}
  const lean=top.reduce((a,h,j)=>a+(j?Math.abs(h-top[j-1]):0),0),w=[0,1,2,3,4,5,6].map(p=>Math.exp(luck*((lean*(p+1)*7+top[p])%5-2)/3)),sum=w.reduce((a,b)=>a+b);return w.map(x=>x/sum)};
 const forecast=({left,tricks},luck,games)=>{const all=games.reduce((a,g)=>a+g.tricks,3),of=games.reduce((a,g)=>a+g.placed/10,6),mean=left/10*(all/of+.05*luck),p=[];for(let n=0,x=Math.exp(-mean);n<=10;x*=mean/++n)p.push(x);return[...Array(tricks).fill(0),...p].slice(0,11)};
 return{ready:true,odds,foresees:true,forecast}})();
if(typeof module!=='undefined')module.exports=Luck;
