# M6.0 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux, Intel Core i5-13420H
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- Engine: `0.6.0`; protocol: `0.7.0`
- World Pack: `fk.synthetic.minimal` 6.0.0
- World Pack BLAKE2b-256: `8324e3e3e72546e8fa2b374ba59d00e32d80d6b5ad981e5de3f5e30d5f7dfd23`
- World data BLAKE2b-256: `975ab487a2321519e90781bf5a0dd5788ecfe7aba1ee4b0760f075db3f11b2ef`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 99,162/s | 10.085 µs |
| Six-cell geographic buffer | 1,209 B | 16,963/s | 58.951 µs |
| Ten-edge mobility buffer | 777 B | 23,919/s | 41.808 µs |
| Six-cell changed-state delta | 153 B | 76,129/s | 13.136 µs |
| Six-cell food buffer | 573 B | 31,663/s | 31.583 µs |
| Six-cell demographic state | 429 B | 32,858/s | 30.434 µs |
| Six-cell demographic flow | 429 B | 39,288/s | 25.453 µs |
| Two-settlement buffer | 213 B | 55,968/s | 17.867 µs |
| Two active physical trade edges | 189 B | 22,784/s | 43.891 µs |
| Six-cell labor v2 buffer | 573 B | 31,132/s | 32.122 µs |
| Six-cell food-trade buffer | 429 B | 30,344/s | 32.955 µs |
| Two knowledge definitions | 273 B | 50,299/s | 19.881 µs |
| One institution definition | 117 B | 94,195/s | 10.616 µs |
| Four settlement-knowledge states | 597 B | 19,208/s | 52.061 µs |
| Two local institution states | 189 B | 49,237/s | 20.310 µs |
| Six capability effects | 417 B | 34,864/s | 28.683 µs |
| Ten local capability states | 549 B | 29,514/s | 33.883 µs |

The deterministic 5,650-year M6.0 replay completed in 12.71 seconds
(approximately 445 simulated years/s) with peak RSS of 74,348 KiB in the
recorded run. Final state: population 83, two settlements, three adopted
settlement-knowledge pairs, no active administrative institution, three
independent discoveries, 413 knowledge-loss events, simulation checksum
`10847`, knowledge checksum `130`, and capability checksum `37206`.

Compared with M5, this first capability implementation increases late-run CPU
cost because every annual tick recomputes contextual contributions. This is an
explicit optimization target for the M6.1 dirty-cache/active-set work, not a
historical calibration result.
