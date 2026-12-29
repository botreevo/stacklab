"""Which player's landings are better on played-out boards (PLAN.md, "Do the mended networks make the best perfect-ten player better?")
  NAMES=first,second,... sets the players. tenchoices.py missing JUDGED FOLDER     board,landing for every pick in FOLDER/NAME-*.csv (tentime scores, two settings: up to 25 to come and before) not among src/tenlost.c's lines in JUDGED
  tenchoices.py read JUDGED FOLDER        each player's picks less the first's, by the playouts, those of src/tenlostone.c (FOLDER/more-*.csv) with them. Share of the chance a move, luck out by slopes fitted on the other half of the boards"""
import os,sys,glob,numpy as np
G=8;N=os.environ.get('NAMES','cand,ending,careless,pair').split(',');STRETCH=((13,25),(26,45),(46,65),(66,85),(86,100));C={};V={};H={}
for l in open(sys.argv[2]):
    x=l.strip().split(',');k=int(x[0]);H[k]=int(x[1]);V[k]=float(x[2])
    if int(x[4])>1:
        for r in np.array(x[5:],float).reshape(int(x[4]),4+3*G):C[k,int(r[0])]=r[4:].reshape(G,3)
P={n:{} for n in N}
for n in N:
    for f in glob.glob(f'{sys.argv[3]}/{n}-*.csv'):
        for l in list(open(f))[1:]:x=l.split(',');k=int(x[0]);P[n][k]=int(x[4] if int(x[1])<=25 else x[6])
K=sorted(k for k in P['cand'] if k in H and all(k in P[n] for n in N))
if sys.argv[1]=='missing':
    for k in K:
        J=sorted({P[n][k] for n in N})
        if len(J)>1:
            for j in J:
                if (k,j) not in C:print(f'{k},{j}')
    sys.exit()
for f in glob.glob(f'{sys.argv[3]}/more-*.csv'):
    for l in open(f):x=l.strip().split(',');C[int(x[0]),int(x[2])]=np.array(x[3:],float).reshape(G,3)
slope={}
for s,(lo,hi) in enumerate(STRETCH):
    for q in (0,1):
        A=np.concatenate([(c-c.mean(0))/V[k] for (k,j),c in C.items() if lo<=H[k]<=hi and k//5%2!=q]);slope[s,q]=np.linalg.lstsq(A[:,1:],A[:,0],rcond=None)[0]
def worth(k,j):
    c=C[k,j];s=next(i for i,(lo,hi) in enumerate(STRETCH) if lo<=H[k]<=hi);return (c[:,0]-c[:,1:]@slope[s,k//5%2]).mean()
print('player,to_come,boards,other_landing,percent_a_move,se,ci95')
for n in N[1:]:
    for lo,hi in ((13,100),)+STRETCH:
        J=[k for k in K if lo<=H[k]<=hi];d=[];o=0
        for k in J:
            a,b=P['cand'][k],P[n][k]
            if a==b:d.append(0);continue
            o+=1;x,y=worth(k,a),worth(k,b);m=np.mean([worth(k,j) for j in {P[z][k] for z in N}]);d.append((y-x)/m if m>0 else 0)
        d=100*np.array(d);se=d.std(ddof=1)/len(d)**.5;print(f'{n},{lo}-{hi},{len(d)},{o},{d.mean():.3f},{se:.3f},{1.96*se:.3f}')
