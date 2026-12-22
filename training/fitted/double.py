"""fitted.py with two networks a depth, on boards from different races. A label takes the placement one of them
prefers and the value the other gives it, so a placement is not preferred for the same error that then inflates it.
usage: double.py SEED --depth 20     saves double-SEED-{a,b}-N.pt; both together play as double-SEED"""
import argparse
from fitted import *

if __name__ == '__main__':
    p = argparse.ArgumentParser(); p.add_argument('seed', type=int); p.add_argument('--depth', type=int, default=20); p.add_argument('--threads', type=int, default=4)
    p.add_argument('--first', type=int, default=1); p.add_argument('--boards', type=int, default=56000); p.add_argument('--epochs', type=int, default=20); a = p.parse_args()
    torch.set_num_threads(a.threads); torch.manual_seed(a.seed); rng = np.random.default_rng(a.seed); N = a.boards; t = time.time(); side = []
    for k, f in enumerate(('race.npz', 'race1.npz')):
        z = np.load(D / f); base = np.concatenate([z['normal'][rng.permutation(len(z['normal']))[:N // 2]], z['disrupted'][rng.permutation(len(z['disrupted']))[:N // 4]]])
        net = Position(); side.append(dict(net=net, base=base, C=Children(base), name='ab'[k]))
        if a.first > 1: net.load_state_dict(torch.load(D / f"double-{a.seed}-{'ab'[k]}-{a.first - 1}.pt"))
    old = [copy.deepcopy(x['net']) if a.first > 1 else None for x in side]
    def label(c, own, other):
        q = c.q(own)
        if own is None: return c.label(q)
        i = np.array([s + q[s:e].argmax() for s, e in zip(c.start[:-1], c.start[1:])]); v = c.reward[i].copy(); live = np.flatnonzero(~c.dead[i])
        v[live] += predict(other, c.child[i[live]]); return v.reshape(-1, 7).mean(1)
    for n in range(a.first, a.depth + 1):
        for k, x in enumerate(side):
            own, other = old[k], old[1 - k]; y = label(x['C'], own, other); fit(x['net'], x['base'], y, a.epochs, a.seed * 1000 + 2 * n + k)
            more = x['C'].picks(x['C'].q(x['net']), rng, N // 4); yp = label(Children(more), own, other); e = predict(x['net'], more) - yp
            loss = fit(x['net'], np.concatenate([x['base'], more]), np.r_[y, yp], a.epochs // 2, a.seed * 1000 + 500 + 2 * n + k, lr=1e-3)
            torch.save(x['net'].state_dict(), D / f"double-{a.seed}-{x['name']}-{n}.pt")
            print(json.dumps(dict(n=n, net=x['name'], train_rmse=round(loss, 2), picked_bias=round(float(e.mean()), 2), seconds=round(time.time() - t))), flush=True)
        old = [copy.deepcopy(x['net']) for x in side]
