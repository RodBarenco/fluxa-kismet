# M9.3 population-specific life-course labor baseline

- Date: 2026-08-09
- Engine/protocol: `0.16.0` / `0.17.0`
- World Pack/schema: `9.0.0` / `7.0.0`
- Formula: `fk-formulas-m9-life-course-labor/1.0.0`
- Runtime: persistent single-thread Fluxa C ABI

## Causal validation

- Synthetic initial population: `1,600` people.
- One-year child effective capacity: `56` worker-equivalents.
- One-year elder effective capacity: `32` worker-equivalents.
- One-year care capacity: `120` worker-equivalents.
- Babylonia-inspired 600-year final population: `2,138` from `6,400` initial.
- Deterministic 5,650-year final population: `84`.
- Cross-process snapshot, causal checksums, World-Pack ID renaming, labor
  identity, population bound, profile heterogeneity, and C ABI replay passed.

The fixture coefficients are synthetic class-D priors. These results validate
implementation and sensitivity, not historical calibration or welfare.

## C ABI measurement

Operation 26 labor layout v3 returns 11 integers per cell:

```text
cell, effective_total, agriculture, market, knowledge, administration,
other, care, child_capacity, elder_capacity, material_condition_ppm
```

| Buffer | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| Labor life-course state | 861 B | 19,978/s | 50.056 us |

The larger response and lower throughput relative to layout v2 are expected:
the buffer grew from seven to eleven fields per cell. It remains far above the
intended host interaction rate; simulation-step cost, not ABI exchange, is the
current optimization target.

