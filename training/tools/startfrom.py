"""A training state that plays as a given network, to go on training it when no state of its own was kept (a network made by a fit, say).
  python3 tools/startfrom.py TRAIN NET.bin SEED OUTDIR [WARM]     TRAIN: a src/pool.c program of the network's shape, without AVERAGE, HARD or SPREAD
Learner and playing network become NET, the optimiser starts empty, and WARM updates (200) at next to no rate fill it and leave the boards in mid-race, while
the network stays put. SEED deals the pieces. Writes OUTDIR/state.bin and training.csv, as tools/carry.py wants them. Give a searching TRAIN its PRUNER_NET."""
import os, subprocess, sys
from pathlib import Path
import numpy as np
train, net, seed, out = str(Path(sys.argv[1]).resolve()), Path(sys.argv[2]).read_bytes(), sys.argv[3], Path(sys.argv[4]); warm = int(sys.argv[5]) if len(sys.argv) > 5 else 200
out.mkdir(parents=True, exist_ok=True); n = len(net); run = lambda *a, rate: subprocess.run([train, *a], cwd=out, env={**os.environ, 'TRAIN_RATE': rate}, check=True, stdout=subprocess.DEVNULL)
run(seed, '4', rate='1e-20'); raw = bytearray((out / 'state.bin').read_bytes()); raw[:2 * n] = net * 2; raw[2 * n:4 * n] = bytes(2 * n); (out / 'state.bin').write_bytes(raw)
run('--resume', 'state.bin', str(warm), rate='1e-20'); raw = (out / 'state.bin').read_bytes(); a = np.frombuffer(net, '<f4')
for k, name in enumerate(('learner', 'player')):
    b = np.frombuffer(raw[k * n:(k + 1) * n], '<f4'); print(f'{name}: largest change {abs(b - a).max():.1e}')
for m in out.glob('model-*.bin'): m.unlink()
