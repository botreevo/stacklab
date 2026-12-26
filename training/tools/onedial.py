"""A dial network (one for every price on dying) with its price fixed for good, as a plain two-output network that src/selfprice.c trains without DIAL, both:MODEL.
python3 tools/onedial.py IN.bin OUT.bin [PRICE]     WIDTH=16, 51,898 weights. PRICE in points a life, 772496: what the record 10,000-piece player starts a race at."""
import sys, numpy as np
x = np.fromfile(sys.argv[1], '<f4'); price = float(sys.argv[3]) if len(sys.argv) > 3 else 772496; assert len(x) == 51898
u = 2 * np.log(price / 3600) / np.log(72e6 / 3600) - 1; dial = np.zeros(16); dial[0] = u; dial[1:10] = np.exp(-8 * (u - (np.arange(9) - 4) / 4) ** 2); dial[15] = 1
at = 13 * 16 + 161 * 24 + 289 * 16 + 592 * 64; d = x[at:at + 16 * 64].reshape(16, 64); one = dial @ d; d[:] = 0; d[15] = one; x.tofile(sys.argv[2])
