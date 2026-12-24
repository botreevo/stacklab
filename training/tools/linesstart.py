"""Gives a network that counts pieces the inputs for lines left (LINESLEFT=1 in src/net.h): python3 tools/linesstart.py OLD.bin NEW.bin
Their weights start at 0, so in the app's 130-line game it plays exactly as OLD does with LEFTOVER=84."""
import sys, numpy as np
w = np.fromfile(sys.argv[1], '<f4'); assert len(w) == 51898
at = 13 * 16 + 161 * 24 + 289 * 16 + (18 * 24 + 10 * 16 + 16) * 64
np.concatenate([w[:at], np.zeros(18 * 64, '<f4'), w[at:]]).tofile(sys.argv[2])
