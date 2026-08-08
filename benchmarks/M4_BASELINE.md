# M4 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux, Intel Core i5-13420H
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- Engine: `0.4.0`; protocol: `0.5.0`
- World Pack: `fk.synthetic.minimal` 4.0.0
- World Pack BLAKE2b-256: `8201d9d054a408057f1a7dfe18bbe9e04476729dd314d83ff742b678999f187a`
- World data BLAKE2b-256: `4cca83f2834012cc571e3bfab1dc116db41612852683af225059df2c8f043672`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 88,689/s | 11.275 µs |
| Six-cell geographic buffer | 1,209 B | 15,496/s | 64.533 µs |
| Ten-edge mobility buffer | 777 B | 21,018/s | 47.579 µs |
| Six-cell changed-state delta | 153 B | 62,661/s | 15.959 µs |
| Six-cell food buffer | 573 B | 27,245/s | 36.704 µs |
| Six-cell demographic state | 429 B | 30,547/s | 32.736 µs |
| Six-cell demographic flow | 429 B | 39,394/s | 25.384 µs |
| Two-settlement buffer | 213 B | 51,900/s | 19.268 µs |
| Two active physical trade edges | 189 B | 21,640/s | 46.211 µs |
| Six-cell labor buffer | 429 B | 38,183/s | 26.190 µs |
| Six-cell food-trade buffer | 429 B | 29,073/s | 34.396 µs |

The deterministic 5,650-year M4 replay completed in 5.89 seconds with peak RSS
of 21,144 KiB, final population 83, two persistent settlements, and simulation
checksum `19256`. Two-edge paths are precomputed when settlement topology
changes; the annual hot path iterates the bounded active path set rather than
searching the edge graph quadratically. This synthetic run is an engineering
stability baseline, not historical calibration or evidence.
