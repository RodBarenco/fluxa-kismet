# ADR 0007: M3 food, cohort demography, and KCAL boundary

- Status: Accepted
- Date: 2026-08-08

## Context

M3 must turn prepared M2 geography into the first mutable causal state without
turning environmental capacity into a population cap or using calibration to
change results. The formula catalog requires conservation of food and
population, cohort-component demography, mortality derived from hazards, and
migration over real generalized costs. The C ABI transports signed i32 values,
so raw annual kcal intermediates are too narrow for even a small population.

## Decision

Use an annual causal tick and fixed-capacity Structure-of-Arrays state per cell.
Population is represented by child, adult, and elder cohorts. Initial sparse
population groups are deterministically expanded with a versioned baseline age
distribution. Food follows:

```text
stock_next = stock + production - consumption - spoilage
```

after exponential spoilage and explicit accessible-energy accounting. Runtime
food energy uses `kcal_thousands`; conversion is explicit at the formula
boundary. Prepared `bioproductive_kcal_year` remains a potential input, never a
population capacity or result multiplier. The M3 integration uses a bounded
harvest fraction for inhabited cells; labor, cultivated-area choice, individual
crops, water balance, and trade remain later causal refinements.

Mortality uses age-specific hazards transformed by `1-exp(-h)` and a
nutrition-dependent Cox-style factor. Births use adult female population and an
annual ASFR. Cohort ageing, births, and deaths use deterministic stochastic
rounding keyed by seed, system, cell, tick, and counter. Food-pressure migration
is calculated from pre-application state, restricted to declared mobility
edges, and applied atomically with equal immigration and emigration.

Base parameters and effective parameters are separate. `KCAL_agriculture`,
`KCAL_storage`, `KCAL_demography`, and `KCAL_migration` are fixed at identity
for M3. Positive parameters use multiplicative power transforms and bounded
parameters use bounded-logit transforms. Identities, stocks, and emergent
results never receive KCAL.

`std.math` is enabled for exponentials, logarithms, powers, and explicit
quantization. `std.libv` and `std.libdsp` remain disabled because transparent
cohort loops and prepared seasonality are preferable at this milestone.

## Consequences

- M3 exposes separate food, demographic-state, and demographic-flow C ABI
  buffers plus a changed-cell delta.
- Food and population conservation, bounds, deterministic replay, ten-year
  behavior, and a 5,650-year long run are automatically tested.
- The six-cell fixture now includes a food-secure river population and a
  food-pressured highland population so migration is exercised.
- The current parameter set is a versioned synthetic baseline, not calibrated
  historical evidence. Calibration remains M8 work.
- Sex-specific cohorts, detailed crop mass, micronutrients, labor allocation,
  trade, perceived migration utility, and empirical parameter provenance remain
  explicit future work.
