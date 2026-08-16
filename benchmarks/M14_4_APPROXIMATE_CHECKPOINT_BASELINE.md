# M14.4 approximate temporal-checkpoint baseline

- Date: 2026-08-16
- Model: fk-checkpoint-surrogate v1
- Decision: ADR 0050
- Scope: proof of measurement pipeline, not historical calibration

## Experiment

Eight exact percolation-minimal trajectories used seeds 918273 through 918280
and checkpoints 10,20,...,100. Each stride was evaluated by leave-one-seed-out
fitting. The model predicts OBS checkpoints only and executes no skipped annual
FK transitions during rollout.

| Stride (years) | One-step NRMSE | Rollout NRMSE | Distribution W1 normalized | Population rollout sMAPE | Settlement MAE |
|---:|---:|---:|---:|---:|---:|
| 10 | 0.254 | 0.748 | 0.244 | 1.57% | 0.182 |
| 20 | 0.418 | 0.773 | 0.260 | 1.83% | 0.194 |
| 50 | 0.901 | 0.874 | 0.299 | 1.66% | 0.268 |

These values are not a quality claim. The sample is tiny, the fixture is not a
historical scenario, and version 1 has no parameter features. They prove the
essential measurement behavior: stride-specific error, recursive error and
distribution error can be recorded, and apparently small population error can
coexist with much larger multivariate error.

## Next gate

The next dataset must vary parameter candidates with paired seeds and frozen
calibration/holdout scenarios. Acceptance envelopes will be defined per output
family and horizon. Exact FK evaluation remains mandatory for finalists.

## Long-stride curve

A second engineering run used four exact percolation-minimal seeds, checkpoints
every 100 years through year 5000, and the same common rollout window 1000–5000
for every model. Therefore the comparison is 40 macro-steps of 100 years,
8 macro-steps of 500 years and 4 macro-steps of 1000 years.

| Stride | Macro-steps | Rollout NRMSE | Distribution W1 normalized | Population sMAPE | All-field sMAPE |
|---:|---:|---:|---:|---:|---:|
| 100 | 40 | 0.208 | 0.087 | 3.36% | 5.15% |
| 500 | 8 | 0.192 | 0.074 | 3.22% | 4.48% |
| 1000 | 4 | 0.209 | 0.083 | 3.75% | 3.26% |

The exact four-seed table took 65.37 seconds to construct. Cross-validating all
three approximate strides took 0.19 seconds after that table existed. Larger
stride is not monotonically worse here: this sparse fixture enters a relatively
regular regime, while shorter strides recursively compound more predictions.
This must not be generalized to regional or parameter-shifted data.

The plotted curve is available in
[M14_4_TEMPORAL_STRIDE_CURVE.png](M14_4_TEMPORAL_STRIDE_CURVE.png).

## Map and population sensitivity

Four World Packs were compared over the same 20–100 window, four paired seeds,
leave-one-seed-out evaluation and ridge 1.0:

| Declared/simulated cells | Initial population | Pack | Rollout NRMSE at stride 10 / 20 / 40 | Population sMAPE at 10 / 20 / 40 |
|---:|---:|---|---|---|
| 6/6 | 500 | percolation-minimal | 0.208 / 0.205 / 0.244 | 1.26% / 1.33% / 1.67% |
| 6/6 | 1,600 | synthetic-minimal | 1.376 / 1.242 / 1.630 | 2.51% / 2.60% / 2.89% |
| 9/9 | 6,400 | babylonia-inspired | 0.998 / 1.034 / 1.076 | 2.30% / 2.43% / 2.96% |
| 1,080/180 | 100,000 | lower-mesopotamia-engineering | 0.482 / 0.478 / 0.544 | 0.16% / 0.18% / 0.30% |

Map size and population do affect the error regime, but not monotonically. The
regional case is smoother and easier for this local affine model than the
smaller synthetic cases, while the two six-cell packs differ sharply after
population, groups and active dynamics change. Dynamic complexity and regime
transitions are therefore required model features; cell count and population
alone cannot select a safe stride.

Exact four-seed 100-year dataset construction took 3.20 seconds for
synthetic-minimal, 10.60 seconds for babylonia-inspired and 154.19 seconds for
lower-mesopotamia-engineering on this run. The visual comparison is available
in [M14_4_MAP_POPULATION_SENSITIVITY.png](M14_4_MAP_POPULATION_SENSITIVITY.png).

## Execution time after training

One exact percolation-minimal trajectory from 0 to 5000 took 16.84 seconds wall
time, including 16.479 seconds inside the shared-prefix forecast series. With
the exact training table already loaded, one approximate rollout over the same
1000–5000 comparison window measured:

| Stride | Macro-steps | Fit time | Persistent rollout | Rollouts/s | Speedup versus one exact 5000-year run |
|---:|---:|---:|---:|---:|---:|
| 100 | 40 | 3.87 ms | 0.306 ms | 3,266 | ~53,800x |
| 500 | 8 | 1.77 ms | 0.080 ms | 12,577 | ~207,000x |
| 1000 | 4 | 1.50 ms | 0.052 ms | 19,281 | ~318,000x |

The speedup compares unlike products intentionally and must retain that label:
the exact run produces causal FK state, while the surrogate produces only
approximate OBS projections. Four exact 5000-year training trajectories cost
65.37 seconds; the three-stride leave-one-seed-out evaluation then took 0.19
seconds. Training cost must be amortized across calibration candidates, and
finalists still require exact FK evaluation.

## Example frozen selection policy

Using the long-stride table and illustrative engineering limits of rollout
NRMSE 0.22, normalized W1 0.09, population sMAPE 3.5% and all-field sMAPE 6%,
the automatic policy rejected stride 1000 on population error and selected:

    calibration.checkpoint_stride_years = 500
    ridge = 1.0
    policy_sha256 = 8b3d830b3300cc1545cbc542aea0e6e99cb66d3526eb9d6328be28e7e3b25e23

These limits demonstrate the mechanism; they are not approved calibration
tolerances. A real experiment freezes its envelopes before K-loss inspection.
