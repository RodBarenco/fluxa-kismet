# ADR 0042: M13 network fringe and persistent center prominence

- Status: Accepted; observational state implemented
- Date: 2026-08-09
- Supersedes: ADR 0041's grid-distance fringe equation

## Context

Grid distance treats a river crossing, road, navigable corridor and blocked
landscape as equivalent. FK already has a generalized-cost accessibility
contract for settlement relations, so agglomeration should not introduce an
incompatible spatial metric. A new center must also be the result of accumulated
functional importance rather than one population threshold or one favorable
year.

Research on ancient settlements separates persistence of occupation,
demographic scale, institutions and cultural practice, and emphasizes interacting
geographic, demographic and institutional drivers. Archaeological network work
also shows that spatial proximity and social connectivity can diverge. Neither
literature provides universal coefficients for creating a city.

## Decision

Replace the Class-D Gaussian grid fringe from ADR 0041 with the same directed
network accessibility family used by relations. Under the current network
contract, the minimum generalized cost is searched over declared paths of at
most two edges:

```text
a_xy = 1000/(1000 + min_path_cost_xy)
A_sc = (a_cell,anchor + a_anchor,cell)/2
m_sc = [N_s/(N_s + N_ref)] * A_sc
```

The bidirectional mean preserves partial membership when access is asymmetric.
No declared path means no functional membership in this first resolution; this
is a data/topology boundary, not a statement that geographic proximity has no
effect.

For every simulated cell, accumulate a prominence memory:

```text
R_c = mean(population_mass, material_attraction, outgoing_connectivity,
           specialized_labor_share, normalized_trade_flow)
P_c(t+1) = 0.90*P_c(t) + 0.10*R_c(t)
I_c = P_c*(1-U_c)
```

`I` is the independent-center signal after removing the share already claimed
by existing settlement fringes; existing anchor cells report zero. Equal weights
and `0.90` retention are explicit Class-D priors. They are not a city threshold.

## Consequences

- A river/road route can connect cells that are not merely close on the raster;
  an undeclared or inaccessible neighbor does not receive invented access.
- Raw prominence cannot create a settlement. Persistence, unclaimed prominence,
  absorptive capacity, competition and stochastic event hazard must be combined
  and tested before replacing the legacy candidate-year rule.
- Prominence costs `O(C+E)`-independent simple cell work per tick. The more
  expensive settlement–cell network projection remains cached and on demand.
- ABI operation 51 advances to layout v2 with raw prominence, persistent
  prominence and independent-center signal.

## Evidence

- Smith et al. (2021), distinct persistence dimensions and interacting drivers:
  <https://doi.org/10.1073/pnas.2018155118>.
- Mills et al. (2013), archaeological network centrality and the divergence of
  distance from social connection: <https://doi.org/10.1073/pnas.1219966110>.
