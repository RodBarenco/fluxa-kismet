# ADR 0034: Exact native integer causal kernels

- Status: Proposed
- Date: 2026-08-09

## Context

Sparse indexes and removal of repeated scans materially improve Fluxa Kismet,
but the regional profile shows that scalar interpreter dispatch dominates
life-course labor, demography and migration. Future capture, coercion, health,
diplomacy and larger worlds would multiply that cost.

`std.libv` is effective for continuous float vectors but does not preserve the
authoritative integer element contract. Generic FFI maps arrays as byte buffers,
so it cannot efficiently exchange fixed-point i32/i64 state without packing.
Threads would parallelize interpreter overhead before solving data ownership
and deterministic reduction.

## Decision

The current Fluxa implementation remains the executable reference. A future
runtime library will expose typed integer **spatial** batch kernels over
Structure-of-Arrays inputs and caller-owned output buffers. One invocation may
process many cells of one subsystem, but it processes exactly one causal tick.
The first kernel is life-course labor; later candidates are demography and
origin-local migration choice.

Temporal batching is forbidden. `Session.advance(steps)` remains a Fluxa loop
over individually committed ticks, and the engine must be able to stop after
every `advance(1)`. Between ticks, a host may inspect state, submit commands,
change authorized scenario inputs, save a snapshot, branch a simulation,
render a game frame, hot-reload behavior or close the session. No native kernel
may privately advance several years or conceal intermediate state.

Every native operation must preserve:

1. integer width, division direction and multiplication order;
2. cohort remainder assignment and RNG coordinates;
3. annual read-before-write boundaries;
4. origin-order reduction for food and migration;
5. population, food and group conservation;
6. every yearly causal checksum produced by the reference backend.
7. the same command/input boundary before and after every individual tick.

The backend is selectable. Differential tests run interpreted and native paths
from the same snapshot and compare all output buffers, not only final totals.
Native output is rejected on the first mismatch. Parallel shards are considered
only after the serial native kernel passes this contract.

## Consequences

New causal systems must use sparse active sets and declare their asymptotic
cost. Dense all-pairs work is forbidden unless the active set is explicitly
bounded. Slow processes may be designed with a documented multiyear cadence,
but existing annual equations will not be rescheduled as an optimization.

This requires a runtime extension capable of receiving and returning typed
integer arrays without float conversion or byte packing. Until it exists,
algorithmic improvements continue in Fluxa and all benchmarks use a persistent,
exactly terminated runtime.

The 100-year benchmark invokes `advance(1)` one hundred times. It is a repeated
interactive-tick test, not authorization for an indivisible 100-year call.
