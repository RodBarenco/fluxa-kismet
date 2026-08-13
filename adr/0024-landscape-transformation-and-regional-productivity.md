# ADR 0024: Landscape transformation and regional productivity

- Status: Accepted
- Date: 2026-08-09

## Context

M9.0 distinguishes immutable World Pack geography from knowledge capabilities,
but its productive application only closes a fixed management gap beneath a
static bioproductive ceiling. With the baseline harvest fraction `h=0.70`:

```text
managed = min(P_physical, h*P_physical*(1+output_effect))
```

Thus technology can currently raise managed potential by at most
`1/h - 1 = 42.86%` relative to the no-capability managed baseline, assuming
sufficient labor. It cannot increase cultivable area, alter water control,
build soil, erode land, accumulate salt, or lose infrastructure. Social and
political relations separately change output per worker, but that is not a
persistent transformation of the landscape.

Scientific agronomy does not support a universal “technology bonus.” Yield gaps
separate potential, water-limited, and actual yield. FAO water-response methods
make crop loss depend on evapotranspiration deficit and crop/stage-specific
response. Soil, nutrients, temperature, pests, and management interact as
constraints. Irrigation may raise output in water-limited land while poor
drainage accumulates salinity and lowers later yield. Mesopotamian evidence and
models make this positive/negative feedback especially relevant to the current
synthetic historical slice.

## Decision

### 1. Separate baseline environment from mutable landscape

Future cell state must distinguish:

```text
natural baseline:
  climate, topography, parent soil, hydrology

mutable landscape stocks:
  cultivable area, soil depth, organic matter, nutrients,
  soil water, groundwater, salinity, erosion damage,
  vegetation cover, irrigation, drainage, terraces, roads
```

The World Pack remains the initial condition and evidence envelope. Mutable
stocks, not edits to the manifest, record human transformation during a run.

### 2. Technology changes mechanisms and stocks

Knowledge alone does not transform land. A capability must be applied through
labor, materials, organization, suitable geography, time, and maintenance:

```text
infrastructure(t+1) = infrastructure(t)
                     + completed_construction
                     - decay - damage - abandonment

completed_construction <= min(design_capacity, labor, materials,
                              coordination, site_suitability)
```

Canals may increase delivered water; drainage may lower waterlogging and salt;
terraces may reduce erosion and expand workable slopes; roads may reduce access
losses. The same intervention can impose labor, ecological, distributional, and
political costs.

### 3. Production is area times crop-specific realized yield

The target contract follows the existing formula catalog:

```text
production(crop,c,t) = harvested_area(crop,c,t)
                       * realized_yield(crop,c,t)

realized_yield = potential_yield
                 * F_water * F_soil * F_nutrients
                 * F_temperature * F_pests * F_management
```

Factors must not double-count conditions already included in potential yield.
Crop choice, varieties/domestication, season, and farming system determine the
appropriate potential and response parameters.

For the reserved FAO water family:

```text
1 - Y_actual/Y_max = K_y * (1 - ET_actual/ET_max)
```

`K_y` is crop- and stage-specific. It is not a global irrigation multiplier.

### 4. Gains and losses arise from conserved flows

At minimum, soil nutrients and salts require balances:

```text
N(t+1) = N(t) + inputs - crop_uptake - erosion_loss - leaching_loss

Salt(t+1) = Salt(t) + salt_in_irrigation + salt_in_groundwater
            - salt_leached - salt_removed
```

Erosion is a physical loss process, with RUSLE retained as a candidate where
its domain assumptions hold. Water withdrawal, conveyance losses, drainage,
sediment, fallow, and maintenance must likewise conserve their applicable
quantities.

Recovery must separate soil mass from soil function. Exported topsoil cannot
reappear through a generic healing rate; soil depth/mass increases only through
declared formation, deposition or imported material. Functional condition
(cover, aggregation, organic matter, infiltration and nutrient cycling) may
recover slowly without human agency when pressure falls, with a rate bounded by
climate, moisture, substrate, remaining biota, slope and prior degradation:

```text
passive_recovery = r_natural * suitability * remaining_recovery_gap
```

Human agency may accelerate functional recovery or reduce future erosion, but
only through an available technique and conserved implementation inputs:

```text
active_recovery <= min(technique_effect, labor, material, water,
                       organization, site_suitability)
condition(t+1) = clamp(condition(t) - functional_damage
                       + passive_recovery + active_recovery, 0, 1)
```

Fallow/abandonment, spontaneous vegetation and succession belong to the passive
path. Cover crops, residue retention, reduced disturbance, revegetation,
terracing, contour works and amendments are distinct active mechanisms. Some
mainly change future RUSLE `C`/`P`; some rebuild organic/nutrient state; terraces
also require persistent constructed stock and maintenance. Neither path erases
irreversible or human-timescale soil-mass loss. Recovery is expected to be
slower and spatially smaller than the damage that severe erosion can cause.

### 5. There is no universal productivity percentage

The effect size is conditional on the starting yield gap and limiting factor.
The same technology can have almost no effect near the attainable ceiling,
large positive effects where it relaxes the binding constraint, or negative
long-run effects when maintenance, drainage, nutrient replacement, or ecological
limits fail. Technology can also raise `Y_max` through crop/variety change, but
that is distinct from closing the gap to an unchanged `Y_max`.

Regional productivity must aggregate explicit areas and yields, while regional
food availability additionally includes storage, transport, trade, and loss.
No single scalar should silently combine all of them.

### 6. Regional productivity is a vector, not only crop yield

Landscape transformation can change several sectors differently:

```text
regional_capacity = [food, pasture, timber, fisheries, extraction,
                     energy, transport, craft/industry, health resilience]
```

A canal may raise crop output and transport capacity while increasing disease
exposure or salinity. Deforestation may temporarily expand fields and timber
output while reducing soil protection and future biomass. Mining may raise
extractive output while depleting a finite stock and damaging water or farmland.
Roads may not change biological yield at all but can greatly increase delivered
surplus by reducing travel and loss. Urban infrastructure may raise labor and
information productivity while consuming land and requiring imported food.

Therefore “more productive” must always name the product, spatial boundary,
time horizon, inputs consumed, and external costs. Sentinel may summarize the
emergent regional effect, but the engine must retain the underlying vector and
flows.

## Required validation before implementation

- Mass balances for water, nutrients, salt, soil loss, harvest, and stocks.
- Infrastructure cannot appear without construction inputs or persist without
  the declared maintenance/decay process.
- Zero water deficit gives no irrigation yield gain; drainage can matter even
  when added water does not.
- Near a binding ceiling, marginal gains diminish.
- Same-seed ablations separate knowledge, construction, maintenance, landscape
  state, crop response, and downstream food/demographic consumers.
- Tests include beneficial transformation, failed maintenance, salinization,
  erosion, recovery/fallow, and geographically unsuitable investment.
- Recovery tests distinguish passive no-agency regeneration, technique-gated
  active rehabilitation, prevention of new erosion and restoration of already
  lost soil mass; these outcomes may not be collapsed into one percentage.
- Parameters are crop-, soil-, climate-, and technology-specific with evidence
  status and sensitivity ranges; modern coefficients do not automatically
  calibrate ancient agriculture.

## Consequences

- The current 42.86% direct management ceiling remains documented as an M9.0
  engineering limit, not a historical claim.
- Future technology may make a region much more or less productive, but only by
  changing explicit constraints and stocks.
- Irrigation becomes a coupled water–infrastructure–drainage–salt system rather
  than a positive bonus.
- Persistent landscape transformation precedes crop-specific calibration and
  any claim about exact historical productivity gains.

## References

- FAO, *Yield Response to Water*:
  https://www.fao.org/4/i2800e/i2800e00.htm
- van Ittersum et al., “Yield gap analysis with local to global relevance”:
  https://doi.org/10.1016/j.fcr.2012.09.009
- Maas and Hoffman, “Crop Salt Tolerance—Current Assessment”:
  https://doi.org/10.1061/JRCEA4.0001137
- Renard et al., *RUSLE Agriculture Handbook 703*:
  https://www.ars.usda.gov/ARSUserFiles/64080530/RUSLE/AH_703.pdf
- Jacobsen and Adams, “Salt and Silt in Ancient Mesopotamian Agriculture”:
  https://doi.org/10.1126/science.128.3334.1251
- Altaweel and Watanabe, “Assessing the resilience of irrigation agriculture”:
  https://doi.org/10.1016/j.jas.2011.12.020
