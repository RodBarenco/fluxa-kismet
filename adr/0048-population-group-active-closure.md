# ADR 0048 — Exact Population-Group Active Closure and Full-Grid Oracle

- Status: Accepted; first subsystem implemented
- Date: 2026-08-16
- Deciders: FK core
- Refines: ADR 0047
- Related: ADR 0046; FK_SPATIAL_SCALE_ACTIVE_CELLS_AND_VALIDATION_CHECKPOINTS.md

## Context

The first M14.1 experiment refreshed a global activity proxy and still scanned
every simulation cell with conditional skips. It was slower because it paid for
marking and branching without removing the scans. The benchmark also mixed
three different cardinalities:

\[
|V_{world}|,\qquad |V_{sim}|,\qquad |A_t|
\]

V_world is every World Pack cell. V_sim is the static prepared simulation
substrate. A_t is a subsystem-specific causal execution set. They are not
interchangeable.

## Decision

1. Each subsystem owns an exact read/write closure. The population-group
   closure for tick \(t\) is:

\[
G_t=\{c\mid P^{group}_{t-1}(c)>0\ \lor\ P_t(c)>0\ \lor
I_t(c)>0\ \lor\ E_t(c)>0\}
\]

   where \(I_t\) and \(E_t\) are realized immigration and emigration.

2. Groups scans V_sim once to build G_t, then directly iterates
   execution_slots; it does not scan V_sim with an if for every group phase.
   Previously occupied cells remain included for the tick in which they become
   empty, so zeroing and provenance conservation are preserved.

3. The reference full-grid updater remains selectable through engineering ABI
   operation 53. It is an oracle, not a gameplay mode. Release equivalence
   requires identical causal fingerprints and observations.

4. ABI operation 52 layout 2 reports world_cells, simulation_cells and
   group_execution_cells separately. Activity is emitted at every checkpoint
   by the same forecast runtime.

## Consequences

- In percolation-minimal, Groups visits 1 of 6 simulation cells, removing
  83.3% of its cell visits while remaining bit-identical to the six-cell oracle.
- In Lower Mesopotamia at tick 10, V_world=1080, V_sim=180 and G_t=180. There
  is no group-phase reduction because the prepared substrate is fully populated.
- Global activity remains an observer. Hydrology, climate, resources, trade and
  politics must receive separate closures before dormant cells leave their hot paths.
- Engine/protocol advance to 0.29.0 / 0.30.0.

## Alternatives Rejected

- Conditional skip inside full-grid loops: rejected by the measured M14.1 regression.
- Reusing ACTIVE plus FRONTIER for every subsystem: rejected because it can omit
  hydrological, event, resource and migration writes.
- Removing the full-grid implementation before equivalence gates: rejected
  because it would remove the causal oracle.
