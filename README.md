# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic, dataset-agnostic historical simulation
engine written in Fluxa-lang. The current implementation is M3: the versioned
protocol plus a validated synthetic World Pack, prepared geography, annual food
balances, three demographic cohorts per cell, sparse migration, snapshots,
deltas, and specialized typed buffers.

Project history is recorded in [CHANGELOG.md](CHANGELOG.md). Architectural
decisions and their consequences are indexed in [adr/README.md](adr/README.md).

Run the headless protocol demonstration:

```sh
./fluxa run main.flx -proj .
```

Run the M3 validation suite:

```sh
tests/run_all.sh
```

Measure the persistent C ABI geographic, food, and demographic buffers:

```sh
tests/run_bench.sh
```

Recorded measurements are kept in [benchmarks/](benchmarks/).

The C ABI test uses the canonical Fluxa host artifacts pinned inside this
project: `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h`. The runner never searches
parent or sibling directories, so the test cannot silently link against another
local Fluxa build.

The engine has no graphics dependency. JSON is currently a control/debug
adapter; it is not the future high-throughput data plane.
