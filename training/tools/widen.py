# Pads a network or correction that reads rows only (COLF=0, RESIDUAL=0) with zeros to the full shape, so that it can play beside full ones: python tools/widen.py IN OUT. It plays the same.
import sys,numpy as np
a=np.fromfile(sys.argv[1],'<f4');n=208+3864;d=a[n:n+448*64].reshape(448,64);r=a[n+448*64:n+448*64+4160];rest=a[n+448*64+4160:]
np.concatenate([a[:n],np.zeros(289*16,'<f4'),np.concatenate([d[:432],np.zeros((160,64),'<f4'),d[432:]]).ravel(),0*r,rest]).astype('<f4').tofile(sys.argv[2])
