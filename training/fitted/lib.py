import ctypes, os, subprocess, pathlib
import numpy as np
from concurrent.futures import ThreadPoolExecutor
here = pathlib.Path(__file__).resolve().parent
so = here / 'exact.so'
if not so.exists() or so.stat().st_mtime < (here / 'exact.c').stat().st_mtime:
    tmp = here / f'exact.{os.getpid()}.so'  # renamed into place, so parallel jobs never load half a file
    subprocess.run(['gcc', '-std=gnu11', '-O3', '-march=native', '-fopenmp-simd', '-shared', '-fPIC',
                    '-DWIDTH=32', '-DCAP=100', '-DSLIDING=0', here / 'exact.c', '-lm', '-o', tmp], check=True)
    tmp.rename(so)
C = ctypes.CDLL(str(so))
C.setup()
C.expand.restype = ctypes.c_long
ptr = lambda a: a.ctypes.data_as(ctypes.c_void_p)

def population(model, seed, want, gap):
    a, b = (np.zeros((want, 15), np.uint16) for _ in range(2))
    C.population(str(model).encode(), ctypes.c_uint(seed), want, gap, ptr(a), ptr(b))
    return a, b

def expand(boards):
    """All legal placements of all 7 pieces: child boards, points, topped-out flags, group starts."""
    boards = np.ascontiguousarray(boards, np.uint16); cap = len(boards) * 400
    child = np.empty((cap, 15), np.uint16); r = np.empty(cap, np.float32)
    dead = np.empty(cap, np.uint8); start = np.empty(len(boards) * 7 + 1, np.int64)
    n = C.expand(ptr(boards), len(boards), ctypes.c_long(cap), ptr(child), ptr(r), ptr(dead), ptr(start))
    assert n >= 0
    return child[:n].copy(), r[:n].copy(), dead[:n].astype(bool), start

def exact(boards, n, fast=1, threads=4):
    boards = np.ascontiguousarray(boards, np.uint16); out = np.zeros(len(boards)); size = max(1, min(500, len(boards) // 16))
    def run(i):
        part = boards[i:i + size]; o = np.zeros(len(part))
        C.exact(ptr(part), len(part), n, fast, ptr(o)); out[i:i + size] = o
    with ThreadPoolExecutor(threads) as pool: list(pool.map(run, range(0, len(boards), size)))
    return out
