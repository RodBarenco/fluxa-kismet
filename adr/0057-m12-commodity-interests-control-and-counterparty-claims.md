# ADR 0057 — M12 commodity interests, control and counterparty claims

- Status: Accepted; M12.5b first resolution implemented
- Date: 2026-08-16
- Related: ADR 0025, ADR 0027, ADR 0040, ADR 0056

## Context

A physical stock does not identify who benefits from it, who may decide its
use, or who holds an enforceable promise against another actor. Collapsing
these states would make political influence equal ownership, capacity equal
wealth, or a promise equal matter. It would also exclude common, plural,
unallocated and contested arrangements found across historical societies.

Natural occurrence is earlier still. Geology may place a material in a cell,
but recoverability depends on knowledge, discovery, grade, geometry,
accessibility, technique, tools, energy, labor, infrastructure and social
feasibility. Those properties belong to the World Pack; occurrence alone never
creates an extractable inventory.

## Decision

1. A World Pack may declare `commodity_interests` over a local commodity pool.
   Each row identifies cell, commodity and population group, with independent
   beneficial `ownership_share_ppm` and decision `control_share_ppm`.
2. Ownership and control sums are independently bounded by one million ppm.
   Their remainder is explicitly unallocated; the engine does not silently
   assign it to the largest, local or politically dominant group.
3. Shares describe undivided participation in the changing physical pool.
   Derived units are `floor(stock * share)`. Share transfer is zero-sum and
   cannot create or destroy stock.
4. A World Pack may declare `initial_transferable_claims` by holder, issuer,
   commodity denomination and amount. A claim is one matrix entry: the same
   amount is the holder's asset and issuer's liability.
5. Claim issue, holder transfer and extinction mutate only the claim matrix.
   They do not produce goods, settle transport, confer control, or guarantee
   collectability. Physical settlement remains a later explicit transaction.
6. ABI operation 60 exposes participation/control rows and holder–issuer claim
   rows. Legacy packs preserve exact empty ledgers.

## Geological and extraction boundary

Future extraction definitions remain World-Pack data and must separate:

- geological knowledge/confidence and in-place amount;
- grade/quality, depth, geometry and depletion state;
- physical accessibility and transport connection;
- required knowledge/capability, tools and installations;
- labor, energy and material inputs;
- recovery fraction, waste/tailings and environmental transformation;
- institutional permission, control and operational withdrawal rights.

This list is a schema commitment, not a completed extraction model. It follows
the UNFC separation of geological knowledge, project feasibility and
economic/social viability. The runtime must not contain material-name branches;
fictional and terrestrial resources use the same property-based contract.

## Consequences

- Private, communal, plural and unallocated pools use one representation.
- Control may be concentrated while benefits are distributed, or vice versa.
- Claims can circulate without being confused with commodities or net wealth.
- ADR 0058 now adds producer organizations, input-control authorization and
  explicit allocation of newly produced output without treating allocation as
  automatic pool ownership. Conserved exchange settlement remains required.
- Claims have no price, maturity, enforcement, default risk or payment effect
  yet; routes and counterpart transactions cannot consume them in this slice.

## Evidence

Schlager and Ostrom distinguish operational access/withdrawal from management,
exclusion and alienation, supporting separate benefit and control dimensions.
The UN System of National Accounts recognizes a financial claim together with
a corresponding counterparty liability. UNFC classifies resources along
geological, feasibility and economic/social axes, so geological presence is
not treated as automatic production.

## Verification

`tests/m12_multicommodity_production.flx` proves independent shares, unallocated
remainders, zero-sum share transfer, claim asset/liability symmetry, claim
issue/extinction without physical stock mutation, persistence across production
and exact empty behavior for legacy packs.
