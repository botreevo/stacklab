"""The threaded trainer against the ordinary one. usage: threads.py ONE_THREAD_TRAINER FOUR_PART_TRAINER
The first update must play and score as with one thread, and the weights must not depend on how many threads run."""
import os, subprocess, sys, tempfile
from pathlib import Path

def run(trainer, threads):
    d = Path(tempfile.mkdtemp())
    subprocess.run([Path(trainer).resolve(), '1', '12'], cwd=d, check=True, stdout=subprocess.DEVNULL, env={**os.environ, 'OMP_NUM_THREADS': str(threads)})
    first = (d / 'training.csv').read_text().splitlines()[1].split(',')
    return first[:1] + first[2:], (d / 'model-12.bin').read_bytes()  # without the seconds

plain, parts = run(sys.argv[1], 1), [run(sys.argv[2], n) for n in (1, 3, 4)]
assert all(p[0] == plain[0] for p in parts), 'the first update plays differently'
assert len({p[1] for p in parts}) == 1, 'the weights depend on the number of threads'
print('threads: same play, same weights')
