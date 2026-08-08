# Changelog

All notable changes to Fluxa Kismet are recorded in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
The project does not yet publish stable releases; versions identify internal
implementation milestones.

## Unreleased

### Planned

- Implement M3 aggregated demography, food production, consumption, and stocks.
- Replace the control/debug JSON adapter when the production data plane is defined.

## 0.2.0 - 2026-08-08

### Added

- CellSchema v2 fields for prepared terrain, water, climate, soil, land-use
  potential, and baseline bioproductivity with explicit fixed-point units.
- Sparse directed mobility-edge buffer with distance, travel time, generalized
  cost, and transport flags.
- C ABI mobility operation and expanded geographic cell buffer.
- M2 invariants for fractions, coordinates, terrain, climate, capacity, edge
  references, self-edges, duplicate edges, and non-negative costs.
- M2 replay, long-run, memory, and protocol-throughput baseline.

### Changed

- Advanced the engine to `0.2.0`, protocol to `0.3.0`, World Pack to `2.0.0`,
  and dataset schema to `2.0.0`.
- Increased the configured Fluxa AST arena to 8,192 nodes to keep the larger
  dispatcher inside pooled parsing allocations.

## 0.1.0 - 2026-08-08

### Added

- M1 synthetic World Pack with a logical 3 by 2 grid, two resources, one
  aggregated population, and no initial settlements or polities.
- Fluxa World Pack loader with manifest/schema checks, structural budgets,
  BLAKE2b-256 content verification, identifier and foreign-key validation, and
  fixed-capacity Structure-of-Arrays buffers.
- Specialized C ABI operations for the world descriptor, cells, resource
  definitions, resource occurrences, population groups, and world deltas.
- Fixtures proving incompatible-schema rejection, hash rejection, and causal
  equivalence after arbitrary identifier changes.
- Persistent-runtime C ABI benchmark for M1 full and delta buffers.

### Changed

- Advanced the engine identity to `0.1.0` and protocol to `0.2.0`.
- Snapshots now identify the loaded World Pack, schema, content hash, grid,
  units profile, and typed-buffer counts.

## 0.0.1 - 2026-08-08

### Added

- Initial Fluxa Kismet repository and headless Fluxa runtime configuration.
- Versioned session lifecycle with create, start, pause, close, and advance operations.
- Ordered command and event queues with deterministic processing rules.
- Full snapshots, revision-based deltas, status reporting, and version metadata.
- Hierarchical deterministic random draws derived from stable simulation coordinates.
- Fluxa tests for lifecycle, queue ordering, snapshots, deltas, determinism, and
  cross-process replay.
- Persistent C ABI entrypoint exposing the M0A protocol through Fluxa wire frames.
- C integration test covering protocol negotiation, lifecycle, queues, state reads,
  invalid requests, recovery, and deterministic replay.
- Official `libfluxa_cabi.so` and `fluxa_cabi.h` artifacts pinned inside the project.

### Changed

- Updated the embedded Fluxa runtime to the version that provides `std.cabi`.
- Made C ABI tests resolve artifacts exclusively from this repository.

### Removed

- External and sibling-directory fallback for C ABI artifacts.
- Preflight from the validation workflow while it remains unavailable.

### Security

- Established the official Fluxa repository as the sole external source of truth:
  <https://github.com/RodBarenco/fluxa-lang>.
