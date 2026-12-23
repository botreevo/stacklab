# when.py : after how many pieces games are given up under the best rule, and when the rest became impossible
import sys,csv,numpy as np
import newgame as G
w=csv.writer(open('ev/when.csv','w'));w.writerow('player,goal,search,given_up_pct,quarter,median,three_quarters,given_up_by_20,given_up_by_50,kept_games_that_fail_end_at_median'.split(','))
for name,n,s,a,b in(('goals',8,'none','known-8-none-fit','known-8-none-test'),('goals',9,'none','known-9-none-fit','known-9-none-test'),('make-ten',10,'none','ten-fit','ten-test'),('make-ten',10,'four','ten-fit','ten-s')):
    A,B=(G.paths(f'ev/re/in/{x}.f32') for x in(a,b));r,k=G.solve(A);got,end=G.play(B,G.byKeep(k,False));q=end<B[1];e=end[q]
    row=[name,n,s,f'{100*q.mean():.0f}',*np.percentile(e,[25,50,75]).astype(int),f'{100*(e<=20).sum()/len(end):.0f}',f'{100*(e<=50).sum()/len(end):.0f}',int(np.median(B[1][~q&(B[2]==0)]))];w.writerow(row);print(*row,flush=True)
