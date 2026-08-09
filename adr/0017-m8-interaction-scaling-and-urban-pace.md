# ADR 0017: M8.1 interaction scaling and urban pace

- Status: Accepted
- Date: 2026-08-09

## Context

Settlement population and area were observable, but area scaled linearly with
population and neither field changed the intensity or timing of social
relations. Larger settlements therefore had more people without producing the
increased encounter opportunities, infrastructure economies, or faster social
rhythms described by urban-scaling research. Adding a direct urban productivity
or mortality bonus would conceal the missing mechanisms.

Empirical urban scaling commonly uses `Y = Y0*N^beta`, while the interaction
model in Bettencourt (2013) derives social output from encounter opportunities
of the form `Y = G*N^2/A_network`. These are population-level regularities for
urban systems, especially modern ones; their exponents are not universal
historical constants. Historical English mortality also shows that an urban
penalty varied by age, disease, migration, and epidemiological integration, so
population size must not directly modify generic mortality.

## Decision

Settlement occupied area scales continuously around a reference population:

```text
A_s = A_ref * (N_s/N_ref)^alpha
```

The first engineering values are `N_ref = 1000` and `alpha = 2/3`. Local density
is converted to a bounded signal, combined with mean network reach, and then
paired across settlements:

```text
D_s = density_s / (density_s + density_ref)
L_s = D_s * (f_local + (1-f_local)*reach_s)
X_ij = sqrt(L_i*L_j) * accessibility_ij
       * (f_move + (1-f_move)*movement_ij)
C_ij = X_ij / (X_ij + h)
```

`movement_ij` is the bounded complement combination of observed trade and
migration contact. Initial values are `f_local = 0.25`, `f_move = 0.50`, and
`h = 0.05`. The half-saturation was selected as an engineering baseline that
retains a measurable long-horizon social ablation in both the minimal and
Babylonia-inspired fixtures; it is not a historical estimate.

Social pace is a separate, potentially superlinear clock:

```text
P_s = clamp((N_s/N_ref)^delta, 0.25, 4.0)
P_ij = sqrt(P_i*P_j)
```

The initial `delta = 1/6` follows the theoretical two-dimensional interaction
case as a calibration prior. `alpha` and `delta` are controlled by `K_urban`;
effective contact, trust persistence, and trust learning remain under `K_rel`.

Contact is valence-neutral. It multiplies both cooperation and insecurity,
accelerates only observed trust learning, weights relational support for
influence, and the lagged settlement pace scales knowledge adoption. No direct
urban mortality term is added. Disease effects require pathogen prevalence,
transmission, migration, sanitation, immunity, and age-specific hazards.

## Consequences

- Settlement area is no longer a decorative linear transform of population.
- Population, area, mobility, trade, migration, knowledge, relations, and
  influence now share an explicit causal contact chain.
- More contact may strengthen beneficial and harmful relations together.
- Raw contact and pace remain observable when their consumers are neutralized,
  enabling a same-seed causal ablation without deleting source state.
- Relation ABI layout v2 adds contact and pace; a separate settlement
  interaction-state buffer exposes population, area, density, reach, intensity,
  and pace.
- The next health implementation must use transmission models rather than
  interpreting an urban-scaling exponent as a mortality coefficient.

## References

- Bettencourt et al., *Growth, innovation, scaling, and the pace of life in
  cities*: https://doi.org/10.1073/pnas.0610172104
- Luís M. A. Bettencourt, *The Origins of Scaling in Cities*:
  https://doi.org/10.1126/science.1235823
- Romola J. Davenport, *Mortality, migration and epidemiological change in
  English cities, 1600–1870*: https://doi.org/10.1016/j.ijpp.2021.05.001
