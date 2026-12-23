'use strict';
// For testing everything about luck but the network: worth is how low and flat a piece can land. Served in place of ../luck.js.
const Luck=(()=>{
 const odds=({board},luck)=>{const top=[];for(let j=0;j<10;j++){let i=0;while(i<20&&!board[i*10+j])i++;top.push(20-i)}
  const lean=top.reduce((a,h,j)=>a+(j?Math.abs(h-top[j-1]):0),0),w=[0,1,2,3,4,5,6].map(p=>Math.exp(luck*((lean*(p+1)*7+top[p])%5-2)/3)),sum=w.reduce((a,b)=>a+b);return w.map(x=>x/sum)};
 return{ready:true,odds}})();
if(typeof module!=='undefined')module.exports=Luck;
