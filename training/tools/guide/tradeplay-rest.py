"""Playouts from both landings of 400 tradeoff pairs. python3 tradeplay.py TAG make | ends | read"""
import sys
from tradeoff import *
tag,what=sys.argv[1:3];M=846;G=128;w=.99**100;PL='ADE';J='BC'
a,off,land=allof(tag,'t-all.bin','t-land.bin');P=np.load(f'{tag}/t-pairs.npy')[400:1246];x=off[400:1246]+P[:,1];y=off[400:1246]+P[:,2]
if what=='make':
    q=np.zeros(2*M,A);q['rows'][::2]=land['rows'][x];q['rows'][1::2]=land['rows'][y];q['group']=np.repeat(500000+np.arange(M),2);q.tofile(f'{tag}/roll.bin')
if what=='ends':
    for k in PL:
        for r in(30,50):
            o=np.fromfile(f'{tag}/roll-{k}-{r}.bin',R);q=np.zeros(len(o),A);q['rows']=o['rows'];q.tofile(f'{tag}/end-{k}-{r}.bin')
if what=='read':
    out=['player,rate,burn_tricks,wait_tricks,burn_costs,se,burn_costs_with_end,se,burn_danger,wait_danger,danger_saved,se,burn_topped_out,wait_topped_out'];Z={}
    for r in(30,50):
        for k in PL:
            o=np.fromfile(f'{tag}/roll-{k}-{r}.bin',R).reshape(M,2,G);e=np.mean([np.fromfile(f'{tag}/endv-{k}-{r}-{j}.bin','f4').reshape(M,2,G,3) for j in J],0);dead=o['died']>0
            pts=e[...,1]*(~dead);dg=np.where(dead,1,w*np.exp(e[...,2]));Z[k,r]=[o['tetrises'].mean(-1),(o['soon']+w*pts).mean(-1),dg.mean(-1),dead.mean(-1)]
        Z['all',r]=[np.mean([Z[k,r][z] for k in PL],0) for z in range(4)]
        for k in(*PL,'all'):
            t,s,d,z=Z[k,r];g=lambda u:(u.mean(),u.std(ddof=1)/M**.5);c=g(t[:,1]-t[:,0]);c2=g(s[:,1]-s[:,0]);v=g(d[:,1]-d[:,0])
            out.append(f'{k},{r},{t[:,0].mean():.3f},{t[:,1].mean():.3f},{c[0]:.4f},{c[1]:.4f},{c2[0]:.4f},{c2[1]:.4f},{d[:,0].mean():.3e},{d[:,1].mean():.3e},{v[0]:.3e},{v[1]:.3e},{z[:,0].mean():.2e},{z[:,1].mean():.2e}')
    open(f'{tag}/playouts.csv','w').write('\n'.join(out)+'\n');print('\n'.join(out))
