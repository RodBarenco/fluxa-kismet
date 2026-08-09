# ADR 0027: M9 surplus-supported capacity capital

- Status: Accepted
- Date: 2026-08-09

## Context

Production above current subsistence needs may support specialists and durable
capacity, but surplus does not automatically become capital, technology,
political power, or progress. The current engine has conserved food and labor,
but no conserved timber, clay, metal, draft power, currency, credit, taxation,
or ownership. Treating food as any of those materials would violate ADR 0025.

## Decision

M9.2 implements a deliberately narrower stock: surplus-supported organized
capacity measured in worker-years. For settlement `s`:

```text
F_s = max(0, production + delivered_imports - exports - annual_food_need)
L_nonag = market + knowledge + administration + other_labor
L_food = min(L_nonag, floor(F_s / adult_annual_food_need))

enabling = mean(cooperation, political_coordination,
                local_compliance, 1-local_resistance)
realization = 0.50 + 0.50*enabling
I_total = floor(L_food*realization)
```

Annual food need already contains the consumption of all workers. `F_s` is
therefore an enabling current-flow test, not food converted into buildings and
not a second consumption charge. Existing food stock remains a conserved
physical reserve. Drawing down that reserve for a project is not implemented.

`I_total` is allocated exactly across productive organization, preservation,
exchange, knowledge, and administration according to the already conserved
nonagricultural labor assignments. Other labor is split 60/40 between
productive and preservation activity. This split is an explicit uncalibrated
engineering prior.

Each capacity stock follows:

```text
K_d(t+1) = floor(0.90*K_d(t)) + I_d(t)
effect_d = maximum_d * K_d/(K_d + 100 worker-years)
```

Maximum effects are 0.15 productive, 0.20 preservation, 0.20 route capacity,
0.15 transport retention, 0.25 knowledge adoption, and 0.20 administration.
All belong to `K_capital`, currently at identity.

Effects operate with one-tick delay. Productive, preservation, and exchange
effects combine by complement with existing capability signals. They can
improve utilization, loss, or capacity of existing physical systems, but cannot
exceed environmental potential, create routes, or create material stocks.
Knowledge support multiplies a nonzero adoption process and cannot reveal an
unknown definition. Administration support cannot activate an institution
without its knowledge and minimum real administrators.

The state exposes local participation as allocation-inclusion evidence and
settlement influence/centralization as concentration evidence. These do not yet
constitute ownership, taxation, a treasury, or a decision right. A future
group/institution control matrix must allocate claims before discretionary
projects, tribute, war, patronage, or elite consumption are modeled.

## Consequences

- Zero current-flow surplus implies zero new supported worker-years even when
  old capital stocks remain.
- Allocations conserve the supported worker-year flow exactly.
- Capital depreciates and has diminishing returns.
- Greater capacity may change population, production, mortality, knowledge,
  trade, and influence, but need not improve every final metric.
- Physical capital remains blocked until its material, labor, construction,
  maintenance, decay, and ownership paths exist.
- C ABI operation 44 and snapshot aggregates expose the state without applying
  another effect.

## References

- Solow, “A Contribution to the Theory of Economic Growth”:
  https://doi.org/10.2307/1884513
- Testart et al., “The Significance of Food Storage Among Hunter-Gatherers”:
  https://doi.org/10.1086/202894
- Kuijt and Finlayson, “Evidence for food storage and predomestication
  granaries”: https://doi.org/10.1073/pnas.0812764106

