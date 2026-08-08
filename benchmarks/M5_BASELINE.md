# M5 benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux, Intel Core i5-13420H
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- Engine: `0.5.0`; protocol: `0.6.0`
- World Pack: `fk.synthetic.minimal` 5.0.0
- World Pack BLAKE2b-256: `47fd4bc970436be19b47eb3ab116eb0e22f08b03e908387b7ff8ba5e0fe32fea`
- World data BLAKE2b-256: `556d7ee80d3fd8d820f9847b80109b41e6e2866c0fce2c3ccaf92c23d1eca703`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 111,122/s | 8.999 µs |
| Six-cell geographic buffer | 1,209 B | 17,766/s | 56.287 µs |
| Ten-edge mobility buffer | 777 B | 24,944/s | 40.090 µs |
| Six-cell changed-state delta | 153 B | 77,242/s | 12.946 µs |
| Six-cell food buffer | 573 B | 30,919/s | 32.343 µs |
| Six-cell demographic state | 429 B | 32,358/s | 30.904 µs |
| Six-cell demographic flow | 429 B | 37,808/s | 26.449 µs |
| Two-settlement buffer | 213 B | 48,950/s | 20.429 µs |
| Two active physical trade edges | 189 B | 23,341/s | 42.843 µs |
| Six-cell labor v2 buffer | 573 B | 30,301/s | 33.002 µs |
| Six-cell food-trade buffer | 429 B | 30,607/s | 32.672 µs |
| Two knowledge definitions | 273 B | 49,379/s | 20.251 µs |
| One institution definition | 117 B | 91,685/s | 10.907 µs |
| Four settlement-knowledge states | 597 B | 20,331/s | 49.187 µs |
| Two local institution states | 189 B | 50,153/s | 19.939 µs |

The deterministic 5,650-year M5 replay completed in 6.20 seconds with peak RSS
of 26,140 KiB. Final state: population 83, two settlements, three adopted
settlement-knowledge pairs, no active administrative institution, three
independent discoveries, 413 knowledge-loss events, simulation checksum `10847`,
and knowledge checksum `130`. This is an engineering baseline, not historical
calibration or evidence.
