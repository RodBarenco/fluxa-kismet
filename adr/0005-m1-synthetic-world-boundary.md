# ADR 0005: M1 synthetic World Pack boundary

- Status: Accepted
- Date: 2026-08-08

## Context

M1 must prove that FK can consume a deterministic, dataset-agnostic world and
expose it through the protocol. Geographic causality belongs to M2, while food
and demographic dynamics belong to M3. Adding arbitrary toy dynamics now would
silently create formulas outside their normative milestones.

## Decision

M1 uses an external synthetic World Pack containing a logical 3 by 2 grid, two
resource definitions, four resource occurrences, one aggregated population,
no settlements, no polities, and no Recognition Pack. Its state remains stable
when simulation time advances. The milestone validates loading, schemas,
structural limits, identifiers, foreign keys, non-negative quantities, content
hashes, typed buffers, snapshots, deltas, replay, bindings, and throughput.

The authoring JSON is cold data. Fluxa loads it once into fixed-capacity,
Structure-of-Arrays buffers. Runtime clients see versioned protocol buffers,
not the source JSON tree. Package identity and content hash are part of every
reproducible snapshot.

## Consequences

- M1 can validate the World Pack boundary without inventing M2/M3 behavior.
- Advancing time produces a valid empty world-data delta until a documented
  causal system changes live state.
- Fixed M1 caps are validation limits for this fixture, not production limits.
- M1 accepts only lexical project-relative paths. The current stdlib text loader
  does not expose canonical-path/symlink confinement, so loading untrusted packs
  remains blocked as a production feature until that boundary is available.
- A later Earth pack can replace the fixture through the same logical loader
  contract, but will require production-scale prepared formats and capacities.
