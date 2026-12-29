"""How much nearer the playouts networks get on kept-out boards, and one less another board by board (PLAN.md, "Do more played-out lessons keep paying?").
   python3 tools/tenlearned.py FOLDER BASE NAME...     FOLDER/NAME.dump as fitted/tenleaffit.c's DUMP writes it, all from the same kept-out lots and the same OLD. Ordinary boards only."""
import sys,numpy as np
def D(n):d=np.fromfile(f'{sys.argv[1]}/{n}.dump').reshape(-1,4);return d[d[:,3]==0]
o=D(sys.argv[2]);den=(o[:,1]-o[:,2]).sum();print(f'network,learned_percent,over_{sys.argv[2]},ci95')
for n in sys.argv[2:]:
    a=D(n);assert np.allclose(a[:,1],o[:,1]);d=o[:,0]-a[:,0];print(f'{n},{100*(o[:,1]-a[:,0]).sum()/den:.2f},{100*d.sum()/den:.2f},{196*np.sqrt(((d-d.mean())**2).sum())/den:.2f}')
