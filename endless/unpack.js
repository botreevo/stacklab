// Turns a packed file of weights (src/pack.py) back into the player's floats.
function unpackWeights(buffer){
 const v=new DataView(buffer),layers=v.getUint16(0,true),shape=(i,k)=>v.getUint16(2+i*8+k*2,true);
 let at=2+layers*8,o=0,size=0;for(let i=0;i<layers;i++)size+=shape(i,0)*shape(i,1);
 const out=new Float32Array(size);
 for(let i=0;i<layers;i++){
  const rows=shape(i,0),width=shape(i,1),plain=shape(i,2),small=shape(i,3)===8,scale=new Float32Array(buffer.slice(at,at+=width*4));
  for(let r=0;r<rows-plain;r++)for(let c=0;c<width;c++,at+=small?1:2)out[o++]=(small?v.getInt8(at):v.getInt16(at,true))*scale[c];
  for(let k=plain*width;k--;at+=4)out[o++]=v.getFloat32(at,true)}
 if(at!==buffer.byteLength)throw new Error('The network file has the wrong size');
 return out}
if(typeof module==='object')module.exports=unpackWeights;
