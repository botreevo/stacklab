# The app's chance of a perfect ten: ten-ending-4 and ten-careless-1, averaged

**Not for merging until the strengths are in.** The two networks and how they're combined are settled. The curves for the shown chance and luck's strengths are still being fitted: `ten-luck.js` here still has the curves of [`../ten-both`](../ten-both/README.md), and must not be used for the shown chance yet.

## What changes against `../ten-both`

One network file: `ten-ending-2` goes, `ten-careless-1` comes. The way round, the average, the count from 8 to come and the 16-bit format are the same.

| Network | File | sha256 |
|---|---|---|
| `ten-ending-4` | [`../ten-ending-4/ten-value-16.weights`](../ten-ending-4/ten-value-16.weights) | `6f6495e67e87e21756d814d076ebf6a7f1bb6d39b8dbe2831312c5ecd219e989` |
| `ten-careless-1` | [`ten-careless-1-16.weights`](ten-careless-1-16.weights) | `9b77f3a5bec0150fbcbf9d783adc16e89b42303d244e78d1eaa36d4d82100f4b` |

Both take the pieces to come on the clock's old scale of 340. Made by `tools/tenconvert.py IN OUT refit` and `tools/pack16.py`; the first network's file comes out the same byte for byte that way.

## Why these two

`ten-ending-2` is blind to overhangs: boards where the outer two columns are open together and the second is roofed over higher up. The strong player builds them on purpose, in a third of its games.

| | Tens with no search, 40,000 deals | Chance given up by its favourite landing | On overhangs | Mistakes missed | False alarms |
|---|---:|---:|---:|---:|---:|
| **These two** | **0.784 ± 0.005%** | **0.89%** | 1.2% | 6.1% | 8.8% |
| `ten-ending-4` alone | 0.763% | 0.92% | 1.2% | 6.3% | 9.4% |
| `ten-careless-1` alone | 0.761% | 1.00% | 1.3% | 6.6% | 8.6% |
| `../ten-both` | 0.741% | 1.77% | 4.4% | 8.9% | 11.4% |
| `ten-ending-2` alone | 0.700% | 7.4% | 25% | 20% | 16% |

Chance given up: 3,951 boards, a quarter each from strong play, overhangs, untidy play and wrecks, judged by a search four pieces deep that ends in another network's values. A mistake is a landing under 75% of the best.
