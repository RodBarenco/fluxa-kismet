# M12 exact closed-future forecast-oracle baseline

- Date: 2026-08-09
- Runtime: pinned project `libfluxa_cabi.so`
- Forecast contract: same World Pack, seed, formulas, and no external inputs
- Equality surface: protocol operation 45, 15 causal fields

## Correctness

The forecast path calls `advance(N)` once in an isolated runtime process. The
reference path opens another isolated process and calls `advance(1)` N times.
Protocol revisions are intentionally excluded; every causal fingerprint field
must be identical.

| World Pack | Seed | Ticks | Forecast population | Result |
|---|---:|---:|---:|---|
| `synthetic-minimal` | 918273 | 100 | 2,148 | exact |
| `synthetic-minimal` | 918273 | 101 | 2,150 | exact |
| `synthetic-minimal` | 918273 | 253 | 2,807 | exact |
| `lower-mesopotamia-engineering` | 4000 | 100 | 111,470 | exact |

The regional run also matched 12 settlements and all climate, simulation,
group, knowledge, capability, settlement-relation, multigroup-relation,
leadership, legitimacy, capital, and world checksums.

## Timing

Measurements before raising the AST pool cap from 24,576 to 32,768:

| World Pack | Ticks | `advance(N)` | N × `advance(1)` | Ratio |
|---|---:|---:|---:|---:|
| `synthetic-minimal` | 100 | 952.798 ms | 938.842 ms | 0.985× |
| `synthetic-minimal` | 101 | 959.055 ms | 1,011.796 ms | 1.055× |
| `synthetic-minimal` | 253 | 2,549.422 ms | 2,611.525 ms | 1.024× |
| `lower-mesopotamia-engineering` | 100 | 18,120.697 ms | 18,144.612 ms | 1.001× |

The grouped request is therefore an exact forecast interface, but not yet a
meaningful simulation speedup. C ABI exchange overhead is negligible beside
the coupled annual transition.

## Current boundary

- Forecasting from an already-running interactive state still needs canonical
  checkpoint import or complete input-log replay.
- Stateful nonlinear feedback and tick-keyed random draws prevent an unproven
  direct jump from being called exact.
- Native phase kernels can accelerate each transition while retaining the same
  tick semantics. Algebraic skipping is allowed only for a subsystem whose
  closed form and cross-subsystem independence have both been proven.
- Approximate surrogate prediction must use a distinct API and report error and
  uncertainty.

## Shared-prefix series

The runner accepts comma-separated horizons and advances only the difference
between consecutive sorted checkpoints. For horizons `100,101,253`, independent
runs require `454` transitions; the shared series requires `253`. Therefore the
exact transition-count speedup is:

`S = 454 / 253 = 1.794466...`

Measured after raising the AST pool cap:

| World Pack | Independent batch runs | Shared series | Measured ratio |
|---|---:|---:|---:|
| `synthetic-minimal` | 5,130.631 ms | 2,944.221 ms | 1.743x |

Every one of the 15 causal fingerprint fields and 30 checkpoint observations
at ticks 100, 101, and 253 was identical to its independent-run value. The
difference from the ideal ratio is process startup, observation, and
measurement noise.

The same shared-prefix series on `lower-mesopotamia-engineering` completed in
55,142.030 ms and returned:

| Tick | Population | Settlements | Simulation checksum |
|---:|---:|---:|---:|
| 100 | 111,470 | 12 | 33,758 |
| 101 | 111,505 | 12 | 10,865 |
| 253 | 115,833 | 12 | 3,337 |

This is an amortized acceleration for inspecting several points of one history.
It does not make a single previously unseen horizon sublinear in its tick count.

The canonical Mesopotamian validation grid uses horizons
`100,200,...,1200`. Independent origin runs require 7,800 transitions, while
one shared trajectory requires 1,200, for an exact transition-count speedup of
`6.5x` before process and observation overhead.
