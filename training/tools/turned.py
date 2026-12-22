"""Turn a file from src/agree.c round, left for right: turned.py p < positions, turned.py c < choices. For judging a left-well network on right-well boards."""
import sys
M=[0,1,3,2,5,4,6];mir=lambda s:''.join('%03x'%int(f'{int(s[i:i+3],16):010b}'[::-1],2) for i in range(0,60,3))
for l in sys.stdin:
  w=l.split()
  if sys.argv[1]=='p':print(w[0],w[1],M[int(w[2])],mir(w[3]))
  else:print(''.join(f' {w[i]} {w[i+1]} {mir(w[i+2])}' for i in range(0,len(w),3)))
