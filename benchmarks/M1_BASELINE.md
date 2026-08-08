# M1 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- World Pack: `fk.synthetic.minimal` 1.0.0
- World content BLAKE2b-256: `1b2096fa63be0674019ef5c8f393bf55f6ca9c83632ef9d9ea975dd705e642bd`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`
- Fluxa C ABI library SHA-256: `4a2e87b3348bc3896aa8ec976b81cdfbebe902521ee04f83282729a9c991ed43`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 153 B | 118,280/s | 8.455 µs |
| Six-cell full buffer | 345 B | 49,643/s | 20.144 µs |
| Empty world delta | 81 B | 264,599/s | 3.779 µs |

The 5,650-tick static-world replay completed with an observed peak RSS of
10,600 KiB and preserved the causal checksum. These values are an engineering
baseline from one local run, not portable pass/fail thresholds. Reproduce the
exchange measurements with `tests/run_bench.sh`.
