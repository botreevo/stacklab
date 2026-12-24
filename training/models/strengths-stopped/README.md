# One network, many strengths: a training stopped on purpose

Stopped at a save point on 24 December, 07:46 UTC, after 27,217 of 48,000 updates (57%, about 3 hours on one core). It wasn't failing. The ordinary 100-piece game is leaving the app's next version, so nothing would use it.

- **It was never tested.** The [planned check](../../PLAN.md) against the untrained mix wasn't run, so nothing is known about whether it plays better. The two short trials in [`strengths-trial`](../strengths-trial) are the only results.
- **To carry on:** `models/strengths-stopped/run.sh DIR`, from `state`. Resuming gives the same network, bit for bit, as never stopping. About 2.3 hours are left.
