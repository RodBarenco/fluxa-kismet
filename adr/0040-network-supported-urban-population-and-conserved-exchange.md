# ADR 0040 — Network-supported urban population and conserved exchange

- Status: Accepted boundary; local/network food-support projection implemented
- Date: 2026-08-09

## Context

A settlement's immediate soil is not a hard population ceiling. The existing
food ledger already lets delivered imports enter consumption, but M4 routes
food surplus to food deficit without a conserved payment or exchanged product.
M9.2 capital is accumulated organized worker-year capacity, not money, treasure
or a transferable claim. Treating it as purchasing power would turn an abstract
capacity directly into food and conceal who produced and surrendered the food.

Comparative zooarchaeology across ancient Southwest Asia finds systematic rural
to urban provisioning and cases where urban demand exceeded immediate local
productive capacity. Historical cases also connect large urban populations to
river/sea transport, fiscal demand, storage and investment. These arrangements
could diversify sources and buffer a local failure, but could also transfer
pressure to rural producers and expose cities to route, political, price and
supply shocks.

## Decision

Separate three quantities for every settlement:

```text
local_food_capacity = local_food_available / per_person_need
network_food_capacity = (local_food_available + delivered_net_imports)
                        / per_person_need
external_support_share = imported_food_consumed / total_food_consumed
```

None is a hard population cap. Actual population responds through food
adequacy, mortality, migration and attraction. A city may remain larger than
local capacity while the network closes its material deficit.

Future economic exchange must be multicommodity and double-sided. For commodity
`q`, a shipment is bounded by real origin supply, route/handling capacity,
losses, destination storage and a buyer's allocated purchasing claim:

```text
ship(i,j,q) <= min(exportable(i,q), route_capacity(i,j,q),
                    storage_gap(j,q), buyer_budget(j,q)/delivered_price(i,j,q))
delivered = shipped - transport_loss
```

Payment must be another conserved flow: a reverse commodity in barter, a
transferable claim backed by prior production/tax/asset, tribute with an
explicit coercive relation, or credit that creates an equal liability. Seller
and buyer balances update together; one budget cannot be spent twice.

Agglomeration may create exportable craft, administrative, information,
transport or other products only through explicit labor, skills, inputs,
capital services and demand. “Service exports” require a paying counterparty.
The current M9.2 capacity stocks may reduce production, preservation,
coordination or exchange costs, but are not themselves spendable wealth.

Urban resilience must depend on source diversity as well as volume. Multiple
partly independent suppliers can buffer local failure; correlated drought,
route closure, war, extraction, rural depletion, price shocks or exhausted
claims can remove that support. Imports may be market exchange, redistribution,
tax, tribute, gift, aid or coercion; the engine retains the mechanism while a
Sentinel may interpret the resulting pattern.

## Required implementation order

1. Add conserved non-food material/product stocks and production recipes.
2. Add ownership/control and transferable claims separately from capacity.
3. Generalize route capacity, loss, storage and allocation by commodity.
4. Implement barter/payment/tribute/credit ledgers with counterparty symmetry.
5. Expose local versus network-supported population and dependency concentration.
6. Feed expected income, food access, prices and disruption risk into attraction.
7. Test route closure, buyer insolvency, supplier failure, coercive extraction
   and diversified-source buffering with no created goods or purchasing power.

## Consequences

Large cities can emerge beyond immediate local food capacity without violating
the geophysical envelope. Their support is relocated to observable hinterlands
and networks rather than erased. Capital can enable trade but cannot conjure
food. The model can distinguish mutually beneficial exchange, fiscal transfer,
tribute and coercive extraction, and can represent both urban resilience and
rural cost.

## Implemented slices

Engine `0.22.0` adds read-only local food after exports, network food available,
local/network coverage, imported food actually required after local allocation,
local/network supportable population and externally supported population. ABI
operation 50 exposes one row per settlement. This projection does not add a
payment mechanism; M4's already-causal delivered food remains the sole cause.
`tests/m4_settlements_markets.flx` proves the decomposition, bounds and a
settlement whose network-supported population exceeds its local support.

Engine `0.36.0` adds M12.5a inventories and production recipes under ADR 0056.
It completes implementation-order item 1 for generic non-food products, but
does not reinterpret M4 food transfers as paid exchange. Engine `0.37.0` and
ADR 0057 add the first resolution of item 2: independent pool participation,
decision control and holder–issuer claims. Producer authorization and items
3–7 remain.

## Evidence

Gaastra, Lawrence and Tumolo (2024) provide comparative archaeological evidence
for long-run rural–urban animal provisioning in Southwest Asia. Kennedy (2011)
links large Mesopotamian cities to productive potential, river transport,
fiscal demand and infrastructure. Anderson and van Wincoop (2003) support
bilateral trade costs relative to all alternatives. These sources constrain the
architecture; no ancient universal coefficient is inferred from them.
