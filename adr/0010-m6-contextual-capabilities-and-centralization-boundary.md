# ADR 0010: M6 contextual capabilities and centralization boundary

- Status: Accepted
- Date: 2026-08-08

## Context

M5 represents discovery, diffusion, adoption, loss, specialists, and local
institutions, but knowledge still has no explicit practical effect. M6 must not
encode a sequence in which counting, writing, an administrative institution, a
population threshold, or a date automatically creates a polity. Historically,
material interdependence, politics, culture, religion, mystical practice,
leadership, coercion, and knowledge can reinforce or oppose one another.

Centralization also creates a feedback tension: it can reduce coordination cost
and provide collective goods while increasing extraction, imposed rules,
inequality, lost autonomy, and resistance. A polity cannot be the first cause of
that process; it must be a persistent result of it.

## Decision

World Pack schema 4 adds a bounded `capability_effect` catalog. Each row maps an
arbitrary knowledge identifier to a stable generic capability family and stores
base, institutional-context, and specialist-practice weights. The current
families are quantification, durable records, coordination, information
accuracy, and administrative reach. They are engine affordances, not named
technologies, eras, government types, or guaranteed outcomes.

For settlement `s`, capability family `c`, and contributing effect `e`:

```text
context_e = (1 - wI_e - wS_e) + wI_e I_s + wS_e S_se
u_e       = base_e * adoption_se * context_e
C_sc      = 1 - product_e(1 - u_e)
```

All terms use bounded ppm arithmetic. `I_s` is observed local institutional
support and `S_se` is specialist sufficiency relative to the knowledge's own
maintenance requirement. The complement product permits several independently
acquired practices to support one capability without unbounded additive scores.
Partial adoption produces partial capability; a categorical adoption threshold
does not act as a magical unlock.

Capability state is a preallocated sparse settlement-by-family table. Definition
rows do not grant state globally, and independent discovery remains distinct
from diffusion. Capability effects participate in causal and replay checks while
arbitrary catalog identifiers remain causally irrelevant.

The session now prevalidates every active phase before advancing a tick. Each
current phase computes and commits its own bounded deltas, and capability state
is calculated after knowledge and institutions for the same tick. Before M6
introduces tax transfers or military casualties across subsystem ownership, the
same boundary must be expanded into explicit prepare, validate, and global
commit stages; no cross-system debit may be applied early.

## Consequences

- Counting and writing-like knowledge can improve several abilities without
  directly creating leadership, a polity, taxation, or territorial control.
- Different knowledge can converge on the same capability and the same
  knowledge can support several capabilities.
- Local adoption, practice, and institutions make the same definition produce
  different effects in different places and years.
- The C ABI exposes both effect definitions and effective local capability state.
- Capability family count is structurally bounded so the steady-state table is
  fixed-capacity and cannot fail after tick prevalidation.

## Next implementation: M6.1

M6.1 will model political agglutination as a persistent coordination network
between settlements and groups. Affinity will be composed from material
interdependence, common threats, trust, cultural and religious overlap, ritual
ties, projects, distance, past conflict, and expected extraction. None of these
components alone will create a polity.

Influence will be distributed among local institutions or leadership sources;
centralization will be derived from normalized influence entropy rather than a
government-type flag. Legitimacy and tension will remain separate per-group
states. Benefits, procedural consistency, participation, symbolic alignment,
burdens, autonomy loss, inequality, coercive injury, and the speed of rule
change will update them independently. The first M6.1 fixture will stop before
taxation, diplomacy, or war and validate agglutination, fragmentation, multiple
leadership forms, and the absence of mandatory political progression.
