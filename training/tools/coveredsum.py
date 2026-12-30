import csv,sys,collections,numpy as np
for f in sys.argv[1:]:
    d=collections.defaultdict(list)
    for r in csv.DictReader(open(f)): d[int(r['game'])//1000].append((12.25*float(r['chance'])*100,12.25*float(r['luck'])*100,float(r['seconds'])))
    print(f)
    for k,v in sorted(d.items()):
        v=np.array(v);x=v[:,0]-v[:,1];print(f'  board {k}: {len(v)} games, {v[:,0].mean():.3f} +- {v[:,0].std()/len(v)**.5:.3f}%, luck out {x.mean():.3f} +- {x.std()/len(v)**.5:.3f}, {v[:,2].mean():.2f} s')
    v=np.array([a for x in d.values() for a in x]);print(f'  all {v[:,0].mean():.3f} +- {v[:,0].std()/len(v)**.5:.3f}')
