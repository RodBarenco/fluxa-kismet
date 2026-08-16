# M14.3 zero-domain and phase-profile baseline

- Date: 2026-08-16
- Engine/protocol: 0.30.0 / 0.31.0
- Decision: ADR 0049
- Runtime policy: one persistent C ABI runtime, explicitly closed after each run

## Instrumentation contract

ABI operation 54 reports cumulative microseconds for eleven session phases and
eight cellular-kernel phases. Profiling is optional and disabled by default.
`tests/run_profile_equivalence.sh` proves that enabling it does not change
STATE, OBS or ACTIVITY at 100, 101 and 253 ticks.

The values below are diagnostic single-run samples, not stable throughput
claims. Scheduler load, CPU frequency and profiling overhead affect them.

## Sparse fixture result

Percolation-minimal, seed 918273, ten ticks, one populated execution cell among
six simulation cells:

| Measurement | Before exact zero guards (us) | After (us) | Change |
|---|---:|---:|---:|
| Session profile total | 32,476 | 22,459 | -30.8% |
| Simulation | 21,778 | 12,175 | -44.1% |
| Reset and labor | 7,050 | 1,590 | -77.4% |
| Migration | 2,042 | 482 | -76.4% |

The after sample's exact STATE fingerprint is unchanged. Repeated benchmark
distributions are required before treating these ratios as performance priors.

## Dense regional control

Lower Mesopotamia, seed 4000, ten ticks:

    world_cells       = 1080
    simulation_cells  = 180
    active_cells      = 180
    group_execution   = 180
    session profile   = 1,897,537 us
    simulation        = 1,240,945 us

All simulation cells contain people, so population-zero guards remove no cell
work. The measured run does not show a gain, as expected. It confirms that the
remaining regional cost is dense or graph-coupled work rather than empty
population arithmetic.

## Rejected global closure

An experimental Simulation closure using current, previous and frontier
population preserved population observations but changed the Simulation and
CenterProminence checksums. Empty connected cells calculate physical potential,
attraction and persistent place memory. The change was reverted; exact oracle
coverage was not weakened.

## Compute implication

The measured candidate boundary for a future Vulkan library is the dense,
regular, integer-buffer work: climate/hydrology transforms, production
potential and other fixed-shape cell kernels. Migration destinations, trade
graphs, provenance groups, settlement events and political relations should
remain sparse CPU phases initially. CPU and compute results must match the full
causal fingerprint, not only final population.
