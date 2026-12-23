'use strict';
// Luck: how the odds of the seven pieces lean, given the board. Loaded by the page, by its worker and by src/rules-test.js.
// odds(state,luck) takes {board, left, tricks, pieces}: 200 cells, 0 where empty, the pieces still to be dealt with this one counted, the
// tricks made and the pieces in a whole game. It gives seven odds that add up to 1, in the order I O J L S Z T. It must depend on nothing else.
// forecast(state,luck,games) gives the chance of ending with each number of tricks from 0 to 10. Its state also has piece, the one in hand, which is
// counted in left. games is what the player's strength is judged from: see Forecast.games. It is only shown, and has no say in the odds.
const Luck=(()=>{
 const ready=false; // no network here yet: the page has no luck setting without one
 const odds=()=>{throw Error('no luck here yet')};
 const foresees=false; // nor a forecast
 const forecast=()=>{throw Error('no forecast here yet')};
 return{ready,odds,foresees,forecast}})();
if(typeof module!=='undefined')module.exports=Luck;
