# M12.1 annual climate forcing baseline

- Date: 2026-08-09
- Engine/protocol: `0.19.0` / `0.17.0`
- Formula: `fk-formulas-m12-climate-forcing/1.0.0`
- Regional World Pack/schema: `0.2.0` / `9.0.0`
- Seed: `4000`

## Implemented contract

The World Pack supplies bounded climate amplitude, temporal persistence,
spatial coherence and productive sensitivity. The engine evolves regional and
local deterministic signals once per tick and applies their mixed factor to
each cell's own prepared physical potential before capability, labor and
production. It does not mutate baseline geography or advance more than one
tick per call.

Pack priors are synthetic Class D:

| Parameter | Value |
|---|---:|
| variability | 120,000 ppm |
| persistence | 700,000 ppm |
| spatial coherence | 850,000 ppm |
| production sensitivity | 600,000 ppm |

They are not a Lower Mesopotamian palaeoclimate reconstruction.

## Same-seed consumer ablation — 10 ticks

Both paths produced climate checksum `33,342`. With the physical consumer
enabled, final-year production was `208,417,366` thousand kcal; with the same
climate observed but its consumer neutralized, it was `206,232,398`. Simulation
checksums diverged, proving downstream causal closure without changing the
stochastic climate trajectory.

## Standard regional replay — 100 interruptible ticks

The test invokes `Session.advance(1)` one hundred times and checks population
and migration conservation after every call.

| Observable | M12.1 result |
|---|---:|
| final population | 111,470 |
| simulation checksum | 33,758 |
| settlement-relation checksum | 10,936 |
| opportunity origin-years | 7,830 |
| all-cause movers | 29,942 |
| final attraction range | 640,252–777,147 ppm |
| final positive opportunity edges | 143 |
| wall time | 24.82 s |
| peak RSS | 116,396 KiB |

The causal addition raised wall time from the optimized M11 reference of 19.46
seconds. The regression is recorded rather than hidden: annual climate state
adds a sparse cell pass and changes later physical/social work. M12 performance
optimization must preserve this baseline's tick-by-tick outputs.

## Explicitly not implemented

- precipitation in millimetres or temperature anomalies;
- drought/flood/cataclysm event entities;
- runoff, river flow, aquifer, soil-water or evapotranspiration balances;
- crops and crop-stage-specific water response;
- irrigation, drainage, salinity or erosion dynamics;
- calibrated historical anomaly series.

