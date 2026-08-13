# ADR 0035: M12 annual climate forcing

- Status: Accepted; first resolution implemented
- Date: 2026-08-09

## Context

World Packs stored precipitation, temperature and seasonality only as static
prepared cell values. Production therefore experienced the same physical
potential every year. This prevented climate variability from affecting food,
migration, settlement and later political history, while adding a historical
event calendar would improperly script the result.

## Decision

Schema 9 World Packs may declare bounded amplitude, temporal persistence,
spatial coherence and production sensitivity in ppm. The engine evolves one
regional and one local deterministic signal per active cell and tick. Their
weighted signal modulates the prepared physical potential before technology,
labor and production. Static geography is never mutated.

The stochastic process is identified by seed, causal cell coordinates and
tick, not arbitrary dataset IDs. Variability zero is the backward-compatible
identity. A consumer switch exists only for same-seed ablation: it preserves
the climate trajectory while neutralizing its physical effect.

## Consequences

Climate now affects causal history without creating or destroying population,
food or resources directly. A wet anomaly cannot make an intrinsically poor
cell equivalent to a highly productive alluvial cell because it multiplies the
cell's own baseline and remains bounded.

The current linear response and pack coefficients are Class-D priors. The state
is not yet precipitation in millimetres. Drought/flood events, hydrology,
evapotranspiration, crops, irrigation, drainage, soil water and salinity remain
separate M12 work. All kernels process one tick and return control before the
next external input.
