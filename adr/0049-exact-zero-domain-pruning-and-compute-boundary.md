# ADR 0049 — Exact Zero-Domain Pruning and Measured Compute Boundary

- Status: Accepted; first zero-domain identities implemented
- Date: 2026-08-16
- Deciders: FK core
- Refines: ADRs 0032, 0034, 0047 and 0048

## Context

The population-group active closure proved that subsystem-specific execution
sets can remove work exactly. Extending the same spatial set to the entire
annual simulation, however, changed the Simulation and CenterProminence
checksums even when population observations remained equal. Connected empty
cells still evaluate biophysical potential and attraction and preserve place
memory. They are physically or historically active even when they contain no
people.

Optimization therefore needs phase measurements and mathematical identities,
not a global definition of dormancy.

## Decision

1. Engineering ABI operation 54 exposes an optional cumulative phase profile.
   Action 1 resets and enables it, action 0 reads it, and action 2 disables and
   clears it.
   The clock is never read while profiling is disabled, and enabling the
   observer must preserve every causal fingerprint.

2. Population-only work may return early where the input domain is exactly
   empty and the previous reset already established the output identity:

\[
L(0)=0,\qquad D(0)=0,\qquad M(0)=0
\]

   Labor skips allocation for a zero-person cell. Demography writes zero next
   cohorts, births and deaths without consuming a random draw. Migration skips
   pressure, destination and draw work when the post-demography population is
   zero.

3. The dense Simulation domain remains V_sim. Empty connected cells are not
   globally skipped while climate, hydrology, physical production potential,
   attraction or persistent prominence can read or write them.

4. A future Vulkan compute backend must retain the integer CPU path as the
   bit-identical oracle. Dense regular SoA phases are the first candidates;
   sparse graph, event and group branches remain CPU work until measured data
   justifies transfer and synchronization costs.

## Consequences

- Profiled and unprofiled forecasts are exactly equal at 100, 101 and 253 ticks.
- On the sparse six-cell fixture, the zero-domain identities materially reduce
  Simulation time. On Lower Mesopotamia all 180 simulation cells carry people,
  so these guards provide no expected saving and add only negligible branches.
- ACTIVE remains an observer, not a universal execution predicate.
- Profile values are diagnostic wall-clock microseconds, are runtime-dependent,
  and are not causal state or calibration evidence.
- Engine/protocol advance to 0.30.0 / 0.31.0.

## Alternatives Rejected

- Skipping all non-populated Simulation cells: rejected by exact checksum
  divergence in potential/attraction and CenterProminence memory.
- Accepting equal final population as equivalence: rejected because hidden
  state affects later trajectories.
- Moving all phases to compute at once: rejected because irregular sparse work
  can cost more in transfer and synchronization than it saves.
