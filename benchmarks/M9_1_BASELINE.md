# M9.1 directed-multigroup benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.14.0` / `0.15.0`
- World Pack/schema: `8.0.0` / `6.0.0`
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Directed multigroup relations | 573 B | 8,313/s | 120.299 µs |

The Synthetic Minimal frame contains two directed rows, one for each ordering
of its two living groups. Every row has 21 integer fields: identities,
populations, physical exposure, contextual observations, group food stress,
five independent relation stocks, two aggregates, and observation/origin flags.
The ABI is a state view and does not apply a second causal effect.

## Structural result in the Babylonia-inspired slice

After 300 deterministic annual ticks:

| Metric | Result |
|---|---:|
| Living provenance groups | 6 |
| Directed group pairs | 30 |
| Physically exposed pairs | 30 |
| Same-origin directed pairs | 2 |
| Pairs with cooperation and rivalry simultaneously | 28 |
| Maximum effective cooperation | 444,437 ppm |
| Maximum effective rivalry | 152,926 ppm |
| Aggregate and conserved group population | 3,488 |

The model does not infer neutrality from a missing or zero relation and does
not create factions, rebels, peoples, religions, cultures, leaders, or polities.

## Causal result

The same-seed 300-year multigroup-consumer ablation produced:

| Metric | Multigroup feedback active | State observed, feedback disabled |
|---|---:|---:|
| Final population | 3,488 | 3,135 |
| Accumulated production | 4,960,785,834 | 4,846,842,837 |
| Accumulated deaths | 33,824 | 32,741 |

The multigroup relation checksum after the first tick is identical in both
branches. Only its downstream cooperation/rivalry publication is disabled, so
the later divergence demonstrates causal closure rather than a changed seed or
changed initial observation. Production remains capped by the World Pack's
physical potential and conserved food path.
