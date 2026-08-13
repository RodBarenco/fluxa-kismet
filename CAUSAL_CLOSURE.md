# Causal closure register

Typed C ABI buffers are views over domain state. They do not apply a second
effect. The owning domain must, however, participate in at least one explicit
causal path and have an ablation or invariant test.

| Buffer or view | Causal owner | Downstream consequence | Current proof |
|---|---|---|---|
| World descriptor | World identity/configuration | Selects the validated causal world | Pack validation and replay |
| Geographic buffer | Cell geography | Production potential and route context | M3 food/demography |
| Annual climate state | World Pack climate process | Physically bounded managed potential before labor-limited production | M12.1 same-seed consumer ablation and 100-tick conservation |
| Extreme-event state | Hazard process plus exposed productive land, vulnerability, capacity and recovery | Persistent productive damage before labor-limited production, then food, demography and migration | M12.2 100-year physical-trajectory consumer ablation, bounds and ABI layout |
| Cellular hydrology | Conserved soil, groundwater and surface stocks plus declared boundary flows | FAO water-response factor before labor-limited production, then food, demography and migration | M12.3 exact per-cell mass balance, same-seed consumer ablation and ABI 49 layout |
| Mobility buffer | Sparse mobility graph | Migration, trade, accessibility, diffusion | M3/M4/M5/M7 tests |
| World delta | Protocol projection | No independent effect; reports changed causal cells | Delta consistency |
| Food buffer | Food balance | Nutrition, mortality, migration, prices | M3 and long replay |
| Demographic state/flow | Cohort demography | Labor, settlements, births, ageing, mortality | M3/M4 invariants |
| Settlement buffer | Emergent settlement state | Markets, knowledge, relations, influence | M4 through M8 tests |
| Trade routes/food trade | Conserved exchange flows | Food access, diffusion, trust, influence evidence | M4/M5/M7/M8 tests |
| Local/network provisioning view | Existing conserved food, delivered imports and consumption | No second effect; attributes the already-causal food support and external dependency | M4 exact decomposition/bounds and ABI 50 layout |
| Agglomeration and urban capacity | Settlement population/area, World-Pack geometry/network, prominence, food, labor and coordination | Absorption raises and capacity-conditioned congestion lowers next-tick opportunity attraction, then migration and later demography | Share identity, forecast checksums and same-seed consumer ablation |
| Recurring place use | Inhabited recurrence memory, observed intercell turnover, food storage and localized labor | Modulates settlement-emergence evidence without classifying sedentism or political organization | Bounded-state tests, checksum/replay and ABI 51 v5 |
| Settlement emergence | Persistent prominence, recurring place attachment, land, absorption, congestion and cached functional competition | Deterministic event-time formation concentrates existing population and creates downstream markets, knowledge and relations | Consumer ablation, no-spawn invariant, forecast fingerprint v4 and ABI 51 v5 |
| Labor buffer | Population/cohort/task capacity and conserved time profiles | Production, knowledge, administration, capital support; care observed pending its consumer | M9.4 profile/replacement invariants plus M4/M5/M6 consumers |
| Knowledge definitions/state | Knowledge process | Capabilities, institutions, retention | M5/M6 ablations |
| Institution definitions/state | Institutional process | Capability context and influence evidence | M5/M6/M8 tests |
| Capability effects/state/applications | Capability process | Production, storage, routes, transport, retention | M6 causal ablation |
| Settlement relations | Relation process | Cooperation, insecurity, influence support | M7 social ablation |
| Settlement interaction state | Urban interaction process | Trust, knowledge pace, social exposure, influence support | M8.1 interaction ablation |
| Influence state | Leadership process | Coordination and imposition pressure | M8 political ablation |
| Conserved group/cell population | Group composition process | Settlement composition and group-specific legitimacy | M9 conservation invariant |
| Directed multigroup relations | Group relation process | One-tick cooperation/rivalry feedback into labor productivity and mortality | M9.1 structural and same-seed consumer ablation |
| Surplus-supported capacity capital | Surplus/capital process | One-tick utilization, preservation, exchange, knowledge, administration and later physical history | M9.2 allocation invariant and same-seed consumer ablation |
| Group-specific local legitimacy | Legitimacy process | Modulates coordination and adds resistance pressure | M8.2 ablation plus M9 composition invariant |
| Social/political causal inputs | One-tick buses | Productivity and mortality hazards | M7/M8 causal ablations |

New substantive state is incomplete until its consumer, observability, same-seed
neutralization, and replay invariants exist. Definition and transport buffers are
not duplicated as causes: their owning systems provide the causal effect.
