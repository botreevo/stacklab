"""How much nearer the playouts networks get on kept-out boards, and one less another board by board (PLAN.md, "Do more played-out lessons keep paying?").
   python3 tools/tenlearned.py FOLDER BASE NAME...     FOLDER/NAME.dump as fitted/tenleaffit.c's DUMP writes it, all from the same kept-out lots and the same OLD. Ordinary boards only.
   HALF=0 takes the first two of the four kept-out lots (56 and 57, to choose on), HALF=1 the others (to quote).
   WILD=.05 leaves out positions whose playouts' own noise, summed over their landings, is over that much of the position's mean squared (weights are about 1/22, SHARE): there the luck taken out ran wild. The rule doesn't look at the networks."""
import os,sys,numpy as np
H=os.environ.get('HALF');CUT=int(os.environ.get('CUT',24364))
def D(n):d=np.fromfile(f'{sys.argv[1]}/{n}.dump').reshape(-1,4);d=d[d[:,3]==0];return d if H is None else d[:CUT] if H=='0' else d[CUT:]
WILD=os.environ.get('WILD');keep=None
if WILD:
    r=D(sys.argv[2]);lim=float(WILD)/22;keep=r[:,2]<=lim;print(f'{(~keep).sum()} of {len(keep)} positions left out')
    D0=D;D=lambda n:D0(n)[keep]
o=D(sys.argv[2]);den=(o[:,1]-o[:,2]).sum();print(f'network,learned_percent,over_{sys.argv[2]},ci95')
for n in sys.argv[2:]:
    a=D(n);assert np.allclose(a[:,1],o[:,1]);d=o[:,0]-a[:,0];print(f'{n},{100*(o[:,1]-a[:,0]).sum()/den:.2f},{100*d.sum()/den:.2f},{196*np.sqrt(((d-d.mean())**2).sum())/den:.2f}')
