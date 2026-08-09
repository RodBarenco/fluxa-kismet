# M7.2 causal-social benchmark baseline

- Date: 2026-08-09
- Engine/protocol: `0.9.0` / `0.10.0`
- World Pack/schema: `8.0.0` / `6.0.0` (unchanged from M7.1)
- Runtime: single thread, persistent C ABI runtime
- Sample: 200,000 exchanges after 1,000 warm-up exchanges

## New data-plane surface

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Social causal inputs (six cells) | 285 B | 57,172/s | 17.491 µs |
| Settlement relations (20 fields) | 309 B | 30,725/s | 32.547 µs |

The complete M7.2 run also measured all earlier operations. They remained in the
same engineering range as [M7_1_BASELINE.md](M7_1_BASELINE.md); the slowest
existing wide frame was the 1,221 B application state at 48.353 µs.

## New causal result

The same-seed 5,650-year social ablation produced:

| Metric | Social active | Consumers disabled |
|---|---:|---:|
| Population | 124 | 122 |
| Accumulated production | 3,119,899,871 | 2,716,145,332 |
| Accumulated deaths | 21,654 | 19,454 |
| Maximum cooperation | 305,197 ppm | 0 |
| Maximum insecurity | 275,000 ppm | 0 |

Raw death totals are higher in the active branch because its population history
contains more person-years; they are not interpreted as a mortality rate.

The official seed `918273` replay now reaches population `87`, whereas M7.1
reached `83`. This is a new downstream consequence, not a repeated preserved
metric. The replay completed in 17.02 seconds with peak RSS of 105,548 KiB;
simulation, knowledge, capability, and relation checksums were `12500`, `45317`,
`17452`, and `1672`.
