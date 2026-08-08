# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic, dataset-agnostic historical simulation
engine written in Fluxa-lang. The current implementation is M1: the versioned
M0 protocol plus a validated synthetic World Pack, specialized typed buffers,
snapshots, deltas, and hierarchical deterministic random draws.

Project history is recorded in [CHANGELOG.md](CHANGELOG.md). Architectural
decisions and their consequences are indexed in [adr/README.md](adr/README.md).

Run the headless protocol demonstration:

```sh
./fluxa run main.flx -proj .
```

Run the M1 validation suite:

```sh
tests/run_all.sh
```

Measure the persistent C ABI M1 buffers:

```sh
tests/run_bench.sh
```

The first recorded measurement is in
[benchmarks/M1_BASELINE.md](benchmarks/M1_BASELINE.md).

The C ABI test uses the canonical Fluxa host artifacts pinned inside this
project: `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h`. The runner never searches
parent or sibling directories, so the test cannot silently link against another
local Fluxa build.

The engine has no graphics dependency. JSON is currently a control/debug
adapter; it is not the future high-throughput data plane.
