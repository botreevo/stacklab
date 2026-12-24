'use strict';
// How the player is shown at work. A dot moves over the board, the outline is the landing nearest to it, and the piece goes there.
// Boards are 200 cells from the top, 0 or 1 + the piece. A slot is four times the piece plus its turn. Points are row then column, in cells.
const GRIDS=[0x00F0,0x2222,0x00F0,0x2222,0x0660,0x0660,0x0660,0x0660,0x0E20,0x44C0,0x8E00,0x6440,0x0E80,0xC440,0x2E00,0x4460,0x06C0,0x4620,0x06C0,0x4620,0x0C60,0x2640,0x0C60,0x2640,0x0E40,0x4C40,0x4E00,0x4640];
const CELLS=GRIDS.map(g=>{const c=[];for(let k=0;k<16;k++)if(g>>(15-k)&1)c.push([k>>2,k&3]);return c});
const cellsOf=m=>CELLS[m.slot].map(([y,x])=>[m.row+y,m.col+x]);
const Aim=(()=>{
 const TURNS=[2,1,4,4,2,2,4],sameSpot=(a,b)=>cellsOf(a).join()===cellsOf(b).join();
 // Every resting place the piece can get to: it can fall a row, slide a column or turn in place, as often as it likes.
 function landings(b,piece){
  const base=piece*4,turns=TURNS[piece],fits=(t,r,c)=>CELLS[base+t].every(([y,x])=>{const i=r+y,j=c+x;return j>=0&&j<10&&i<20&&(i<0||!b[i*10+j])});
  const seen=new Set(),queue=[],out=[],visit=(t,r,c)=>{const k=t*1000+(r+4)*20+c+3;if(r>=-4&&!seen.has(k)&&fits(t,r,c)){seen.add(k);queue.push([t,r,c])}};
  for(let t=0;t<turns;t++)for(let c=-2;c<10;c++)visit(t,-4,c);
  for(let q=0;q<queue.length;q++){const[t,r,c]=queue[q];if(!fits(t,r+1,c))out.push({slot:base+t,row:r,col:c});visit(t,r+1,c);visit(t,r,c-1);visit(t,r,c+1);visit((t+1)%turns,r,c);visit((t+turns-1)%turns,r,c)}
  return out}
 const centre=m=>{const c=cellsOf(m);return[c.reduce((s,p)=>s+p[0]+.5,0)/4,c.reduce((s,p)=>s+p[1]+.5,0)/4]};
 // Centres pushed apart where two are nearer than a cell, so the turns of a piece about one point stop sharing it.
 function spread(centres){
  const p=centres.map(c=>c.slice()),n=p.length,clamp=(v,m)=>Math.min(m,Math.max(.5,v));
  for(let step=0;step<300;step++){
   const f=p.map((q,a)=>{let fi=.2*(centres[a][0]-q[0]),fj=.2*(centres[a][1]-q[1]);
    for(let k=0;k<n;k++){if(k===a)continue;const di=q[0]-p[k][0],dj=q[1]-p[k][1],d=Math.sqrt(di*di+dj*dj);if(d>=1)continue;if(d<1e-6){fi+=a<k?-1:1;continue}fi+=di/d*(1-d);fj+=dj/d*(1-d)}
    return[fi,fj]});
   for(let a=0;a<n;a++)p[a]=[clamp(p[a][0]+.2*f[a][0],19.5),clamp(p[a][1]+.2*f[a][1],9.5)]}
  return p}
 // The way to a landing from where the dot is.
 function plan(board,move,from){
  const all=landings(board,move.slot>>2);let k=all.findIndex(m=>sameSpot(m,move));if(k<0)k=all.push(move)-1;
  return{all,points:spread(all.map(centre)),k,from}}
 // Where the dot is, a share of the way through a piece's turn, and the landing outlined. It gets there with a little of the turn to spare, so the choice is seen.
 const ARRIVES=.85;
 function at(p,phase){
  const x=Math.min(1,phase/ARRIVES),e=x*x*(3-2*x),to=p.points[p.k],dot=[p.from[0]+(to[0]-p.from[0])*e,p.from[1]+(to[1]-p.from[1])*e];
  let k=p.k;if(x<1){let near=Infinity;p.points.forEach((q,i)=>{const d=(q[0]-dot[0])**2+(q[1]-dot[1])**2;if(d<near){near=d;k=i}})}
  return{dot,landing:p.all[k],centre:centre(p.all[k])}}
 return{plan,at,landings,centre}})();
if(typeof module!=='undefined')module.exports={Aim,CELLS,cellsOf};
