# ADR 0008: M4 explicit settlements, conserved labor, and routed markets

- Status: Accepted
- Date: 2026-08-08

## Context

M4 must introduce urban concentration and exchange without treating a grid cell
as a city, inventing population capacity, or moving food outside the prepared
mobility graph. `FORMULAS.md` also requires labor allocation, price adjustment,
transport loss, and import dependency to remain explicit and conserved. The
runtime architecture requires bounded hot state and stable entity handles.

## Decision

Settlements are sparse explicit entities in a preallocated pool. Each has a
stable slot identifier, generation, anchor cell, concentrated population, and
continuous area. Automatic founding requires population, production, network
access, and two consecutive qualifying annual ticks. M4 automatically founds
at most one primary market per cell, while the settlement pool and anchor model
do not make cell and settlement identities equivalent.

Adult labor is transformed into available labor with a bounded participation
rate, then conserved across agriculture, market work, and other activity.
Agricultural potential is labor-constrained before it enters the food balance.
All labor and production KCAL families are identity-valued in the baseline.

A market is anchored by a settlement and connected through the sparse mobility
network. Food moves only on declared directed edges. Direct and deterministic
two-edge paths are supported so an uninhabited transit cell need not become a
settlement. Every physical edge conserves `shipped = delivered + loss`; route
capacity and exponential time-dependent loss apply per edge. Prices adjust by
bounded exponential tâtonnement from local excess demand. Settlement emergence
is staged after migration and applied with the tick's other state deltas.
Two-edge paths are precomputed only when settlement topology changes, keeping
the annual trade path proportional to the bounded active route set.

## Consequences

- Cells remain geographic containers; settlements and markets are causal
  entities with their own state and typed C ABI representation.
- Global food conservation includes transport loss, and labor allocation has a
  directly testable identity.
- Route choice is intentionally limited to direct and two-edge paths in M4;
  general network flow and endogenous infrastructure remain later work.
- The synthetic world forms two markets after two years and exchanges food
  through a non-market transit cell in year three.
- The parameter set remains synthetic and versioned, not empirical calibration.
