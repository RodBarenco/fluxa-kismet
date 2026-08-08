# ADR 0011: M6 causal capability applications and multidomain boundary

- Status: Accepted
- Date: 2026-08-08

## Context

ADR 0010 made knowledge locally contextual, but capability scores did not yet
alter material history. A simulation could therefore finish much like the world
without labor, trade, institutions, or practical knowledge. Direct population
multipliers would make the numbers move while hiding the causal mechanism.

Historical outcomes also cross biological, energetic, productive, ecological,
geographic, health, market, infrastructural, social, cultural, political,
military, technological, migration, and shock domains. Five capability families
cannot be the ontology of that world, and labels such as religion, writing, or
state must remain Sentinel interpretations of emergent patterns.

## Decision

World Pack schema 5 adds `capability_applications`. Each row maps an arbitrary
capability family to a generic mechanism code and a bounded maximum effect. The
effective application is the complement-product of all local contributors:

```text
A_sm = 1 - product_c(1 - C_sc * maximum_effect_cm)
```

The session publishes applications to a neutral fixed-capacity bus before each
annual simulation step. Publication uses the previously committed capability
state, creating an explicit one-tick causal lag and avoiding algebraic cycles.
Consumers own their physics and bounds. The first vertical slice implements:

1. managed harvest, capped by environmental production potential;
2. stock protection, reducing spoilage hazard rather than deleting losses;
3. route capacity, increasing bounded physical carrying capacity;
4. transport protection, reducing transit hazard;
5. knowledge retention, reducing loss probability.

The bus reserves 16 mechanism codes but only implemented consumers receive
meaning. This is capacity, not a claim that the world has 16 dimensions. New
domains require their own conserved state, equations, validation, and ablation
before gaining a mechanism code.

Counterfactual validation uses identical seed and World Pack with the bus active
and disabled. Assertions target causal quantities such as normalized retained
stock, production, and downstream population. Absolute waste alone is not a
valid protection measure because a more productive world can retain more food
and also lose more total mass.

Fluxa implementation follows the complete game example's stable patterns:
neutral modules break coupling, orchestrators dispatch small sibling methods,
Block fields precede readers, and namespaced results are assigned to locals
before being passed onward. New functions stay below the 256-node boundary.

## Consequences

- Knowledge can now change population indirectly through explicit material
  chains without a magical demographic bonus.
- World Packs choose mappings, while the engine defines and bounds physics.
- The C ABI distinguishes capability definitions, local capability state,
  application definitions, and effects actually applied.
- One-tick lag makes replay order observable and deterministic.
- Sentinel may later classify writing-like or religion-like effects from state
  trajectories; those categories never become causal unlock flags.

## Next implementation: M7 political agglutination

Add persistent group and settlement relations built from material dependence,
distance, mobility, trust, kin/cultural and ritual affinity, common threats,
collective projects, past violence, and expected extraction. Influence remains
distributed; leadership and centralization emerge from its concentration.
Legitimacy, compliance, autonomy loss, inequality, coercion, rule-change speed,
and tension remain separate feedback states. No single threshold creates a
polity, government type, religion, or mandatory historical progression.
