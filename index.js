for(const c of document.querySelectorAll('[data-piece]')){const b=Paper.badge(+c.dataset.piece,64);c.width=b.width;c.height=b.height;c.getContext('2d').drawImage(b,0,0)}
