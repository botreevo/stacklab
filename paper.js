'use strict';
// Pieces cut from paper. Each kind has a colour and a paper of its own, in the order I O J L S Z T, and every piece is cut out whole.
// Boards are 200 cells from the top, 0 or 1 + the piece. Rows 4 to 19 are drawn, and the red line is under the first of them.
const Paper=(()=>{
 const TOP=4,ROWS=16,INKS=['#182732','#972719','#d69c1b','#846db0','#ecaac0','#5f9361','#006572'],EDGES=['#182732','#7a1f14','#a87608','#6a5494','#bd6a80','#467547','#00525d'],BOARD='#f9f0da',DOTS='#bfa878',ZONE='#f0cdb6',LINE='#ab3a24',INK='#30261b';
 const SHAPES=['....####','.##..##.','#...###.','..#.###.','.##.##..','##...##.','.#..###.'];
 // The outline of some cells, d inside their edge, with corners of radius r, as one path. Cells are row then column, and S is the size of one.
 function outline(cells,d,r,S){
  const has=(i,j)=>cells.some(([a,b])=>a===i&&b===j),next=new Map(),path=new Path2D();
  for(const[i,j]of cells)for(const[di,dj]of[[-1,0],[0,1],[1,0],[0,-1]]){if(has(i+di,j+dj))continue;
   const end=s=>{const a=i+dj*s,b=j-di*s,t=s*(S/2+(!has(a,b)?-d:has(a+di,b+dj)?d:0));return[((j+.5)*S+dj*(S/2-d)-di*t).toFixed(3),((i+.5)*S+di*(S/2-d)+dj*t).toFixed(3)].join(' ')};next.set(end(-1),end(1))}
  while(next.size){
   const loop=[];let at=next.keys().next().value;while(next.has(at)){loop.push(at.split(' ').map(Number));const to=next.get(at);next.delete(at);at=to}
   const c=loop.filter((q,n)=>{const a=loop.at(n-1),b=loop[(n+1)%loop.length];return Math.abs((q[0]-a[0])*(b[1]-q[1])-(q[1]-a[1])*(b[0]-q[0]))>.01}),l=c.at(-1);
   path.moveTo((l[0]+c[0][0])/2,(l[1]+c[0][1])/2);c.forEach((q,n)=>{const b=c[(n+1)%c.length];path.arcTo(q[0],q[1],b[0],b[1],r)});path.closePath()}
  return path}
 // One sheet of each paper, 6 cells square. It is slow to draw, so it is drawn once, when first needed, and scaled to every size. A phone's boards need no more than 64 dots a cell.
 const sheets=[],FINE=Math.min(screen.width,screen.height)<600?64:96;
 function sheet(t){
  if(sheets[t])return sheets[t];
  const S=FINE,n=6,c=document.createElement('canvas');c.width=c.height=Math.ceil(n*S);const h=c.getContext('2d');h.scale(S,S);h.lineCap='round';
  let a=77+t*991;const rnd=()=>{a=a+0x6D2B79F5|0;let q=Math.imul(a^a>>>15,1|a);q=q+Math.imul(q^q>>>7,61|q)^q;return((q^q>>>14)>>>0)/4294967296};
  const pale=[1.25,1,.9,.95,1.1,.85,1.15][t],dark=[1.6,1.5,.85,1,.8,1,1.6][t],W=v=>`rgba(255,246,222,${v*pale})`,D=v=>`rgba(34,20,8,${v*dark})`;
  const many=(k,f)=>{for(let i=0;i<k*n*n;i++)f(i)},line=(...p)=>{h.beginPath();h.moveTo(p[0],p[1]);for(let i=2;i<p.length;i+=2)h.lineTo(p[i],p[i+1]);h.stroke()};
  const hair=(len,width,style,bend,dir=rnd()*7)=>{const x=rnd()*n,y=rnd()*n,e=dir+(rnd()-.5)*bend*2,mx=x+Math.cos(dir)*len/2,my=y+Math.sin(dir)*len/2;h.strokeStyle=style;h.lineWidth=width;h.beginPath();h.moveTo(x,y);h.quadraticCurveTo(mx,my,mx+Math.cos(e)*len/2,my+Math.sin(e)*len/2);h.stroke()};
  const clouds=(k,w,d)=>many(k,()=>{const x=rnd()*n,y=rnd()*n,q=.35+rnd()*.5,g=h.createRadialGradient(x,y,0,x,y,q),light=rnd()<.55;g.addColorStop(0,light?W(w):D(d));g.addColorStop(1,light?W(0):D(0));h.fillStyle=g;h.fillRect(x-q,y-q,2*q,2*q)});
  many(45,()=>{const v=.1*(.4+rnd());h.fillStyle=rnd()<.5?W(v):D(v);h.fillRect(rnd()*n,rnd()*n,.035,.035)});if(t!==3)clouds(1.2,.07,.07);
  if(t===0){for(let y=.05;y<n;y+=.125){h.strokeStyle=W(.07+rnd()*.06);h.lineWidth=.035;line(0,y,n,y)}for(let x=.3;x<n;x+=1.1){h.strokeStyle=W(.1);h.lineWidth=.03;line(x,0,x,n)}} // laid
  if(t===1)many(7,()=>{h.fillStyle=rnd()<.65?W(.16+rnd()*.24):D(.2+rnd()*.15);h.beginPath();h.ellipse(rnd()*n,rnd()*n,.03+rnd()*.05,.02+rnd()*.025,rnd()*7,0,7);h.fill()}); // flecks
  if(t===2)many(15,()=>hair(.14+rnd()*.3,.028,rnd()<.7?D(.22):W(.26),.05,Math.PI/2+(rnd()-.5)*.5)); // straw
  if(t===3)clouds(2.6,.17,.15);
  if(t===4)for(let i=0;i<n*3.4;i++)for(const f of[1,-1]){let x=-.5,y=i/3.4*2-n/2+(rnd()-.5)*.3;h.strokeStyle=f>0?D(.2):D(.14);h.lineWidth=.026;h.beginPath();h.moveTo(x,y);while(x<n){x+=.22+rnd()*.3;y+=f*(.16+rnd()*.2)*(rnd()<.8?1:-.6);h.lineTo(x,y)}h.stroke()} // creases
  if(t===5)many(3.2,()=>hair(.7+rnd()*.9,.028,rnd()<.7?W(.27):D(.15),1)); // long fibres
  if(t===6)for(const turn of[0,1])for(let y=.05;y<n;y+=.1){let x=-rnd();while(x<n){const len=.15+rnd()*.7;h.strokeStyle=rnd()<.6?W(.03+rnd()*.085):D(.04+rnd()*.09);h.lineWidth=.045;turn?line(y,x,y,x+len):line(x,y,x+len,y);x+=len}} // linen
  return sheets[t]=c}
 // One piece, or what is left of one. from: which part of the sheet it is cut from, 0 to 15.
 function cut(h,t,cells,S,from=0){
  const d=outline(cells,S*.035,S*.12,S);
  h.save();h.shadowColor='#3a2a1066';h.shadowBlur=S*.13;h.shadowOffsetY=S*.06;h.fillStyle=INKS[t];h.fill(d);h.restore();
  h.save();h.clip(d);h.save();h.strokeStyle='#ffffff55';h.lineWidth=S*.07;h.translate(0,S*.03);h.stroke(d);h.restore();
  if(S>=11){const top=Math.min(...cells.map(q=>q[0])),left=Math.min(...cells.map(q=>q[1])),q=from/8;h.imageSmoothingQuality='high';h.drawImage(sheet(t),q*FINE,(2-q)*FINE,4*FINE,4*FINE,left*S,top*S,4*S,4*S)} // smaller than that the colour has to do
  h.restore()}
 // A piece on its own, in a silhouette four cells by two.
 function badge(t,S=32){const c=document.createElement('canvas');c.width=4*S;c.height=2*S;const cells=[...SHAPES[t]].flatMap((v,k)=>v==='#'?[[k>>2,k&3]]:[]),h=c.getContext('2d');h.translate(t===0?0:t===1?0:S/2,t===0?-S/2:0);cut(h,t,cells,S);return c}
 // Which piece each cell came from, so that pieces are cut out whole. Nothing in play depends on it.
 class Pieces{
  constructor(board){this.last=0;this.ids=new Int32Array(200);this.guess(board)}
  // Takes in a piece placed, and any rows it fills.
  add(cells){const ids=this.ids,rows=new Set();this.last++;for(const[i,j]of cells)if(i>=0){ids[i*10+j]=this.last;rows.add(i)}
   for(const i of[...rows].sort((a,b)=>a-b)){let j=0;while(j<10&&ids[i*10+j])j++;if(j===10){ids.copyWithin(10,0,i*10);ids.fill(0,0,10)}}}
  // Fills in the cells it can't account for, four of a kind at a time.
  guess(board){const ids=this.ids;
   for(let k=0;k<200;k++)if(!board[k])ids[k]=0;
   for(let k=0;k<200;k++){if(!board[k]||ids[k])continue;const g=[k];this.last++;ids[k]=this.last;for(let n=0;n<g.length&&g.length<4;n++)for(const[di,dj]of[[0,1],[1,0],[0,-1],[-1,0]]){const i=Math.floor(g[n]/10)+di,j=g[n]%10+dj,m=i*10+j;if(g.length<4&&i>=0&&i<20&&j>=0&&j<10&&!ids[m]&&board[m]===board[k]){ids[m]=this.last;g.push(m)}}}}
  // Every piece as {t, c, id}: its kind, its cells and which one it is. Cells that cleared rows have parted are apart.
  parts(board){const ids=this.ids,seen=new Set(),out=[];
   for(let k=TOP*10;k<200;k++){if(!board[k]||seen.has(k))continue;const g=[k];seen.add(k);for(let n=0;n<g.length;n++)for(const[di,dj]of[[0,1],[1,0],[0,-1],[-1,0]]){const i=Math.floor(g[n]/10)+di,j=g[n]%10+dj,m=i*10+j;if(i>=TOP&&i<20&&j>=0&&j<10&&!seen.has(m)&&board[m]===board[k]&&ids[m]===ids[k]){seen.add(m);g.push(m)}}
    out.push({t:board[k]-1,id:ids[k],c:g.map(m=>[Math.floor(m/10)-TOP,m%10])})}
   return out}}
 // A board on a canvas, as sharp as the screen allows up to two dots a pixel: a third can't be seen here, and costs time. What has been placed is only drawn again when it changes.
 function onto(canvas){
  const g=canvas.getContext('2d'),under=document.createElement('canvas'),u=under.getContext('2d');let S=0,was='',shown=[];
  // A piece is cut out once and kept as a picture while it is on the board, until a cleared row takes some of it.
  let kept=new Map();const show=list=>{for(const p of list){
    const top=Math.min(...p.c.map(q=>q[0])),left=Math.min(...p.c.map(q=>q[1])),cells=p.c.map(([i,j])=>[i-top,j-left]),key=p.t+' '+p.id+' '+cells.join(),edge=Math.ceil(S*.3);let c=kept.get(key);
    if(!c){c=document.createElement('canvas');c.width=(1+Math.max(...cells.map(q=>q[1])))*S+2*edge;c.height=(1+Math.max(...cells.map(q=>q[0])))*S+2*edge;const h=c.getContext('2d');h.translate(edge,edge);cut(h,p.t,cells,S,p.id*7%16);kept.set(key,c)}
    u.drawImage(c,left*S-edge,top*S-edge)}};
  return{
   get cell(){return S},
   // Starts a picture: the bare board and the pieces on it.
   begin(board,placed){
    const wide=canvas.getBoundingClientRect().width,s=Math.max(8,Math.round(wide*Math.min(2,devicePixelRatio||1)/10));if(s!==S&&wide){S=s;canvas.width=under.width=10*S;canvas.height=under.height=ROWS*S;was='';shown=[];kept.clear()}
    const now=board?board.join('')+placed.ids.join():'none';
    if(now!==was){was=now;const parts=board?placed.parts(board):[],names=parts.map(p=>p.t+' '+p.id+' '+p.c.join()),before=new Set(shown);shown=names;
     // A piece more, and the rest as they were: that piece is all there is to draw.
     const added=parts.filter((_,n)=>!before.has(names[n]));if(before.size&&added.length===1&&names.length===before.size+1)show(added);
     else{u.fillStyle=BOARD;u.fillRect(0,0,10*S,ROWS*S);u.fillStyle=ZONE;u.fillRect(0,0,10*S,S);u.fillStyle=DOTS;for(let i=2;i<ROWS;i++)for(let j=1;j<10;j++){u.beginPath();u.arc(j*S,i*S,S*.055,0,7);u.fill()}
      u.fillStyle=LINE;u.fillRect(0,S-S*.03,10*S,Math.max(2,S*.05));kept=new Map([...kept].filter(([k])=>parts.some(p=>k.startsWith(p.t+' '+p.id+' '))));show(parts)}}
    g.globalAlpha=1;g.drawImage(under,0,0)},
   // Where a piece would go: a dashed outline in its colour. ends: it would end the game.
   landing(t,cells,ends){const c=cells.map(([i,j])=>[i-TOP,j]),d=outline(c,S*.05,S*.12,S);g.save();g.fillStyle=ends?LINE:INKS[t];g.strokeStyle=ends?LINE:EDGES[t];g.globalAlpha=ends?.35:.2;g.fill(d);g.globalAlpha=1;g.setLineDash([S*.2,S*.13]);g.lineWidth=S*.075;g.stroke(d);g.restore()},
   // The dot the player moves, and the dashed line to the middle of the landing. Points are row then column, in cells.
   dot(at,centre){const[y,x]=[(at[0]-TOP)*S,at[1]*S],q=S/30;g.save();g.strokeStyle=INK+'99';g.lineWidth=1.5*q;g.setLineDash([3*q,3*q]);g.beginPath();g.moveTo(x,y);g.lineTo(centre[1]*S,(centre[0]-TOP)*S);g.stroke();g.setLineDash([]);g.beginPath();g.arc(x,y,5.5*q,0,7);g.fillStyle=INK;g.fill();g.lineWidth=2*q;g.strokeStyle=BOARD;g.stroke();g.restore()},
   // Rows that have just been cleared, or would be.
   rows(list,trick,alpha){g.save();g.globalAlpha=alpha;g.fillStyle=trick?'#e0a63a':'#fffaf0';for(const i of list)g.fillRect(0,(i-TOP)*S,10*S,S);g.restore()}}}
 return{TOP,ROWS,INKS,outline,cut,badge,Pieces,onto}})();
