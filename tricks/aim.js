'use strict';
// How the app turns a pointer into a placement (voltrevo/turbostack: spreadOut in web/game.wac, web/aim.wac and web/drag.wac).
// Points are row then column, in cells.
const Aim=(()=>{
 const centre=cells=>[cells.reduce((s,c)=>s+c[0]+.5,0)/4,cells.reduce((s,c)=>s+c[1]+.5,0)/4];
 // Centres pushed apart where two are nearer than a cell, so the turns of a piece about one point stop sharing it.
 function spread(centres){
  const p=centres.map(c=>c.slice()),n=p.length,clamp=(v,m)=>Math.min(m,Math.max(.5,v));
  for(let step=0;step<300;step++){
   const f=p.map((q,a)=>{let fi=.2*(centres[a][0]-q[0]),fj=.2*(centres[a][1]-q[1]);
    for(let b=0;b<n;b++){if(b===a)continue;const di=q[0]-p[b][0],dj=q[1]-p[b][1],d=Math.sqrt(di*di+dj*dj);if(d>=1)continue;if(d<1e-6){fi+=a<b?-1:1;continue}fi+=di/d*(1-d);fj+=dj/d*(1-d)}
    return[fi,fj]});
   for(let a=0;a<n;a++)p[a]=[clamp(p[a][0]+.2*f[a][0],19.5),clamp(p[a][1]+.2*f[a][1],9.5)]}
  return p}
 // The placement whose point is nearest, among those of one turn if it is locked (-1: any).
 function closest(ps,points,turn,i,j){let best=-1,near=Infinity;ps.forEach((m,k)=>{if(turn>=0&&m.turn!==turn)return;const d=(points[k][0]-i)**2+(points[k][1]-j)**2;if(d<near){near=d;best=k}});return best}
 // A finger moves the aim: a dead zone and a gentle start, then half to double speed with how fast it goes.
 const fade=d=>d<1?.5*d*d:d-.5;
 function drag(now){let last=now,speed=0,travel=0;return{get last(){return last},
  // distance is the latest step, radius the distance from where the finger went down. Returns how far the aim goes.
  advance(distance,radius,at){
   let dt=at-last;if(dt<=0)dt=.1;last+=dt;
   speed+=(1-Math.exp(-dt/30))/(1-Math.exp((now-last)/30))*(distance*1000/dt-speed);
   const t=(speed-2)/16,gain=t<=0?.5:t>=1?2:.5+1.5*t*t*(3-2*t);
   if(!travel){if(radius<=.1)return 0;distance=radius-.1}
   const before=travel;travel+=distance;return gain*(fade(travel)-fade(before))}}}
 return{centre,spread,closest,drag}})();
if(typeof module!=='undefined')module.exports=Aim;
