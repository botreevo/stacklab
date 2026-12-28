"""Reads src/tenlost.c (PLAN.md, "Where does the new best perfect-ten player still lose the most tens?"): python3 tools/tenlost.py OUT.csv FILE...
A stretch's figure is the share of the chance lost a move, by weight, times its moves: % of all tens. Errors by resampling boards."""
import os,sys,numpy as np
G=8;NOW,HEAVY,NET,E4=2,4,1,8;ST=((13,25),(26,45),(46,65),(66,85),(86,100));BIN=(.03,);rng=np.random.default_rng(1)
def load(files):
    P=[];RIGHT={tuple(map(int,l.split(','))) for l in open(os.environ['RIGHT']).readlines()[1:]} if 'RIGHT' in os.environ else set() # landings to leave out
    for f in files:
        for l in open(f):
            if not l.endswith('\n'):continue
            x=l.split(',');p=dict(k=int(x[0]),h=int(x[1]),v=float(x[2]),w=float(x[3]),n=int(x[4]))
            if p['n']>1:
                a=np.array(x[5:],float).reshape(p['n'],4+3*G);by=a[:,1].astype(int);p.update(at=a[:,0].astype(int),by=by,net=a[:,2],look=a[:,3],c=a[:,4::3],e=a[:,5::3],l=a[:,6::3])
                p['trap']=[p[q] for q in('at','by','net','look','c')]
                ok=np.array([(p['k'],int(j)) not in RIGHT for j in p['at']]);p['fell']=int(np.bitwise_or.reduce(by[~ok])) if (~ok).any() else 0
                if ok.sum()<len(ok):
                    assert ok[np.flatnonzero(by&NOW)[0]];p.update({q:p[q][ok] for q in('at','by','net','look','c','e','l')},n=int(ok.sum()));by=p['by']
                    for q in(HEAVY,NET,E4):
                        if p['fell']&q:by[np.flatnonzero(by&NOW)[0]]|=q # its pick is out: counted as today's
                p.update(now=int(np.flatnonzero(by&NOW)[0]),heavy=int(np.flatnonzero(by&HEAVY)[0]),best=int(np.flatnonzero(by&NET)[0]),e4=int(np.flatnonzero(by&E4)[0]))
                if not p['c'].any():p['n']=1 # not one playout made it: nothing to lose (added after the first reading, which divided by nought on two boards)
            P.append(p)
    return P
def slopes(S):
    c=lambda p,z:((z-z.mean(1,keepdims=True))/p['v']).ravel();J=[p for p in S if p['n']>1]
    X=np.stack([np.concatenate([c(p,p[q]) for p in J]) for q in 'el'],1);Y=np.concatenate([c(p,p['c']) for p in J]);return np.linalg.lstsq(X,Y,rcond=None)[0]
def prepare(P): # x: each group's chance of each landing with the luck out, over the chance of today's landing
    for lo,hi in ST:
        S=[p for p in P if lo<=p['h']<=hi]
        for half in(0,1):
            b=slopes([p for p in S if p['k']//5%2!=half])
            for p in S:
                if p['n']>1 and p['k']//5%2==half:
                    x=p['c']-b[0]*p['e']-b[1]*p['l'];s=x.mean();p['x']=x/s;p['d']=p['x']-p['x'][p['now']] # over the mean of all, as today's own mean is noisier
        for p in S:
            if p['n']>1:r=np.log(p['look']/p['look'][p['now']]);p['gap']=np.exp(np.minimum(r,.5))-1;p['bin']=np.digitize(-p['gap'],BIN)
        yield (lo,hi),S
def sizes(J,cal): # squared error of (landing less today's) about its value, by products of separate groups
    n=np.zeros(len(BIN)+1);d=np.zeros(len(BIN)+1)
    for p in J:
        for j in range(p['n']):
            if j==p['now']:continue
            r=p['d'][j]-cal*p['gap'][j];x=(r.sum()**2-(r*r).sum())/(G*(G-1));n[p['bin'][j]]+=p['w']*x;d[p['bin'][j]]+=p['w']
    return n/np.maximum(d,1e-9)
def calibrate(J):a=sum(p['w']*(p['gap']*p['d'].mean(1)).sum() for p in J);return a/max(1e-9,sum(p['w']*(p['gap']**2).sum() for p in J))
def figures(S,moves):
    W=sum(p['w'] for p in S);J=[p for p in S if p['n']>1];cal=calibrate(J);T=np.maximum(sizes(J,cal),0);sd=T**.5;f=dict(shown=0,model=0,heavy=0,net=0,e4=0);over={2:0,5:0,10:0}
    for p in J:
        m=cal*p['gap']
        for a,o in((p['d'][:,:4],p['d'][:,4:]),(p['d'][:,4:],p['d'][:,:4])):
            s2=np.delete(a,p['now'],0).var(1,ddof=1).mean()/4;w=T[p['bin']]/(T[p['bin']]+s2+1e-12);e=m+w*(a.mean(1)-m);e[p['now']]=0;f['shown']+=p['w']*o[int(np.argmax(e))].mean()/2
        z=m+sd[p['bin']]*p['z'];z[:,p['now']]=0;top=z.max(1);f['model']+=p['w']*top.mean()
        for c in over:over[c]+=p['w']*(top*(top>c/100)).mean()
        for q,j in(('heavy',p['heavy']),('net',p['best']),('e4',p['e4'])):f[q]+=p['w']*p['d'][j].mean()
    r={k:100*moves*v/W for k,v in f.items()};r.update({f'model moves over {c}%':100*moves*v/W for c,v in over.items()});r.update({'error of near landings %':100*sd[0],'error of others %':100*sd[1],'slope of the look':cal,'boards':len(S)});return r
if __name__=='__main__':
    out=sys.argv[1];P=load(sys.argv[2:]);R={};B={}
    for (lo,hi),S in prepare(P):
        for p in S:
            if p['n']>1:p['z']=rng.standard_normal((200,p['n']))
        m=hi-lo+1;R[lo,hi]=figures(S,m);B[lo,hi]=[figures([S[i] for i in rng.integers(0,len(S),len(S))],m) for _ in range(200)]
    rows=['stretch,figure,value,se,a_move']
    for s in ST:
        for k,v in R[s].items():e=np.std([b[k] for b in B[s]]);rows.append(f'{s[0]} to {s[1]},{k},{v:.3f},{e:.3f},'+('' if 'error' in k or k in('slope of the look','boards') else f'{v/(s[1]-s[0]+1):.4f}'))
    for k in('shown','model','heavy','net','e4','model moves over 2%','model moves over 5%','model moves over 10%'):
        rows.append(f"all,{k},{sum(R[s][k] for s in ST):.3f},{sum(np.var([b[k] for b in B[s]]) for s in ST)**.5:.3f},")
    open(out,'w').write('\n'.join(x if x.count(',')==4 else x for x in rows)+'\n');print('\n'.join(rows))
