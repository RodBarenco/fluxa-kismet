# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic, dataset-agnostic historical simulation
engine written in Fluxa-lang. The current implementation is M9.2: the versioned
protocol plus a validated synthetic World Pack, prepared geography, annual food
and cohort demography, conserved labor, explicit settlements, market prices,
sparse-route trade, specialist labor, knowledge discovery/diffusion/loss,
local administrative institutions, contextual knowledge capabilities with
causal effects on production, storage, trade, transport, and knowledge loss,
multidomain settlement relations, social/symbolic context, trust and tension,
causal cooperation and insecurity effects on productivity and mortality,
distributed settlement influence, entropy-derived centralization, and separate
political coordination and imposition-pressure effects; interaction-scaled
settlement area, contact intensity, and social pace; heterogeneous local
legitimacy, participation, autonomy loss, political inequality, grievance,
compliance, and resistance; conserved provenance groups through demography and
migration; group-specific settlement legitimacy; snapshots, deltas, and typed
buffers; and directed multigroup exposure with independent persistent
cooperation and rivalry that causally affect later physical history.
It also observes current-flow food surplus, conserves its supported
nonagricultural worker-year allocation, and accumulates depreciating productive,
preservation, exchange, knowledge, and administrative capacity without
inventing physical materials.

Project history is recorded in [CHANGELOG.md](CHANGELOG.md). Architectural
decisions and their consequences are indexed in [adr/README.md](adr/README.md).
The implemented equations, baseline parameters, World Pack data, evidence
classes, and complete research bibliography are collected in
[MATHEMATICAL_FOUNDATIONS.md](MATHEMATICAL_FOUNDATIONS.md). The broader,
status-labelled research record is maintained in
[BIBLIOGRAPHY.md](BIBLIOGRAPHY.md).

Run the headless protocol demonstration:

```sh
./fluxa run main.flx -proj .
```

Run the M9.2 validation suite:

```sh
tests/run_all.sh
```

Measure the persistent C ABI world, demographic, market, knowledge,
institution, and capability buffers:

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
