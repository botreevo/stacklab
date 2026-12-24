"""python3 tools/tenmerge.py BEFORE AGAIN OUT: the games of a run of src/tenplay.c (BEFORE.csv, .claims, .boards), with those that AGAIN=BEFORE.csv played again put in their place. A game's first board has 96 pieces or more to come."""
import sys,numpy as np
old,new,out=sys.argv[1:4]
def games(p):
    lines=open(p+'.csv').read().split('\n')[1:-1];c=np.fromfile(p+'.claims','f4').reshape(-1,3);b=np.fromfile(p+'.boards','u2').reshape(-1,20);cut=np.append(np.flatnonzero(c[:,0]>=96),len(c));assert len(cut)==len(lines)+1 and len(b)==len(c)
    return {int(l.split(',')[0]):(l,c[i:j],b[i:j]) for l,i,j in zip(lines,cut,cut[1:])}
a,n=games(old),games(new);assert set(n)=={g for g in a if int(a[g][0].split(',')[1])<=8}
for g in n:k=a[g][1][:,0]>=9.5;m=n[g][1][:,0]>=9.5;assert (a[g][1][k,:2]==n[g][1][m,:2]).all() and (a[g][2][k]==n[g][2][m]).all() # the same until then
a.update(n);open(out+'.csv','w').write('game,left,made,chance,ten\n'+''.join(a[g][0]+'\n' for g in sorted(a)));np.concatenate([a[g][1] for g in sorted(a)]).tofile(out+'.claims');np.concatenate([a[g][2] for g in sorted(a)]).tofile(out+'.boards')
