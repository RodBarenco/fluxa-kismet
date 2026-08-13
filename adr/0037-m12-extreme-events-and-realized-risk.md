# ADR 0037: M12 extreme events and realized risk

- Status: Accepted; implemented first resolution
- Date: 2026-08-09

## Context

M12.1 produces bounded annual climate anomalies but does not distinguish an
extreme physical event from its social and material consequences. Treating a
drought, flood, storm, fire, or geological disturbance as an automatic
catastrophe would erase exposure, vulnerability, preparedness, and recovery.
Conversely, scripting dated Mesopotamian disasters would fit the validation
trajectory instead of testing the engine.

UNDRR and IPCC risk frameworks distinguish hazard, exposure, vulnerability,
capacity, and realized impact. IPCC AR6 also treats compound and cascading
risks as distinct from an isolated event. These sources determine the model
structure, not the numerical priors of the synthetic regional fixture.

## Decision

Schema-10 World Packs may declare annual priors, maximum footprint radius, and
maximum duration for five generic hazard families: drought, flood, storm,
wildfire, and geological disturbance. The pack also owns minimum event
intensity, climate and cascade coupling, damage recovery, and the maximum
productive-damage response. Zero hazards and zero maximum damage are an exact,
fast backward-compatible identity.

Each annual event draw is deterministic from seed, hazard family, and tick. A
realized event receives an intensity, duration, stochastic centre, and bounded
Manhattan footprint. Drought probability responds to negative climate anomaly;
flood probability responds to positive anomaly. Active drought can raise fire
risk, and active storm can raise flood risk. These are generic causal links,
not a historical calendar.

Per-cell productive impact is evaluated only after the physical event:

```text
combined_exposure = 1 - product_h(1 - intensity_h * exposure_h)
impact = combined_exposure * (1 - coping_capacity) * maximum_damage
recovered_damage = previous_damage * (1 - recovery_rate)
damage_next = recovered_damage + (1 - recovered_damage) * impact
production_factor = 1 - damage_next
```

Worked-land exposure is used for drought and fire; flood exposure is higher in
river/coastal cells; storm and geological exposure follow land fraction.
Administrative capacity accumulated by the existing surplus-capital system is
the first coping-capacity consumer. All state is fixed-point ppm.

## Consequences

The same physical event can have little or substantial productive effect,
depending on footprint, exposed land, capacity, prior damage, and recovery.
No population is directly created or deleted. Food, demography, migration, and
settlement respond through the existing production chain.

Protocol operation 48 exposes regional event counts/intensities and per-cell
active events and realized damage. The forecast fingerprint includes the
extreme-event checksum. A 100-year same-seed ablation preserves the physical
hazard trajectory but diverges downstream when productive damage is consumed.

This is a Class-D engineering resolution. Manhattan footprints, synthetic
frequencies, aggregate production damage, and the broad geological category
are not historical or physical calibration. Hydrology, soil, infrastructure
damage, health, mortality, warning, displacement, and material reconstruction
remain later causal layers. The next dependency is M12.3 hydrology, soil, and
resource stocks.

## References

- UNDRR, *Exposure*, Sendai Framework terminology:
  https://www.undrr.org/terminology/exposure
- IPCC AR6 WGII, Chapter 1, *Point of Departure and Key Concepts*:
  https://www.ipcc.ch/report/ar6/wg2/chapter/chapter-1/
- UNDRR, *Extensible data schemas for multiple hazards, exposure and
  vulnerability data*:
  https://www.undrr.org/publication/extensible-data-schemas-multiple-hazards-exposure-and-vulnerability-data
