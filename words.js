// What the pages call four lines cleared at once. Change it here only: pages say it through Say, or with <span data-say="many"></span>.
// Titles and descriptions are written out, for search engines and link previews: index.html, endless/index.html and README.md.
const words=(one,many)=>{const big=s=>s[0].toUpperCase()+s.slice(1);return{one,many,Many:big(many),rate:one+' rate',Rate:big(one)+' rate',flash:big(one)+'!',means:''/*`A ${one} is four lines cleared at once.` goes under the slider with a word that needs it*/}};
const Say=words('Tetris','Tetrises');
for(const e of document.querySelectorAll('[data-say]'))e.textContent=Say[e.dataset.say];
