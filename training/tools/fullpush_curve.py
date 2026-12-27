"""The full-push dealer's curves by level: the price, the starting purse, and the line of tools/pushluck.sh that plays it (PLAN.md, "A dealer that spends the level's full push")."""
from pathlib import Path
from math import exp
import numpy as np
C=(1.119, 5.75, 2.25)
up=lambda L:1+C[0]/(1+L/C[1])**C[2]
down=lambda L:1.05-.15*L**4/(L**4+100)
price=lambda L:.19/(1+(L/15.7)**3)
purse=lambda L:100*(.0425*L*(up(L) if L>0 else down(-L)))**2*(1 if L>0 else -1)
T=str(Path(__file__).resolve().parent.parent/'results/luck/trained')+'/'
def line(tag,L,f,n):return f'{tag}{L} {f} {n} ten3 {purse(L):.8g} 3 '+(f'dealp:{price(L):.5g}:{T}full-1.bin' if L>0 else f'dealv:{T}small-1.bin')+' 0'
def fit(X,Y):
    X,Y=np.array(X,float),np.array(Y);best=(9,)
    for b in np.arange(2,20,.25):
        for c in np.arange(.8,5,.05):
            u=1/(1+X/b)**c;a=(u*(Y-1)).sum()/(u*u).sum();e=((a*u+1-Y)**2).sum()
            if e<best[0]:best=(e,round(float(a),3),round(float(b),2),round(float(c),2))
    return best
if __name__=='__main__':
    X=[1,2,3,5,7,10,14,20];r=fit(X,[1.79,1.55,1.43,1.29,1.205,1.118,1.05,1.03]);print(r,[round(1+r[1]/(1+x/r[2])**r[3],3) for x in X])
