#!/usr/bin/env python3
"""Fit each network's values to the points really scored after, from src/cohort.c's output, for CALIBRATED=1.

  python3 tools/cohort.py RECORDS.csv ... > calibration.txt

A line a network: its slope, then what to add at 1, 5, 10, 20, 40, 80, 160, 240 and 340 pieces left, straight lines between.
Errors on stderr resample races."""
import sys, numpy as np
K = np.array([1, 5, 10, 20, 40, 80, 160, 240, 340])
D = np.concatenate([np.loadtxt(f, delimiter=',') for f in sys.argv[1:]]); race, left, real, V = D[:, 0].astype(int), D[:, 1], D[:, 2], D[:, 3:]
_, race = np.unique(race, return_inverse=True); R = race.max() + 1
k = np.clip(np.searchsorted(K, left, 'right') - 1, 0, len(K) - 2); t = (left - K[k]) / (K[k + 1] - K[k]); H = np.zeros((len(left), len(K))); i = np.arange(len(left)); H[i, k] = 1 - t; H[i, k + 1] = t
w = 1 / np.maximum(left, 5)  # what is still to come varies about in proportion to the pieces left
for j in range(V.shape[1]):
    X = np.c_[V[:, j], H]; A = np.zeros((R, X.shape[1], X.shape[1])); B = np.zeros((R, X.shape[1])); np.add.at(A, race, X[:, :, None] * X[:, None, :] * w[:, None, None]); np.add.at(B, race, X * (w * real)[:, None])
    c = np.linalg.solve(A.sum(0), B.sum(0)); print(' '.join(f'{x:.4f}' for x in c)); g = np.random.default_rng(0); b = []
    for _ in range(200): m = np.bincount(g.integers(0, R, R), minlength=R); b.append(np.linalg.solve(np.tensordot(m, A, 1), m @ B))
    e = np.std(b, 0); d = real - V[:, j]; print(f'network {j + 1}: slope {c[0]:.3f} +- {e[0]:.3f}; real minus predicted, by pieces left: ' + ', '.join(f'{lo}-{hi} {d[(left > lo) & (left <= hi)].mean():+.0f}' for lo, hi in zip(K[:-1], K[1:])), file=sys.stderr)
