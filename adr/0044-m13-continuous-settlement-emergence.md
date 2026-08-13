# ADR 0044: M13 continuous settlement emergence

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-09

## Context

The legacy rule created a settlement after two consecutive years above a fixed
population minimum, provided production and a mobility edge existed. It made
many centers appear synchronously, treated isolated or nonagricultural
communities as impossible, and converted a scenario scale into a categorical
definition. M13.1 and M13.2 now provide the missing continuous state:
persistent prominence, network competition, absorptive capacity and congestion.

Empirical and theoretical work supports multiple geographic, demographic,
interaction and path-dependent routes to agglomeration, but does not provide a
universal ancient settlement threshold or annual coefficient. Consequently the
event equation is explicit and testable, while its first coefficients remain
Class-D priors rather than Mesopotamian calibration.

## Decision

For every inhabited land cell without an anchor, calculate:

```text
M_i = (N_i/(N_i + N_half))^q
C_i = 1 - product_s(1-foundation_membership_si)
X_i = P_i*(1-C_i)
H_i = (land_i + absorption_i + 1-congestion_i)/3
E_i = X_i*M_i*H_i
lambda_i = lambda_max*E_i/(E_i + E_half)
p_i = 1-exp(-lambda_i)
```

`P` is persistent center prominence and `C` is the combined established claim
captured when existing settlements formed. Population is a smooth
half-saturation curve, not a
minimum. Only population conservation, positive land and finite storage remain
hard implementation constraints. The initial priors are `q=4`,
`E_half=0.05`, and `lambda_max=0.02 year^-1`; the World-Pack
`settlement_minimum_population` field is temporarily interpreted as `N_half`
until a schema rename.

Annual proposals use deterministic causal coordinates. Within a tick they are
resolved by descending evidence. After each accepted center, remaining
candidates recompute their probability against the updated claim field. This
removes synchronous-neighbor artifacts without imposing one center per year or
a minimum separation. Formation concentrates a fraction of people already in
the cell and never creates population.

The combined claim field is updated once when a settlement forms. This first
resolution treats the founding catchment as path-dependent memory; later
growth does not yet expand it and abandonment cannot yet erode it. Annual reads
are therefore O(cells), rather than recomputing cell-by-settlement network paths
every year. ABI operation 51 layout v4 exposes evidence, event probability and
the realized event flag; forecast fingerprint v3 includes the emergence state.

## Consequences and limits

- The same material state can produce different event times under different
  seeds, while a seed remains exactly replayable.
- Settlement identity is no longer equivalent to population above a line.
- Nearby formation is inhibited continuously, not forbidden.
- The established-claim cache is distinct from ABI 51's current functional
  membership; dynamic catchment growth/decay remains pending.
- Population, land, capacity and congestion affect formation, but political
  foundation, planned colonies, fission, fusion, abandonment and settlement
  death remain future mechanisms.
- The current cell anchor and initial concentration are still coarse; subcell
  location and a conserved multicell population footprint remain pending.
- Sensitivity and historical calibration must vary the full parameter family;
  the values above must not be tuned individually to the Uruk target.

## Evidence

- Page (1999), endogenous clustering and sensitivity to initial conditions:
  <https://doi.org/10.1006/juec.1998.2091>.
- Bosker & Buringh (2017), physical geography as a major empirical determinant
  of urban chances: <https://doi.org/10.1016/j.jue.2015.09.003>.
- Ortman & Coffey (2017), interaction benefits versus movement costs in
  middle-range archaeological settlements:
  <https://doi.org/10.1017/aaq.2017.42>.
- Hirth (1978), gateway communities at strategic long-distance exchange
  locations: <https://doi.org/10.2307/279629>.
