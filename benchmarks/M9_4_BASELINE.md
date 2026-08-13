# M9.4 cohort-consistent demographic replacement baseline

- Date: 2026-08-09
- Engine/protocol: `0.17.0` / `0.17.0`
- Formula: `fk-formulas-m9-demographic-replacement/1.0.0`
- Synthetic target net reproduction rate: `1.02`
- Derived aggregate adult ASFR: `0.102662` births/female/year

## Causal validation

- Synthetic food-secure 600-year replay: `1,600 -> 2,467` people.
- Synthetic deterministic 5,650-year replay: `2,490` people for seed `918273`.
- The same replay previously ended at `84`; tracing showed `FAR = 2.0` while
  population fell, identifying a hidden sub-replacement demographic baseline
  rather than an environmental equilibrium.
- Babylonia-inspired 600-year replay: `6,400 -> 29,299` people.
- Babylonia-inspired relations counterfactual: `19,104` active versus `8,559`
  neutral after 600 years.
- The 5,650-year result is recorded for reproducibility, but tests assert the
  replacement identity and causal direction rather than pinning this exact
  population as a desired outcome.

These are synthetic class-D scenario results, not historical population
estimates. Age-specific fertility and survival calibration remains future work.

## Persistent C ABI measurement

| Buffer | Response | Throughput | Mean latency |
|---|---:|---:|---:|
| World descriptor | 165 B | 104,507/s | 9.569 us |
| Geographic buffer | 1,209 B | 17,977/s | 55.627 us |
| Mobility buffer | 777 B | 25,283/s | 39.553 us |
| World delta | 153 B | 75,003/s | 13.333 us |
| Food buffer | 573 B | 31,907/s | 31.342 us |
| Demographic state | 429 B | 33,085/s | 30.226 us |
| Demographic flow | 429 B | 39,911/s | 25.056 us |
| Settlement buffer | 213 B | 58,168/s | 17.192 us |
| Trade routes | 189 B | 24,218/s | 41.291 us |
| Labor life-course state | 861 B | 21,474/s | 46.567 us |
| Food trade | 429 B | 31,381/s | 31.866 us |
| Knowledge definitions | 273 B | 51,619/s | 19.373 us |
| Institution definitions | 117 B | 93,803/s | 10.661 us |
| Knowledge state | 597 B | 20,506/s | 48.766 us |
| Institution state | 189 B | 51,535/s | 19.404 us |
| Capability effects | 417 B | 35,571/s | 28.112 us |
| Capability state | 549 B | 30,901/s | 32.361 us |
| Capability applications | 237 B | 59,001/s | 16.949 us |
| Application state | 1,221 B | 20,332/s | 49.183 us |
| Settlement relations | 333 B | 27,798/s | 35.974 us |
| Social causal input | 285 B | 55,763/s | 17.933 us |
| Influence state | 333 B | 32,332/s | 30.929 us |
| Political input | 285 B | 55,682/s | 17.959 us |
| Interaction state | 237 B | 37,754/s | 26.487 us |
| Local legitimacy state | 597 B | 14,270/s | 70.075 us |
| Group population state | 165 B | 17,141/s | 58.340 us |
| Multigroup relations | 573 B | 8,333/s | 120.004 us |
| Surplus capital state | 813 B | 5,939/s | 168.374 us |

The formula change does not alter C ABI layouts. All buffers remain comfortably
above the intended host interaction rate; simulation stepping remains the
dominant cost.
