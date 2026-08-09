# ADR 0020: Grievance, mobilization, and faction fission boundary

- Status: Accepted
- Date: 2026-08-09

## Context

M8.2 introduced grievance and resistance, but neither is an actor. Turning a
high scalar directly into a rebel group would conflate dissatisfaction,
collective action, organization, and armed conflict. It would also make
population appear unless membership were connected to the conserved group
state.

Research supports a staged distinction. Individual participation depends on a
distribution of thresholds, not an average hard cutoff. Publicly visible
opposition can cascade while private preferences remain hidden. Grievance alone
does not predict rebellion: organization, resources, networks, political
opportunity, exclusion, and state capacity alter whether and how people act.
Diversity by itself is therefore not a conflict multiplier.

## Decision

Current `grievance`, `compliance`, and `resistance` remain dispositions and
causal pressures. They do not create a group, faction, leader, rebellion, or
casualty event. A later implementation must preserve this sequence:

```text
experienced conditions
-> latent grievance and private preference
-> expressed dissent and perceived participation
-> mobilization readiness
-> coalition alignment and organization
-> stochastic fission hazard
-> conserved membership transfer into a faction
-> selected action repertoire
```

Mobilization readiness must combine grievance with network reach, cohesion,
organizational resources, political opportunity, and perceived participation,
attenuated by risk and repression. It must use a distribution of actor
thresholds or an equivalent heterogeneous representation, never one universal
rebellion threshold.

If fission is realized, members move from existing provenance groups into a
separate organizational membership state. No people are created. A faction may
cross provenance identities and a provenance group may contain supporters,
opponents, and nonparticipants. Its action repertoire may include exit or
migration, evasion, noncompliance, protest, bargaining, sabotage, or armed
rebellion; these are alternatives selected from capabilities, opportunity, and
cost, not mandatory rungs of one ladder.

## Consequences

- A dissatisfied population can remain inactive, negotiate, exit, or mobilize.
- Resistance in the current engine must not be reported as a rebel population.
- Implementation is deferred until network/organization, resources/logistics,
  coercion/repression, leadership/faction, and explicit event/casualty states
  exist alongside conserved group composition.
- Sentinel may later classify emergent effects as rebellion-like, religious-like,
  or political without those labels being hardcoded into group identity.

## References

- Granovetter, “Threshold Models of Collective Behavior”:
  https://doi.org/10.1086/226707
- Kuran, “Sparks and Prairie Fires”:
  https://doi.org/10.1007/BF00116762
- Wimmer, Cederman, and Min, “Ethnic Politics and Armed Conflict”:
  https://doi.org/10.1177/000312240907400208
- Cederman, Wimmer, and Min, “Why Do Ethnic Groups Rebel?”:
  https://doi.org/10.1017/S0043887109990219
- Gleditsch and Ruggeri, “Political Opportunity Structures, Democracy, and
  Civil War”: https://doi.org/10.1177/0022343310362293
- Regan and Norton, “Greed, Grievance, and Mobilization in Civil Wars”:
  https://doi.org/10.1177/0022002704273441

