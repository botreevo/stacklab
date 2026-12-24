"""Positions for src/holelook.c: python3 tools/holelook.py positions|ask|more|ask2 WORK, called by tools/holelook.sh. Reading them is holelook_read.py's."""
import csv, glob, random, sys
W = sys.argv[2] + '/'
def holes(rows):
    n = up = 0
    for i in range(0, len(rows), 3): x = int(rows[i:i + 3], 16); n += bin(up & ~x).count('1'); up |= x
    return n
if sys.argv[1] == 'positions':
    random.seed(20261224); two, none, other = [], [], 0
    for b in range(5000, 5008):
        for r in csv.DictReader(open(f'{W}{b}.times')):
            n = holes(r['rows']); line = f"{int(r['block']) * 256 + int(r['race'])} {r['left']} {r['rows'].rjust(60, '0')} {r['piece']}"
            if n >= 2: two.append(line)
            elif n == 0: none.append(line)
            else: other += 1
    open(W + 'counts', 'w').write(f'{len(two)} {none and len(none)} {other}\n')
    for i, l in ((0, random.sample(two, 6000)), (75, random.sample(none, 2000))): # 80 lines a part
        for k in range(0, len(l), 80): open(f'{W}p{i + k // 80}.pos', 'w').write('\n'.join(l[k:k + 80]) + '\n')
elif sys.argv[1] == 'more':
    random.seed(7); one = [f"{int(r['block']) * 256 + int(r['race'])} {r['left']} {r['rows'].rjust(60, '0')} {r['piece']}" for b in range(5000, 5008) for r in csv.DictReader(open(f'{W}{b}.times')) if holes(r['rows']) == 1]
    l = random.sample(one, 1600)
    for k in range(20): open(f'{W}p{100 + k}.pos', 'w').write('\n'.join(l[80 * k:80 * k + 80]) + '\n')
elif sys.argv[1] == 'ask2':
    for i in range(120):
        l = [x.split() for x in open(f'{W}p{i}.look2')]
        open(f'{W}p{i}.l3', 'w').writelines(' '.join(x[1:]) + '\n' for y, x in zip(l[::2], l[1::2]) if set(y[7::2]) != {'0'})
else:
    for i in range(100):
        l = [x.split() for x in open(f'{W}p{i}.look')]; c, p = l[::2], l[1::2]; assert len(c) == len(p) and all(x[0] == 'C' for x in c) and all(x[0] == 'P' for x in p)
        open(f'{W}p{i}.l1', 'w').writelines(' '.join(x[1:]) + '\n' for x in p if len(x) > 7)
        open(f'{W}p{i}.l2', 'w').writelines(' '.join(x[1:]) + '\n' for y, x in zip(c, p) if set(y[7::2]) != {'0'})
