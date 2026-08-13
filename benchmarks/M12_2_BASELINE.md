# M12.2 extreme-event baseline

- Date: 2026-08-09
- Engine/protocol: `0.20.0` / `0.21.0`
- Formula: `fk-formulas-m12-extreme-events/1.0.0`
- Regional World Pack/schema: `0.3.0` / `10.0.0`
- Seed: `4000`

## Implemented contract

Five deterministic hazard families have separate annual priors, intensity,
duration and bounded spatial footprints. Climate anomaly can alter drought and
flood occurrence; active drought can raise wildfire risk and active storm can
raise flood risk. Realized productive damage combines hazard intensity,
exposed productive land, administrative coping capacity, prior damage and
recovery. An event is therefore not automatically a catastrophe.

All event parameters in this engineering pack are Class-D priors. They are not
historical frequencies or calibrated physical vulnerability functions.

## Same-seed consumer ablation — 100 ticks per branch

The active and neutral branches realized the same 17-event physical trajectory
and the same hazard checksum `27,132`. Peak aggregate cellular productive
damage in the active observation path was `11,342,679 ppm-cell`. Neutralizing
the production consumer preserved the hazard trajectory while changing the
later simulation checksum.

## Standard regional replay — 100 interruptible ticks

The test invokes `Session.advance(1)` one hundred times and verifies population
and migration conservation after every call.

| Observable | M12.2 result |
|---|---:|
| final population | 111,591 |
| simulation checksum | 39,524 |
| settlement-relation checksum | 34,350 |
| opportunity origin-years | 7,875 |
| all-cause movers | 30,260 |
| final attraction range | 629,380–777,116 ppm |
| final positive opportunity edges | 142 |
| measured runner wall time | 21.89 s |
| profiled annual pipeline | 18.99 s |
| profiled simulation phase | 10.91 s |

The population differs from M12.1 (`111,470`) because event damage changes
food and later demographic history; it is not a calibrated improvement toward
the provisional historical curve. Runtime comparisons are descriptive because
the executable, resolver reserve, and causal workload changed together.

## Explicitly deferred

- physical runoff, discharge, inundation depth and soil moisture;
- hazard-specific infrastructure, mortality and health vulnerability;
- warning, evacuation, reconstruction and material replacement;
- sourced palaeoclimate or event chronologies;
- separate earthquake, eruption, landslide and sediment processes;
- GIS-calibrated footprints and historical event-rate inference.
