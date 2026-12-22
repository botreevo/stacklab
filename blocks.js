'use strict';
// The app's moulded blocks and board colours (voltrevo/turbostack, web/draw.wac), as canvases to draw with. Pieces are in
// the order I O J L S Z T.
const Blocks=(()=>{
 const COLOURS=[0xf6e7bc,0xe87957,0xe5ad46,0xa2a2ed,0xe197b6,0xa8cf84,0x71c8ce],EMPTY=0x242d33,RED=0x492e32,ENDING=0xe5534b,MASKS=[0xf0,0x66,0x8e,0x2e,0x6c,0xc6,0x4e];
 const tint=(c,s)=>Math.trunc(s>0?c+(255-c)*s/64:c+c*s/160),css=rgb=>'#'+rgb.toString(16).padStart(6,'0');
 function face(kind,x,y,size){
  if(x===size-1||y===size-1||!x&&!y)return EMPTY;
  let s=0;
  if(y>=size-3||x===size-2)s=-45;else if(!x||!y)s=34;
  else if(size>=14){
   const u=Math.trunc(x*24/size),v=Math.trunc(y*24/size);s=9-v;
   if(kind===0&&v%4===0)s-=24;
   if(kind===1&&u%5<2&&v%5<2)s-=22;
   if(kind===2&&u%4===0)s-=26;
   if(kind===3&&(Math.trunc(u/3)+Math.trunc(v/3))%2===0)s-=18;
   if(kind===4&&(u+24-v)%6<2)s-=25;
   if(kind===5&&v%4<2&&(u+Math.trunc(v/4)*3)%6<3)s-=20;
   if(kind===6&&(u+v)%6<2)s-=24;
  }
  const c=COLOURS[kind];return tint(c>>16,s)<<16|tint(c>>8&255,s)<<8|tint(c&255,s)}
 function paint(w,h,colour){const c=document.createElement('canvas');c.width=w;c.height=h;const g=c.getContext('2d'),d=g.createImageData(w,h);
  for(let y=0;y<h;y++)for(let x=0;x<w;x++){const rgb=colour(x,y),o=(y*w+x)*4;if(rgb<0)continue;d.data[o]=rgb>>16;d.data[o+1]=rgb>>8&255;d.data[o+2]=rgb&255;d.data[o+3]=255}
  g.putImageData(d,0,0);return c}
 const mix=(a,b,k)=>[16,8,0].reduce((r,s)=>r|Math.trunc(((a>>s&255)*k+(b>>s&255)*(8-k))/8)<<s,0);
 const solid=size=>COLOURS.map((_,k)=>paint(size,size,(x,y)=>face(k,x,y,size)));
 const empty=(size,colour=EMPTY)=>paint(size,size,(x,y)=>x===size-1||y===size-1?colour+0x0a0a0a:colour);
 const ghost=size=>COLOURS.map(c=>paint(size,size,(x,y)=>mix(c,EMPTY,x<1||y<1||x===size-2||y===size-2?8:1)));
 // A piece on its own, in a centred silhouette two rows high.
 const badge=k=>{const left=k<2?0:8,top=k?0:8;return paint(64,32,(x,y)=>{x-=left;y-=top;return x<0||y<0||x>63||y>31||!(MASKS[k]&128>>((y>>4)*4+(x>>4)))?-1:face(k,x%16,y%16,16)})};
 return{solid,empty,ghost,badge,css,COLOURS,EMPTY,RED,ENDING}})();
