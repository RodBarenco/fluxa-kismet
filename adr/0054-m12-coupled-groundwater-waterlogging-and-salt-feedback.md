# ADR 0054 — M12 coupled groundwater, waterlogging and salt feedback

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-16
- Related: ADR 0024, ADR 0025, ADR 0039, ADR 0051–0053

## Context

ADR 0053 moved salt below the root zone but treated it as leaving the modeled
system. That could not represent a rising saline water table, aeration stress,
salt returning by capillarity, or drainage discharge. Scientific drainage
guidance treats these as a coupled water-and-salt system.

## Decision

1. Add a separate aquifer salt stock. Root-zone leaching is an internal transfer
   into this stock, not a regional salt sink.
2. Represent shallow-water-table pressure continuously as groundwater storage
   divided by a declared storage capacity. It is a bounded proxy, not a measured
   historical depth.
3. Aeration damage uses a smooth saturating response to pressure. It is
   multiplied with the separate root-zone salinity response, preventing either
   from masquerading as the other.
4. Baseflow debits aquifer salt. The fraction of baseflow that infiltrates moves
   salt to the root zone; the remainder is an explicit regional salt export.
5. Capillary return is bounded by root-zone water deficit, water-table pressure,
   a declared maximum fraction and available groundwater. It transfers both
   water and aquifer salt. In the annual kernel it replenishes next year's soil
   water; it does not retroactively alter current evapotranspiration.
6. Maintained drainage now withdraws groundwater physically. Drain water and
   its salt are explicit boundary outputs. The same condition stock still
   improves root-zone leaching efficiency.
7. Required identities are:

   `RootSalt' = RootSalt + irrigation + baseflow_return + capillary - leaching`

   `AquiferSalt' = AquiferSalt + leaching - baseflow - capillary - drain_salt`

   `RootSalt + AquiferSalt` changes only through irrigation input, baseflow
   export and drainage export.
8. ABI 57 layout 1 exposes the aquifer and coupling ledger. Engine/protocol
   advance to 0.34.0/0.35.0.

## Consequences

- Irrigation can create a delayed rise in groundwater, aeration loss and salt
  recycling even when root-zone leaching initially appears beneficial.
- Drainage reduces groundwater and salt but cannot act without constructed
  condition, maintenance and water to discharge.
- Storage capacity and response curves are Class-D engineering priors. A future
  hydrogeologic pack must provide depth, specific yield, soil texture and
  crop-duration evidence.

## Evidence base

- Ayers and Westcot (1985), *Water Quality for Agriculture*, FAO Irrigation and
  Drainage Paper 29 Rev. 1: <https://www.fao.org/4/t0234e/t0234e00.htm>.
- FAO (2001), *Drainage of Irrigated Lands*:
  <https://www.fao.org/4/ai587e/ai587e.pdf>.
- Steduto et al. (2012), *Crop Yield Response to Water*, FAO 66, including
  AquaCrop aeration stress: <https://www.fao.org/4/i2800e/i2800e00.htm>.

These establish causal directions and accounting requirements, not the numeric
priors of the synthetic Mesopotamian fixture.

## Verification

`tests/m12_salinity_drainage.flx` verifies both salt ledgers, combined regional
conservation, water/salt co-transport, continuous aeration stress, physical
drainage ablation, productive closure and legacy identity through ABI 57.
