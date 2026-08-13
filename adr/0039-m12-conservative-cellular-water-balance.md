# ADR 0039 — M12 conservative cellular water balance

- Status: Accepted; implemented first resolution
- Date: 2026-08-09

## Context

Annual climate forcing and extreme events changed productive potential, but no
material water stock connected precipitation, rivers, droughts, floods and
agricultural output. This could double-count climate and could not demonstrate
mass conservation. The geophysical-envelope contract also requires technology
to transform accessible flows without inventing water.

## Decision

Schema 11 activates an annual, per-cell water ledger in `10^3 m3`. Soil,
groundwater and retained surface water are authoritative stocks. Precipitation,
river renewal and floodwater are declared boundary inputs; evapotranspiration
and runoff are boundary outputs. Infiltration, groundwater recharge and
baseflow are internal transfers. Each update must satisfy:

`S_t + G_t + U_t + P_t + R_t + F_t = S_(t+1) + G_(t+1) + U_(t+1) + ET_t + Q_t`

Climate modifies precipitation, drought reduces it and flood intensity adds
surface water. Once hydrology is active, the old direct climate-production
multiplier becomes identity, preventing double counting. Agricultural response
uses the FAO yield-response form:

`F_water = max(0, 1 - Ky * (1 - ETa/ETm))`

All coefficients in the engineering pack are Class-D priors, not calibration.
Packs before schema 11 preserve the exact identity path. ABI operation 49
exposes stocks, flows, response and the conservation residual. A same-seed
consumer ablation proves that the physical trajectory is unchanged while later
causal history changes.

## Consequences

The engine now distinguishes water input, storage, internal transfer, loss and
productive consequence. River renewal remains an explicit external boundary,
not water created inside the cell. This first annual resolution does not yet
route runoff between cells, represent seasonal crop stages, compute FAO-56 ET0
from weather variables, or model irrigation, drainage, salinity and extraction.
Those additions must preserve the same ledger and may not exceed physical
stocks or geophysical access.

## Evidence

The balance structure follows FAO Irrigation and Drainage Paper 56; the
evapotranspiration-to-yield response follows Papers 33 and 66. AQUASTAT informs
the separation of renewable precipitation, river and groundwater flows.
Pack-specific numeric priors remain synthetic until sourced data exist.
