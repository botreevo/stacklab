"""python3 tools/tenmore.py GAMES_A_FILE TENS_PERCENT OUT.csv NAME=FILE...    FILE: lines of src/tenmore.c, whole sets of games. What each stronger search would gain in the stretch NAME, in % of all perfect tens
A move's gain counts 5 / (the chance it was taken with), for tenplay.c keeps one board in five. Errors by position."""
import sys,csv,numpy as np
per,tens,out=float(sys.argv[1]),float(sys.argv[2]),csv.writer(open(sys.argv[3],'w'),lineterminator='\n');out.writerow('stretch,player,games,positions,differ_percent,gain_percent_of_tens,se,gain_a_changed_move_percent,ten_largest_share_of_variance,seconds_a_move'.split(','))
total={1:[],2:[]}
for a in sys.argv[4:]:
    name,f=a.split('=');L=[l.strip().split(',') for l in open(f)];games=per*len({l[0] for l in L})
    for q,who in ((1,'wider'),(2,'deeper')):
        d=[];w=[];v=[];dif=0;t=[]
        for l in L:
            if l[5]=='-1':continue
            t.append(float(l[8+q]));take=float(l[3])
            if l[5+q]=='0':d.append(0);w.append(1/take);v.append(0);continue
            m=[float(x) for x in l[11::2]];dif+=1/take;d.append((m[q]-m[0])/take);v.append(m[0]/take);w.append(1/take)
        d=np.array(d);g=500*d/games/(tens/100);se=(g**2).sum()**.5;top=np.sort(g**2)[::-1];total[q].append((g.sum(),se))
        r=[name,who,int(games),len(d),100*dif/sum(w),g.sum(),se,100*d.sum()/sum(v),top[:10].sum()/se**2,np.mean(t)];out.writerow(r[:4]+['%.3g'%x for x in r[4:]]);print(*r[:4],*['%.3g'%x for x in r[4:]])
for q,who in ((1,'wider'),(2,'deeper')):
    s=np.array(total[q]);print('all',who,'%.2f +- %.2f'%(s[:,0].sum(),(s[:,1]**2).sum()**.5));out.writerow(['all',who,'','','','%.3g'%s[:,0].sum(),'%.2g'%(s[:,1]**2).sum()**.5,'','',''])
