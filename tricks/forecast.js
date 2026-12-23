'use strict';
// What a game may come to: the chance of each number of tricks from 0 to 10, and what that means for the player's level. The chances
// themselves come from luck-model.js, in the worker. Also loaded by src/rules-test.js.
const Forecast=(()=>{
 // What anyone could work out from the board is made exact: tricks made can't be lost, and each one still to come takes 40 cells, from those on
 // the board and four for every piece left. So clearing one to three lines rules ten out, and so does nothing that can't be seen.
 // Whatever is left can happen, even where the network gives it nothing: it takes for granted that a trick that is ready will be made.
 const most=({board,left,tricks})=>tricks+Math.floor((board.reduce((n,v)=>n+!!v,0)+4*left)/40);
 function honest(chances,state){const top=most(state),p=chances.map((x,n)=>n<state.tricks||n>top?0:Math.max(1e-12,x)),sum=p.reduce((a,b)=>a+b);
  return sum>0?p.map(x=>x/sum):p.map((_,n)=>+(n===state.tricks))}
 // What a player's strength is judged from, as the network's level wants it: every game of the usual deal, oldest first, finished or given up. Those
 // given up have to be there, or a player who starts again often looks far better than they are. It leaves out practice, games with luck and
 // any seed played before. This is not the level on the page, which is only the best game: strength decides the chances, and the level
 // decides which of them are added up.
 const games=(kept,variant)=>kept.filter(e=>e.placed&&e.tricks<=10&&JSON.stringify({...JSON.parse(e.variant),luck:undefined})===variant&&(!e.abandoned||/^[01]{200}$/.test(e.board)&&e.left>0&&e.left<=100))
  .map(e=>({finished:!e.abandoned,tetrises:e.tricks,left:e.left,board:e.abandoned?Array.from(e.board,Number):undefined,luck:JSON.parse(e.variant).luck||0,practice:!!e.practice,seed:e.seed})).slice(-600); // it only looks at the last 200 that count
 // Up to two lines for the player, each a name and a chance, or true for what is done already. level: their best before this game, or null.
 function goals(p,level,tricks){
  const least=n=>p.slice(0,n).some(x=>x>0)?Math.min(1-1e-12,p.slice(n).reduce((a,b)=>a+b,0)):1,top=p.length-1;if(level===null)return[];
  if(tricks>level)return[['Level up',true],...tricks<top?[['One more',least(tricks+1)]]:[]];
  return[['Match',tricks===level||least(level)],...level<top?[['Level up',least(level+1)]]:[]]}
 // A chance in words. 0% is only for what can't happen and 100% for what is certain.
 const percent=x=>x===true?'✓':x<=0?'0%':x<.01?'<1%':x>=1?'100%':x>.99?'>99%':Math.round(100*x)+'%';
 return{most,honest,games,goals,percent}})();
if(typeof module!=='undefined')module.exports=Forecast;
