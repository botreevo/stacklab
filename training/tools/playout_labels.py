# playouts + boards -> one line a landing of positions with a rival: race id, left, k, candidate, points, search value, before, after, then sums over halves of the playouts at 3 and 10 pieces
import sys,csv
play,boards,seed=sys.argv[1:4];A={}
for r in csv.reader(open(play)):
    if len(r)==16 and int(r[6])>1:
        h=int(r[9])%2;v=A.setdefault((int(r[0]),int(r[7])),[0,0,0,0]);v[h]+=float(r[11]);v[2+h]+=float(r[12]);v.append(1) if False else None
        A[int(r[0]),int(r[7]),'n']=int(r[9])+1
for r in csv.reader(open(boards)):
    k=(int(r[0]),int(r[4]))
    if k in A:
        n=A[k+('n',)]//2;print(seed,r[1],r[0],r[2],r[4],r[6],r[5],r[7],r[8],*('%.2f'%(x/n) for x in A[k]),sep=',')
