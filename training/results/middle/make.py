"""choices.csv.gz from the gate's files: python3 results/middle/make.py WORK. A row is a move where the network's landing isn't the record's; gain is points, the network's less the record's, 32 playouts each, and var the variance of that mean."""
import csv, gzip, io, json, sys
import numpy as np
W = sys.argv[1] + '/'; out = io.StringIO(); w = csv.writer(out, lineterminator='\n'); w.writerow('network block race left gain var'.split())
for name in ('middle711', 'middle712', 'kept701', 'kept702'):
    rows = []
    for k in range(40):
        for l in open(f'{W}{name}.{k}.v'): x = l.split(); v = np.array(x[4:], float).reshape(2, 2, -1)[:, 1]; e = v[1] - v[0]; rows.append((name, int(x[0]) // 256, int(x[0]) % 256, int(x[1]), round(e.mean(), 1), round(e.var(ddof=1) / len(e))))
    w.writerows(sorted(rows)); print(name, len(rows), json.load(open(f'{W}{name}.json')), open(f'{W}{name}.at').read().strip())
open('results/middle/choices.csv.gz', 'wb').write(gzip.compress(out.getvalue().encode(), 9, mtime=0))
