# M7.1 social-context benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux, Intel Core i5-13420H
- Runtime: single thread, one persistent `fluxa_cabi_runtime`
- Sample: 200,000 exchanges after 1,000 warm-up exchanges per operation
- Engine/protocol: `0.8.0` / `0.9.0`
- World Pack/schema: `8.0.0` / `6.0.0`
- Package hash: `ffc3d22dad5d0a71526db4f3eb53beb3be1fe29cdd85b8524e184d35eaed29e4`
- Data hash: `6de0865aaeb4fcbe7e55ddb0dfebe104ba8d6084bf3662ae50d219ce6a9da493`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 99,773/s | 10.023 µs |
| Geographic buffer | 1,209 B | 16,526/s | 60.511 µs |
| Mobility buffer | 777 B | 24,418/s | 40.954 µs |
| World delta | 153 B | 73,632/s | 13.581 µs |
| Food buffer | 573 B | 29,706/s | 33.663 µs |
| Demographic state | 429 B | 31,325/s | 31.923 µs |
| Demographic flow | 429 B | 38,870/s | 25.727 µs |
| Settlement buffer | 213 B | 51,474/s | 19.427 µs |
| Trade routes | 189 B | 21,675/s | 46.136 µs |
| Labor buffer | 573 B | 29,269/s | 34.165 µs |
| Food trade | 429 B | 29,862/s | 33.487 µs |
| Knowledge definitions | 273 B | 45,806/s | 21.831 µs |
| Institution definitions | 117 B | 83,775/s | 11.937 µs |
| Knowledge state | 597 B | 19,117/s | 52.309 µs |
| Institution state | 189 B | 47,548/s | 21.031 µs |
| Capability effects | 417 B | 33,479/s | 29.870 µs |
| Capability state | 549 B | 28,930/s | 34.566 µs |
| Capability applications | 237 B | 56,246/s | 17.779 µs |
| Application state | 1,221 B | 19,473/s | 51.352 µs |
| Settlement relations (20 fields) | 309 B | 29,660/s | 33.715 µs |

The deterministic 5,650-year replay completed in 17.46 seconds with peak RSS
of 92,588 KiB. Final population was 83, with one settlement relation and
relation checksum `1672`. Simulation, knowledge, and capability checksums remain
`32378`, `28036`, and `17452`. This is an engineering baseline on a synthetic
fixture, not historical calibration.
