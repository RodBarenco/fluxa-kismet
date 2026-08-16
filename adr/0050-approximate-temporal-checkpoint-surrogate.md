# ADR 0050 — Approximate Temporal Checkpoint Surrogate for Calibration

- Status: Accepted; state-only first resolution implemented
- Date: 2026-08-16
- Deciders: FK core
- Related: ADR 0036; ADR 0046; Mathematical Fast-Forward Feasibility;
  FK Surrogate-Assisted K Calibration

## Context

The exact FK transition has an annual causal dependency chain and an
Omega(N) worst-case information requirement. Earth-scale parameter search
cannot afford to evaluate every candidate, seed and year with the exact engine.
Shared-prefix checkpoints remove repeated prefixes but do not remove annual
transitions.

Calibration can nevertheless use a separate approximate observer model to
screen candidates, provided its statistical distance from exact FK runs is
measured as temporal stride grows and every accepted parameter is eventually
evaluated by the exact engine.

## Decision

1. Approximate checkpoint projection has a separate tool, artifact identity and
   output kind. It never uses the exact forecast name and always emits
   `approximate=true`.

2. Version 1 learns a regularized affine delta map from exact seeded checkpoint
   observations:

\[
\widehat O_{t+s}=O_t+g_s(O_t,t)
\]

   where stride `s` belongs to the model identity. Recursive rollout applies
   the learned macro map without executing annual FK transitions.

3. Leave-one-seed-out evaluation reports, for each stride:

   - normalized RMSE for one macro-step;
   - normalized RMSE and sMAPE for recursive rollout;
   - normalized empirical Wasserstein-1 distance across seed distributions;
   - population rollout sMAPE and settlement rollout MAE.

4. Population-only agreement is insufficient. A stride is usable only under a
   future experiment-specific multivariate error envelope. Error must be
   reported by stride, horizon, scenario, parameter domain and holdout split.

5. Version 1 is state-only. It may interpolate dynamics inside the represented
   scenario and parameter domain, but it cannot yet rank unseen K candidates.
   Parameter-family and World-descriptor features are required before it enters
   the calibration acquisition loop.

6. Approximate checkpoints are observations, not causal state. They cannot be
   imported into an exact interactive session or presented as an FK history.

7. `calibration.checkpoint_stride_years` is a frozen execution parameter in
   every surrogate-assisted K experiment manifest. It is not a causal K and
   never changes an FK trajectory. Candidate values are evaluated before the K
   search; the policy selects the largest stride satisfying every declared
   multivariate, distributional and output-family envelope. The initial
   engineering candidate grid `100,500,1000` is not a universal hard limit.

8. The selected stride, ridge, rollout window, error limits, measured metrics,
   training-table hash and policy hash are immutable provenance of that
   experiment. They may not be changed after examining historical calibration
   loss. A different World/parameter domain requires a new selection artifact.

9. Automatic selection rejects the whole candidate set when no stride fits all
   envelopes. It never falls back silently to the candidate with the smallest
   population error.

## Consequences

- Macro projection cost is independent of the number of skipped annual FK
  transitions after the model has been trained.
- Exact runs remain necessary to construct training/holdout tables and validate
  every final K candidate.
- Larger strides trade speed for both local and accumulated statistical error;
  the curve is empirical rather than assumed.
- A later parameter-aware model must follow the dataset, paired-seed,
  provenance, licensing and holdout rules in the existing surrogate calibration
  specification.
- Once selected, checkpoint stride is firm for the corresponding K experiment,
  making compute cost and approximation error reproducible across candidates.

## Alternatives Rejected

- Calling `advance(100)` a fast checkpoint: rejected because it still performs
  100 annual transitions.
- Scaling one annual causal tick by 100 inside FK: rejected because it silently
  changes thresholds, stochastic events and conservation paths.
- Accepting a model from population error alone: rejected because the first
  experiment showed materially larger multivariate divergence.
- Treating stride as another causal K: rejected because it controls the offline
  approximation and must not alter the exact model family being calibrated.
