# M2 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- World Pack: `fk.synthetic.minimal` 2.0.0
- World Pack BLAKE2b-256: `91e8b49d9dc4e625530bc30c5803ec24ce32e4982844f9da47ab691dd3a7a581`
- World data BLAKE2b-256: `fbafca0f1c0b2762929f38f3983d129fed9e5e27b56b1c888727ccc52b751446`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 72,402/s | 13.812 µs |
| Six-cell geographic buffer | 1,209 B | 17,618/s | 56.759 µs |
| Ten-edge mobility buffer | 777 B | 25,134/s | 39.786 µs |
| Empty world delta | 81 B | 268,111/s | 3.730 µs |

The 5,650-tick static-geography replay completed in an observed 0.06 seconds
with peak RSS of 10,708 KiB and preserved the causal checksum. These values are
one local engineering baseline, not portable pass/fail thresholds.
