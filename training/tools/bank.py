"""The bank of near-death boards inside a resume file from src/selfprice.c (no DIAL), as "distance,rows" lines for BANK_BOARDS.
usage: bank.py RESUME OUT.txt     The bank is the last thing in the file. Each shelf's boards get its nearest distance."""
import sys,numpy as np
raw=open(sys.argv[1],'rb').read();size=4*2048*40+16+68*(200*40+4)+4*100;size=(size+3)//4*4+4;size=(size+7)//8*8+8 # boards, filled, paths, hunters, luck, hunted
at=len(raw)-size;rows=np.frombuffer(raw,'<u2',4*2048*20,at).reshape(4,2048,20);filled=np.frombuffer(raw,'<i4',4,at+4*2048*40)
assert ((0<filled)&(filled<=2048)).all() and rows.max()<1024,'not where the bank should be'
with open(sys.argv[2],'w') as f:
    for k,n in enumerate(filled):
        assert rows[k,:n].any(1).all()
        for r in rows[k,:n]:f.write(f'{(1,11,26,61)[k]},'+''.join(f'{x:03x}' for x in r)+'\n')
print('bank shelves',*filled)
