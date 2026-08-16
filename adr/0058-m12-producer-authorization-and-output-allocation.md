# ADR 0058 — M12 producer authorization and output allocation

- Status: Accepted; M12.5c implemented
- Date: 2026-08-16
- Related: ADR 0040, ADR 0056, ADR 0057

## Context

Recipes previously consumed shared inputs and credited a local pool without
identifying which organization could operate the process or to whom its new
output was allocated. Treating every producer as fully authorized would erase
input control; distributing new output using the pool's old ownership shares
would reward non-producers automatically.

## Decision

1. World Packs may declare plural `production_operators` by cell, recipe and
   population group. Operational `capacity_share_ppm` and
   `output_share_ppm` are independent fields, with output share bounded by the
   declared capacity share.
2. For each operator, usable capacity is the minimum of its declared capacity
   and its decision-control share over every recipe input. Recipe authorization
   is the bounded sum of those usable shares.
3. Realized batches are multiplied by authorization before physical input
   limits are applied. Input, labor, declared capacity and technical capability
   remain prior bounds.
4. Realized output is attributed among operators using their output weights,
   each bounded again by actual input control and normalized by total recipe
   authorization. Integer truncation and undeclared shares remain explicitly
   unallocated physical output.
5. Producer allocation is not pool ownership, payment, a transferable claim or
   guaranteed delivery. Those states change only through later conserved
   settlement mechanisms.
6. ABI operation 60 layout 2 appends operator definitions and realized output
   allocation. Packs without operators preserve an exact empty identity.

## Consequences

- Production responds continuously to plural control rather than a categorical
  owner or leader.
- Capacity, input authority and output benefit may be distributed differently.
- No operator can allocate more output weight than its effective authority.
- Unallocated output remains in physical inventory and is visible; it is not
  silently assigned to the dominant group.
- Multicommodity routing and double-sided settlement remain the next slice.

## Evidence

Schlager and Ostrom's bundle-of-rights analysis supports separating use and
management authority from alienation and benefit. Grossman and Hart support
the relevance of residual control when contracts are incomplete. The System
of National Accounts and supply/use accounting support attributing production
without confusing it with payment or a financial claim. No universal ancient
organizational coefficient is inferred from these sources.

## Verification

`tests/m12_multicommodity_production.flx` proves plural authorization, a
continuous response to a control transfer, deterministic producer allocation,
explicit integer remainder, physical supply/use closure, ablation and legacy
identity. The C ABI suite proves layout 2 and cross-process replay.
