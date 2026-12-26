"""A rows-only perfect-ten network (37,034 weights) as one with columns (51,898) that says the same: its columns' weights are nought. So networks of both shapes can play as one in one build.
python3 tools/rowsascolumns.py IN.bin OUT.bin"""
import sys,numpy as np
x=np.fromfile(sys.argv[1],'<f4');assert len(x)==37034;a=13*16+161*24;b=a+432*64
np.concatenate([x[:a],np.zeros(289*16,'<f4'),x[a:b],np.zeros(160*64,'<f4'),x[b:]]).tofile(sys.argv[2])
