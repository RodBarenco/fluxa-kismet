# ADR 0030: M9 population-specific life-course labor profiles

- Status: Accepted; implemented first resolution
- Date: 2026-08-09

## Context

The previous engine derived all labor from `adults * 0.70` and divided it with
global source-code shares. This excluded children and elders, made every
population identical, hid care, and treated availability as productivity.
ADR 0029 defined the full scientific boundary; this record implements its first
causal resolution without claiming historical calibration.

## Decision

World Pack schema 7 supplies a labor profile for every population row. A profile
contains both market contexts, the three currently conserved demographic
cohorts, and six task domains: agriculture, exchange, knowledge,
administration, other production, and care. Each row independently declares
bounded participation `p`, time share `tau`, and task capacity `eta`.

For cell `c`, population `g`, cohort `a`, and task `d`:

```text
profile_effect[g,a,d] = floor(p[g,a,d] * tau[g,a,d] * eta[g,a,d])
L[g,a,d,c] = floor_ppm(P[g,a,c], profile_effect[g,a,d])

L_effective[g,a,d,c,t] = floor_ppm(L[g,a,d,c], material_condition[c,t])

L[d,c,t] = sum(g,a, L_effective[g,a,d,c,t])
L_total[c,t] = sum(d, L[d,c,t])
```

`P[g,a,c]` is an exact integer apportionment of each conserved cell cohort by
the current group composition. Remainders go deterministically to the last
present group, so the allocation of each cohort equals its cell total.

Profile validation requires exactly six distinct tasks for every referenced
profile/context/cohort combination, values in `[0,1]`, and
`sum_d tau[g,a,d] <= 1`. Effective task capacity may be smaller than allocated
person-time because ability, tools, skill, or health can limit output.

Material food adequacy affects the following year's capacity without creating a
generic quality-of-life score:

```text
condition_next = 0.25 + 0.75*clamp(FAR, 0, 1)
```

This floor and slope are class-D engineering priors. Nutrition already affects
mortality independently. Longer survival changes the observed cohort
composition and therefore labor through actual surviving children, adults, and
elders rather than a direct “life expectancy bonus.”

The two bundled profiles are synthetic fixtures chosen to make invariants and
population heterogeneity observable. They are not estimates of Babylonia or a
generic pre-industrial society.

## Explicit limits

- The first implementation evaluates the three existing cohorts; it does not
  yet implement the age-knot interpolation reserved by ADR 0029.
- Sex composition, gender-role state, pregnancy/lactation, disability,
  seasonality, coercion, schooling, and individual skill are not yet ledgers.
- Gini is not inferred from aggregate food or prices. Distributional inequality
  requires household/person or explicit quantile/resource-access state before
  it may affect nutrition, health, fertility, time, or task access.
- Care is observable capacity but its release of other workers and effects on
  health/development are not yet consumed downstream.

## Validation

- Strict World Pack profile completeness, bounds, uniqueness, and time budget.
- Arbitrary-ID causal equivalence includes the resolved profile values.
- Effective total equals the six task capacities and remains bounded by people.
- Child, elder, and care capacities are positive when declared by the profile.
- The result differs from the removed `adults * 0.70` scalar.
- Snapshot and C ABI labor layout v3 expose the new state.

## Consequences

- No global labor participation or task-share constants remain in parameters.
- Populations in the same cell may make different contributions without
  changing their conserved membership.
- Child work can be represented but is neither automatic nor interpreted as
  harmless; its health, learning, and coercion consequences remain explicit
  future mechanisms.
- The next demographic refinement can replace each cohort with age knots while
  preserving the profile fields and task consumers introduced here.
