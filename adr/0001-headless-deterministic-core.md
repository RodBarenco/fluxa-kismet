# ADR 0001: Headless deterministic simulation core

- Status: Accepted
- Date: 2026-08-08

## Context

Fluxa Kismet must run historical simulations reproducibly and serve different
hosts without coupling simulation rules to rendering, audio, or a particular
dataset. Host-specific concerns inside the engine would make replay and testing
harder and would unnecessarily constrain future integrations.

## Decision

The engine is a headless Fluxa application. Its core owns deterministic state
transitions and exposes them through a protocol boundary. Graphics, audio,
storage, transport, datasets, and presentation remain adapters or host concerns.
The M0A milestone deliberately starts with an empty, dataset-agnostic simulation
profile so that the protocol can stabilize before domain rules are introduced.

## Consequences

- The same simulation logic can run under tests, Kismet, or another host.
- Core behavior can be validated without platform or UI dependencies.
- Dataset and presentation features require explicit adapters instead of direct
  access from the simulation core.
