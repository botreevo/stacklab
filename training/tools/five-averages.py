"""Score slow averages of the weights from a tools/five.sh run, without touching the run.
usage: python3 tools/five-averages.py SEED OUTDIR UPDATE
Averages OUTDIR/copies (one network every 40 updates) up to UPDATE as tools/carry.py does: start from the first copy, then move
towards each later one, with time constants of 300, 1,000 and 3,000 updates. Each is raced like the decayed copy (greedy, blocks
0-31) in OUTDIR/averages-UPDATE. The same command carries on after an interruption. Then every scored average in OUTDIR is paired
by race with the decayed copy from the same update, in results/five/averages.csv and averages-races.csv, keeping other seeds' rows."""
import csv,math,statistics as st,subprocess,sys
from pathlib import Path
import numpy as np
seed,out,end=sys.argv[1],Path(sys.argv[2]).resolve(),int(sys.argv[3]);T=[300,1000,3000]
d=out/f'averages-{end}';d.mkdir(exist_ok=True)
at=sorted(int(p.stem) for p in (out/'copies').glob('*.bin') if int(p.stem)<=end)
assert at[-1]==end and all(b-a==40 for a,b in zip(at,at[1:])),'copies are missing'
nets={t:None for t in T}
for n in at:
    net=np.fromfile(out/f'copies/{n}.bin','<f4').astype('<f8')
    for t in T:nets[t]=net.copy() if nets[t] is None else nets[t]+(1-math.exp(-40/t))*(net-nets[t])
for t in T:
    nets[t].astype('<f4').tofile(d/f'{t}.bin')
    if (d/f'{t}.csv').exists():continue
    ps=[subprocess.Popen(['build-five/race',str(i*8),str(i*8+7),str(d/f'{t}.bin')],stdout=open(d/f'{t}-{i}.tmp','w'),stderr=subprocess.DEVNULL) for i in range(4)]
    assert not any([p.wait() for p in ps])
    parts=[(d/f'{t}-{i}.tmp').read_text().splitlines(True) for i in range(4)]
    (d/'all.tmp').write_text(''.join(parts[0]+[l for p in parts[1:] for l in p[1:]]));(d/'all.tmp').rename(d/f'{t}.csv')
    for i in range(4):(d/f'{t}-{i}.tmp').unlink()
def read(p):
    r={(r['block'],r['race']):(int(r['points']),int(r['topped'])) for r in csv.DictReader(open(p))};assert len(r)==8192,p;return r
def table(name,head):
    p=Path('results/five')/name;kept=[r for r in csv.reader(open(p)) if r[0] not in (seed,'seed')] if p.exists() else []
    w=csv.writer(open(p,'w'),lineterminator='\n');w.writerow(head.split(','));w.writerows(kept);return w
s=table('averages.csv','seed,update,average_updates,points,points_se,topped_percent,decayed_points,decayed_topped_percent,difference,se')
a=table('averages-races.csv','seed,update,average_updates,block,race,points,topped')
se=lambda x:st.stdev(x)/len(x)**.5
for g in sorted(out.glob('averages-*'),key=lambda p:int(p.name[9:])):
    u=int(g.name[9:]);dec=out/f'decay-{u+1000}/races.csv';dec=read(dec) if dec.exists() else read(out/f'decay-{u}/races.csv')
    for t in T:
        if not (g/f'{t}.csv').exists():continue
        m=read(g/f'{t}.csv');p=[v[0] for v in m.values()];x=[m[k][0]-dec[k][0] for k in m]
        for k,v in m.items():a.writerow([seed,u,t,*k,*v])
        row=[seed,u,t,f'{st.mean(p):.0f}',f'{se(p):.0f}',f'{st.mean(v[1] for v in m.values())*100:.1f}',f'{st.mean(v[0] for v in dec.values()):.0f}',f'{st.mean(v[1] for v in dec.values())*100:.1f}',f'{st.mean(x):.0f}',f'{se(x):.0f}']
        s.writerow(row);print(*row)
