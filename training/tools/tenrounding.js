// How a small table would do: loss of choosing by rounded chances, share of boards that are ever a best landing, and each piece's best chance on all boards with 9 to come
const fs=require('fs'),S=require('./tensolve.js')(10);const B=fs.openSync(process.argv[2]);let at=0;const L=[];
for(let k=1;k<=10;k++){let b=Buffer.alloc(8);fs.readSync(B,b,0,8,at);const c=Number(b.readBigUInt64LE(0));at+=8;if(k<4){at+=24*c;continue;}const K=[],V=[];b=Buffer.alloc(24*c);fs.readSync(B,b,0,24*c,at);at+=24*c;const o=[];for(let i=0;i<c;i++){const p=b.readFloatLE(24*i+16);if(p>0)o.push([b.readUInt32LE(24*i)+b.readUInt32LE(24*i+4)*2**32,p]);}o.sort((x,y)=>x[0]-y[0]);L[k]={K:Float64Array.from(o,x=>x[0]),V:Float32Array.from(o,x=>x[1])};}
const find=(T,k)=>{let a=0,b=T.K.length-1;while(a<=b){const m=a+b>>1;if(T.K[m]<k)a=m+1;else if(T.K[m]>k)b=m-1;else return m;}return -1;};
const rows=['layer,sample,loss_byte_pct,loss_4bit_pct,ever_best_pct'];const out=new Uint32Array(400);
for(const n of [10,9,8,7,6]){const P=L[n],T=L[n-1];let lo=1,hi=0;for(const v of T.V){if(v<lo)lo=v;if(v>hi)hi=v;}lo=Math.log(lo);hi=Math.log(hi);const Q=v=>Math.round((Math.log(v)-lo)/(hi-lo)*255);
 const all=n>8,step=all?1:n===8?1:40,ever=new Uint8Array(T.K.length);let sum=0,l8=0,l4=0,count=0;const tops=n===9?new Float32Array(P.K.length*7):0;
 for(let i=0;i<P.K.length;i+=step){const k=P.K[i],a=k%2**20,b=Math.floor(k/2**20);count++;for(let q=0;q<7;q++){const m=S.land(a,b,q,out);let top=0,q8=-1,v8=0,q4=-1,v4=0;const I=[];for(let j=0;j<m;j+=2){const f=find(T,out[j]+out[j+1]*2**20);if(f<0)continue;const v=T.V[f],e=Q(v),g=(e+8)/17|0;I.push(f);if(v>top)top=v;if(e>q8){q8=e;v8=v;}if(g>q4){q4=g;v4=v;}}for(const f of I)if(T.V[f]===top)ever[f]=1;sum+=top;l8+=top-v8;l4+=top-v4;if(tops)tops[7*i+q]=top;}}
 let e=0;for(const x of ever)e+=x;const r=[n-1,count,(100*l8/sum).toFixed(3),(100*l4/sum).toFixed(2),step===1?(100*e/ever.length).toFixed(1):''];rows.push(r.join());console.log(r.join());
}
fs.writeFileSync(process.argv[3],rows.join('\n')+'\n');
