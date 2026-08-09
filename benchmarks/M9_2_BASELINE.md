# M9.2 surplus-supported capacity benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.15.0` / `0.16.0`
- World Pack/schema: `8.0.0` / `6.0.0`
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Surplus-supported capacity capital | 813 B | 5,861/s | 170.628 µs |

The Synthetic Minimal frame contains two settlement rows of 31 integer fields.
It exposes the food-flow source, nonagricultural and food-supportable labor,
social/political realization, exact worker-year allocation, five depreciating
stocks, six bounded effects, inclusion/concentration evidence, physical food
reserve, and dominant-settlement flag. Reading the frame applies no effect.

## Structural result in the Babylonia-inspired slice

After 300 deterministic annual ticks:

| Metric | Result |
|---|---:|
| Active settlement rows | 5 |
| Rows with positive current-flow surplus | 5 |
| Rows with positive productive-capital stock | 5 |
| Current net surplus | 11,077,507 kcal_thousands |
| Current supported investment | 302 worker-years |
| Final maximum productive effect | 96,236 ppm |
| Maximum productive effect observed over the run | 110,629 ppm |

For every row, supported labor is no greater than nonagricultural labor,
invested labor is no greater than food-supportable labor, and the five integer
allocations sum exactly to invested worker-years.

## Causal result

The same-seed 300-year capital-consumer ablation produced:

| Metric | Capacity returns active | Capital observed, returns disabled |
|---|---:|---:|
| Final population | 3,466 | 3,488 |
| Accumulated production | 5,025,635,387 | 4,960,785,834 |
| Accumulated deaths | 33,781 | 33,824 |

The surplus/capital checksum after the first tick is identical in both
branches. State continues accumulating in both; only its downstream returns are
neutralized. The active branch produces more, but does not mechanically maximize
final population because knowledge, settlement, trade, demographic, and
mortality histories also change.

## Boundary

These stocks are worker-years of organized capacity. They are not buildings,
land, water, timber, clay, metal, money, credit, tax revenue, military equipment,
or ownership. Physical capital remains unimplemented until its conserved
materials, construction, maintenance, decay, access, and control exist.
