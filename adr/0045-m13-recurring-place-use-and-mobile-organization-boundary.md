# ADR 0045: M13 recurring place use and mobile-organization boundary

- Status: Accepted; first place-use resolution implemented
- Date: 2026-08-09
- Supersedes: ADR 0044's population-response term

## Context

M13.3 removed a binary minimum but retained
`(N/(N+N_half))^4` inside settlement emergence. That curve was continuous, yet
population mass still stood in for residential concentration. This is unsafe:
mobile communities may be large, revisit constructed camps, maintain ritual or
exchange centers and support complex political organization without becoming a
permanent urban settlement.

Archaeological research treats mobility/sedentism as multidimensional. Move
frequency and distance are distinct; residential and logistical movement are
distinct; duration, recurrent occupation, storage and built investment provide
different evidence. Research on Eurasian pastoralism also rejects settlement or
sedentism as prerequisites for institutional and political complexity.

## Decision

### 1. Settlement evidence no longer contains a population-response gate

Population remains one component of the independently accumulated prominence
field, but it is no longer multiplied a second time or raised to a fourth
power. The legacy World-Pack `settlement_minimum_population` is not read by the
formation mechanism.

### 2. Observe recurring place use without classifying a lifeway

For each cell and annual tick:

```text
Z_t = 1 when the cell is inhabited, otherwise 0
R_t = rho*R_(t-1) + (1-rho)*Z_t
T_t = (immigration + emigration)/(population + immigration + emigration)
S_t = food_stock/(food_stock + annual_food_need)
L_t = localized_labor/available_labor
F_t = mean(1-T_t, S_t, L_t)
A_t = R_t * [a_min + (1-a_min)*F_t]
```

`localized_labor` currently includes market, knowledge and administration.
`R` is observed recurrence, `T` annual intercell turnover, and `A` attachment
to the place at current resolution. The first Class-D priors are `rho=0.90` and
`a_min=0.35`. The positive floor permits recurrent camps or gathering places to
remain causally possible without fixed storage or urban occupations.

Settlement evidence becomes:

```text
X_i = persistent_prominence_i * (1-established_claim_i)
H_i = mean(land_i, absorption_i, 1-congestion_i)
E_i = X_i*A_i*H_i
lambda_i = lambda_max*E_i/(E_i+E_half)
p_i = 1-exp(-lambda_i)
```

The first event priors are `E_half=0.05` and `lambda_max=0.001/year`. Retaining
M13.3's `0.02/year` after changing the evidence scale saturated the 64-row
entity store before year 30; the re-normalization is an engineering stability
prior, not a fit to a historical settlement count.

No social cutoff is introduced. Positive population and land remain physical
preconditions, while finite settlement storage remains an implementation bound.

### 3. Place use and political organization are orthogonal

`A` is not sedentism, culture, polity, leadership or administrative power.
Political organization must be an entity/membership layer independent of both
provenance groups and settlements. It may span cells, include several
provenances, divide one provenance, move, aggregate seasonally or operate from
several recurrent places. M15 must move political consumers onto that layer;
settlement-based leadership remains an explicitly incomplete urban projection.

## Limits and required next resolution

The annual 10-arc-min grid cannot observe within-cell or seasonal circulation.
Food stock is not yet separated into portable and fixed storage, and localized
labor is not a building ledger. Therefore `A` is a first observable proxy with
declared uncertainty, not a reconstructed mobility regime. A later World-Pack
and dynamic state must separate move frequency, move distance, residential and
logistical mobility, seasonal return, territorial range and fixed investment.

## Consequences

- A large population no longer receives a second, steep formation multiplier.
- Long recurrent use can matter without being labeled sedentary.
- Annual turnover can attenuate attachment but never categorically prohibit a
  center.
- ABI operation 51 layout v5 exposes recurrence, turnover, storage attachment,
  localized labor and combined place attachment.
- Forecast fingerprint v4 covers the new causal memory.
- This change does not claim to implement nomadic political organization; it
  prevents M13 from using settlement formation as its substitute.

## Evidence

- Kelly (1992): <https://doi.org/10.1146/annurev.an.21.100192.000355>.
- Binford (1980): <https://doi.org/10.2307/279653>.
- Kent (1992): <https://doi.org/10.1017/S0002731600054779>.
- Grove et al. (2023): <https://doi.org/10.1016/j.jasrep.2023.104266>.
- Haas et al. (2019): <https://doi.org/10.1017/aaq.2018.88>.
- Frachetti (2012): <https://doi.org/10.1086/663692>.
- Honeychurch (2014): <https://doi.org/10.1007/s10814-014-9073-9>.
