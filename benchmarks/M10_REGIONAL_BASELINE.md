# M10 regional engineering baseline

Date: 2026-08-09

## Scope

Deterministic single-thread replay of
`packs/lower-mesopotamia-engineering`, from 4000 to 2800 BCE in annual steps.
The pack contains 1,080 geographic cells, 180 causally active corridor cells,
592 directed mobility edges, two conserved population groups and 100,000
initial people. It is synthetic engineering data, not historical GIS input.

The original wall-time observation of approximately 22 minutes is invalid as a
performance baseline: five earlier Fluxa test runtimes were later found still
consuming CPU concurrently. The causal output remains the deterministic
correctness reference, but its contaminated wall time must not be used for
capacity planning. Clean short-run measurements begin with M11.1.

## Results

| Year BCE | Population | Settlements | Concentrated | Largest centre | Mean FAR (ppm) |
|---:|---:|---:|---:|---:|---:|
| 4000 | 100,000 | 0 | 0 | 0 | — |
| 3900 | 108,314 | 12 | 19,247 | 2,469 | 1,876,141 |
| 3800 | 109,572 | 12 | 23,024 | 2,588 | 1,842,630 |
| 3700 | 110,220 | 12 | 26,387 | 2,588 | 1,842,672 |
| 3600 | 110,726 | 14 | 27,722 | 2,598 | 1,807,531 |
| 3500 | 111,598 | 14 | 29,266 | 2,598 | 1,809,659 |
| 3400 | 113,740 | 15 | 30,908 | 2,598 | 1,811,444 |
| 3300 | 117,118 | 18 | 34,200 | 2,598 | 1,742,876 |
| 3200 | 119,846 | 18 | 35,054 | 2,598 | 1,714,782 |
| 3100 | 122,463 | 21 | 38,288 | 2,598 | 1,709,154 |
| 3000 | 123,579 | 23 | 39,947 | 2,598 | 1,709,854 |
| 2900 | 124,094 | 23 | 41,602 | 2,598 | 1,704,882 |
| 2800 | 125,840 | 27 | 46,240 | 2,598 | 1,698,432 |

The engine did not reproduce the provisional validation trajectory. Population
reached only 113,740 rather than more than 250,000 by 3400 BCE; no dominant
large centre emerged; and population grew from 3100 to 2800 BCE instead of
contracting. These are failed validation observations, not parameters to force.

The current pack has static climate and no dynamic irrigation salinization,
soil degradation, route contraction or exogenous migration pressure. The next
causal work must represent and independently source those drivers before any K
calibration against the proposed historical checkpoints.

The run also established the acceleration target recorded in ADR 0032. The
single-thread replay remains the golden checksum path for later vector/native
and deterministic parallel implementations.

## Century growth decomposition

For each interval, `g_100 = (P_end - P_start) / P_start` and
`g_year = (P_end / P_start)^(1/100) - 1`.

| Interval BCE | Population change | Century growth | Annual compound rate |
|---:|---:|---:|---:|
| 4000–3900 | +8,314 | 8.31% | 0.0799% |
| 3900–3800 | +1,258 | 1.16% | 0.0116% |
| 3800–3700 | +648 | 0.59% | 0.0059% |
| 3700–3600 | +506 | 0.46% | 0.0046% |
| 3600–3500 | +872 | 0.79% | 0.0078% |
| 3500–3400 | +2,142 | 1.92% | 0.0190% |
| 3400–3300 | +3,378 | 2.97% | 0.0293% |
| 3300–3200 | +2,728 | 2.33% | 0.0230% |
| 3200–3100 | +2,617 | 2.18% | 0.0216% |
| 3100–3000 | +1,116 | 0.91% | 0.0091% |
| 3000–2900 | +515 | 0.42% | 0.0042% |
| 2900–2800 | +1,746 | 1.41% | 0.0140% |

The 4000–3400 window grows 13.74%, or about 0.0215% per year compounded,
roughly one seventh of the provisional historical rate of 0.15% per year. The
complete 4000–2800 run grows 25.84%, or about 0.0192% per year.

Population is monotonically increasing; its growth rate is not. The observed
rate has an initial surge, a slow plateau, an acceleration from approximately
3500 to 3100 BCE, and a later deceleration. The timing is qualitatively
interesting, but the acceleration is delayed, too small, produces no dominant
centre and never changes the sign of population growth. From 3100 to 2800 BCE
the model grows about 2.76% instead of producing the provisional contraction.

## Hypotheses opened by the shape

The initial 8.31% century may reflect the non-stationary 30/60/10 starting age
structure, formation of the first settlements, activation of settlement-backed
capabilities, or a mixture. It is not yet classified as an initialization
artefact. Separate same-state ablations must identify each contribution.

The 3500–3100 acceleration coincides with increasing settlement count and
concentrated population, so an urban feedback is plausible but not yet proven.
Required ablations are settlement consumers off, capital consumers off and a
stable-age initial population, each preserving the same physical pack and seed.

Mean FAR falls from about 1.88 to 1.70 but remains above adequacy. The current
nutrition-mortality equation clamps FAR to 1.0 before computing its deficit, so
surplus above adequacy does not further lower nutritional mortality. Excess can
still matter through storage, specialization, capacity and attraction, but the
current migration rule activates only below FAR 0.9. This explains the zero
migration checkpoints and identifies a missing opportunity/attraction channel
rather than a reason to inflate ASFR.

Dynamic irrigation remains a strong candidate missing cause: it could increase
accessible water, managed area and local carrying capacity while requiring
labor, maintenance and drainage and eventually creating salinization risk.
That chain must be implemented and ablated before attributing either the
acceleration or the absent decline to irrigation.
