# ADR 0038: Evolving language, culture, and observer projection

- Status: Proposed boundary
- Date: 2026-08-09

## Context

The engine already accepts static relational context channels for kinship,
language, custom, symbolic affinity, and ritual contact. They are synthetic
priors attached to origin contexts, not evolving language or culture. Current
provenance-group colors in the Python observer are derived from origin location
and must not be interpreted as cultural distance.

Future language, practice, knowledge, identity, and symbolic state can help
explain communication, coordination, attraction, boundary maintenance,
rejection, coalition, rivalry, assimilation, and fission. None of those effects
has a universal sign: similarity can support cooperation or sharpen rivalry;
difference can impede communication or support complementary exchange.

## Decision boundary

Language and culture will be distributions over populations and places, not a
single immutable group code. At minimum, the future state must distinguish:

- language repertoire, competence, mutual intelligibility, bilingualism, and
  transmission between generations;
- practices and norms by domain, with prevalence, salience, cost, and rate of
  transmission or loss;
- symbolic and ritual participation, including overlapping memberships;
- knowledge/capability from identity and practice: knowing a technique is not
  equivalent to belonging to a culture;
- self-identification, external classification, and provenance as different
  variables.

Pairwise proximity will be a vector of domain distances. A contextual kernel
may weight that vector for communication, marriage, trade, ritual, politics,
or conflict, but it cannot directly emit friendship or hostility. Material
interdependence, exposure, inequality, coercion, memory, institutions,
leadership, and common threats remain independent inputs.

Population remains conserved. Mixing, assimilation, language shift, conversion,
and fission transfer or transform shares of existing people; they never spawn
people or replace provenance history. State transitions require contact,
transmission opportunity, incentives/pressure, learning cost, and persistence.

## Observer projection

Map colors are a read-only projection, never causal state. Once cultural vectors
exist, the observer may assign perceptually separated colors from a deterministic
low-dimensional projection while preserving color continuity between ticks.
Mixed cells use explicit composition rather than choosing a winner. A separate
distance/uncertainty view is required because no RGB palette faithfully
represents every high-dimensional cultural relation.

Until that state exists, provenance colors remain labelled as provenance only.
Sentinels may later recognize signatures resembling language families,
religious fields, cultural regions, or diasporas without those historical names
entering the causal engine.

## Required evidence and tests before implementation

- comparative evidence for language transmission, bilingualism, shift, and
  mutual intelligibility;
- cultural-evolution evidence separating vertical, horizontal, and oblique
  transmission;
- domain-specific similarity effects rather than a universal affinity weight;
- conservation under mixture, assimilation, migration, fission, and capture;
- invariance to arbitrary group and trait identifiers;
- same-seed ablations for communication, coordination, boundary, and observer
  consumers independently;
- deterministic color continuity and explicit uncertainty/mixture legends.
