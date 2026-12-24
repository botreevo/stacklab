# Lives of the start, sought and plain, four seeds combined, and their ratios.   python3 tools/sought_ratios.py
import csv,math,sys
R=sys.argv[1] if len(sys.argv)>1 else "results/sought"; d={}
for n in('start','sought','plain'):
    r=list(csv.DictReader(open(f'{R}/lives-{n}.csv'))); L=[math.log(float(x['tetrises_per_life'])) for x in r]; s=[float(x['rel_se']) for x in r]
    w=[1/x**2 for x in s]; m=sum(a*b for a,b in zip(w,L))/sum(w); se=sum(w)**-.5; mm=sum(L)/4; sp=math.sqrt(sum((x-mm)**2 for x in L)/3)
    d[n]=(m,se,L,mm,sp); av=lambda k:sum(float(x[k]) for x in r)/4
    print(f"{n}: {math.exp(m)/1e6:.2f}M ({math.exp(m-1.96*se)/1e6:.2f}-{math.exp(m+1.96*se)/1e6:.2f}) equal-weight {math.exp(mm)/1e6:.2f} spread {sp:.3f} mean rel_se {sum(s)/4:.3f} chi2 {sum(b*(a-m)**2 for a,b in zip(L,w)):.1f}/3 rate {av('tetris_rate_pct'):.2f} searched {av('searched_pct'):.2f} us {av('us_a_move_busy'):.1f} coremin {sum(float(x['core_minutes']) for x in r)}")
for a,b in(('sought','start'),('plain','start'),('sought','plain')):
    m=d[a][0]-d[b][0]; e=math.hypot(d[a][1],d[b][1]); D=[x-y for x,y in zip(d[a][2],d[b][2])]; q=sum(D)/4; sd=math.sqrt(sum((x-q)**2 for x in D)/3)/2
    print(f"{a}/{b}: {math.exp(m):.3f} ({math.exp(m-1.96*e):.3f}-{math.exp(m+1.96*e):.3f}); by seed {[round(math.exp(x),2) for x in D]} paired t {math.exp(q):.3f} ({math.exp(q-3.182*sd):.3f}-{math.exp(q+3.182*sd):.3f})")
