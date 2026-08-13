# M13.4 recurring place-use baseline

- Date: 2026-08-09
- Engine/protocol: `0.27.0` / `0.28.0`
- Regional test: Lower Mesopotamia engineering pack, seed `4000`, 100
  interruptible annual advances

## Scientific correction

M13.3's event process was continuous, but its fourth-power population response
still duplicated population mass as a proxy for concentration. M13.4 removes
that term. Formation now combines persistent prominence with annual occupation
recurrence, observed intercell turnover, food-storage attachment and localized
market/knowledge/administrative labor. These measurements do not label a
population sedentary and do not represent political organization.

The first Class-D memory family uses `rho=0.90`, recurring-activity floor
`0.35`, evidence half-saturation `0.05` and maximum event hazard `0.001/year`.
The hazard was rescaled as a family after the new evidence normalization: the
old `0.02/year` saturated the 64-row settlement storage before year 30. The
accepted value produced 7 centers at year 30 and retained finite storage. This
is an engineering stability prior, not calibration to an archaeological count.

## Synthetic causal counterfactual

At 100 years with seed `918273`:

| Metric | Emergence active | Consumer neutralized |
|---|---:|---:|
| Formation events / settlements | 2 / 2 | 0 / 0 |
| Final population | 1,787 | 1,774 |

Formation itself conserves population. The later difference arises from the
market, knowledge, capability and relational systems that consume settlements.

## Regional 100-year result

| Metric | M13.3 | M13.4 |
|---|---:|---:|
| Final population | 115,717 | 113,769 |
| Settlements / events | 28 / 28 | 19 / 19 |
| Wall time | 35.29 s | 28.16 s |
| Profiled session time | 32.333586 s | 25.137280 s |
| Simulation phase | 13.471982 s | 13.407399 s |
| Place use + prominence + emergence | included in 3.089918 s | 3.028763 s |
| Maximum RSS | 118,860 KiB | 118,972 KiB |

The new O(cells) memory did not increase the combined M13 phase. Fewer premature
settlements reduced downstream pair/entity work, producing a faster total run.
No historical target selected the seed or the event count.

## ABI observation cost

After 1,000 warm-up and 200,000 measured exchanges, ABI operation 51 layout v5
produced a `1,473 B` frame at `14,075/s`, with mean latency `71.049 us`. The five
new per-cell observables explain the larger frame and observer-only cost.

## Correctness

- recurrence, turnover, storage, localized labor and attachment remain in
  `[0,1]`;
- no population-response or World-Pack population scale is read by formation;
- positive population and land remain physical preconditions;
- deterministic event-time competition and no-spawn conservation remain;
- active/inactive consumer branches diverge without inventing people;
- batch, tickwise and shared-prefix forecasts match exactly at 100, 101 and 253;
- ABI v5 and cross-process replay pass;
- the 100-year regional replay conserves migration and population;
- every checked run, including the rejected saturation run and 120-second
  timeout, ended with no Fluxa process remaining.
