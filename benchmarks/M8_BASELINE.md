# M8 distributed-influence benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.10.0` / `0.11.0`
- World Pack/schema: `8.0.0` / `6.0.0` (unchanged)
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Influence state | 333 B | 31,429/s | 31.818 µs |
| Political causal input | 285 B | 55,452/s | 18.034 µs |

The 1,221 B capability-application state remained the widest and slowest frame
at 48.268 µs. The existing 20-field settlement relation buffer measured 33.450
µs, and the new political-input buffer remained below 20 µs. All measurements
use the canonical single-thread persistent C-to-Fluxa ABI path.

## Causal result in the Babylonia-inspired slice

The same-seed 300-year political-publication ablation produced:

| Metric | Political effects active | Political publication disabled |
|---|---:|---:|
| Population | 3,583 | 3,054 |
| Accumulated production | 5,108,198,280 | 5,002,423,200 |
| Accumulated deaths | 34,413 | 32,856 |
| Maximum political coordination | 542,086 ppm | 0 |
| Maximum imposition pressure | 296,014 ppm | 0 |

The active branch contains more person-years, so its larger raw death count is
not interpreted as a higher mortality rate. The independent coordination and
pressure channels both reach the physical simulation; neither is a direct
population multiplier.

At year 300 the slice had five influence sources, normalized influence sum
`999,998` ppm, centralization `323,490` ppm, and settlement source 3 as the
current maximum. No polity was created.
