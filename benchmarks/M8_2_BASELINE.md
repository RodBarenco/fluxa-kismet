# M8.2 local-legitimacy benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.12.0` / `0.13.0`
- World Pack/schema: `8.0.0` / `6.0.0` (unchanged)
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Local constituency legitimacy | 549 B | 16,394/s | 60.999 µs |

The frame contains two rows of twenty fields in the minimal fixture. It keeps
antecedents, costs, persistent legitimacy, downstream responses, and raw versus
effective political signals observable instead of compressing them into one
score. The 1,221 B capability-application state remained the widest frame and
measured 48.893 µs in the same run.

## Causal result in the Babylonia-inspired slice

The same-seed 300-year legitimacy-consumer ablation produced:

| Metric | Legitimacy feedback active | Raw political signals |
|---|---:|---:|
| Population | 3,092 | 3,178 |
| Accumulated production | 4,837,081,479 | 4,895,863,186 |
| Accumulated deaths | 32,564 | 32,987 |
| Maximum effective coordination | 502,307 ppm | 604,363 ppm |
| Maximum effective pressure | 392,191 ppm | 330,191 ppm |
| Maximum observed resistance | 370,263 ppm | 370,263 ppm |

Both branches calculate legitimacy observations. The neutral branch bypasses
only their political consumers by republishing raw coordination and pressure.
The equal resistance maximum confirms that source state remains observable;
the population, production, mortality, coordination, and pressure differences
confirm that the active feedback reaches physical history.

## Structural observation

At year 300 the active slice contained five local constituencies. Mean
legitimacy was `505,720` ppm, maximum autonomy loss `343,745` ppm, maximum
political inequality `164,428` ppm, and maximum current resistance `46,237`
ppm. Legitimacy differed across constituencies. No polity was created.
