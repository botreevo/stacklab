'use strict';
// Works out the odds after the placement being aimed at, so that they are there when it is made.
importScripts('luck.js');
onmessage=e=>postMessage({key:e.data.key,odds:Luck.odds(e.data.state,e.data.luck)});
