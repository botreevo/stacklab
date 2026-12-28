"""Boards tools/tenfooled.sh has already played on keep their results in another run of it with the same two players and tries. From training/.
  python3 tools/tenfooledkeep.py split DIR OLD...    after `tenfooled.py flag DIR ..`: DIR/new/boards.txt, the boards no OLD run played on
  python3 tools/tenfooledkeep.py join DIR OLD...     DIR/play-{E,C}-0.csv from the OLD runs' and DIR/new's play files, numbered as DIR/boards.txt"""
import sys,os,csv,glob
what,O,*old=sys.argv[1:]
def lines(f):return [l.strip() for l in open(f) if l.strip()]
want=lines(O+'/boards.txt');known={}
for d in old:
    for i,b in enumerate(lines(d+'/boards.txt')):known.setdefault(b,(d,i))
new=[b for b in want if b not in known]
if what=='split':
    os.makedirs(O+'/new',exist_ok=True);open(O+'/new/boards.txt','w').write(''.join(b+'\n' for b in new));print(len(want),'boards,',len(new),'new')
else:
    assert lines(O+'/new/boards.txt')==new
    for i,b in enumerate(new):known[b]=(O+'/new',i)
    for x in 'EC':
        at={};head=None
        for d in [*old,O+'/new']:
            for f in glob.glob(f'{d}/play-{x}-*.csv'):
                r=csv.reader(open(f));h=next(r);assert head in (None,h);head=h;g=h.index('game')
                for q in r:at.setdefault((d,int(q[g])//1000),[]).append(q)
        n={len(at[known[b]]) for b in want};assert len(n)==1,n
        w=csv.writer(open(f'{O}/play-{x}-0.csv','w'),lineterminator='\n');w.writerow(head)
        for i,b in enumerate(want):
            for q in at[known[b]]:q=list(q);q[g]=str(i*1000+int(q[g])%1000);w.writerow(q)
    print(len(want),'boards,',n,'games each')
