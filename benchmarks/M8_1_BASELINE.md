# M8.1 interaction-scaling benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.11.0` / `0.12.0`
- World Pack/schema: `8.0.0` / `6.0.0` (unchanged)
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Settlement relations v2 | 333 B | 26,932/s | 37.130 µs |
| Settlement interaction state | 237 B | 37,069/s | 26.977 µs |

The relation buffer grew from 20 to 22 public fields per row to expose raw
contact intensity and pair pace. The separate settlement buffer exposes
population, area, density, geographic reach, local interaction intensity, and
pace without requiring the host to reconstruct the model. The widest existing
frame remained the 1,221 B capability-application state at 49.687 µs.

## Causal result in the Babylonia-inspired slice

The same-seed 300-year interaction-consumer ablation produced:

| Metric | Interaction effects active | Neutral interaction inputs |
|---|---:|---:|
| Population | 3,178 | 3,583 |
| Accumulated production | 4,895,863,186 | 5,108,198,280 |
| Accumulated deaths | 32,987 | 34,413 |
| Knowledge checksum | 4,110 | 57,629 |
| Influence checksum | 6,145 | 23,463 |
| Maximum cooperation | 709,073 ppm | 864,901 ppm |

The result is deliberately not a direct urban-population bonus. Contact and
pace alter trust memory, positive and negative relational signals, knowledge
adoption, and leadership support. Their downstream balance can therefore help
or hurt population depending on the conditions produced by the simulation.
Raw deaths are not compared as mortality rates because the branches contain
different populations and person-years.

## Structural observation

At year 300 the five settlements all deviated from the old linear area rule.
Their pace ranged from `786,668` to `1,051,678` ppm and maximum pair contact was
`691,390` ppm. These are endogenous consequences of population, sublinear area,
local density, accessibility, trade, and migration; they are not settlement
class constants.
