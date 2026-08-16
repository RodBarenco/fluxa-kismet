# ADR 0055 — M12 conserved topsoil and functional recovery

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-16
- Related: ADR 0024, ADR 0039, ADR 0051–0054

## Context

The engine already represented water control, salinity and groundwater, but a
damaged cell could not lose physical soil or recover after pressure declined.
A single abstract healing percentage would be physically wrong: exported
topsoil and recoverable functions such as cover, aggregation, infiltration and
biological activity operate on different stocks and timescales.

## Decision

1. Store topsoil depth in micrometres and conserve it exactly:

   `M(t+1) = M(t) + formation + river_deposition - erosion_export`.

2. Use a bounded RUSLE-style response, not a calibrated RUSLE prediction. The
   engineering response multiplies runoff, slope, erodibility and cover/use
   factors. The maximum loss is a World-Pack Class-D prior.
3. Store functional condition separately in ppm. Erosion damages it, while
   passive recovery follows a gap-closing curve bounded by site suitability and
   continuously declining land-use pressure.
4. Active biological/management rehabilitation requires available technique,
   labor, organization, moisture and site suitability. It competes for the same
   residual landscape labor used by constructed works and drainage.
5. Neither passive nor active functional recovery adds topsoil depth. Future
   imported sediment or amendments must be explicit conserved commodities.
6. Keep production coupling multiplicative and separately ablatable. Missing
   pack parameters retain the exact legacy identity.
7. Expose eleven per-cell fields through ABI operation 58, including the exact
   physical residual.

## Consequences

- Abandonment can permit gradual passive recovery without human agency.
- Knowledge and organized labor can accelerate functional rehabilitation, but
  only where the site and water permit it.
- Severe erosion can remain effectively irreversible on human timescales even
  when some ecological function returns.
- The current coefficients exercise causal structure; they do not reconstruct
  ancient Mesopotamian erosion rates.
- Explicit physical materials, amendments and traded sediment remain naturally
  downstream of M12.5 multicommodity accounting.

## Evidence

- USDA NRCS/ARS RUSLE2 documents erosion as the product of erosivity,
  erodibility, slope, cover-management and support-practice factors and limits
  its domain to sheet/rill erosion driven by rainfall and runoff.
- FAO distinguishes prevention, mitigation and rehabilitation; severely
  degraded land generally requires longer and more costly intervention.
- Yang et al. (2023) find heterogeneous restoration effects on erosion, soil
  carbon and nitrogen across vegetation, soil and terrain contexts, supporting
  conditional rather than universal recovery coefficients.

## Verification

`tests/m12_soil_recovery.flx` checks exact depth conservation, positive erosion,
formation and deposition, passive recovery without agency, technique/labor-
gated active recovery, the invariant that active recovery cannot manufacture
topsoil, active-path ablation and legacy identity.
