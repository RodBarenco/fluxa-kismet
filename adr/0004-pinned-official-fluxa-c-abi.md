# ADR 0004: Pinned official Fluxa C ABI

- Status: Accepted
- Date: 2026-08-08

## Context

Kismet needs a low-overhead C boundary while keeping one persistent Fluxa
runtime. Local Fluxa copies may contain experimental files and cannot establish
the provenance of runtime behavior. Tests that silently discover a sibling
build can pass against the wrong ABI.

## Decision

Use Fluxa's wire-based C ABI for the complete C to Fluxa to C path. The Fluxa
runtime stays persistent and exchanges typed frames through `cabi.flx`. The
official repository at <https://github.com/RodBarenco/fluxa-lang> is the sole
external source of truth. `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h` are
pinned inside this repository from official commit
`251f3e73baf087299d12a6a24fc33c9146078aa5`. The test runner never searches
outside the project root. Preflight is not used until it is operational.

Verified SHA-256 values:

- `libfluxa_cabi.so`: `4a2e87b3348bc3896aa8ec976b81cdfbebe902521ee04f83282729a9c991ed43`
- `src/cabi/fluxa_cabi.h`: `4dbdf97cf05f3f7cd36ea8645d18e7f0484fcdaad84cd2974999bb5972e1ef97`
- Embedded `fluxa`: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

## Consequences

- Builds and tests have an auditable ABI provenance and do not depend on a
  developer's filesystem layout.
- The binary artifact increases repository size and currently targets x86-64
  Linux with its documented dynamic dependencies.
- Updating Fluxa requires an explicit artifact replacement, hash review, full
  deterministic test run, and a changelog entry.
