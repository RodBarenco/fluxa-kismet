# M14.2 population-group active-set baseline

- Date: 2026-08-16
- Engine/protocol: 0.29.0 / 0.30.0
- Decision: ADR 0048
- Runtime policy: one persistent C ABI runtime, explicitly closed after each run

## What is measured

The checkpoint now distinguishes world_cells, simulation_cells,
active/frontier/dormant observer cells and group_execution_cells.

group_execution_cells is the actual number of cells visited by the expensive
population-group phases. The active backend builds one exact closure and uses
direct slot iteration. The full-grid option selects the reference oracle.

## Exact equivalence

| Pack | Seed | Checkpoints | Active execution | Oracle execution | STATE/OBS |
|---|---:|---|---:|---:|---|
| percolation-minimal | 918273 | 100,101,253 | 1/6 | 6/6 | exact |
| lower-mesopotamia-engineering | 4000 | 10 | 180/180 | 180/180 | exact |

Multigroup conservation, group relations and causal-closure tests also pass.

## Work removed versus total runtime

For percolation-minimal, direct group-cell visits fall from 6 to 1 per phase:

\[
1-\frac{1}{6}=83.3\%
\]

Three 253-tick samples produced median forecast intervals of approximately
919 ms active-set versus 950 ms full-grid. The whole-engine gain is only about
3% because this fixture is tiny and non-group phases still dominate.

Lower Mesopotamia demonstrates why the cardinalities must remain separate:

    world_cells      = 1080
    simulation_cells = 180
    active_cells     = 180
    group_execution  = 180

The World Pack already excludes 900 cells from its static simulation substrate,
so Groups has no additional dormant population work to remove at tick 10.
This result neither disproves active sets nor supports a 70% whole-engine claim;
it identifies where that saving has already occurred.

## Checkpoint pipeline

ABI 52 layout 2 is read in the same forecast branch at every checkpoint.
run_batch.sh no longer starts a second Fluxa runtime or recomputes the final
horizon for activity. Horizons are sorted and deduplicated; 5,5,10 produces
two checkpoints and ten causal transitions.

## Compute boundary

Future Vulkan compute is complementary to active closures. Dense SoA kernels
such as climate, hydrology, production and diffusion are candidates for
deterministic integer dispatch. Sparse group, graph and event logic remains on
the CPU until a benchmark demonstrates a net transfer and synchronization gain.
Every compute backend must remain bit-identical to the CPU oracle.
