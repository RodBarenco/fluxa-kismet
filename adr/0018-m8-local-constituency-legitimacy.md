# ADR 0018: M8.2 local constituency legitimacy and political tension

- Status: Accepted
- Date: 2026-08-09

## Context

M8.1 produces distributed influence, centralization, coordination, imposition,
social relations, and local interaction, but every affected population responds
to political concentration in the same implicit way. This makes coordination
and pressure causal while leaving legitimacy, voice, autonomy, and unequal
political power decorative or absent.

Research does not support treating legitimacy as popularity, material benefit,
or coercive compliance alone. Performance, trustworthiness, procedural justice,
voice, and normative alignment are separable antecedents. Centralization can
enable coordination while also concentrating burdens and reducing autonomy.
These effects vary among affected constituencies and do not imply an inevitable
transition to a State.

The current demographic engine does not yet preserve multiple cultural,
religious, economic, or legal group identities through migration and cohort
change. Claiming full per-group legitimacy would therefore overstate the state
model actually available.

## Decision

M8.2 creates one persistent local constituency per active settlement. It is a
bounded pre-state political viewpoint, not an ethnicity, religion, nation,
class, citizen body, or administrative district. A later schema may place
multiple explicit groups inside each settlement without changing the legitimacy
field meanings.

For constituency `i`:

```text
performance_i = mean(raw_coordination_i, food_adequacy_i, cooperation_i)
participation_i = min(1, influence_i/equal_influence_share)
procedure_i = mean(participation_i, trust_i,
                   1-expected_extraction_i, 1-centralization_change)
symbolic_i = mean(symbolic_affinity_i, ritual_contact_i)
burden_i = mean(raw_imposition_i, expected_extraction_i, tension_i)

autonomy_loss_i = centralization * (1-participation_i)
political_inequality_i = centralization
                         * max(0, dominant_influence-influence_i)

positive_i = mean(performance_i, procedure_i,
                  participation_i, symbolic_i)
cost_i = mean(burden_i, autonomy_loss_i, political_inequality_i)
target_i = positive_i * (1-cost_i/2)
legitimacy_i(t) = rho*legitimacy_i(t-1) + (1-rho)*target_i(t)
```

The first observation initializes the stock from its target. The initial
engineering memory is `rho = 0.9` under `K_state`.

Legitimacy does not delete objective burdens. It changes how raw political
conditions reach physical consumers:

```text
grievance_i = mean(burden_i, autonomy_loss_i,
                   political_inequality_i, rule_change_i)
              * (1-legitimacy_i)
compliance_i = legitimacy_i * (1-grievance_i)
resistance_i = centralization * grievance_i

effective_coordination_i = raw_coordination_i
    * (floor + (1-floor)*compliance_i)
effective_pressure_i = complement(raw_pressure_i,
    resistance_weight*resistance_i)
```

The initial coordination floor is `0.5` and resistance weight is `0.25`, both
class-D engineering priors under `K_state`. Raw and effective signals remain
separately observable. A consumer switch republishes raw coordination and
pressure unchanged while retaining legitimacy observations for a same-seed
causal ablation.

## Consequences

- Political concentration now has heterogeneous local acceptance and cost.
- Performance, procedure, participation, symbolic alignment, burdens, autonomy,
  inequality, legitimacy, grievance, compliance, and resistance stay separate.
- Legitimate coordination and resistance feed existing productivity and
  mortality paths with a one-tick lag; no population multiplier is introduced.
- No legitimacy threshold creates a polity, leader, government, religion, or
  mandatory political stage.
- The C ABI exposes a 20-field local-constituency buffer and snapshots expose
  aggregate legitimacy, autonomy, inequality, resistance, and checksum.
- True within-settlement group legitimacy remains blocked on explicit group
  composition conserved through demography and migration.

## References

- Levi, Sacks, and Tyler, *Conceptualizing Legitimacy, Measuring Legitimating
  Beliefs*: https://doi.org/10.1177/0002764209338797
- Levi and Sacks, *Legitimating beliefs: Sources and indicators*:
  https://doi.org/10.1111/j.1748-5991.2009.01066.x
- Tyler, *Psychological Perspectives on Legitimacy and Legitimation*:
  https://doi.org/10.1146/annurev.psych.57.102904.190038
- Lind, Kanfer, and Earley, *Voice, Control, and Procedural Justice*:
  https://doi.org/10.1037/0022-3514.59.5.952
- Currie et al., *Rise and fall of political complexity in island South-East
  Asia and the Pacific*: https://doi.org/10.1038/nature09461
