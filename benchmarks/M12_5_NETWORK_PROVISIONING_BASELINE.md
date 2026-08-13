# M12.5 network-provisioning projection baseline

- Date: 2026-08-09
- Engine/protocol: `0.22.0` / `0.23.0`
- Causal formula remains: `fk-formulas-m12-cellular-hydrology/1.0.0`
- Fixture/seed: `synthetic-minimal` / `515151`

## Scope

This is a read-only attribution over M4's already-causal conserved food trade.
It does not implement payment, wealth, barter, tribute, credit or non-food
commodities. Local food is allocated after exports; imports are attributed to
consumption only when local food does not cover it.

## Importing settlement after three annual ticks

| Observable | Result |
|---|---:|
| local food coverage | 685,312 ppm |
| network food coverage | 928,964 ppm |
| locally supportable population | 369 |
| network-supportable population | 500 |
| externally supported population | 141 |

The fixture proves that delivered physical food can support more people than
the immediate local supply without changing the geophysical production limit.
Global and per-edge food conservation still pass. ABI 50 additionally proves
for every settlement row that network food equals local-after-exports plus
delivered imports and that externally supported population is bounded by actual
population.

## Deferred causal economy

- conserved non-food products and production recipes;
- ownership/control and transferable purchasing claims;
- symmetric barter/payment and non-double-spending allocation;
- tribute, redistribution, gift and coercive extraction mechanisms;
- credit assets/liabilities, insolvency and terms of trade;
- supplier diversity, concentration and route-failure stress.
