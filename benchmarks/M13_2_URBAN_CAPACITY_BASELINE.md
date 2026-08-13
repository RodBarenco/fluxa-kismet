# M13.2 urban capacity baseline

- Date: 2026-08-09
- Engine/protocol: `0.25.0` / `0.26.0`
- Regional test: Lower Mesopotamia engineering pack, seed `4000`, 100
  interruptible annual advances

## Causal counterfactual

On the synthetic fixture after 20 years:

| Metric | Consumer active | Consumer neutralized |
|---|---:|---:|
| Aggregate attraction | 3,586,634 | 3,366,022 |
| Aggregate absorption | 2,860,650 | calculated in both branches |
| Aggregate congestion | 443,519 | calculated in both branches |

The ablation disables only the attraction consumer. Both physical states remain
bounded and both branches retain living populations.

## Regional 100-year result

| Metric | M13.1 observation-only | M13.2 causal |
|---|---:|---:|
| Final population | 117,487 | 118,052 |
| Wall time | 34.72 s | 35.38 s |
| Profiled session time | 31.751484 s | 32.434063 s |
| Persistent-prominence phase | 0.652423 s | 0.638427 s |

The `+565` population difference is emergent: migration itself remains
conserved, but redistribution changes later local food, mortality and fertility
conditions. This is a mechanism check, not historical calibration.

## ABI observation cost

After 1,000 warm-up and 200,000 measured exchanges on the synthetic fixture,
operation 51 layout v3 produced a `1,185 B` frame at `14,283/s`, with mean
latency `70.012 us`. The projection remains cached by tick.

## Correctness

- absorption and congestion remain independently bounded;
- density creates no congestion without a capacity gap;
- the consumer has a one-tick lag;
- C ABI layout v3 and cross-process replay pass;
- regional population conservation is checked every year.
