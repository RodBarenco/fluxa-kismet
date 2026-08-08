# Changelog

All notable changes to Fluxa Kismet are recorded in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
The project does not yet publish stable releases; `0.1.0` identifies the M0A
foundation milestone.

## Unreleased

### Planned

- Implement the next simulation milestone on top of the stable M0A protocol.
- Replace the control/debug JSON adapter when the production data plane is defined.

## 0.1.0 - 2026-08-08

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
