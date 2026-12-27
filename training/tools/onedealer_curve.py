"""The one trained dealer's curves by level, -10 to +20: the price and the starting purse, and the line of tools/pushluck.sh that plays it (PLAN.md, "One network that deals at every level")."""
from pathlib import Path
NET=str(Path(__file__).resolve().parent.parent/'results/luck/trained/one-1.bin')
def price(L): return .215/(1+(L/17)**2)*L*L/(L*L+4) if L>0 else .1/(1+(-L/5)**3) # below 0 it's a share of the chance the board has (src/dealp.h)
def much(L): return 1+L*L/(L*L+.6)*(1/(1+L/1.54)+.32*L**8/(L**8+14.5**8)) if L>0 else .905+.52*(-L/5)**2.5 # the purse's root against the level's own
def purse(L): return (1 if L>0 else -1)*100*(.0425*L*much(L))**2
def line(tag,L,f,n): return f'{tag}{L:g} {f} {n} ten3 {purse(L):.8g} 3 dealp:{max(price(L),1e-4):.5g}:{NET} 0'
