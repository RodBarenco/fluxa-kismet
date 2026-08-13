# Exact temporal fast-forward — mathematical feasibility

- Date: 2026-08-09
- Status: proof boundary before implementation
- Scope: exact equality with the ordinary FK transition, not approximation

## 1. Claim that must be proved

Let `X_t` be the complete causal state at tick `t`, including every physical,
demographic, group, knowledge, capability, relational, political, capital, and
climate field. Let `U_t` contain accepted external inputs and let `F_t` be the
versioned one-tick transition:

`X_(t+1) = F_t(X_t, U_t)`

An N-tick exact forecast is therefore:

`X_(t+N) = F_(t+N-1) o ... o F_(t+1) o F_t(X_t)`

A **temporal fast-forward** exists only if that composition has a compact
representation that can be constructed and evaluated in asymptotically less
than N sequential transition evaluations. Avoiding N C ABI calls while keeping
the N internal transitions is not temporal fast-forward.

## 2. Why matrix exponentiation is not presently valid for the whole engine

For a time-invariant linear system `X_(t+1) = A X_t`, binary exponentiation
computes `A^N X_t` in `O(log N)` matrix compositions. An affine system can be
lifted by one dimension and treated similarly. FK does not currently satisfy
those hypotheses globally.

| FK phase | Compact-composition obstacle | Conditional opportunity |
|---|---|---|
| Climate | tick-keyed innovations, integer rounding, clamp | affine composition inside a certified unclamped interval; innovations still need an exact aggregate |
| Labor and production | coefficients depend on current cohorts, material adequacy, capabilities, relations, and capital | vector/native evaluation of one tick |
| Food and trade | `min`, `max`, deficits, surpluses, route activation, stock bounds | piecewise-affine macro-step only while every active-set guard is certified |
| Demography | rates depend on food and social state; stochastic rounding is tick keyed | Leslie exponentiation only for a frozen-rate counterfactual, not the current causal engine |
| Migration | destination choice, opportunity sign, cost guard, conservation and stochastic rounding | no current compact map; spatial kernel can reduce per-tick cost |
| Settlements | persistence counters, creation threshold, changing area and topology | skip only when interval bounds prove no threshold crossing |
| Knowledge/institutions | stochastic discovery/loss and adoption/institution thresholds | event-free certified intervals or hazard-specific jump methods after proof |
| Relations/legitimacy/capital | endogenous targets, saturating updates, clamps, changing rows and dominant source | conditional affine/rational blocks with guard certification |

Using a Leslie matrix while freezing food, mortality, migration, institutions,
or climate would answer a different question and is not allowed to claim the
same result as the coupled engine.

## 3. Worst-case lower-bound argument for the current transition

The engine contains independent tick-addressed draws whose outcomes can change
discovery, loss, migration rounding, demography, and climate innovations. A
draw at an arbitrary intermediate tick can cross a threshold and change all
later state. Consider two valid draw streams equal everywhere except tick `k`;
one crosses a settlement or knowledge guard and the other does not. Their final
states differ.

Consequently, an exact algorithm must either inspect every causally relevant
draw/guard or evaluate a proven aggregate representation containing the same
information. The current hash-addressed draw sequence and coupled piecewise
transition have no such compact aggregate. In the oracle model, an algorithm
that ignores an arbitrary intermediate draw cannot distinguish the two streams;
therefore a general sublinear-in-N exact jump is not currently established and
has an `Omega(N)` worst-case information requirement.

This does not prove that every future FK subsystem must be linear in N. It
proves that the present full engine cannot honestly claim a generic logarithmic
or constant-time temporal jump merely because its formulas are known.

## 4. Exact acceleration modes that remain valid

### 4.1 Shared-prefix trajectory index

For queries `n_1 ... n_q` from the same initial state, sort the horizons and
evaluate the trajectory once to `max(n_i)`, recording requested checkpoints.
The transition count changes from:

`C_independent = sum_i n_i`

to:

`C_indexed = max_i n_i`

The ideal transition-count speedup is:

`S_prefix = (sum_i n_i) / max_i n_i`

For `100, 101, 253`, the exact theoretical ratio is `454 / 253 = 1.794...`.
For Mesopotamian century checkpoints `100, 200, ..., 1200`, it is
`7800 / 1200 = 6.5`. After materialization, reading an indexed checkpoint is
`O(1)`. The first trajectory construction remains `O(max n)`.

### 4.2 Faster exact one-tick transition

Native integer/vector kernels can reduce the constant cost of each spatial
phase while preserving the annual dependency boundary. Parallel scenario
branches can accelerate calibration and uncertainty ensembles. Neither changes
the mathematical tick count, but both reduce time-to-result honestly.

### 4.3 Certified macro-steps

A subsystem may use a composed macro-step over an interval only when it emits a
certificate proving all of the following:

1. its transition family is closed under composition on that interval;
2. coefficients and external inputs have a compact exact representation;
3. integer rounding is reproduced exactly;
4. no clamp, threshold, active-set, topology, or row-membership guard changes;
5. no omitted subsystem writes a consumed field inside the interval;
6. the composed result equals the reference buffers at the interval boundary.

If any guard cannot be proved, the interval is split recursively and ultimately
falls back to ordinary ticks. This can accelerate long quiet regimes without
asserting that all historical periods are quiet.

### 4.4 Cycle skipping

If the complete causal state and the transition phase repeat exactly, the cycle
length can be skipped. Tick-keyed randomness must also repeat or be included in
the phase state. No useful cycle is currently known; checksum equality alone is
insufficient evidence of a full-state cycle.

## 5. Required proof and benchmark gate

A candidate fast-forward backend is accepted only after:

- equality of every typed causal buffer, not only population or checksums;
- tests at horizons `0`, `1`, `2`, powers of two, primes, threshold-adjacent
  values, and long irregular values;
- multiple seeds and World Packs, including the regional engineering pack;
- explicit tests around clamp, route, migration, settlement, knowledge, and
  dominance transitions;
- replay with the same accepted input log;
- comparison after every macro-step boundary;
- wall-time and memory measurements against the same-process reference;
- automatic fallback whenever a proof certificate fails.

Only a candidate passing both equality and lower wall time may be named a fast
forecast. Protocol operation 45 and the current branch runner are preliminary
oracles for this work, not evidence of temporal acceleration.

## 6. Recommended implementation order

1. Build an exact shared-prefix trajectory index for Mesopotamian checkpoint
   inspection and measure the predicted amortized speedup.
2. Extend the equality oracle from subsystem checksums to all typed buffers.
3. Move the dominant spatial phases to exact native integer kernels.
4. Instrument guard transitions and identify empirically long stable regimes.
5. Prototype one certified macro-step on the simplest eligible stock recurrence;
   reject it if the certificate or wall-time gate fails.
6. Add checkpoint import and canonical input-log replay before forecasting from
   a live interactive session.
