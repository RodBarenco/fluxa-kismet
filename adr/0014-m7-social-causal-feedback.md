# ADR 0014: M7 causal feedback from relations to physical history

- Status: Accepted
- Date: 2026-08-09

## Context

M7.1 changed relation scores and checksums but left the 5,650-year population
unchanged. That exposed an architectural failure: rich social state was being
reported to Sentinel without being consumed by material or biological systems.
Adding a direct population multiplier would hide rather than repair the missing
causal chain.

## Decision

Relations publish two generic, bounded cell signals with a one-tick lag:
cooperation and insecurity. Cooperation is the current agglutination condition.
Insecurity combines conflict memory and expected extraction, attenuated by
learned trust. Multiple relations combine by bounded complement product.

Worker output uses a bounded multiplier:

```text
M_work = clamp(1 + w_coop*C - w_risk*R, 0.25, 2.0)
```

Mortality follows the proportional-hazard form already selected in
`FORMULAS.md`:

```text
h_social = h_nutrition * exp(beta_risk*R - beta_coop*C)
```

The transform applies independently to child, adult, and elder base hazards.
It does not create births, people, food, or labor. Higher population can also
produce more cumulative deaths because it creates more person-years; therefore
the paired test compares trajectories rather than interpreting raw death totals
as welfare.

The synthetic K values are engineering parameters, not historical estimates.
An initial calibration that caused extinction was rejected. The accepted
fixture must retain both populations and produce a non-zero final difference.

## Consequences

- Social and symbolic conditions now reach production, survival, and population
  through explicit equations.
- Positive affinity cannot erase conflict or extraction; both reach consumers
  independently through the relation calculation.
- Disabling only the social bus preserves observed relations while removing
  their physical consequences, enabling a clean same-seed ablation.
- Leadership and legitimacy can now build on causal social relations rather
  than decorative scores, but remain unimplemented.
