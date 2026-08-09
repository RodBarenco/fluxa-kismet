# ADR 0029: Population-specific labor life course, sex, and gender boundary

- Status: Accepted; implementation boundary
- Date: 2026-08-09

## Context

The implemented labor pool is `adults * 0.70`. It excludes productive work by
children and elders, treats all adults alike, and records neither care nor
domestic work. It therefore cannot represent populations whose work begins,
peaks, changes task, or declines at different ages, nor divisions of labor that
vary with ecology, technology, household organization, sex, and gender.

The evidence does not support replacing that scalar with one universal pair of
male/female multipliers. Hunting skill can peak well after physical maturity;
children can contribute food, care, processing, and domestic work; older people
can remain productive in different tasks; and observed gender patterns vary
substantially among populations and activities. Historical sources also
systematically under-record household, informal, and women's work.

## Decision

Labor availability will become a World-Pack-supplied, population-specific life
course profile. Biological sex and socially organized gender are separate
dimensions when the evidence supports both. Neither is an occupation, a rank,
or a universal productivity coefficient. There will be no source-code age at
which work switches on or off.

Each population/task profile supplies ordered age knots. The deterministic
class-D baseline evaluates values between knots by fixed-point piecewise-linear
interpolation:

```text
curve(x; (a0,v0)...(an,vn)) =
    v_i + (v_(i+1)-v_i) * (x-a_i)/(a_(i+1)-a_i)
    where a_i <= x <= a_(i+1)
```

Participation, available time, capacity, skill, risk, and task access have
independent curves. They need not peak at the same age or even be monotonic.
The knots and their uncertainty/provenance belong to the World Pack; only the
bounded interpolation and conservation rules belong to the engine.

For population `g`, age band `a`, recorded sex class `s`, social-role profile
`r`, task domain `d`, season `q`, and tick `t`:

```text
person_years[g,a,s,r,t] = conserved_population[g,a,s,r,t]

time_budget[g,a,s,r,q,t] =
    subsistence + care + domestic + craft + exchange + knowledge
    + administration + military + communal + recovery

sum(time_budget) <= available_time[g,a,s,r,q,t]

effective_labor[d,t] = sum(g,a,s,r,q,
    person_years * participation[d] * time_share[d]
    * health_capacity[d] * skill[d] * tool_access[d])
```

All factors are bounded and task-specific. Age changes physical capacity,
experience, learning, risk, and task choice continuously rather than through a
single active/inactive cutoff. Pregnancy, lactation, disability, illness,
nutrition, and recovery may constrain particular time or energy budgets when
represented, but never diminish a person's population membership or social
value. Cooperative care can release another person's time, so care is causal
labor rather than disappearance from the economy.

Gendered task allocation is learned, institutional, and mutable. It may alter
access, expected roles, specialization, compensation, exposure, and autonomy;
it cannot hard-lock every member of a sex into a task. A dataset that lacks
defensible sex/gender evidence must use an explicit unknown/mixed profile, not
invent a historical division.

Task output remains bounded by energy, health, material, land, water,
technology, access, and skill. One person-year cannot be assigned twice. Paid,
market, household, care, subsistence, coerced, military, and communal work must
remain distinguishable even when several contribute to the same final output.

## Required implementation order

1. Replace the three broad demographic cohorts with conserved age resolution
   sufficient to evaluate dataset curves; no band boundary may itself define
   whether a person works.
2. Add optional sex composition and social-role profiles to World Packs with
   strict unknown-data semantics.
3. Add conserved annual/seasonal time budgets and non-market work domains.
4. Calculate task-specific capacity from participation, health, skill, and
   tools; then allocate it without double counting.
5. Couple births, pregnancy/lactation, illness, disability, ageing, migration,
   group membership, and future tracked persons to the same population ledger.
6. Calibrate profiles per population and period, with uncertainty ranges and
   sensitivity tests; never copy one ethnography into all worlds.

## Required validation

- Exact conservation across age, sex/unknown, role, group, and tracked-person
  views after birth, ageing, migration, fission, and death.
- Time allocation is nonnegative and never exceeds the available budget.
- Care and domestic work remain observable and can causally release or consume
  capacity without creating workers.
- Children and elders may contribute where a profile permits, but schooling,
  learning, rest, risk, and health constraints remain explicit.
- A profile can reproduce documented pre-industrial child work without making
  child work inevitable, harmless, equally productive, or universal.
- Different tasks can have different age-productivity shapes for the same
  population; one generic age-efficiency curve is forbidden.
- Changing a gender-role profile can redistribute tasks without changing total
  population or biological composition.
- Physical task requirements interact with bodies, health, tools, and skills;
  no global sex or gender productivity bonus is permitted.
- Same-seed ablations show demographic, productive, care, health, and knowledge
  consequences without breaking material or person conservation.

## Consequences

- The current `adults * 0.70` remains documented as a synthetic temporary
  approximation and must not be calibrated as historical truth.
- “Working-age population” becomes a derived view of a multidomain time budget,
  not a fixed age interval.
- Sex-related biology can matter where mechanistically relevant while gendered
  labor remains an emergent, population-specific social organization.
- The Sentinel can later recognize patterns resembling historical divisions of
  labor, households, guilds, corvée, professional specialization, or changing
  gender norms without those labels being engine primitives.

## References

- Koster et al., “The life history of human foraging”:
  https://doi.org/10.1126/sciadv.aax9070
- Gurven, Kaplan, and Gutierrez, “How long does it take to become a proficient
  hunter?”: https://doi.org/10.1016/j.jhevol.2006.05.003
- Lew-Levy et al., “Socioecology shapes child and adolescent time allocation”:
  https://doi.org/10.1038/s41598-022-12217-1
- Froehle et al., “Physical activity and time budgets of Hadza forager
  children”: https://doi.org/10.1002/ajhb.23209
- Gurven et al., “Physical Activity and Modernization among Bolivian
  Amerindians”: https://doi.org/10.1371/journal.pone.0055679
- Codding, Bliege Bird, and Bird, “Provisioning offspring and others”:
  https://doi.org/10.1098/rspb.2010.2403
- Anderson et al., “The Myth of Man the Hunter,” including its methodological
  correction: https://doi.org/10.1371/journal.pone.0287101 and
  https://doi.org/10.1371/journal.pone.0309543
- Humphries, *Childhood and Child Labour in the British Industrial Revolution*:
  https://doi.org/10.1017/CBO9780511780455
