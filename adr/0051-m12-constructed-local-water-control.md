# ADR 0051 — M12 constructed local water control

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-16
- Related: ADR 0024, ADR 0025, ADR 0039

## Context

The cellular water ledger represented rainfall, river renewal, soil water,
groundwater, evapotranspiration and runoff, but people could not yet alter the
local path of those flows. A direct “irrigation productivity bonus” would break
the geophysical contract: knowledge cannot create water, infrastructure or
food, and productive gain must pass through the conserved hydrologic state.

M12.4 also requires physical construction, labor, operation, maintenance and
decay. The first slice must remain narrower than a regional canal network until
intercell withdrawal, conveyance loss and delivery can be represented without
violating conservation.

## Decision

1. Each active cell may carry a continuous `water_control_condition_ppm`
   stock. It represents local earthen works such as bunds, retention basins,
   small levees and short field channels, not an abstract technology level.

2. Site suitability is the continuous product of land fraction, cultivable
   fraction and a declining slope response. A World Pack declares the maximum
   engineering slope; the built stock cannot erase that geophysical envelope.

3. Operational condition diverts a bounded fraction of water remaining after
   natural infiltration into managed infiltration:

   `I_managed = U_after_natural * condition * maximum_diversion`

   The exact same volume is removed from retained surface water/runoff. It is
   therefore an internal transfer in the existing water ledger, never a new
   input. There is no independent yield multiplier: production changes only
   through actual evapotranspiration and the FAO `Ky` response.

4. Condition is persistent and advances annually. Maintenance receives first
   claim on the local “other” labor capacity. Unmet maintenance activates
   proportional decay. New construction uses only remaining labor and a
   continuous response to water need, site suitability, productive technique,
   administrative support and labor saturation. No settlement or population
   threshold triggers construction.

5. Labor committed to the landscape is subtracted before surplus-capital
   allocation. The same worker-year cannot construct earthworks and become
   another capacity stock in the same tick.

6. Construction affects the following annual hydrology step; operation uses
   the condition already present at the beginning of the year. This makes the
   causal ordering explicit and preserves interruptibility at every tick.

7. Missing World Pack parameters are the exact identity. The Lower Mesopotamia
   engineering values are Class-D priors for mechanism testing, not historical
   calibration.

8. ABI operation 55 exposes per-cell condition, suitability, delivery
   fraction, managed infiltration, maintenance labor, construction labor and
   uncommitted labor. Protocol/engine advance to 0.32.0/0.31.0.

## Consequences

- Local water control can increase realized production only where physical
  water, a suitable site and maintained infrastructure coincide.
- Abandoned works persist temporarily and decay rather than disappearing with
  population or knowledge.
- ADR 0052 now adds the first short intercell conveyance ledger. Explicit
  clay/reed/wood stocks, drainage, salt, extreme-event reconstruction and
  seasonal crop stages remain subsequent M12.4 slices.
- Intercell canals debit a source cell, represent conveyance loss and credit a
  destination cell in one deterministic transfer ledger.

## Evidence

The hydrologic accounting and yield path retain the FAO-56 and FAO `Ky` basis
recorded in ADR 0039 and `docs/FORMULAS.md`. The persistent-condition and
maintenance contract follows ADR 0024. Mesopotamian irrigation constraints and
salinity risks remain grounded in the references listed there, including
Jacobsen and Adams and Altaweel and Watanabe; they do not yet calibrate these
Class-D coefficients.

## Verification

`tests/m12_constructed_water_control.flx` checks exact water conservation,
bounded condition, positive managed infiltration, downstream production
closure, same-seed consumer ablation and exact identity for an older pack.
