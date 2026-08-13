# ADR 0032: Regional kernel acceleration boundary

- Status: Proposed
- Date: 2026-08-09

## Context

The 1,080-cell Lower Mesopotamia engineering replay moved the dominant cost
away from the persistent C ABI and into interpreted annual loops over physical,
demographic, group and relational state. Sparse adjacency indexes and omission
of causally isolated zero-state cells reduce unnecessary work, but a 1,200-year
regional validation still exposes a scale boundary.

`std.libv` provides native vector fill, copy, arithmetic and reduction-shaped
primitives. `std.flxthread` provides concurrency, but Fluxa thread `Block`
instances are isolated; the present mutable Blocks therefore cannot simply be
shared among workers.

## Decision

Acceleration will preserve the existing equations, annual causal order and
integer conservation contracts. Work proceeds in measured stages:

1. keep geography sparse and index mobility by cell;
2. reshape hot state as structure-of-arrays and benchmark native vectorizable
   reset, copy and aggregation kernels;
3. introduce a purpose-built native batch kernel only where `libv` cannot
   express the branch-heavy operation without repeated interpreter crossings;
4. consider threads only after the state can be partitioned into cell shards,
   with immutable annual inputs, local output buffers and a fixed-order merge.

Parallel execution must reproduce the single-thread causal checksum exactly.
No approximate neighbor budget, unordered floating-point reduction, concurrent
mutation of shared population, or change to model coefficients is permitted as
a performance optimization.

## Consequences

`libv` is a candidate optimization, not an automatic solution for every loop.
Threads are deferred until ownership and reduction rules are explicit. Each
stage requires a same-pack benchmark plus equality of yearly checkpoints,
group conservation, settlement relations and final checksums against the
single-thread reference.
