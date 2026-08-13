# M13.1 network fringe and prominence baseline

- Date: 2026-08-09
- Engine/protocol: `0.24.0` / `0.25.0`
- Runtime: project-pinned `fluxa` and `libfluxa_cabi.so`
- Regional test: Lower Mesopotamia engineering pack, seed `4000`, 100
  interruptible annual advances

## Regional cost

| Metric | Result |
|---|---:|
| Final population | 117,487 |
| Wall time | 34.72 s |
| Profiled session time | 31.751484 s |
| Persistent-prominence phase | 0.652423 s |
| Prominence share of profiled time | 2.05% |

The population and causal simulation checksum remained `117487` and `33898`
on the pre-consumer trajectory. M13.1 is intentionally observational: this
measurement isolates the cost of retaining historical prominence without
claiming a demographic improvement.

## ABI observation cost

Operation 51 layout v2 was measured after nine synthetic-pack ticks, with
1,000 warm-up and 200,000 measured persistent-runtime exchanges:

| Buffer | Frame | Throughput | Mean latency |
|---|---:|---:|---:|
| Agglomeration spatial v2 | 1,041 B | 16,047/s | 62.315 us |

The settlement–cell accessibility projection is cached by tick. Repeated map
reads serialize the cached state; advancing a tick invalidates it naturally.

## Correctness gates

- core + fringe + dispersed = exactly 1,000,000 ppm per cell;
- raw, persistent and independent-center signals remain bounded;
- batch and tickwise fingerprints, now including prominence, match exactly at
  100, 101 and 253 ticks;
- C ABI layout and cross-process replay pass;
- every test process is run under timeout/group cleanup.
