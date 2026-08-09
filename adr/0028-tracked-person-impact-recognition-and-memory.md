# ADR 0028: Tracked-person impact, recognition, and memory boundary

- Status: Accepted; implementation boundary
- Date: 2026-08-09

## Context

Particular people can accelerate discovery, connect networks, organize labor,
mediate conflict, concentrate resources, command forces, preserve practices, or
become durable symbols. They are not limited to political leaders. At the same
time, randomly spawning a “great person” would create unexplained agency,
duplicate population, and confuse real impact with later fame.

## Decision

No important person will be generated as an effect or historical category.
Future tracked persons must be members of the conserved population:

```text
P[g,c,t] = untracked[g,c,t] + count(tracked persons in g,c,t)
```

Birth, ageing, migration, injury, and death must update both sides without
double counting. Tracking is an observability promotion of an existing person,
not creation of another person.

A person's causal contribution will be domain-specific and bounded by:

```text
impact_d = competence_d * opportunity_d * accessible_resources_d
           * network_reach_d * institutional_fit_d * physical_feasibility_d
```

No universal genius or charisma scalar may accelerate every domain. Teams,
teachers, collaborators, followers, institutions, opponents, and material
resources remain causal. A person's death may remove coordination while a
transmitted practice persists.

Actual impact, contemporary recognition, resource access, and historical memory
are separate stocks. Recognition can feed back into resources and opportunity,
creating cumulative advantage; it can also misattribute collective work.
Memory depends on transmission media, institutions, oral networks, monuments,
political sponsorship, suppression, and later reinterpretation.

The engine will expose generic effect signatures: affected domain, resources
mobilized, networks bridged, acceleration relative to a counterfactual,
beneficiaries, harmed groups, persistence, recognition, and memory. Sentinel
may later say that a signature resembles an inventor, administrator, healer,
merchant, commander, ritual specialist, artist, founder, or other historically
salient role. The engine will not assign those identities.

## Required validation before implementation

- Exact tracked/untracked population conservation.
- No impact without domain opportunity, resources, network, and feasible path.
- Same-seed removal/substitution counterfactuals for attributed impact.
- Team and institutional contributions retained rather than assigned wholly to
  one person.
- Recognition and memory can diverge from actual causal impact.
- Death, migration, succession, teaching, and knowledge retention invariants.

## Consequences

- Leadership remains only one possible kind of individual influence.
- “Important” becomes a Sentinel interpretation of measured trajectory, never
  a spawned class or hidden bonus.
- M9.2 surplus and capacity provide resources/opportunities that future people
  may use, but do not automatically create a notable individual.
- Tracked-person conservation and life course precede strategic commanders,
  dynasties, named inventors, or remembered founders.

## References

- Flannery, “Process and Agency in Early State Formation”:
  https://doi.org/10.1017/S0959774300015183
- Merton, “The Matthew Effect in Science”:
  https://doi.org/10.1126/science.159.3810.56
- Bol, de Vaan, and van de Rijt, “The Matthew Effect in Science Funding”:
  https://doi.org/10.1073/pnas.1719557115
- Liu et al., “Modeling knowledge diffusion in scientific innovation networks”:
  https://doi.org/10.1007/s11192-015-1761-9

