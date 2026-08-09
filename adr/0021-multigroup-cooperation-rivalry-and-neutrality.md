# ADR 0021: Multigroup cooperation, rivalry, and neutrality

- Status: Accepted
- Date: 2026-08-09

## Context

Conserved provenance groups make multiple groups observable in the same world,
but M9.0 does not yet represent group-to-group relations. A binary ally/enemy
flag would be insufficient. One group may cooperate with several groups, rival
others, and remain neutral or uninvolved toward another coalition at the same
time. The same pair may also cooperate in trade while competing politically.

Neutrality must not be encoded as a missing edge or as `1-rivalry`. Missing
observation, weak contact, indifference, deliberate nonalignment, mediation,
and costly abstention are different causal situations.

## Decision

The future relational state will be directed, domain-specific, and many-to-many.
For group `g` toward group `h` in domain `d`, it will preserve separate bounded
stocks rather than one exclusive label:

```text
contact(g,h,d)
cooperation(g,h,d)
rivalry(g,h,d)
neutrality(g,h,d)
```

These channels need not sum to one. Cooperation and rivalry may coexist across
domains or even within an interdependent relationship. Neutrality is observable
only when there is sufficient contact or an explicit opportunity to take a
side; otherwise the state is unknown or unexposed, not neutral.

Pairwise matrices are necessary but not sufficient. Coalition state must also
represent multigroup alignment because a group's stance toward a coalition
cannot always be reconstructed from independent pair averages. A group may:

- cooperate with more than one coalition or network;
- rival multiple groups for different reasons;
- stay neutral in a conflict while maintaining trade with both sides;
- mediate, hedge, defect, or change alignment over time;
- contain internally divided factional memberships.

Transitions must arise from observed contact, exchange, dependency, common
threat, extraction, exclusion, trust, conflict memory, symbolic affinity,
organizational links, leadership, and expected costs. No provenance identifier
creates a default alliance or rivalry.

## Causal boundary

The first implementation should add relation state and observability before
faction creation:

```text
conserved group composition
-> directed group contact by domain
-> cooperation / rivalry / neutrality stocks
-> multigroup coalition alignment
-> mobilization opportunities and organizational membership
-> possible conserved faction fission
```

Cooperation may improve coordination, information, trade, mutual aid, or joint
production. Rivalry may increase obstruction, insecurity, exclusion, resource
competition, or coercive costs. Neutrality does not produce either effect by
default, but deliberate neutrality may carry opportunity, protection,
reputation, or enforcement costs when a conflict is salient.

## Consequences

- “Multigroup” becomes an explicit network/coalition problem, not a dominant
  group plus isolated minorities.
- Neutral groups remain visible to Sentinel and may later be recognized as
  nonaligned, mediating, indifferent, isolated, or constrained.
- Group relations can change without changing provenance or inventing people.
- Mobilization and rebellion remain deferred until this relation layer and
  organizational membership exist.

