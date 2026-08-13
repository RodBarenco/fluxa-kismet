# M11.1 controlled regional performance

Date: 2026-08-09

## Execution contract

Measurements use `tools/run_fluxa_checked.sh`. The runner creates a dedicated
process group, detects the expected PASS token or runtime failure, applies a
deadline, terminates the exact group and verifies that the group is gone. A PASS
with a surviving runtime is a failed execution.

## libv contract probe

`std.libv` filled, copied and reduced two 32,768-element `float arr` vectors in
the smoke test. Applying `libv.fill` to the engine's fixed-point `int arr`
buffers changed the observed element type to float and immediately violated a
runtime type contract. That experiment was reverted.

Consequently:

- conserved population, food, labor and fixed-point ppm state remain integer;
- `libv` is available for future continuous float feature fields and dense
  linear algebra;
- integer buffer primitives require a typed native kernel or runtime extension,
  not an unsafe float conversion.

## Clean short-run measurements

| Case | Wall time | Population | Simulation checksum | Relation checksum |
|---|---:|---:|---:|---:|
| regional 2-year structural run | 3.22 s | 100,492 | — | — |
| regional 10-year before relation cache | 7.60 s | 102,777 | 51,926 | 25,806 |
| regional 10-year after relation cache | 6.16 s | 102,777 | 51,926 | 25,806 |
| regional 10-year after aggregate/profile work | 4.55 s | 102,777 | 51,926 | 25,806 |
| regional 10-year after demographic hazard reuse | 4.45 s | 102,777 | 51,926 | 25,806 |

The first sparse relation optimization reduced the controlled 10-year wall time
by about 19% without changing any reported value. It caches directed settlement
accessibility until topology changes and scans only each pair's outgoing edges
for direct trade rather than the entire mobility graph.

The second pass cached annual legitimacy aggregates instead of repeatedly
scanning all 1,080 cells for every group/settlement row. It also computes the
social and political mortality multipliers once per active cell, because the
same two multipliers apply to all three age cohorts. The controlled wall time
is now about 41% below the initial clean run, with identical population and
checksums.

The final subsystem profile (microseconds accumulated over ten annual steps)
was: total 1,802,803; cell simulation 1,091,396; groups 76,267; knowledge
13,925; capabilities 53,799; settlement relations 201,374; group relations
138,211; leadership 63,479; legitimacy 66,545; and capital 25,534. Cell
simulation is therefore the next optimization target.

No clean 1,200-year performance measurement has been run. The earlier 22-minute
observation was CPU-contaminated and is retained only as provenance.

## M11.2 causal-cost note

The first continuous attraction/opportunity-migration slice raises the same
10-year test to about 5.06 seconds. This is not comparable as a pure regression:
it adds one attraction evaluation per active cell, scans outgoing alternatives,
and causes spatial redistribution. The new reference result is population
102,759, simulation checksum 15,825 and relation checksum 53,644. Across ten
years, 701 origin-years realized opportunity migration and 7,808 people moved
under all causes. Annual global population and migration conservation passed.

## Fine-grained cellular profile

The M11.2 cellular kernel was split into independently timed phases without
changing causal order or results. Raising `warm_func_cap` from its default 32
to 256 allowed the enlarged engine's hot functions to remain in the runtime's
warm table. Two consecutive clean runs then reported approximately 4.68–4.70
seconds wall time and 1.20–1.22 seconds inside `Simulation.step` over ten years.

After removing the second outgoing-edge scan from opportunity migration, the
representative phase profile was:

| Cellular phase | 10-year time |
|---|---:|
| reset and life-course labor | 565,174 us |
| food production preparation | 114,427 us |
| routed trade | 27,012 us |
| consumption, attraction and demography | 347,461 us |
| migration | 126,549 us |
| settlement update | 11,394 us |
| invariant validation | 6,302 us |
| state apply | 8,220 us |

Population `102,759`, simulation checksum `15,825`, relation checksum `53,644`,
701 opportunity origin-years and 7,808 total movers remained identical. The
life-course labor kernel is still the largest interpreter cost. Its exact
cohort remainder allocation was changed from repeated quadratic scans to one
last-group lookup plus three running totals.

Further order-of-magnitude improvement requires a native **integer** batch
kernel. `std.libv` cannot be used for authoritative fixed-point state because
its operations currently expose float elements, while generic FFI exposes
arrays only as byte buffers. The interpreter implementation remains the
reference oracle for a future typed `int arr` kernel.

## Standard 100-tick regional baseline

The controlled regional standard now invokes `Session.advance(1)` one hundred
times. This preserves the interactive input, pause, inspection and snapshot
boundary after every tick; it is not a temporally batched 100-year operation.

The first clean standard run completed in 22.84 seconds. Exact interpreter
optimizations then:

- specialized the six life-course task positions while preserving both ppm
  floor operations;
- prepared immutable-within-tick demographic, attraction and migration
  parameters once at the start of each tick;
- reused managed physical potential between production and attraction;
- retained the same annual conservation assertions and all output values.

The resulting clean run completed in 19.46 seconds (about 15% faster):

| Observable | Value |
|---|---:|
| final population | 111,221 |
| simulation checksum | 55,655 |
| relation checksum | 20,126 |
| opportunity origin-years | 7,737 |
| all-cause movers | 28,767 |
| attraction range | 647,681–776,539 ppm |
| positive directed opportunity edges at year 100 | 153 |

The ten subsystem timers totalled 16.57 seconds, of which `Simulation.step`
used 8.36 seconds. Its phase profile was labor 3.50 s, demography/attraction
2.21 s, food preparation 1.06 s and migration 1.03 s. Settlement relations,
at 2.10 s outside the cellular kernel, are the next measured optimization
target. Runtime startup and project loading account for most of the remaining
wall time and are amortized by the persistent host.
