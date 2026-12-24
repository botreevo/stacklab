"""tens_read.py DIR SETTING GAMES BASE NAME... : tens by exact chance on the same deals, each NAME against BASE (tens_test.sh's files)"""
import sys,re,numpy as np
d,s,n,base,*names=sys.argv[1:]
def load(m):
    a=np.concatenate([np.loadtxt(f'{d}/{s}-{m}-{i}.csv',delimiter=',',skiprows=1) for i in range(int(n)//1000)]);assert len(a)==int(n);return a
def time(m):
    t=[re.search(r'(\d+) moves, ([\d.]+) us',open(f'{d}/{s}-{m}-{i}.txt').read()) for i in range(int(n)//1000)];w=[int(x[1]) for x in t];return sum(int(x[1])*float(x[2]) for x in t)/sum(w)
b=load(base);print('network,games,chance_percent,tens_played,gain_percent,se,us_a_move')
for m in (base,*names):
    a=load(m);assert (a[:,0]==b[:,0]).all();x,y=a[:,3],b[:,3];r=x.mean()/y.mean();e=(x-r*y).std(ddof=1)/len(x)**.5/y.mean()
    print(f'{m},{n},{100*x.mean():.5f},{int(a[:,4].sum())},{100*(r-1):+.2f},{100*e:.2f},{time(m):.1f}')
