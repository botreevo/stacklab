"""How much dropout (PLAN.md, "Dropout while learning"): dropoutpick.py 0=LOG .05=LOG ... -> the largest share whose network does as well after 5,000 updates as the one without.
Over the last 1,000 updates in the logs: at least 97% as many Tetrises a piece in clean play, and a price on dying of at least 80%. If none does, .02."""
import csv,sys
def last(f):
    r=[x for x in csv.DictReader(open(f)) if x['update'].isdigit()];e=int(r[-1]['update']);assert e==105000,(f,e);r=[x for x in r if int(x['update'])>e-1000];assert len(r)==10
    s=lambda k:sum(float(x[k]) for x in r);return s('clean_tetrises')/s('clean_pieces'),s('price_tetrises')/len(r)
t=[a.split('=',1) for a in sys.argv[1:]];assert float(t[0][0])==0;a,b=last(t[0][1]);best=.02
for x,f in t[1:]:
    c,d=last(f);print(f'{x}: Tetrises a piece {100*c/a:.1f}%, price {100*d/b:.0f}%',file=sys.stderr)
    if c>=.97*a and d>=.8*b:best=max(best,float(x))
print(best)
