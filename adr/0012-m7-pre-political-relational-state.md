# ADR 0012: M7 pre-political multidomain relational state

- Status: Accepted
- Date: 2026-08-08

## Context

Material surplus, trade, knowledge, or population cannot independently create a
state. Political agglutination historically mixes geography, interdependence,
mobility, trust, culture, ritual, threats, conflict, extraction, legitimacy,
coercion, and the practical capacity to coordinate. Compressing these domains
into a few unnamed parameters would make leadership appear hardcoded even if no
government label existed.

## Decision

M7 begins with persistent canonical relations between unordered settlement
pairs. The first implemented observation layer stores accessibility, delivered
trade interdependence, migration contact, food-security similarity, price
convergence, knowledge overlap, coordination overlap, learned trust, tension,
and agglutination conditions as separate bounded ppm fields.

Accessibility may traverse two physical edges. Trust is a slowly retained
memory updated by observed trade and migration contact. Tension currently
observes distance and price divergence. Agglutination combines the implemented
positive conditions and is attenuated by tension, but it is not a polity,
leadership flag, or transition threshold.

Cultural and symbolic affinity, ritual ties, common-threat alignment, past
conflict, coercive injury, extraction expectations, inequality, autonomy loss,
and procedural legitimacy remain explicit missing channels. They contribute
nothing until backed by their own state and evidence; they are not folded into
trust or assigned neutral constants.

All calculations are split into small sibling methods below Fluxa's 256-node
function boundary. Namespaced results are materialized before reuse where call
shape could otherwise corrupt bindings.

## Consequences

- The engine can observe conditions resembling early federation, alliance, or
  integration without naming any of those outcomes.
- Sentinel can later classify relation histories; its labels do not feed the
  causal model.
- A polity remains impossible in this slice, by design.
- Leadership requires the next layer: multiple influence sources, contribution
  and dependency flows, legitimacy per group, and centralization derived from
  influence concentration rather than a leader type.
