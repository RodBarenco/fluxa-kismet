# ADR 0019: M9 conserved provenance groups and group-specific legitimacy

- Status: Accepted
- Date: 2026-08-09

## Context

Settlement-level constituencies cannot represent different responses inside the
same place. A future faction, migration history, or coalition also cannot be
credible if people appear from a threshold instead of being transferred from
the demographic state. The World Pack already supplies population rows, but
previous milestones aggregated them after initialization.

## Decision

Each initial population row defines one stable provenance group identifier. The
identifier carries no automatic ethnic, religious, linguistic, class, national,
or political meaning. The engine preserves every group's integer population by
cell through aggregate births, deaths, and migration:

```text
group_after_demography(g,c) = round_share(group(g,c), population(c),
                                          population_after_demography(c))
group_next(g,o) -= migrating_share(g,o)
group_next(g,d) += migrating_share(g,o)
sum_g group_next(g,c) = aggregate_population_next(c)
```

Quotients use integer floors and remainders are assigned deterministically to
the last present group, making the
cell and global identities exact rather than approximately conserved. Births
and deaths are proportional because the engine has no evidence-backed
group-specific biological rates.

Local legitimacy now has one row per active settlement/group pair. Material
performance remains local; participation compares political share to global
population share; symbolic alignment uses the group's origin context relative
to the current dominant influence source. Legitimacy memory is keyed by the
stable settlement/group pair. Political feedback is population-weighted before
being published to the existing cell bus.

## Consequences

- Demography, migration, settlement composition, legitimacy, and the C ABI now
  preserve and expose the same people.
- Diversity alone produces no conflict, identity, faction, or political goal.
- Group identifiers remain fixed provenance labels; membership choice,
  coalition, conversion, assimilation, and factional fission are not yet state.
- The Babylonia-inspired fixture splits one central population row into two
  synthetic groups without changing the cell or world population total.
- ABI operation 42 exposes positive group/cell rows; legitimacy operation 41
  advances to layout 2 with explicit settlement, group, and population fields.
