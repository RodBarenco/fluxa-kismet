# ADR 0052 — M12 conserved short intercell water conveyance

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-16
- Related: ADR 0024, ADR 0025, ADR 0039, ADR 0051

## Context

ADR 0051 allowed maintained earthworks to retain water inside one cell. It did
not represent the historically decisive act of withdrawing water beside a
river and delivering it to nearby cultivable land. Treating delivery as a new
target-cell input without debiting a source would create water; dividing source
water independently for every target would oversubscribe it.

The first intercell slice must remain small enough to preserve annual
interruptibility and deterministic integer accounting. Regional branching
networks, reservoirs, pumping and drainage require additional stocks and
operating decisions.

## Decision

1. At World initialization, each target chooses the nearest active river cell
   within at most two Manhattan grid cells. Ties retain deterministic cell-slot
   order. A source is physically eligible only when:

   `elevation_target <= elevation_source + maximum_lift_m`.

   The engineering pack permits two metres of local lift/grade accommodation;
   this is a Class-D prior, not a claim about a specific ancient canal.

2. Annual target demand uses last year's observed water deficit, current
   constructed condition and current crop-water demand:

   `D_j = ETm_j * (1 - F_water,j,t-1) * delivery_fraction_j`.

   There is no fixed settlement or population threshold. A zero deficit, zero
   constructed condition or absent eligible source produces zero demand.

3. Withdrawable source water is a bounded fraction of the prepared renewable
   river boundary input:

   `A_s = RiverInput_s * maximum_withdrawal_fraction`.

   For targets sharing source `s`, allocation is proportional when total demand
   exceeds availability:

   `X_j = D_j` when `sum(D_s) <= A_s`, otherwise
   `X_j = A_s * D_j/sum(D_s)`.

   Integer floors may leave water unwithdrawn but can never oversubscribe the
   source.

4. Delivery declines multiplicatively with grid distance:

   `Delivered_j = X_j * retention_per_cell^distance_j`

   `Loss_j = X_j - Delivered_j`.

5. The hydrologic ledger records `X_j` as an output of the source cell and
   `Delivered_j` as an input of the target cell. Thus every cell still has zero
   balance residual, and regionally:

   `sum(Withdrawal) = sum(Delivery) + sum(ConveyanceLoss)`.

6. Delivered water enters the existing surface/infiltration path. It has no
   direct production multiplier; effects still pass through ET, FAO `Ky`, food
   and later causal systems.

7. A dedicated conveyance-consumer ablation disables only intercell transfer,
   preserving local earthworks, construction and maintenance. This separates
   the two landscape mechanisms experimentally.

8. ABI 55 advances to layout 2 with source cell, route distance, demand,
   withdrawal, delivery and loss. Engine/protocol advance to 0.32.0/0.33.0.

## Consequences

- Nearby dry cells can receive renewable river water without erasing source
  scarcity, topography, distance or conveyance loss.
- Several targets compete for one finite annual source through a deterministic
  proportional allocation rather than iteration-order priority.
- The fixed nearest-source topology is a first resolution. Dynamic branching,
  source switching, canals crossing inactive cells, reservoirs, seasonal flow,
  political allocation, material stocks, pumping energy, drainage and salinity
  remain pending.
- The two-cell engineering reach is a declared model-domain limit, not a
  universal maximum canal length.

## Verification

`tests/m12_constructed_water_control.flx` verifies positive withdrawal and
delivery, `withdrawal = delivery + loss`, exact per-cell hydrologic balance,
spatial production closure, conveyance-only ablation, full landscape ablation
and exact legacy identity.
