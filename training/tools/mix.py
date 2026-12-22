"""Average the weights of networks of one shape. usage: mix.py OUT MODEL[*WEIGHT] [MODEL[*WEIGHT] ...]

Weights default to 1 and are scaled to sum to 1. Models are the raw float32 files that eval and race read.
"""
import sys,numpy as np
def mix(parts):
    total=0;scale=sum(w for _,w in parts)
    for path,w in parts:total=total+np.fromfile(path,'<f4').astype('f8')*(w/scale)
    return total.astype('<f4')
if __name__=='__main__':
    parts=[(p.split('*')[0],float(p.split('*')[1]) if '*' in p else 1.) for p in sys.argv[2:]]
    mix(parts).tofile(sys.argv[1])
