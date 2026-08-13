# M12.3 conservative cellular hydrology baseline

- Date: 2026-08-09
- Engine/protocol: `0.21.0` / `0.22.0`
- Formula: `fk-formulas-m12-cellular-hydrology/1.0.0`
- Regional World Pack/schema: `0.4.0` / `11.0.0`
- Seed: `4000`

## Implemented contract

Each active cell owns integer soil, groundwater and retained-surface stocks in
`10^3 m3`. Precipitation, river renewal and floodwater are explicit boundary
inputs; evapotranspiration and runoff are boundary outputs. Infiltration,
recharge and baseflow are internal transfers. Climate and drought alter
precipitation; flood intensity adds surface water. The FAO `Ky` response maps
actual versus required evapotranspiration into productive potential exactly
once. All regional numeric coefficients are Class-D engineering priors.

## Ten-year invariant and same-seed ablation

Every active-cell/year residual was exactly zero. Aggregate observed flows over
the ten checked years were:

| Observable | Value (`10^3 m3`) |
|---|---:|
| precipitation input | 96,950,416 |
| river boundary input | 210,780,240 |
| evapotranspiration output | 149,763,458 |
| runoff boundary output | 145,459,744 |

The realized water-response range was `302,666–1,000,000 ppm`. Neutralizing only
the productive consumer preserved the hydrology checksum for the same seed and
horizon while changing the later simulation checksum.

## Regional checkpoints

The exact shared-prefix C ABI forecast remained interruptible and deterministic.
Population was `102,647` at year 10, `110,459` at year 50 and `117,487` at the
standard year-100 checkpoint; the corresponding settlement counts were 12, 20
and 24. The 100-year exact C ABI run took `30.334 s` wall time (`29.603 s` in
the transition interval). These are diagnostic outputs, not calibration claims.
The increasing interval cost reflects downstream settlement/relation work as
the number of active settlements grows, not the single linear hydrology pass
alone.

## Explicitly deferred

- upstream-to-downstream flow routing and inundation depth;
- seasonal water and crop-stage resolution;
- sourced ET0 weather inputs and crop-specific `Kc`/`Ky`;
- irrigation, drainage, withdrawals, salinity and infrastructure;
- water quality, access distribution and health effects;
- empirical palaeohydrological parameterization.
