# ADR 0033: Continuous attraction and opportunity migration

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-09

## Context

Migration previously existed only as a response to food adequacy below 0.9.
The regional baseline therefore omitted movement toward productive, connected
or organizing places while food remained adequate. Increasing fertility would
not repair that missing causal channel and would conflate regional population
growth with spatial redistribution.

Attraction cannot be a settlement flag or an unlimited technological bonus.
It must remain continuous, pay mobility costs and respect the environmental
potential available to each cell. It also must move existing cohort members
rather than create population.

## Decision

Each active cell receives a fixed-point attraction field combining food
adequacy, physically bounded managed-production headroom, outgoing network
access and the current concentrated share. The four weights sum to one and are
explicit Class-D priors. A directed destination competes only after a
saturating generalized-cost penalty. Positive advantage becomes a weaker,
saturating opportunity-migration rate under `K_migration`.

Realized migrants use deterministic stochastic rounding and retain their age
cohort. Every annual step must satisfy equal global immigration/emigration and
`P(t+1)=P(t)+births-deaths`. Food-pressure movement remains a distinct cause.

## Consequences

Abundance and agglomeration can now redistribute population without changing
ASFR or bypassing geophysics. Redistribution may alter later births and deaths
because people experience a different cell history; that is a causal effect,
not population creation.

This first resolution is spontaneous opportunity movement only. Networks of
kin, information uncertainty, forced movement, return, congestion, health,
inequality, planned colonization, settlement fringe and matrix-colony lineage
remain explicit future work. The parameters have not been fitted to Uruk or to
the provisional Mesopotamian checkpoints.
