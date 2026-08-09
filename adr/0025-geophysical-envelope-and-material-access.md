# ADR 0025: Geophysical envelope and material access

- Status: Accepted
- Date: 2026-08-09

## Context

Technology changes access, conversion, transport, storage, and use efficiency,
but it does not erase the location, quantity, quality, or renewal rate of matter
and energy. A hyperarid region does not become naturally wetter than an alluvial
river system because irrigation knowledge exists. Water can be captured,
transferred, pumped, reused, or desalinated only from a source and at explicit
energy, material, infrastructure, loss, maintenance, and waste costs.

The current World Pack already stores climate, precipitation, river class,
topography, soil, land fractions, resources, and sparse mobility. These values
must become physical boundary conditions for landscape transformation rather
than decorative descriptors or bonuses that capabilities can override.

## Decision

### 1. Preserve a hard physical envelope

For every resource `r`, cell `c`, and tick `t`, future state must distinguish:

```text
stock[r,c,t]          finite material currently present
renewal[r,c,t]        physically generated flow
inflow/outflow        transported material
accessible[r,c,t]     subset reachable with current infrastructure
extraction[r,c,t]     material removed this tick
loss/waste[r,c,t]     transformed but not delivered product
```

The general conservation identity is:

```text
stock(t+1) = stock(t) + renewal + inflow
             - extraction - outflow - irreversible_loss
```

No knowledge, institution, polity, or capability may add material outside an
explicit source or renewal process.

### 2. Separate natural favorability from achieved supply

Natural favorability describes the geophysical site: precipitation, runoff,
aquifer recharge, river flow, soil, elevation, slope, climate, and distance to
sources. Achieved supply describes what a society delivers after infrastructure
and conversion.

A dry coastal cell may achieve high delivered freshwater through desalination
and transport, but it remains naturally water-poor and pays the required energy,
capital, maintenance, intake, brine, and conveyance costs. This distinction
prevents achieved output from silently rewriting geography.

### 3. Technology acts on feasible operations

Capabilities may:

- discover or measure a resource;
- increase the accessible fraction of a known stock;
- reduce conversion, transport, or storage losses;
- substitute one material or energy source for another;
- raise recycling or recovery;
- construct infrastructure that moves a conserved flow;
- raise extraction rate, potentially accelerating depletion.

Capabilities may not:

- create water, ore, fertile soil, land area, biomass, or energy ex nihilo;
- exceed transport capacity or source availability;
- make access cost independent of distance, terrain, depth, quality, or hazard;
- turn a renewable flow into an unlimited stock;
- conceal depletion, pollution, heat, brine, tailings, or other declared waste.

### 4. Hard bounds precede socioeconomic multipliers

The causal order for production and transformation must be:

```text
geophysical availability
-> technically accessible quantity
-> constructed extraction/conversion capacity
-> labor, organization, and energy utilization
-> delivered useful output
-> social distribution and political allocation
```

Social or political coordination can determine how much feasible capacity is
realized and who receives its product. It cannot multiply output beyond the
material and energy envelope.

### 5. Renewable, nonrenewable, and imported supply remain distinct

Withdrawal may temporarily exceed local renewable flow by drawing down stored
groundwater, soil reserves, forests, or mineral stocks. This is not renewed
productivity and must reduce future stock. Imported material increases local
supply while decreasing another location or external source and consuming route
capacity. Reuse delays loss but does not create perfect circularity unless every
declared physical loss is zero.

## Required validation

- Exact source/sink balances for every implemented material.
- Zero source and zero stored stock imply zero extraction regardless of
  capability value.
- Increasing technology cannot violate stock, flow, energy, or route capacity.
- Same technology produces different outcomes under different geophysics.
- Drawdown raises current access only by reducing future stock.
- Desalination, pumping, transfer, and recycling expose their energy, material,
  infrastructure, loss, and waste paths before affecting delivered water.
- Snapshots retain both natural favorability and achieved supply.

## Consequences

- Atacama-like hyperaridity and Babylonia-like alluvial water access remain
  physically different even if both societies know irrigation.
- Technology can radically change habitation and achieved production, but only
  by paying explicit physical costs inside the envelope.
- ADR 0024's landscape transformations become constrained flows rather than
  unconstrained productivity modifiers.
- The next implementation should reuse World Pack geography and sparse routes
  as hard inputs before adding new water, soil, energy, or material stocks.

## References

- FAO AQUASTAT, definition of internal renewable water resources:
  https://www.fao.org/faoterm/viewentry/en/?entryId=100400
- Elimelech and Phillip, “The Future of Seawater Desalination”:
  https://doi.org/10.1126/science.1200488
- Ritter et al., “A 68 ka precipitation record from the hyperarid core of the
  Atacama Desert”: https://doi.org/10.1016/j.gloplacha.2019.103054
- Jacobsen and Adams, “Salt and Silt in Ancient Mesopotamian Agriculture”:
  https://doi.org/10.1126/science.128.3334.1251

