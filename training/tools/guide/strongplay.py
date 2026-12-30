"""Playouts from both boards of 400 pairs a rule. python3 play.py TAG make | read"""
import sys,subprocess,numpy as np
from lib import *
tag,what=sys.argv[1:3];RULES=('low-beside','tidy-wait','no-deep-slot','burn-opens-a-gap','burn-no-clean-place','burn-high-and-bumpy');M=400;G=128
nets=[l.strip().split(',') for l in open('nets.csv')]
if what=='make':
    a,off,land,V=load(tag);rng=np.random.default_rng(7);q=[];keep=[]
    for r,name in enumerate(RULES):
        P=np.load(f'{tag}/pairs-{name}.npy');P=P[np.sort(rng.permutation(len(P))[:M])];assert len(P)==M
        z=np.zeros(2*M,A);z['rows'][::2]=land['rows'][P[:,1]];z['rows'][1::2]=land['rows'][P[:,2]];z['group']=np.repeat(r*100000+np.arange(M),2);q.append(z);keep.append(P)
    np.concatenate(q).tofile(f'{tag}/roll.bin');np.save(f'{tag}/roll-pairs.npy',np.stack(keep))
if what=='ends': # the boards the playouts ended on, for the networks that didn't play
    for k in 'AEF':
        for s in ('0',):
            r=np.fromfile(f'{tag}/roll-{k}-{s}.bin',R);q=np.zeros(len(r),A);q['rows']=r['rows'];q.tofile(f'{tag}/end-{k}-{s}.bin')
if what=='read':
    D={};w=.99**100;rows=['rule,player,careless,tricks_rule,tricks_other,tricks_ahead,se,worth_ahead,se,topped_out_rule,topped_out_other,topped_out_fewer,se,sampled_pairs']
    for s in ('0',):
        for k in 'AEF':
            r=np.fromfile(f'{tag}/roll-{k}-{s}.bin',R).reshape(len(RULES),M,2,G)
            end=np.mean([np.fromfile(f'{tag}/endv-{k}-{s}-{j}.bin','f4').reshape(len(RULES),M,2,G,3)[...,1] for j in 'BCD'],0);end[r['died']>0]=0
            D[k,s]=t=[r['tetrises'].mean(-1),(r['soon']+w*end).mean(-1),(r['died']>0).mean(-1)]
        D['all',s]=[np.mean([D[k,s][i] for k in 'AEF'],0) for i in range(3)]
        for q,name in enumerate(RULES):
            for k in ('A','E','F','all'):
                t,wo,d=[x[q] for x in D[k,s]];e=lambda x:x.std(ddof=1)/len(x)**.5;dt,dw,dd=t[:,0]-t[:,1],wo[:,0]-wo[:,1],d[:,1]-d[:,0]
                rows.append(f'{name},{k},{s},{t[:,0].mean():.3f},{t[:,1].mean():.3f},{dt.mean():.4f},{e(dt):.4f},{dw.mean():.4f},{e(dw):.4f},{d[:,0].mean():.5f},{d[:,1].mean():.5f},{dd.mean():.5f},{e(dd):.5f},{M}')
    open(f'{tag}/playouts.csv','w').write('\n'.join(rows)+'\n');print('\n'.join(rows))
