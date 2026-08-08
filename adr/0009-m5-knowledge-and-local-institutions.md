# ADR 0009: M5 knowledge state and local administrative institutions

- Status: Accepted
- Date: 2026-08-08

## Context

M5 must add knowledge, diffusion, specialists, institutions, and administrative
capacity without making a definition automatically true everywhere. The formula
contract requires `discovered != diffused != adopted != institutionalized`, hard
prerequisites, non-global diffusion, and possible knowledge loss. Institutions
and state capacity have no universal scientific equation and must remain
observable component models rather than a generic civilization score.

## Decision

World Pack schema 3 contains bounded generic `knowledge_definition` and
`institution_definition` catalogs plus separate initial knowledge-state rows.
Catalog IDs carry no behavior by name. Knowledge state is a preallocated sparse
settlement-by-definition table with independent-discovery, diffusion, adoption,
institutionalization, specialist, and loss fields.

Hard prerequisites make discovery unavailable until the prerequisite is locally
adopted. Independent discovery uses a versioned annual hazard and hierarchical
deterministic draw. Realized market exchange provides M5's contact edge for
external diffusion; adoption then follows separate innovation and imitation
terms. Low specialist counts expose adopted knowledge to bounded stochastic
loss, while institutional support protects it. Event history is represented by
bounded counters rather than an ever-growing log.

Adult labor remains conserved and now explicitly allocates knowledge specialists
and administrators. A local administrative institution requires adopted
knowledge, enough administrators, and two qualifying years. Its capacity is the
minimum of normalized knowledge adoption and administrative staffing. This is
local organized capacity, not yet a polity, territorial claim, tax system, or
player command executor.

The simulation tick completes settlement and market state before the knowledge
phase. Knowledge and institution deltas are calculated and applied atomically
inside their phase. KCAL knowledge and state families remain at identity in the
baseline; catalog definitions, state identities, and emergent results are never
K-scaled.

## Consequences

- A catalog entry does not grant knowledge to any population or settlement.
- Independent discovery, incoming diffusion, adoption, and institutionalization
  can be queried and tested separately.
- The six-cell fixture demonstrates diffusion through a trade transit cell,
  prerequisite-gated discovery, two local institutions, and late knowledge loss.
- Trade is only the first contact network. Migration, conquest, teaching,
  writing, religion, diplomacy, and dedicated information routes remain later
  diffusion channels.
- Legitimacy, taxation, territorial administration, polities, and coercive reach
  remain M6 responsibilities.
