'use strict';
// Works out the odds after the placement being aimed at, so that they are there when it is made, and the forecast. Says ready once it can, or failed.
// With &check in its address it only finds out whether this device gives exactly the same odds as every other, which takes some seconds.
const v='?v='+new URLSearchParams(self.location.search).get('v'),check=self.location.search.includes('&check');
importScripts('luck.js'+v,'luck-model.js'+v);if(check)importScripts('luck-check.js'+v);
let odds=null,model=null,player=null;const asked=[];
// Asked with a piece it gives the chances of the final count, for a player judged by the games last sent.
function answer({key,state,luck,piece,games}){
 if(piece===undefined){postMessage({key,odds:odds(state,luck)});return}
 if(games)player=model.level(games);postMessage({key,chances:model.chances({board:state.board,left:state.left,tetrises:state.tricks},player,piece)})}
onmessage=e=>odds?answer(e.data):asked.push(e.data);
fetch('luck.bin'+v).then(r=>{if(!r.ok)throw Error(r.status);return r.arrayBuffer()}).then(bytes=>{
 odds=Luck.open(bytes=>model=makeLuck(bytes),bytes);if(check)postMessage({same:luckCheck(makeLuck(bytes),300)===Luck.VERSION});else{postMessage({ready:true});asked.splice(0).forEach(answer)}}).catch(()=>postMessage({failed:true}));
