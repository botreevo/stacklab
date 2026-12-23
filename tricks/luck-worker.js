'use strict';
// Works out the odds after the placement being aimed at, so that they are there when it is made, and the forecast. Says ready once it can, or failed.
// With &check in its address it only finds out whether this device gives exactly the same odds as every other, which takes some seconds.
const v='?v='+new URLSearchParams(self.location.search).get('v'),check=self.location.search.includes('&check');
importScripts('luck.js'+v,'luck-model.js'+v);if(check)importScripts('luck-check.js'+v);
const strength=games=>model.level(games); // from what the page knows of the player to what the model is asked with
let odds=null,model=null,player=null;const asked=[];
// Asked with a piece it gives the chances of the final count, for a player judged by the games last sent. With a goal too, whether a new game is
// the better bet for that many.
// Asked with games left part way it says the chance of each to reach its goal, by id, and whether that is better than a new game's, a few at a time, as a slow phone may not get to them all.
function answer({key,state,luck,piece,games,left,goal}){
 if(left){const by=strength(games),least=(state,goal)=>model.chances(state,by).slice(goal).reduce((a,b)=>a+b,0),fresh={};while(left.length){const marks={};for(const{id,board,left:n,tricks,goal}of left.splice(0,10)){const chance=least({board,left:n,tetrises:tricks},goal);fresh[goal]??=least({board:Array(200).fill(0),left:100,tetrises:0},goal);marks[id]={chance,better:chance>fresh[goal]}}postMessage({key,marks,more:left.length>0})}return}
 if(piece===undefined){postMessage({key,odds:odds(state,luck)});return}
 if(games)player=strength(games);postMessage({key,chances:model.chances({board:state.board,left:state.left,tetrises:state.tricks},player,piece),...goal&&{bet:model.restart({board:state.board,left:state.left,tetrises:state.tricks},player,goal)}})}
onmessage=e=>odds?answer(e.data):asked.push(e.data);
fetch('luck.bin'+v).then(r=>{if(!r.ok)throw Error(r.status);return r.arrayBuffer()}).then(bytes=>{
 odds=Luck.open(bytes=>model=makeLuck(bytes),bytes);if(check)postMessage({same:luckCheck(makeLuck(bytes),300)===Luck.VERSION});else{postMessage({ready:true});asked.splice(0).forEach(answer)}}).catch(()=>postMessage({failed:true}));
