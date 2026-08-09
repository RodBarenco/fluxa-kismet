# M9.0 conserved-group benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.13.0` / `0.14.0`
- World Pack/schema: `8.0.0` / `6.0.0`
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New and changed data-plane surfaces

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Group population state | 165 B | 17,333/s | 57.693 µs |
| Group-specific local legitimacy | 597 B | 14,228/s | 70.286 µs |

The group frame contains the two positive group/cell rows in Synthetic Minimal.
Each row exposes group identifier, origin cell, current cell, and conserved
population. Legitimacy layout 2 contains two rows of 22 fields with explicit
settlement, group, population, antecedents, costs, stock, responses, raw and
effective political signals.

## Conservation result in the Babylonia-inspired slice

After 300 deterministic annual ticks:

| Metric | Result |
|---|---:|
| Provenance groups | 6 |
| Positive group/cell rows | 6 |
| Cells containing multiple groups | 1 |
| Aggregate population | 3,135 |
| Sum of all group/cell populations | 3,135 |
| Active settlement/group legitimacy rows | 6 |

The fixture preserves its original 6,400-person initial population while
splitting the central cell between two synthetic provenance rows. Per-cell,
per-group, and global checks are exact integer invariants.

## Causal result

The same-seed 300-year legitimacy-consumer ablation produced:

| Metric | Group legitimacy active | Raw political signals |
|---|---:|---:|
| Population | 3,135 | 3,178 |
| Accumulated production | 4,846,842,837 | 4,895,863,186 |
| Accumulated deaths | 32,741 | 32,987 |
| Maximum effective coordination | 564,060 ppm | 604,363 ppm |
| Maximum effective pressure | 374,028 ppm | 330,191 ppm |
| Maximum observed resistance | 261,795 ppm | 261,795 ppm |

Both branches retain group composition and calculate the same resistance
source state. Only the downstream legitimacy consumers are neutralized.

