"""What each player's choices give up by pieces to come, from the landings judged for results/tens/app-new/overhang-search.csv (shared store, turbo7/overhang-search-judged.tgz):  python3 tools/tenlost.py DIR OUT.csv
DIR: bank.kinds, bank.txt, judged-big8.csv and look/j?.csv. Columns 4 to 7 of those are the app's next pair with no search, taught50, taught90 and deep90. Lost: the chance given up over the chance of the best, both summed over the stretch's boards."""
import csv,glob,sys,numpy as np
R,O=sys.argv[1:3];rd=lambda f:list(csv.reader(open(f)))
kind=[l.strip() for l in open(R+'/bank.kinds')];left=[int(l.split()[0]) for l in open(R+'/bank.txt')]
J={int(r[0]):np.array(r[1:],float) for f in glob.glob(R+'/look/j?.csv') for r in rd(f)[1:]};D={int(r[0]):max(float(v) for v in r[1:]) for r in rd(R+'/judged-big8.csv')[1:]}
N=['none','taught50','taught90','deep90'];o=csv.writer(open(O,'w'),lineterminator='\n');o.writerow(['boards_from','to_come_from','to_come_to','boards']+[x for n in N for x in(n+'_lost_a_move_percent','se')])
for name,ks in(('strong play',['strong']),('strong play and overhangs',['strong','overhang'])):
    G=[g for g in J if kind[g] in ks];L=np.array([left[g] for g in G]);top=np.array([max(D[g],J[g].max()) for g in G]);loss=np.array([top[i]-J[g][4:8] for i,g in enumerate(G)]);tot=np.zeros(4);var=np.zeros(4)
    for a,b in((12,20),(21,30),(31,45),(46,60),(61,80),(81,100)):
        m=(L>=a)&(L<=b);r=loss[m].sum(0)/top[m].sum();e=np.sqrt(((loss[m]-r*top[m][:,None])**2).sum(0))/top[m].sum();tot+=r*(b-a+1);var+=(e*(b-a+1))**2
        o.writerow([name,a,b,m.sum()]+['%.4f'%(100*x) for p in zip(r,e) for x in p])
    o.writerow([name,'all moves added up','',len(G)]+['%.2f'%(100*x) for p in zip(tot,var**.5) for x in p]);print(name,len(G),(100*tot).round(1),(100*var**.5).round(1))
