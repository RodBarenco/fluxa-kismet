# ADR 0056 — M12 multicommodity inventories and production recipes

- Status: Accepted; M12.5a implemented
- Date: 2026-08-16
- Related: ADR 0025, ADR 0027, ADR 0040, ADR 0055

## Context

Food is conserved by the demographic ledger, but other resources previously
existed only as static geophysical occurrences. There was no economic inventory
and no generic way to transform several inputs plus labor into a product. Money,
tribute, craft specialization or purchasing power built on that absence would
create value without a physical production counterpart.

## Decision

1. Reuse World-Pack resource identifiers as commodity types while keeping
   geophysical occurrences and economic inventories as different states.
2. Add optional initial commodity stocks, production recipes and a separate
   input table. A recipe declares one output, any number of inputs, a labor-task
   code, labor per batch, optional capability mechanism and per-cell capacity.
3. For commodity `q` in cell `c`, close the annual supply/use identity exactly:

   `S'_(c,q) = S_(c,q) - intermediate_use_(c,q) + output_(c,q)`.

4. Bound recipe batches by available task labor, declared capacity, capability
   when required, and every physical input. Inputs are debited before outputs
   are credited, so output from one recipe cannot feed another in the same tick.
5. Recipes compete deterministically for remaining inputs and labor in declared
   order in this first resolution. Proportional buyer/producer allocation belongs
   to the later M12.5 route and market layer.
6. Commodity production consumes real labor. Task-5 labor is also removed from
   the residual labor available to surplus-supported capital.
7. ABI operation 59 exposes sparse stock, input-use, output and residual rows.
   Packs without the optional model preserve the exact empty identity.

## Consequences

- Production and specialization can now be constructed from inspectable
  physical recipes rather than scalar bonuses.
- A resource occurrence is not automatically owned, extracted or available as
  inventory; extraction remains a later explicit recipe/boundary.
- Input use and product supply are conserved per product. Cross-product mass
  comparisons require compatible World-Pack units and explicit residual/waste
  commodities where applicable.
- ADR 0057/M12.5b represents pool participation, decision control and claims;
  ADR 0058/M12.5c adds organizations, authorization and output allocation.
  Multicommodity transport, barter, tribute and credit remain pending.

## Evidence

Eurostat physical material-flow accounts distinguish extraction, imports,
exports, use and processed outputs. Eurostat supply/use methodology requires
product supply to equal intermediate use, final use, capital formation and
exports. Leontief's input-output formulation motivates explicit technical input
coefficients without implying that modern coefficients apply historically.

## Verification

`tests/m12_multicommodity_production.flx` proves input debit, output credit,
labor debit, capacity bounds, exact per-product residuals, production ablation,
separation from geophysical occurrences and legacy identity.
