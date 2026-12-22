"""Do right-well networks score higher? Compares runs of the same recipe only (results/tune/well-side.csv).

The difference is averaged over recipes, each weighted by left*right/(left+right). The p value counts every way of
sharing the same scores between the same numbers of left and right runs within each recipe. No randomness.
"""
import csv,itertools,math
from collections import defaultdict
from pathlib import Path
C=defaultdict(lambda:{'left':[],'right':[]})
for r in csv.DictReader(open(Path(__file__).parent.parent/'results/tune/well-side.csv')):C[r['recipe']][r['well']].append(int(r['points']))
cells=[(k,c['left'],c['right']) for k,c in C.items() if c['left'] and c['right']]
gap=lambda l,r:sum(r)/len(r)-sum(l)/len(l)
def mean(c):
    w=[len(l)*len(r)/(len(l)+len(r)) for l,r in c];return sum(a*gap(l,r) for a,(l,r) in zip(w,c))/sum(w)
for k,l,r in cells:print(f'{k}: {len(l)} left, {len(r)} right, right minus left {gap(l,r)/408:+.2f} points of max')
seen=mean([(l,r) for _,l,r in cells]);ways=[]
for _,l,r in cells:
    a=l+r;ways.append([([x for i,x in enumerate(a) if i not in c],[a[i] for i in c]) for c in itertools.combinations(range(len(a)),len(r))])
null=[mean(c) for c in itertools.product(*ways)]
print(f'all: {seen/408:+.2f} ± {math.sqrt(sum(x*x for x in null)/len(null))/408:.2f}, two-sided p {sum(abs(x)>=abs(seen)-1e-9 for x in null)/len(null):.3f}')
print('only one side seen:',', '.join(k for k,c in C.items() if not(c['left'] and c['right'])))
