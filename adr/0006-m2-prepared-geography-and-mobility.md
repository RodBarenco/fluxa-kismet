# ADR 0006: M2 prepared geography and sparse mobility

- Status: Accepted
- Date: 2026-08-08

## Context

M2 introduces grid, terrain, water, prepared climate, mobility, and initial
environmental capacity. The mathematical catalog does not yet define a formula
that converts these inputs into a supported human population. Geography must
also remain World Pack data: the Earth's canonical 10 arc-minute grid cannot
become a hard-coded engine assumption.

## Decision

Extend CellSchema v2 with fixed-point, explicitly unit-labelled prepared data:
area in hectares; land, cultivable, and pasture fractions in parts per million;
elevation in metres; slope in parts per thousand; coast and river indicators;
annual precipitation in millimetres; temperature and seasonality in
millidegrees Celsius; soil fertility in thousandths; and baseline
bioproductivity in kcal/year.

Bioproductivity is World Pack input, not population capacity and not a result
multiplier. M2 does not mutate population from it. Production, consumption, and
demographic consequences remain M3 responsibilities.

Mobility is a sparse directed edge buffer. Each edge carries origin,
destination, physical distance in metres, prepared travel time in minutes,
generalized cost in thousandths, and flags. M2 does not build an all-pairs
matrix or run pathfinding. The synthetic pack uses a 3 by 2 Cartesian grid;
the 10 arc-minute decision remains specific to the future Earth World Pack.
Reproducibility records both the validated data-file hash and a package hash
over the exact manifest and data bytes, so semantic manifest changes are visible.

## Consequences

- Geographic state is strongly typed and deterministic without float drift.
- Mixed coastal cells retain their land fraction instead of becoming binary.
- Terrain and transport can be replaced by another pack without engine branches.
- M2 validation is bounded at 16 cells and 48 directed edges. Load-time duplicate
  checks are quadratic only inside these small declared caps; steady-state M2
  advance is O(1), allocation-free, and leaves prepared geography immutable.
- Production-scale pack preparation, adjacency indexing, routing, climate
  anomalies, and dynamic environmental processes remain future work.
