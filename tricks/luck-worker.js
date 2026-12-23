'use strict';
// Works out the odds after the placement being aimed at, so that they are there when it is made, and the forecast for the game in hand.
importScripts('luck.js');
onmessage=({data:{key,state,luck,games,forecast}})=>postMessage(forecast?{key,forecast:Luck.forecast(state,luck,games)}:{key,odds:Luck.odds(state,luck)});
