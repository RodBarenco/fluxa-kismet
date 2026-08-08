# ADR 0003: Coordinate-based deterministic randomness

- Status: Accepted
- Date: 2026-08-08

## Context

A shared mutable random-number stream makes results depend on call order. Adding
an unrelated draw can then alter every later outcome, which harms replay,
parallelization, debugging, and historical comparison.

## Decision

Random values are derived from stable coordinates: session seed, system,
entity, tick, and local counter. A draw is therefore a pure result of its
identity rather than the current position of a global random stream.

## Consequences

- Equal inputs produce equal outcomes across runs and process boundaries.
- Independent systems can add draws without shifting unrelated outcomes.
- Callers must assign stable coordinate identities and manage local counters
  consistently.
