"""quit_compare.py: pieces a hit of players that know about restarts, against the plain player with the best restart rule, on the same deals.
usage: python3 tools/quit_compare.py OUT.csv GOAL FIT TEST PLAYER...     FIT and TEST: comma lists of TRACK files of src/goals.c, the rule is found on FIT
PLAYER: name=comma list of csv files from src/quitplay.c, on TEST's deals in the same order. Rows are added to OUT.csv."""
import sys,os,csv,numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));import newgame as N
out,goal,fit,test=sys.argv[1:5];load=lambda l:[np.concatenate(x) for x in zip(*map(N.paths,l.split(',')))]
A,B=load(fit),load(test);r,keep=N.solve(A);start=float(np.median(A[0][:,0]))
players={'every game to the end or the hit':N.play(B,lambda i,q,h:q>-1),'new game once the goal is lost':N.play(B,lambda i,q,h:q>0),'chance under .6 of the start x left/100':N.play(B,lambda i,q,h:q>=.6*start*(100-i)/100),'best rule':N.play(B,N.byKeep(keep,False))}
for a in sys.argv[5:]:
    name,l=a.split('=');z=np.concatenate([np.loadtxt(f,delimiter=',',skiprows=1,ndmin=2) for f in l.split(',')]);assert len(z)==len(B[1]);players[name]=(z[:,1]*(1-z[:,3]),z[:,2])
g0,e0=players['best rule'];r0=g0.sum()/e0.sum();rows=[]
for name,(g,e) in players.items():
    g=np.asarray(g,float);r1=g.sum()/e.sum();d=(e-g/r1)/g.sum()-(e0-g0/r0)/g0.sum();se=d.std()*len(d)**.5 # of the difference in pieces a hit
    rows.append(dict(goal=goal,player=name,games=len(e),pieces_a_hit=f'{1/r1:.2f}',saved_against_best_rule_pct=f'{100*(1-r0/r1):.2f}',error=f'{100*se*r0:.2f}',goal_made_pct=f'{100*g.mean():.2f}',pieces_a_game=f'{e.mean():.1f}'));print(*rows[-1].values(),sep=' | ')
new=not os.path.exists(out);w=csv.DictWriter(open(out,'a',newline=''),list(rows[0]),lineterminator='\n');new and w.writeheader();w.writerows(rows)
