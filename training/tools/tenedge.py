import sys,numpy as np
names=sys.argv[1].split(',');per=8000*.01374/12.25
for f in sys.argv[2:]:
    a=np.loadtxt(f,delimiter=',',ndmin=2);w=1/a[:,2]*(100/56 if 'part' in f else 1)
    def sh(k,p,ms):
        d=(a[:,3]-p)*w;print(f'{f} {k:10s} lost {100*d.sum()/per:.3f} +- {100*(d*d).sum()**.5/per:.3f}% of all tens  {ms}')
    sh('played',a[:,4],'')
    for i,k in enumerate(names):
        g=(a[:,5+2*i]-a[:,4])*w
        sh(k,a[:,5+2*i],f'{(w*a[:,6+2*i]).sum()/w.sum():.1f} ms/position {w.sum()/8000:.2f} positions/game, gain {100*g.sum()/per:.3f} +- {100*(g*g).sum()**.5/per:.3f}')
