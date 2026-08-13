# M13.3 continuous settlement-emergence baseline

> Historical baseline. ADR 0045/M13.4 supersedes the fourth-power population
> response and the `0.02/year` hazard normalization; these values remain here
> only to reproduce the earlier profile.

- Date: 2026-08-09
- Engine/protocol: `0.26.0` / `0.27.0`
- Regional test: Lower Mesopotamia engineering pack, seed `4000`, 100
  interruptible annual advances

## Causal counterfactual

On the synthetic fixture after 100 years:

| Metric | Emergence active | Consumer neutralized |
|---|---:|---:|
| Settlement formation events | 2 | 0 |
| Active settlements | 2 | 0 |
| Final population | 1,870 | 1,778 |

Formation itself leaves total and cell population unchanged; the later
population divergence comes from settlement-backed markets, knowledge,
capabilities and relations. A direct formation invariant verifies that
concentrated population remains a subset of people already in the anchor cell.

## Regional 100-year result

| Metric | M13.2 | M13.3 |
|---|---:|---:|
| Final population | 118,052 | 115,717 |
| Active settlements / formation events | legacy rule | 28 / 28 |
| Wall time | 35.38 s | 35.29 s |
| Profiled session time | 32.434063 s | 32.333586 s |
| Simulation phase | 13.496966 s | 13.471982 s |
| Prominence plus emergence phase | 0.638427 s | 3.089918 s |
| Maximum RSS | not recorded | 118,860 KiB |

The regional population change is emergent rather than spawned: settlement
timing changes market, specialization, capability and relation histories, which
then alter food, migration, mortality and fertility. The 28 centers include
small explicit anchors; they are not a claim that Lower Mesopotamia had 28
archaeological cities at this checkpoint.

## Engineering sensitivity

The accepted Class-D family uses population exponent `4`, evidence
half-saturation `0.05`, and maximum hazard `0.02 year^-1`. Higher exploratory
hazards were rejected before this baseline: `0.50` saturated the 64-row storage
capacity by year 10, `0.10` produced 38 centers by year 30, and `0.03` produced
36 by year 100 with a 50.66 s wall time. This is a numerical stability and
capacity check, not historical curve fitting. Historical calibration must vary
the family jointly and compare settlement hierarchy, locations and population,
not tune this coefficient alone.

## ABI observation cost

After 1,000 warm-up and 200,000 measured exchanges on the synthetic fixture,
operation 51 layout v4 produced a `1,113 B` frame at `17,101/s`, with mean
latency `58.476 us`. The different frame size relative to M13.2 reflects both
the three added cell fields and the stochastic fixture's current settlement
count.

## Correctness

- zero population or zero land cannot form an anchor;
- all other drivers enter through continuous curves;
- proposals are deterministic by seed/cell/tick;
- same-tick competition is recomputed after every accepted center;
- formation never creates population;
- consumer ablation yields zero formation while preserving living population;
- batch and tickwise forecast fingerprints match exactly at 100, 101 and 253;
- C ABI layout v4, cross-process replay and annual regional conservation pass;
- the checked runner closed every Fluxa process, including timed-out exploratory
  variants.
