# Do two builds of src/goal.c forecast the same count of Tetrises, on 400 boards from as many games? python3 tests/goal.py PLAIN OTHER [POINTS OWN]
# With a points network and its own games: do they agree about the formula, which is that network's forecast?
# A clock kept from another board once put the fast build 2.4 Tetrises out, and nothing noticed. Rounding to 16 bits costs under .01.
import subprocess,sys
F='models/win/forecast-130-tetris-record.bin';B='tests/goal-boards.bin'
A=[sys.argv[3],sys.argv[4],'-'] if len(sys.argv)>3 else ['-','-',F]
def means(goal):
    out=subprocess.run([goal,'check',*A,B,'400'],check=True,capture_output=True,text=True).stdout.splitlines();assert len(out)==400
    return [sum(i*float(p) for i,p in enumerate(l.split(','))) for l in out]
a,b=map(means,sys.argv[1:3]);worst=max(abs(x-y) for x,y in zip(a,b));good=worst<.05 # a nan fails too
print(f"{sys.argv[2]}: {'the formula' if len(sys.argv)>3 else 'the forecast'} is at most {worst:.4f} Tetrises from the plain build's, over 400 boards from {min(a):.1f} to {max(a):.1f}{'' if good else '. FAILED: over .05'}");sys.exit(not good)
