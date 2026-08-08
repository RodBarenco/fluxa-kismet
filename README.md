# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic, dataset-agnostic historical simulation
engine written in Fluxa-lang. The current implementation is the M0A protocol
skeleton: versioned sessions, ordered command/event queues, snapshots, deltas,
and hierarchical deterministic random draws.

Run the headless protocol demonstration:

```sh
./fluxa run main.flx -proj .
```

Run the M0A validation suite:

```sh
tests/run_all.sh
```

The C ABI test uses the canonical Fluxa host artifacts. It searches this project
and then the sibling `../fluxa` build directory. Set `FLUXA_CABI_ROOT` when the
directory containing `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h` is elsewhere:

```sh
FLUXA_CABI_ROOT=/path/to/fluxa tests/run_cabi.sh
```

The engine has no graphics dependency. JSON is currently a control/debug
adapter; it is not the future high-throughput data plane.
