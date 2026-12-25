"""python3 tools/pack16.py IN.weights OUT.weights: a WTCK file of app/export.py in 16-bit numbers (version 2): each array is one float32, its unit, and int16 weights, weight = unit x number. app-luck/ten-luck.js reads both."""
import os,struct,sys
import numpy as np
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))+'/../app')
from export import read,NAMES
with open(sys.argv[2],'wb') as f:
    f.write(b'WTCK'+struct.pack('<II',2,12))
    for n,a in zip(NAMES,read(sys.argv[1])):
        u=np.float32(abs(a).max()/32767);f.write(struct.pack('<I',len(n))+n.encode()+struct.pack('<I',a.ndim)+struct.pack(f'<{a.ndim}I',*a.shape)+u.tobytes()+np.rint(a/u).astype('<i2').tobytes())
