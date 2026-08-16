# ADR 0053 — M12 conserved root-zone salinity and drainage

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-16
- Related: ADR 0024, ADR 0025, ADR 0039, ADR 0051, ADR 0052

## Context

Constructed infiltration and conveyance can raise production quickly while
accumulating dissolved salts. Without a salt stock, irrigation has only an
upside; without a physical drainage path, maintenance labor could erase
degradation without moving material.

## Decision

1. Root-zone salt is an integer stock in kilograms. Because hydrologic volumes
   use `10^3 m3`, `water_volume * concentration_mg_l` yields kilograms exactly.
2. Salt-bearing infiltration is the infiltrated share attributable to local
   river water and delivered water. Conveyance exports are removed before
   source-cell salt entry, preventing double counting. Precipitation, floods
   and baseflow carry no new salt until their own quality stocks exist.
3. Annual input is `I_salt*C_irrigation`. Removal uses already-conserved
   groundwater recharge; drainage condition raises the usable leaching fraction
   but creates no water. Removal cannot exceed available salt.
4. The exact ledger is `S_(t+1)=S_t+Input-Leached`, with zero residual per cell.
5. Yield response is continuous and saturating:
   `F_salt=1-D_max*C/(C+C_half)`. Its coefficients are Class D until replaced
   by crop-specific evidence.
6. Drainage is a separate maintained condition stock. It uses only “other”
   labor left after water-control works and responds continuously to salinity,
   technique, administration and site suitability.
7. ABI 56 layout 1 exposes stock, flows, concentration, yield factor, drainage
   condition, labor and residual. Engine/protocol advance to 0.33.0/0.34.0.

## Consequences

- Irrigation can improve water adequacy while producing a delayed material
  liability; drainage mitigates rather than abolishes it.
- Water, salt and labor remain independently auditable and ablatable.
- The first pool omits crop-specific thresholds, groundwater salt feedback,
  waterlogging, sodicity, capillary rise and spatial drain networks.

## Verification

`tests/m12_salinity_drainage.flx` proves exact cell/regional accounting,
physical invariance under yield ablation, greater salt without drainage, lower
resulting production and legacy identity through the C ABI suite.

## Evidence base

- Maas and Hoffman (1977), crop-specific salt tolerance:
  <https://doi.org/10.1061/JRCEA4.0001137>.
- Jacobsen and Adams (1958), coupled salt/silt history in Mesopotamian
  agriculture: <https://doi.org/10.1126/science.128.3334.1251>.
- Altaweel and Watanabe (2012), conditional mitigation through maintenance,
  drainage and leaching: <https://doi.org/10.1016/j.jas.2011.12.020>.

These sources justify the causal dimensions. They do not calibrate the
engineering fixture's Class-D coefficients or its smooth aggregate yield curve.
