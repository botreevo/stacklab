"""Does the error left after the search rank networks as their games did? (PLAN.md, "Is the network too small to hold more of the lessons?", step 1)
   RIGHT=runs-ten/lost/right.csv python3 tools/tenrank.py LANDINGS FOLDER LIST    LIST: name, build, file, perfect tens in % (0: none) a line; the second line's network is left out, as it's the judge's own"""
import sys,numpy as np
N=[l.split() for l in open(sys.argv[3])];sys.argv=[sys.argv[0],*sys.argv[1:3],*[n[0] for n in N]];sys.path.insert(0,'tools');import tenleft as A
T={n[0]:float(n[3]) for n in N};own='lesson-903';K=[n for n in T if T[n] and n!=own];t=np.array([T[n] for n in K]);R=np.random.default_rng(3)
print('network,percent_tens,'+','.join(r.replace(' ','_') for r in A.ROUND))
for n in T:print(n,T[n] or '',*(f'{A.m(A.E[n,r]):.2f}' for r in range(4)),sep=',')
def cor(r,i=slice(None),z=None):return np.corrcoef([A.m(A.E[n,r],i) for n in K],t if z is None else z)[0,1]
for r in range(4):print(f'{A.ROUND[r]}: correlation {cor(r):.2f}; boards drawn afresh and the games\' luck {np.round(np.percentile([cor(r,i,t+.009*R.standard_normal(len(t))) for i in A.I[:1000]],(2.5,97.5)),2)}')
g=lambda q,i=slice(None):np.mean([A.m(A.E[n,3],i) for n in q]);big,small=('les7','les10'),('lesson-904','ten-lesson-903','ten-lesson-904')
d=[g(big,i)-g(small,i) for i in A.I[:2000]];print(f'larger lessons networks less ordinary: {g(big)-g(small):+.2f}, {(g(big)-g(small))/np.std(d):+.1f} errors')
L=[n for n in K if 'les' in n or n=='average'];P=[n for n in K if n not in L];print(f'lessons {g(L):.2f}, the others {g(P):.2f}; within each kind the correlation is',*(f'{np.corrcoef([A.m(A.E[n,3]) for n in q],[T[n] for n in q])[0,1]:.2f}' for q in(L,P)))
print('glance, within each kind:',*(f'{np.corrcoef([A.m(A.E[n,0]) for n in q],[T[n] for n in q])[0,1]:.2f}' for q in(L,P)))
