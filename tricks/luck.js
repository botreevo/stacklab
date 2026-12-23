'use strict';
// Luck: how the odds of the seven pieces lean, given the board. Loaded by the page, by its worker and by src/rules-test.js.
// odds(state,luck) takes {board, left, tricks, pieces}: 200 cells, 0 where empty, the pieces still to be dealt with this one counted, the
// tricks made and the pieces in a whole game. It gives seven odds that add up to 1, in the order I O J L S Z T. It must depend on nothing else.
const Luck=(()=>{
 const ready=false; // no network here yet: the page has no luck setting without one
 const odds=()=>{throw Error('no luck here yet')};
 return{ready,odds}})();
if(typeof module!=='undefined')module.exports=Luck;
