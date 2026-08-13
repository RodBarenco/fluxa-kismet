# ADR 0043: M13 absorptive capacity, congestion, and attraction

- Status: Accepted; first causal resolution implemented
- Date: 2026-08-09

## Context

Agglomeration can increase opportunity while population growth can outrun food,
space, infrastructure and organization. Neither effect follows from population
alone. A large center with provisioning, land, routes, care and coordination may
continue absorbing people; a smaller center can experience stress when those
systems lag. Historical work identifies food surplus, geography, agglomeration,
human capital, institutions, disease, conflict and mobility constraints as
jointly relevant, but supplies no universal cross-period coefficient.

## Decision

Calculate two separate bounded cell states after each annual physical step:

```text
food = min(network_food_coverage, 1)
land_room = 1 - built_area/land_area                 [settlement anchor]
network = out_degree/(out_degree+2)
care = care_labor/(care_labor + population/10)
coordination = inherited political coordination

absorption B = mean(food, land_room, network, care, coordination)
density D = urban_density/(urban_density + reference_density)
congestion G = D*(1-B)
```

Outside an explicit settlement, density pressure is zero and land room follows
the World-Pack land fraction. This allows promising rural locations to possess
absorptive potential without calling them cities.

The next tick's opportunity attraction becomes:

```text
attraction' = clamp(attraction
                    + w_B*B
                    - w_G*G, 0, 1)
w_B = 0.10; w_G = 0.15                         [Class D, urban K family]
```

The one-tick lag prevents algebraic feedback inside a tick. Positive and
negative channels remain separately observable and can coexist. ABI operation
51 advances to layout v3.

## Consequences and limits

- Absorption and congestion now causally alter opportunity migration and its
  downstream spatial/demographic history.
- Density is not intrinsically harmful: it produces congestion only through the
  current capacity gap.
- The care term is a labor-capacity proxy, not health-service adequacy. Housing,
  water, sanitation, disease, inequality, route saturation and capital stocks
  will replace or expand these first-resolution proxies in M13.3/M14.
- Equal absorption weights, the `population/10` care reference and attraction
  weights are Class-D priors, exposed through the urban K family where applicable.
- A same-seed consumer ablation preserves living populations in both branches
  and proves a distinct attraction trajectory.

## Evidence

- Jedwab, Johnson & Koyama (2022), joint benefits and constraints in premodern
  urban growth: <https://doi.org/10.1016/j.regsciurbeco.2020.103598>.
- Klassen et al. (2021), distinct center/metropolitan growth and top-down plus
  bottom-up infrastructure at Angkor: <https://doi.org/10.1016/j.jaa.2021.101323>.
- Barthel & Isendahl (2013), local food/water infrastructure and network shocks
  in historical cities: <https://doi.org/10.1016/j.ecolecon.2012.06.018>.
