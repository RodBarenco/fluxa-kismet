# M6.1 causal-closure benchmark baseline

- Date: 2026-08-08
- Architecture: x86-64 Linux, Intel Core i5-13420H
- Runtime model: single thread, one persistent `fluxa_cabi_runtime`
- Measured exchanges per case: 200,000 after 1,000 warm-up exchanges
- Engine: `0.7.0`; protocol: `0.8.0`
- World Pack: `fk.synthetic.minimal` 7.0.0
- World Pack BLAKE2b-256: `dd4b51ef2a9a8d2867640ade0b52d6146903ea1684d6e4e234c0df90a135abf5`
- World data BLAKE2b-256: `8677ca112bbeb64950f8316ae8fc9ed2200f102eb423cd7728c274825fd4f6a0`
- Fluxa runtime SHA-256: `aa17c1d0d5ea44c2845e0722c38bbccfc023613017cdaf5fd0810b0af8b096ad`

| Exchange | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 103,328/s | 9.678 µs |
| Six-cell geographic buffer | 1,209 B | 17,530/s | 57.046 µs |
| Ten-edge mobility buffer | 777 B | 24,199/s | 41.323 µs |
| Six-cell changed-state delta | 153 B | 74,510/s | 13.421 µs |
| Six-cell food buffer | 573 B | 29,975/s | 33.362 µs |
| Six-cell demographic state | 429 B | 31,463/s | 31.783 µs |
| Six-cell demographic flow | 429 B | 37,977/s | 26.332 µs |
| Two-settlement buffer | 213 B | 54,034/s | 18.507 µs |
| Two active physical trade edges | 189 B | 22,857/s | 43.751 µs |
| Six-cell labor v2 buffer | 573 B | 30,621/s | 32.657 µs |
| Six-cell food-trade buffer | 429 B | 30,695/s | 32.579 µs |
| Two knowledge definitions | 273 B | 49,573/s | 20.172 µs |
| One institution definition | 117 B | 92,029/s | 10.866 µs |
| Four settlement-knowledge states | 597 B | 19,968/s | 50.079 µs |
| Two local institution states | 189 B | 49,482/s | 20.210 µs |
| Six capability effects | 417 B | 33,564/s | 29.794 µs |
| Ten local capability states | 549 B | 34,852/s | 28.693 µs |
| Five capability applications | 237 B | 67,711/s | 14.769 µs |
| 32 settlement-mechanism states | 1,221 B | 20,354/s | 49.131 µs |

The deterministic 5,650-year replay completed in 12.90 seconds
(approximately 438 simulated years/s) with peak RSS of 85,060 KiB. Final state:
population 83, two settlements, four adopted settlement-knowledge pairs, no
active administrative institution, three independent discoveries, 352
knowledge-loss events, simulation checksum `32378`, knowledge checksum `28036`,
and capability checksum `17452`.

The paired 150-year ablation produced population 696 versus 694 and production
238,762,519 versus 199,500,000 with the application bus active versus disabled.
Normalized retained stock was 947,053 ppm versus 923,116 ppm. These are
Route capacity was 117,999 versus 100,000 kcal-thousands, matched-route
retention was 997,884 versus 997,004 ppm, and the knowledge-preservation signal
was 475,997 versus zero. These are engineering causal checks on a synthetic
world, not historical calibration.
