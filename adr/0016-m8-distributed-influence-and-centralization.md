# ADR 0016: M8 distributed influence and causal centralization

- Status: Accepted
- Date: 2026-08-09

## Context

M7 produced causal cooperation and insecurity between settlements, but had no
representation of who could coordinate whom. Creating a polity from population,
writing-like knowledge, one institution, or an agglutination threshold would
hardcode a political progression. Conversely, exposing an influence score that
did not affect material or biological history would violate causal closure.

Network centrality has several legitimate meanings rather than one universal
measure. M8 therefore treats its concentration formula as a versioned class-D
contract, informed by network-level centralization measures rather than as a law
of political development. Experimental work also supports keeping centralized
coordination and legitimacy-dependent burdens separate instead of assuming
centralization is uniformly beneficial.

## Decision

Every active settlement is an influence source. Its observed evidence is the
mean of population share, export share, coordination, information accuracy,
administrative reach, institutional support, and relational support:

```text
E_i = mean(P_i, X_i, C_i, I_i, A_i, N_i, R_i)
T_i = E_i^gamma / sum_j(E_j^gamma)
Q_i(t) = normalize(rho*Q_i(t-1) + (1-rho)*T_i(t))
```

`gamma = 3` and `rho = 0.9` are initial engineering parameters under `K_state`,
not historical estimates. Influence remains distributed; no categorical leader
field is created. The dominant source is only the current maximum share.

Concentration is the complement of normalized Shannon entropy:

```text
H_norm = -sum_i(Q_i*ln(Q_i)) / ln(N)
Centralization = 1 - H_norm
```

For fewer than two sources, centralization is zero because no inter-settlement
political concentration can yet be inferred.

The dominant source's practiced coordination and administrative reach combine
with each relation's agglutination, tension, expected extraction, and the speed
of concentration change. They publish two independent one-tick-lag signals:
political coordination and imposition pressure. Both affect productivity and
age-cohort mortality through bounded weights and proportional hazards. Neither
creates people, food, a polity, a ruler type, taxation, or coercive personnel.

## Consequences

- Writing-like and administrative capabilities can support influence but
  cannot independently create leadership.
- Centralization may improve coordination while simultaneously increasing the
  cost of imposed rules; neither channel cancels the other before observation.
- Influence state, concentration, dominant source, coordination, and pressure
  are available through snapshots and typed C ABI buffers.
- A same-seed ablation must diverge in population, production, and mortality
  history when only political causal publication is disabled.
- Legitimacy by group, explicit inequality, coercive injury, fiscal transfers,
  rebellion, territorial claims, and polity persistence remain future state.

## References

- Linton C. Freeman, *Centrality in Social Networks: Conceptual Clarification*:
  https://doi.org/10.1016/0378-8733(78)90021-7
- David De Cremer and Gary van Dijk, *Centralized sanctioning and legitimate
  authority promote cooperation in humans*:
  https://pmc.ncbi.nlm.nih.gov/articles/PMC3131358/
