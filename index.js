for(const c of document.querySelectorAll('[data-piece]'))c.getContext('2d').drawImage(Blocks.badge(+c.dataset.piece),0,0);
