# M3 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- Engine: `0.3.0`; protocol: `0.4.0`
- World Pack: `fk.synthetic.minimal` 3.0.0
- World Pack BLAKE2b-256: `14f738daa72f8eb0a14978d070105ff5e4b0cb3a6330e4d81331508704748815`
- World data BLAKE2b-256: `4cca83f2834012cc571e3bfab1dc116db41612852683af225059df2c8f043672`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 88,831/s | 11.257 µs |
| Six-cell geographic buffer | 1,209 B | 14,248/s | 70.184 µs |
| Ten-edge mobility buffer | 777 B | 21,958/s | 45.540 µs |
| Six-cell changed-state delta | 153 B | 59,837/s | 16.712 µs |
| Six-cell food buffer | 573 B | 25,805/s | 38.752 µs |
| Six-cell demographic state | 429 B | 26,774/s | 37.349 µs |
| Six-cell demographic flow | 429 B | 31,870/s | 31.377 µs |

The deterministic 5,650-year M3 replay completed in 4.51 seconds with peak RSS
of 11,328 KiB and final simulation checksum `52215`. This synthetic run is an
engineering stability baseline, not historical calibration or evidence.
