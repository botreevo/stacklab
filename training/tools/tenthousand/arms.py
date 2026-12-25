"""arms.py ROOT NAME...: players raced by arms.sh against the record player's stored races on blocks 24-25, and against each other, paired."""
import csv,sys,os,numpy as np
G={}
for r in csv.DictReader(open(os.path.dirname(os.path.abspath(__file__))+'/../../results/recipe-10000/races.csv')):
    if r['player'] in('record','20261224','20261225'):G.setdefault(r['player'],{})[int(r['block']),int(r['race'])]=[float(r[k]) for k in('tetrises','luck','pieces','lines','nes')]
for a in sys.argv[2:]:
    for b in(24,25):
        for q in range(0,256,8):
            o=f'{sys.argv[1]}/races/{a}-{b}-{q}'
            if not os.path.exists(o+'.luck'):sys.exit(f'{a} is not finished: no peeking')
            for x,l in zip(csv.DictReader(open(o+'.csv')),csv.DictReader(open(o+'.luck'))):
                assert all(x[k]==l[k] for k in('block','race','tetrises','points'));G.setdefault(a,{})[b,int(x['race'])]=[float(x['tetrises']),float(l['luck']),float(x['pieces']),float(x['lines']),float(x['nes'])]
K=sorted(G['record']);G={g:np.array([v[k] for k in K]) for g,v in G.items()}
sh=lambda d:'%+.1f ± %.1f'%(d.mean(),d.std(ddof=1)/len(d)**.5)
o={g:v[:,0]-v[:,1] for g,v in G.items()}
for g,v in G.items():
    T,P=v[:,0],v[:,2];e=P<10000;L=10000-P;c=np.minimum(P,9660).sum();d=(L>340).sum()
    print(f"{g}: luck out {sh(o[g])} plain {sh(T)} | early {e.sum()} (over 340 left {d}) left q {np.percentile(L[e],[25,50,75]).round()} | deaths/M before last 340 {1e6*d/c:.1f} | no Tetris {(T==0).sum()} | rate {400*T.sum()/v[:,3].sum():.1f}% per 1,000 {1000*T.sum()/P.sum():.1f} | NES {v[:,4].mean()/12000:.1f}% | lost by dying {(L*T.sum()/P.sum()).mean():.0f}")
    if g!='record':
        k=~e&(G['record'][:,2]>=10000);z=T-G['record'][:,0];print(f"   less record: luck out {sh(o[g]-o['record'])} plain {sh(z)}, both finish ({k.sum()}) {sh(z[k])}")
S=sys.argv[2:]
for i,a in enumerate(S):
    for b in S[:i]:print(f'{a} less {b}: luck out {sh(o[a]-o[b])} plain {sh(G[a][:,0]-G[b][:,0])}')
