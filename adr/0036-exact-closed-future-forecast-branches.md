# ADR 0036 — Exact closed-future forecast branches

- Status: Accepted; implemented first resolution
- Date: 2026-08-09

## Context

Hosts need to inspect a possible state 100, 101, 253, or any other number of
ticks ahead without mutating the interactive session. The forecast must be
exactly equivalent to the ordinary annual transition, not a surrogate or a
second set of formulas.

The current transition is nonlinear, stateful, thresholded, and coupled. Tick
`t + 1` consumes physical and social state produced at tick `t`, while random
draws are keyed by tick. No general closed form or sublinear temporal jump has
been demonstrated.

## Decision

An exact forecast oracle is a disposable branch runtime loaded from the same World
Pack and seed. It calls the same `Session.advance` implementation as the
interactive session. The first resolution supports a closed future from the
initial World-Pack state: no commands, events, or external parameter changes
are assumed after initialization.

The primary runtime is never advanced by the forecast tool. Because C ABI v1
allows one embedded runtime per host process, each branch owns a separate
short-lived process. Protocol operation 45 exposes a read-only causal
fingerprint. Verification runs one process with `advance(N)` and another with
N calls to `advance(1)`, then compares tick,
population, settlement count, and every implemented subsystem checksum.

Protocol revision is excluded from causal equality because request grouping
changes revision count without changing simulated history.

## Consequences

- Forecast-oracle horizons are arbitrary and exact under the declared
  closed-future contract, but this is not yet a fast-forward claim.
- The batched host request removes C ABI round trips but still evaluates every
  causally dependent tick; it is not yet a sublinear temporal algorithm.
- Several horizons from the same origin share one trajectory prefix. The exact
  transition-count cost is `max(n_i)` instead of `sum(n_i)`; this amortized
  acceleration is implemented by the comma-separated series runner.
- Forecasts from a live non-initial state require canonical checkpoint import
  or replay of the complete accepted input log before they can be claimed.
- Later native kernels may accelerate the transition, but must remain equal to
  the tick-by-tick oracle at yearly checkpoints and final typed buffers.
- Approximate surrogate forecasts, if added, require a separate API and must
  report uncertainty; they can never use the exact-forecast name.
