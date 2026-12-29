"""table.py N PLAYER.csv... : the first N lives of each, and the ratio of Tetrises a life to the first file's, lives resampled by seed"""
import csv,sys,numpy as np
n=int(sys.argv[1]);r=np.random.default_rng(1);base=None
for f in sys.argv[2:]:
    a=np.array([[float(v) for v in x.values()] for x in csv.DictReader(open(f))])[:n];q,t,o,d,p=a[:,1:6].T
    i=r.integers(0,len(a),(20000,len(a)));w=t[i].sum(1)/np.maximum(d[i].sum(1),1e-9);out=f'{f}: {len(a)} lives, {int(len(a)-d.sum())} cut; Tetrises a life {t.sum()/max(d.sum(),1e-9):.0f} ({np.percentile(w,2.5):.0f}-{np.percentile(w,97.5):.0f}), pieces {q.sum()/max(d.sum(),1e-9):.0f}, per 100 {100*t.sum()/q.sum():.2f}, rate {400*t.sum()/(4*t.sum()+o.sum()):.1f}%, push {p.sum()/q.sum()/.04515625:.3f}'
    if base is None: base=(i,w,t.sum()/max(d.sum(),1e-9))
    else:
        w2=t[base[0]].sum(1)/np.maximum(d[base[0]].sum(1),1e-9);x=w2/base[1];out+=f'; ratio {t.sum()/max(d.sum(),1e-9)/base[2]:.2f} ({np.percentile(x,2.5):.2f}-{np.percentile(x,97.5):.2f})'
    print(out)
