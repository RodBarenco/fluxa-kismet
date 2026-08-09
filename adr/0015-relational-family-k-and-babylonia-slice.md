# ADR 0015: Relational-family K and synthetic Babylonia-inspired slice

- Status: Accepted
- Date: 2026-08-09

## Context

The M7 relation family contains benefits and costs across bounded social
signals, productivity weights, and positive mortality coefficients. Tuning each
constant independently would make calibration opaque and could accidentally
turn a global strength adjustment into a claim that relations are uniformly
beneficial. The engine also needed a less minimal fixture to expose whether the
new causal paths remain visible in a connected, unequal alluvial setting.

## Decision

One positive meta-parameter, `K_rel`, controls the whole relational family. For
a bounded baseline `p`, the effective value is:

```text
logit(p_effective) = logit(p) + w * ln(K_rel)
```

For a positive coefficient `theta`, the effective value is:

```text
theta_effective = theta * K_rel^w
```

The initial engineering sensitivity is `w = 0.5`. `K_rel = 1` is an exact
identity. Increasing K strengthens cooperation and insecurity together; it is
an intensity control, not a welfare or historical-fit control. Zero and one
remain fixed boundaries, and raw World Pack observations remain untouched.

The new `babylonia-inspired` World Pack is a synthetic 3x3 test slice. It maps
documented alluvial dependencies, waterways, exchange, administrative
knowledge, and heterogeneous social tensions onto existing generic engine
fields. It does not encode Babylon, kingship, religion, writing, or an
inevitable polity as named outcomes. Its provenance and evidentiary mapping are
kept beside the pack.

## Consequences

- A later calibration run can move all relational causal strengths through one
  versioned parameter while retaining per-channel sensitivity weights.
- A family-wide increase also amplifies costs, preventing optimistic tuning by
  construction.
- The direct contract test checks identity, monotonicity, boundaries, and both
  transform families.
- The historical slice supplies a deterministic trajectory and a same-seed
  social-bus ablation, but its numbers are hypotheses for testing rather than
  empirical estimates.
- The next implementation can add distributed influence and leadership
  pressure using these observable relations; it must not infer a named state or
  institution directly from the fixture.
