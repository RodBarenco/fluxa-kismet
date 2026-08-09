# ADR 0026: M9 directed multigroup causal relations

- Status: Accepted
- Date: 2026-08-09

## Context

M9.0 conserves provenance groups, while ADR 0022 requires directed,
multilayer relations before coalition or mobilization can be represented. The
model also needs those relations to affect history without turning culture,
religion, ethnicity, technology, or geography into hard actor labels.

## Decision

For every ordered pair of living groups `(g,h)`, M9.1 observes physical exposure
from the current conserved group/cell distribution. Exposure is bounded by
co-residence or the declared sparse mobility graph; absent physical access
cannot be repaired by a social multiplier.

The current context prior comes from the two groups' origin cells and retains
affinity channels, common threat, conflict memory, and expected extraction as
separate observations. Equal origins mean shared initial context, not common
ethnicity, religion, political stance, or permanent identity.

Five persistent relation stocks are updated independently:

```text
material cooperation = exposure * mean(common threat, shared food stress,
                                       1 - extraction)
social cooperation = exposure * affinity * (1 - conflict memory)
political cooperation = exposure * common threat * (1 - extraction)
resource rivalry = exposure * mean(shared food stress, extraction)
political rivalry = exposure * mean(conflict memory, extraction)

stock(t) = 0.90*stock(t-1) + 0.10*target(t)
```

Cooperation is the mean of its three layers; rivalry is the mean of its two
layers. Both can be positive for the same ordered pair. Neither is the
complement of the other. No relation record, zero exposure, or two zero stocks
may be interpreted as neutrality; neutrality remains episode-relative future
state under ADR 0022.

The two aggregates publish to the existing one-tick relation bus, weighted by
the source group's current cell shares and by a baseline feedback weight of
`0.25`. They therefore alter feasible labor productivity and mortality hazards
on the next tick. They cannot raise production above the static environmental
potential, create food or water, bypass routes, or overwrite the hard envelope
of ADR 0025.

Rows use a stable ordered-pair key and are exposed by snapshot and C ABI
operation 43. The resolver scope reserve rises from 768 to 1024 because the
dispatcher and imported module surface grew; the hard limit of 256 AST nodes
per function/method remains unchanged.

## Consequences

- Six living groups produce 30 directed rows; direction can diverge as their
  distributions and future group-specific observations diverge.
- The same pair may cooperate materially while competing for resources or
  political influence.
- A same-seed consumer ablation must change physical history while leaving the
  first observed relation state unchanged.
- Current origin-cell context is a synthetic prior. Group-specific trade,
  asymmetric beliefs, coalition membership, episode stance, mobilization, and
  faction transfers remain future work.
- No polity, ruler, religion, culture, people, rebel group, or faction is
  inferred by this layer.

## References

- Cartwright and Harary, “Structural Balance”:
  https://doi.org/10.1037/h0046049
- Szell, Lambiotte, and Thurner, “Multirelational Organization of Large-scale
  Social Networks”: https://doi.org/10.1073/pnas.1004008107
- Kivela et al., “Multilayer Networks”:
  https://doi.org/10.1093/comnet/cnu016
- McAdam and Paulsen, “Specifying the Relationship Between Social Ties and
  Activism”: https://doi.org/10.1086/230319

