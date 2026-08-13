# ADR 0031: Demographic replacement contract

- Status: Accepted
- Date: 2026-08-09

## Context

The three-cohort engine used a fixed annual adult ASFR of `0.08`. In isolation
that number looked plausible, but it was incompatible with the same fixture's
child mortality, adult mortality, and cohort-transition rates. The implied net
reproduction rate was below one. A fully fed population therefore fell from
1,600 to tens of people over the 5,650-year replay and then wandered under
deterministic stochastic rounding. The recorded final value `84` was one seed's
realization of that numerical-demographic drift, not an ecological equilibrium.

## Decision

Derive the food-secure baseline ASFR from the implemented cohort process. Let
`s_c = exp(-h_c)`, `q_c = 1/L_c`, `s_a = exp(-h_a)`, and `q_a = 1/L_a`.
For the engine's geometric cohort residence times:

```text
P(child eventually enters adult) = s_c*q_c / (1 - s_c*(1-q_c))
E(surviving adult exposure years) = s_a / (1 - s_a*(1-q_a))
ASFR = R_target / (female_share * P_enter_adult * E_adult_years)
```

This is a renewal/Leslie-style replacement identity. Its structure is class B;
the synthetic fixture target `R_target = 1.02` is an explicit class-D parameter,
not a historical estimate. It is computed from baseline hazards, not current
hazards, so nutrition, cooperation, insecurity, coordination, and imposition
remain capable of changing survival and realized population history.

The long-run test asserts the causal expectation of the food-secure fixture —
growth from its initial population — instead of asserting one exact final
population. Exact replay remains tested separately for the same seed.

## Consequences

- The seed `918273` synthetic replay now reaches a material, food-regulated
  population near 2,500 rather than drifting around dozens while food is ample.
- Population differences produced by labor, capabilities, relations, and
  mortality are no longer masked by a hidden sub-replacement baseline.
- This does not claim historical calibration or replace future age-specific
  fertility, sex composition, household formation, pregnancy, disease, or
  migration models.
- Future World Packs may supply a calibrated reproduction target or complete
  age schedules; they must retain the declared equation, provenance, units,
  uncertainty, and validation split.

## References

- Leslie, P. H. (1945), “On the Use of Matrices in Certain Population
  Mathematics,” *Biometrika* 33(3), 183–212.
- United Nations Population Division, *World Population Prospects 2024:
  Methodology*.
