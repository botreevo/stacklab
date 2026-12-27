"""Boards as small SVGs that follow the page's light or dark colours."""
import numpy as np
from lib import cells
def spots(land): # the piece's four cells (row from the top, column)
    g=int(land['grid'])&0xffff;return [(int(land['row'])+k//4,int(land['col'])+k%4) for k in range(16) if g>>(15-k)&1]
def board(rows,piece=None,mark=(),label='',show=None,tint=None,arrow=None):
    """rows: the board before the piece. piece: its cells. mark: cells to ring. show: how many rows to draw. tint: columns to shade."""
    c=cells(np.asarray(rows)[None])[0];full=set()
    if piece:
        d=c.copy()
        for y,x in piece:assert not d[y,x];d[y,x]=1
        full={y for y in range(20) if d[y].all()}
    if show is None:
        tops=[y for y in range(20) if c[y].any()]+[y for y,_ in (piece or [])];show=min(20,max(8,20-min(tops)+1)) if tops else 8
    U=20;t=20-show;W=10*U;H=show*U;o=[f'<svg class="bd" viewBox="-1 -1 {W+2} {H+2}" role="img" aria-label="{label}"><rect width="{W}" height="{H}" class="well"/>']
    for x in tint or ():o.append(f'<rect x="{x*U}" width="{U}" height="{H}" class="tint"/>')
    o.append(f'<path class="grid" d="'+''.join(f'M{x*U} 0v{H}' for x in range(1,10))+''.join(f'M0 {y*U}h{W}' for y in range(1,show))+'"/>')
    p=set(piece or [])
    D={}
    for y in range(t,20):
        for x in range(10):
            k='new' if (y,x) in p else 'old' if c[y,x] else None
            if k:D.setdefault(k+(' gone' if y in full else ''),[]).append(f'M{x*U+2} {(y-t)*U+2}h16v16h-16z')
    for k,q in D.items():o.append(f'<path class="{k}" d="{"".join(q)}"/>')
    for y in full:o.append(f'<rect x="0" y="{(y-t)*U}" width="{W}" height="{U}" class="line"/>')
    for y,x in mark:o.append(f'<rect x="{x*U+2}" y="{(y-t)*U+2}" width="{U-4}" height="{U-4}" rx="2" class="ring"/>')
    return ''.join(o)+f'<rect width="{W}" height="{H}" class="edge"/></svg>'
CSS='''
.bd{width:100%;height:auto}.bd .well{fill:var(--well)}.bd .grid{stroke:var(--gridline);stroke-width:1!important;fill:none}.bd .edge{fill:none;stroke:var(--axis);stroke-width:2}
.bd path{stroke-width:2;stroke-linejoin:round}.bd .old{fill:var(--cell);stroke:var(--cell)}.bd .new{fill:var(--c1);stroke:var(--c1)}.bd .gone{opacity:.55}.bd .line{fill:none;stroke:var(--c3);stroke-width:2.5}.bd .ring{fill:none;stroke:var(--c2);stroke-width:3}.bd .tint{fill:var(--c3);opacity:.16}
:root{--well:#fafaf8;--gridline:#ecece8;--cell:#8f8f8a}@media (prefers-color-scheme:dark){:root{--well:#121212;--gridline:#242424;--cell:#7d7d78}}
.pair{display:grid;grid-template-columns:1fr 1fr;gap:18px;max-width:520px;align-items:end}.pair figure{margin:0}.one{max-width:240px}
.pair b.y,.pair b.n{display:block;font-size:15px;margin:0 0 6px}.pair b.y{color:var(--good)}.pair b.n{color:var(--bad)}:root{--good:#00805f;--bad:#b8470f}@media (prefers-color-scheme:dark){:root{--good:#2cc9a5;--bad:#f58a52}}
.eg{margin:22px 0 30px}.eg>p{margin:10px 0 0}
'''
if __name__=='__main__':
    from lib import *
    a,off,land,V=load('tr');idx=np.repeat(np.arange(len(a)),np.diff(off));rng=np.random.default_rng(0);k=0
    for i in rng.integers(0,len(land),4000):
        if land['fin'][i]:continue
        c=cells(a['rows'][idx[i]][None])[0].copy()
        for y,x in spots(land[i]):assert not c[y,x];c[y,x]=1
        keep=c[~c.all(1)];d=np.zeros((20,10),bool);d[20-len(keep):]=keep;assert (d==cells(land['rows'][i][None])[0]).all() and 20-len(keep)==land['lines'][i];k+=1
    print(k,'landings drawn right')
