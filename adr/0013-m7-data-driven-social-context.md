# ADR 0013: M7 data-driven social and symbolic relation context

- Status: Accepted
- Date: 2026-08-08
- Supersedes: the missing-channel reservation in ADR 0012

## Context

ADR 0012 deliberately left culture, symbolism, ritual, threat, conflict, and
extraction outside the first material relation slice. Treating those absent
domains as zero forever would make geography and markets dominate political
agglutination. Treating them as one composite affinity would hide opposing
causes and invite a hardcoded religion or culture score.

## Decision

World Pack schema 6 adds canonical cell-pair `relation_contexts`. Each row keeps
kinship overlap, language overlap, custom overlap, symbolic affinity, ritual
contact, common-threat alignment, conflict memory, and expected extraction as
independent bounded ppm observations. Identifiers remain arbitrary and are
converted to causal cell slots for checksums and replay equivalence.

Positive social channels enter agglutination alongside material observations.
Conflict memory and expected extraction enter tension alongside distance and
price divergence. No channel is sufficient, no threshold creates a polity,
and no field is named religion, ethnicity, nation, or government. Such labels
belong to later Sentinel interpretation of trajectories.

The current synthetic values are fixtures, not historical calibration. Future
World Packs must cite provenance and may update these channels dynamically from
group composition, ritual participation, violence, taxation, migration, and
other modeled events.

## Consequences

- Similar material systems can agglutinate differently because their social
  histories differ.
- A common threat can increase cooperation while conflict and extraction still
  raise tension independently.
- The ABI exposes all twenty relation fields, allowing Sentinel to classify
  effects without feeding its labels back into causality.
- Leadership remains the next layer and must arise from distributed influence,
  contribution, dependency, legitimacy, and coercive capacity.
