# ADR 0041: M13 soft spatial agglomeration and multicell footprint

- Status: Accepted; first projection implemented
- Date: 2026-08-09

## Context

The canonical grid is 10 arc-min. Lower Mesopotamia cells contain about
`194.779–300.150 km2` of land, with a mean of `291.584 km2`. A cell is therefore
neither a city nor an exclusive city slot. A settlement can be smaller than a
cell, share one with other settlements, or eventually cross several cells
without becoming several duplicated entities.

The engine estimates built area with `A(N)=A_ref(N/N_ref)^alpha`, using
`A_ref=1 km2`, `N_ref=1000`, and the uncalibrated Class-B/D prior `alpha=2/3`.
Settlement-scaling evidence supports a sublinear family, but not a universal
coefficient or boundary definition. Archaeological survey similarly shows that
the measured edge of a city depends on whether suburbs and extramural surfaces
are included.

## Decision

Keep one authoritative settlement identifier and separate two spatial layers:

1. physical built area, measured continuously in `10^-3 km2` and compared with
   each cell's actual land area;
2. functional membership, represented by continuous core, fringe and dispersed
   shares rather than categorical cell ownership.

For settlement `s` and cell `c`, the first M13 projection computes:

```text
q_s = A_s/L_anchor
b_s = 2*sqrt(A_s/pi)/sqrt(L_anchor)
m_sc = N_s/(N_s+N_ref)
       * exp[-d_grid(s,c)^2 / (2*(0.75+sqrt(q_s))^2)]
```

`q` is the anchor-cell area equivalent. `b` is a geometric diagnostic: under a
centered circular-footprint/square-cell idealization, `b>=1` means the footprint
reaches a neighboring cell boundary. It is not a causal threshold. The `0.75`
tile fringe scale is an explicit Class-D engineering prior and will become a
World-Pack/calibration parameter after accessibility replaces grid distance.

Overlapping memberships combine as `U=1-product_s(1-m_sc)`. The physical core
share currently uses built area anchored in the cell; fringe is
`(1-core)*U`, and dispersed is the exact residual. The three shares sum to one.
ABI operation 51 computes and exposes both settlement metrics and cell shares
on demand. Because the first resolution is observational, it is deliberately
absent from the per-tick causal hot path.

## Mesopotamian scale check

At the mean land-cell area, the current power law yields:

```text
equal one full cell: N ~= 4,979,040
centered circular footprint first reaches an edge: N ~= 3,465,616
250,000 people concentrated in one settlement: A ~= 39.685 km2
```

Thus the built core of an ancient Mesopotamian city should normally remain a
fraction of one FK cell. Its market, migration, administrative, linguistic or
provisioning fringe may cross cells much earlier. Uruk survey estimates of
roughly 250 ha around 3100 BCE and 400 ha in the early third millennium are
only 2.5–4.0 km2, reinforcing the scale distinction rather than calibrating the
motor directly.

## Consequences and next boundary

- Multi-cell identity is supported without copying a settlement per cell.
- Soft fringe overlap does not imply fusion, political control, colony status,
  cultural sameness or a new settlement.
- This projection is observational in its first resolution and therefore does
  not change population trajectories yet.
- Actual sparse built-area allocation still requires subcell anchor coordinates,
  continuity/topology, barriers and a conserved occupied-area ledger. Until
  then `q`, `b` and the minimum-cell lower bound are diagnostics, not a fabricated
  map of buildings.
- The next M13 slice will replace radial grid distance with mobility/accessibility
  and add persistent prominence, congestion and absorptive capacity before any
  causal attraction feedback is enabled.

## Evidence

- Ortman et al. (2015), settlement area exponents and ancient scaling:
  <https://doi.org/10.1126/sciadv.1400066>.
- Hammer et al. (2023), city/suburb boundary uncertainty and southern
  Mesopotamian urban areas: <https://doi.org/10.1086/725907>.
