'use strict';
// Luck: how the odds of the seven pieces lean, given the board. luck-model.js works them out with the network in luck.bin, always in
// luck-worker.js, as it takes too long to do between two frames. It is fetched once a game with luck, or the forecast, is wanted.
// What the page needs to know without the network is here. Loaded by the page, by the worker and by src/rules-test.js.
const Luck=(()=>{
 // Which odds these are: the checksum of the model, from luck-check.js. Kept with every game that has luck, and part of the address the
 // files are fetched from, so that an old copy of one is never used with a new copy of another. A new model needs a new one, and new FIRST.
 const VERSION='4eb08e9e';
 // Which files these are, for their address: it goes up when they change though the odds don't.
 const FILES=VERSION+'-4';
 // The network only knows this deal.
 const fits=s=>s.pieces===100&&s.last&&!s.longs&&!s.evens;
 // The odds of the first piece at each setting, so that a game can start before the network is here. In the order I O J L S Z T.
 const FIRST={
  '-2':[0.13419933484933422,0.13882610445752802,0.13677389538259227,0.14297888740868608,0.1483351093588408,0.16261421816163008,0.13627245038138855],
  '-1.5':[0.1364678097239399,0.13992507701694845,0.13839538643259094,0.1430025383982917,0.1469374962945123,0.15725098775343027,0.13802070438028646],
  '-1':[0.13873595692726357,0.14099344650174986,0.1399970756958539,0.14298633503069633,0.1455124890877759,0.15202226663763196,0.13975243011902846],
  '-0.5':[0.14079713491807855,0.14193802691084598,0.14143561474934324,0.1429376269700132,0.1441947456322453,0.1473848698218355,0.14131198099763823],
  '0.5':[0.14532704526189558,0.14392641502012726,0.14454014484746178,0.14271944331715333,0.14122764000036425,0.13756740374207516,0.14469190781092273],
  '1':[0.1477940284378991,0.1449589435848135,0.14619784487545381,0.14253787685908534,0.13957363947700815,0.1324326537151554,0.14650501305058458],
  '1.5':[0.1512827186183806,0.14635886762043004,0.14850222611521138,0.14220767785804533,0.13719279005442306,0.12542008039260139,0.14903563934090822],
  '2':[0.15517142456308658,0.14783663513591092,0.15101565028389544,0.14174091939037792,0.13448629843399376,0.11793894505330312,0.1518101271394323]};
 // From the model and its weights to odds(state,luck). state is as Rules.stateOf gives it. The first odds are checked, for a damaged
 // file. Whether this device agrees with the others to the last digit is another matter, which only links depend on: see check in luck-worker.js.
 function open(make,bytes){
  const model=make(bytes),odds=({board,left,tricks},luck)=>model.odds({board,left,tetrises:tricks},luck),empty={board:new Uint8Array(200),left:100,tricks:0};
  for(const luck of[-2,1])if(odds(empty,luck).some((o,p)=>!(Math.abs(o-FIRST[luck][p])<1e-9)))throw Error('these are not the odds they should be');
  return odds}
 return{VERSION,FILES,FIRST,fits,open}})();
if(typeof module!=='undefined')module.exports=Luck;
