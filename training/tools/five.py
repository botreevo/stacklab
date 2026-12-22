"""Pair the copies made by tools/five.sh with today's network. usage: python3 tools/five.py SEED=OUTDIR [SEED=OUTDIR ...]
Updates results/five/races.csv and paired.csv for the seeds given, keeping other seeds' rows. Core-hours are training seconds times cores."""
import csv,statistics as st,sys
from pathlib import Path
races=lambda path,keep:[r for r in csv.DictReader(open(path)) if keep(r)]
today={} # (seed, updates with decay): (core-hours, {race: points})
info={(r['seed'],r['mark']):r for r in races('results/deep/summary.csv',lambda r:r['shape']=='control')}
for r in races('results/deep/races.csv',lambda r:r['shape']=='control'):
    i=info[r['seed'],r['mark']];today.setdefault((r['seed'],int(i['updates_decayed'])),(int(i['seconds_decayed'])/3600,{}))[1][r['block'],r['race']]=int(r['points'])
for r in races('results/tune/races.csv',lambda r:r['arm']=='rate-0005' and r['updates']=='3400'):
    today.setdefault((r['seed'],3400),(None,{}))[1][r['block'],r['race']]=int(r['points'])
out=Path('results/five');out.mkdir(exist_ok=True)
given={a.split('=',1)[0] for a in sys.argv[1:]}
kept={f:[r for r in csv.reader(open(out/f)) if r[0] not in given|{'seed'}] if (out/f).exists() else [] for f in ('races.csv','paired.csv')}
allraces=csv.writer(open(out/'races.csv','w'),lineterminator='\n');allraces.writerow('seed,updates_decayed,block,race,points,topped'.split(','));allraces.writerows(kept['races.csv'])
paired=csv.writer(open(out/'paired.csv','w'),lineterminator='\n')
paired.writerow('seed,updates_decayed,core_hours,points,points_se,control_seed,control_updates_decayed,control_core_hours,control_points,difference,se'.split(','));paired.writerows(kept['paired.csv'])
se=lambda x:st.stdev(x)/len(x)**.5
for arg in sys.argv[1:]:
    seed,d=arg.split('=',1)
    for copy in sorted(Path(d).glob('decay-*/races.csv'),key=lambda p:int(p.parent.name[6:])):
        n=int(copy.parent.name[6:]);mine={}
        for r in races(copy,lambda r:True):
            allraces.writerow([seed,n,r['block'],r['race'],r['points'],r['topped']]);mine[r['block'],r['race']]=int(r['points'])
        assert len(mine)==8192,copy
        hours=float((copy.parent/'training.csv').read_text().splitlines()[-1].split(',')[1])*4/3600;p=list(mine.values())
        for (s,u),(h,theirs) in sorted(today.items(),key=lambda x:(x[0][1],x[0][0]!=seed)):
            assert theirs.keys()==mine.keys(),(s,u);x=[mine[k]-theirs[k] for k in mine]
            row=[seed,n,f'{hours:.2f}',f'{st.mean(p):.0f}',f'{se(p):.0f}',s,u,h and f'{h:.2f}',f'{st.mean(theirs.values()):.0f}',f'{st.mean(x):.0f}',f'{se(x):.0f}']
            paired.writerow(row);print(*row)
