from tradeoff import *
a,off,land=allof('tt','t-all.bin','t-land.bin');P=np.load('tt/t-pairs.npy');x=off[:-1]+P[:,1];y=off[:-1]+P[:,2];head=np.zeros(off[-1]*3+len(a),bool);head[off[:-1]*3+np.arange(len(a))]=True
for r in(30,40,50):
    for k in 'ABCDEF':
        try:v=np.fromfile(f'tt/t-{k}-{r}.bin','f4')[~head].reshape(-1,3)
        except FileNotFoundError:continue
        d=v[y,2]-v[x,2];print(r,k,'network says waiting multiplies the danger by',f'median {np.exp(np.median(d)):.2f}, geometric mean {np.exp(d.mean()):.2f} (x/÷ {np.exp(d.std()/len(d)**.5):.2f}), more danger on {100*(d>0).mean():.0f}%')
