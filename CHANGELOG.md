# Changelog

All notable changes to Fluxa Kismet are recorded in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
The project does not yet publish stable releases; versions identify internal
implementation milestones.

## Unreleased

### Added

- Add M12.5c plural producer organizations with input-control-bounded recipe
  authorization and deterministic realized-output allocation. Keep capacity,
  control, allocation, pool ownership and claims distinct; preserve explicit
  unallocated output. Extend ABI 60 to layout 2, add ADR 0058, and advance
  engine/protocol to 0.39.0/0.40.0.

- Add M12.5b commodity interests and counterparty claims. World Packs may
  declare independent beneficial/control shares over local commodity pools and
  symmetric holder–issuer claims. Transfers never mutate physical stock;
  claims remain distinct from payment or delivery. Add ABI 60, ADR 0057,
  geological extraction schema boundary, and advance engine/protocol to
  0.37.0/0.38.0.

- Add M12.5a conserved multicommodity inventories and World-Pack production
  recipes. Separate economic stocks from geophysical occurrences, support
  multiple physical inputs, debit declared task labor and optional capability,
  delay outputs until every input plan is closed, and expose exact supply/use
  residuals through ABI 59. Add ADR 0056, ablation/legacy tests, and advance
  engine/protocol to 0.36.0/0.37.0.

- Add M12.4e conserved topsoil and functional landscape recovery. Separate
  physical depth from recoverable function, drive bounded RUSLE-style erosion
  from runoff/slope/soil/use, permit site- and pressure-bounded passive
  succession, and gate active rehabilitation by technique, labor,
  organization, moisture and site. Add ABI 58, exact ledger/ablation tests,
  ADR 0055, and advance engine/protocol to 0.35.0/0.36.0.

- Add M12.4d coupled groundwater, waterlogging and salt feedback. Preserve a
  separate aquifer salt stock, route leached salt into it, transport water and
  salt through baseflow/capillarity/drainage, and apply a separate continuous
  aeration response. Add coupled conservation tests, ABI 57, ADR 0054, and
  advance engine/protocol to 0.34.0/0.35.0.

- Add M12.4c conserved root-zone salinity and maintained drainage. Attribute
  salt to actual salt-bearing infiltration, remove it only through existing
  recharge, conserve the cell ledger exactly, debit drainage labor after water
  works, and close a continuous salinity response into production. Add physical
  and consumer ablations, snapshot coverage, ABI 56, ADR 0053, and advance
  engine/protocol to 0.33.0/0.34.0.

- Add M12.4b conserved short intercell water conveyance. Nearby targets choose
  an eligible river source under distance/elevation constraints, compete
  proportionally for a finite withdrawal fraction, and receive water after
  distance-dependent loss. Debit sources and credit targets in the cellular
  ledger, prove withdrawal equals delivery plus loss, add conveyance-only
  ablation, ABI 55 layout 2, ADR 0052, and advance engine/protocol to
  0.32.0/0.33.0.

- Add the first causal M12.4 constructed-landscape slice. Maintained local
  earthworks now redirect a bounded share of existing surface water into
  managed infiltration without creating water or multiplying yield directly.
  Construction depends continuously on site, water need, technique,
  organization and remaining labor; maintenance failure causes decay, and
  committed worker-years are removed before surplus-capital allocation. Add
  snapshot coverage, ABI 55, ADR 0051, exact conservation/ablation/legacy
  identity tests, and advance engine/protocol to 0.31.0/0.32.0.

- Add M14.4 separate approximate temporal-checkpoint projection for offline
  calibration. Fit and roll out stride-specific state models without annual FK
  transitions, label every artifact as approximate, and measure leave-one-seed-
  out one-step, recursive and distributional error. Automatically select the
  largest stride satisfying explicit envelopes, freeze policy/model hashes, and
  reject experiments with no acceptable candidate. Add ADR 0050, deterministic
  selection/rejection tests and the first stride-distance baseline; exact FK
  remains the final evaluation oracle.

- Add M14.3 optional cumulative phase profiling through engineering ABI 54,
  with an exact profiled/unprofiled equivalence gate. Eliminate labor,
  demography and migration work on mathematically empty population domains;
  retain physically active empty cells after a global Simulation closure failed
  the full causal checksum oracle. Add ADR 0049 and the M14.3 benchmark, and
  advance engine/protocol to 0.30.0/0.31.0.

- Add M14.2 exact population-group active closure with direct slot iteration,
  a bit-identical full-grid ABI oracle, and explicit world/simulation/execution
  cardinalities in checkpoint activity layout 2. Emit activity at every
  checkpoint from the original forecast session, remove duplicated batch
  replay, add seeded batch evaluation with interval-censored timing, ADR 0048
  and the M14.2 benchmark; advance engine/protocol to 0.29.0/0.30.0.

- Add M14.0 checkpoint-first active-cell accounting: ACTIVE/FRONTIER/DORMANT observational
  state with on-demand ABI 52, shared-prefix checkpoint batch runner and sentinel batch
  evaluation; add ADR 0046, engine/protocol `0.28.0`/`0.29.0`, `tools/run_batch.sh`,
  `tools/eval_batch_distribution.py`, `tools/profile_active_cells.sh` and
  `benchmarks/M14_0_CHECKPOINT_BASELINE.md`; keep hot path full-grid for equivalence.

- Add M14.1 active-cell scaffolding: on-demand mobility-edge activity accounting
  and active/frontier slot arrays for future per-subsystem active sets; add ADR 0047.

- Add M13.4 recurring place-use state: occupation recurrence memory, observed
  annual turnover, storage attachment, localized labor and combined place
  attachment. Remove the duplicated fourth-power population response from
  formation evidence, while keeping a continuous path for recurrent mobile or
  seasonal places. Explicitly separate this state from future mobile political
  organization; add ADR 0045, ABI 51 layout v5, forecast fingerprint v4 and
  engine/protocol `0.27.0`/`0.28.0`.

- Start M13 with real land-cell area versus continuous settlement built area,
  centered boundary-reach and minimum-cell diagnostics, and overlapping soft
  core/fringe/dispersed spatial membership. Add ABI operation 51, direct and C
  ABI invariants, ADR 0041, and advance engine/protocol to `0.23.0`/`0.24.0`.
  Keep the observational projection on demand and outside the annual hot path.
- Calculate the Lower Mesopotamia multicell scale explicitly: about 3.47 million
  people to touch a mean-cell edge under a centered circular idealization and
  4.98 million for built area equal to one mean land cell. These are diagnostics,
  not settlement thresholds or historical calibration.
- Add M13.1 network-defined functional fringe using bidirectional generalized
  cost and persistent cell prominence from population, material attraction,
  connectivity, labor specialization and trade flow. Expose unclaimed
  independent-center evidence in ABI 51 layout v2 without yet turning it into a
  settlement threshold; advance engine/protocol to `0.24.0`/`0.25.0`.
- Add M13.2 absorptive capacity from network food adequacy, physical room,
  connectivity, care labor and coordination. Define congestion as density
  conditioned by the remaining capacity gap, then feed both channels with a
  one-tick lag into opportunity attraction. Add same-seed consumer ablation,
  ABI 51 layout v3 and engine/protocol `0.25.0`/`0.26.0`.
- Replace the legacy two-year population threshold with M13.3 deterministic
  event-time settlement emergence. Combine persistent prominence, soft
  population mass, land, absorption, congestion and cached network competition;
  resolve simultaneous proposals after each accepted center and conserve all
  residents. Add consumer ablation, ABI 51 layout v4, forecast fingerprint v3,
  ADR 0044, and engine/protocol `0.26.0`/`0.27.0`.

- Add M12.3 schema-11 annual cellular hydrology with conserved soil,
  groundwater and surface stocks; explicit precipitation, river and flood
  boundary inputs; infiltration, recharge and baseflow transfers; and explicit
  evapotranspiration and runoff outputs in integer `10^3 m3` units.
- Replace direct climate-production forcing for schema-11 packs with a single
  FAO `Ky` water-response path, preventing double counting while preserving the
  geophysical baseline and zero-impact behavior of older packs.
- Add drought/precipitation and flood/surface-water coupling, exact per-cell
  balance residuals, same-seed consumer ablation, debug snapshot identity,
  ABI operation 49 and forecast fingerprint coverage.
- Advance engine/protocol to `0.21.0`/`0.22.0` and the regional engineering
  pack to `0.4.0`, schema `11.0.0`; all hydrological coefficients remain
  explicit Class-D priors rather than historical calibration.
- Add ADR 0039 and update the FAO/AQUASTAT formula and evidence records.
- Refine the M12.4 landscape contract so erosion recovery distinguishes
  passive no-agency regeneration, technique/input-gated active rehabilitation,
  prevention of future loss and actual soil-mass replacement; add FAO and
  meta-analytic evidence for local, gradual and context-dependent recovery.
- Add ADR 0040 and an M12.5 boundary for cities supported beyond immediate
  local food capacity by conserved network provisioning. Distinguish physical
  imports, spendable claims, capacity capital, barter, tax/tribute and credit;
  require multicommodity counterflows, supplier concentration and route-shock
  tests before trade-derived agglomeration enters M13.
- Implement the first ADR-0040 projection: local food after exports, delivered
  network availability, local/network coverage, imports attributed to current
  consumption, and locally/network/externally supported population. Add ABI 50,
  snapshot aggregation, exact M4 invariants, engine `0.22.0` and protocol
  `0.23.0`; no payment or spendable wealth is implied.

- Add ADR 0038 for evolving language/culture vectors, contextual proximity,
  conserved mixture and non-causal observer color projection.
- Add a spatial-observer roadmap inventorying the many ABI layers not yet
  rendered and planning a larger interactive, selectable, level-of-detail map.
- Add M12.2 deterministic drought, flood, storm, wildfire and geological-event
  families with intensity, duration, bounded spatial footprints, climate
  coupling, drought-to-fire and storm-to-flood cascades.
- Separate physical hazards from realized productive risk through explicit
  exposure, administrative coping capacity, persistent damage and recovery;
  zero-hazard packs retain a fast identity path.
- Add schema-10 extreme-event parameters, snapshot fields, C ABI operation 48,
  forecast fingerprint coverage and a 100-year same-seed consumer ablation.
- Add ADR 0037 and UNDRR/IPCC-backed mathematical and bibliographic records;
  all regional event coefficients remain Class-D engineering priors.

- Add an exact closed-future forecast runner backed by an independent C ABI
  runtime, with arbitrary horizons and an optional tick-by-tick equivalence
  oracle.
- Add the read-only forecast causal fingerprint buffer and protocol operation
  45 so forecast and reference runs compare every implemented causal subsystem.
- Add the formal exact-fast-forward feasibility boundary: full-engine
  composition requirements, current worst-case `Omega(N)` information
  argument, shared-prefix speedup equation, certified macro-step conditions,
  and a differential proof gate that forbids calling host batching “fast”.
- Add exact shared-prefix forecast series for arbitrary comma-separated
  horizons. The `100,101,253` gate reduces the transition count from 454 to 253,
  matches all independent causal fingerprints, and measures a 1.743x wall-time
  improvement on the synthetic pack.
- Add a dedicated Lower Mesopotamia century runner for ticks
  `100,200,...,1200`, reducing the validation-table workload from 7,800 to
  1,200 annual transitions while retaining annual causal semantics.
- Add protocol operation 46 with a read-only century observation vector for
  continuous urban hierarchy, material, demographic, climate, knowledge,
  relational and political checkpoint reporting; advance protocol to `0.19.0`.
- Require forecast observations to satisfy population partition, hierarchy,
  bounded-ratio and non-negative-flow invariants and to match the causal
  fingerprint; differential gates now compare all 30 observations.
- Add read-only C ABI spatial checkpoint operation 47 and advance protocol to
  `0.20.0`, providing per-cell demographic, food, migration, attraction and
  settlement state for external live maps without visual state entering the
  simulation.
- Add a Python/Matplotlib live observer that reconstructs per-cell population
  and settlement maps from ABI buffers, plots the provisional historical
  population comparison, saves optional PNG frames, and owns/terminates its
  forecast subprocess group.
- Compose the map from World-Pack river, land, rainfall, fertility, cultivable
  and bioproductivity fields and conserved group/cell provenance rows; document
  that forest, bathymetry and cultural-distance colors remain unavailable
  until represented explicitly.

- Add a consolidated implementation-gap register and M12–M16 dependency plan.
- Add schema-9 World Pack climate-process parameters, deterministic annual
  regional/local climate state, bounded physical-potential forcing, snapshot
  observability and a same-seed consumer ablation under ADR 0035.
- Add a schema-8, 1,080-cell Lower Mesopotamia engineering pack with sparse
  population placements, 592 mobility edges and a scenario-owned settlement
  threshold; it is explicitly not historical GIS data or a Sentinel.
- Scale the geographic and population buffers, index sparse mobility by source
  cell, skip causally isolated zero-state cells during annual dynamics, and
  expand settlement-pair relations beyond the former 64-row ceiling.
- Record ADR 0032 for a benchmark-gated progression from sparse SoA state to
  native vector kernels and only then deterministic cell-sharded threading.
- Record the full 4000–2800 BCE M10 engineering replay as a failed historical
  validation baseline: insufficient growth and urban hierarchy, no late
  contraction; mark its approximately 22-minute wall time as performance-invalid
  because residual test runtimes were later found competing for CPU.
- Add an exact-process-group Fluxa test runner, a `libv` float-vector contract
  probe, and clean 2/10-year regional measurements; cache settlement
  accessibility and sparse pair trade for a 19% same-checksum improvement.
- Add a continuous, geophysically bounded cell-attraction field and conserved
  opportunity migration over directed mobility edges, with saturating response,
  explicit travel-cost friction and deterministic stochastic rounding.
- Add phase-level cellular profiling, expand the runtime warm-function table to
  256 entries, remove quadratic cohort-allocation scans and reuse the selected
  opportunity advantage without rescanning outgoing edges; all regional short-run
  causal outputs remain identical.
- Promote the regional regression standard from 10 to 100 individually
  interruptible ticks and reduce its clean wall time from 22.84 to 19.46 seconds
  through exact task specialization and per-tick parameter preparation.
- Define a non-Sentinel Lower Mesopotamia 4000–2800 BCE regional validation
  contract: provisional growth and contraction checkpoints, urban concentration,
  redistribution and hierarchy observables, no scripted historical targets,
  and spatial/material prerequisites for a 10-arc-minute replay.
- Add public mathematical-foundations and status-labelled general-bibliography
  companions to the README, separating implemented equations and synthetic
  parameters from future model candidates and collecting data provenance.
- Preserve World Pack provenance groups through aggregate demography and
  migration with exact integer cell and global conservation.
- Compute persistent legitimacy per settlement/group composition and aggregate
  its causal political feedback by population.
- Expose group/cell population state through C ABI operation 42 and expand the
  legitimacy ABI to its explicit 22-field layout 2.
- Record the grievance-to-mobilization-to-fission boundary in ADR 0020: current
  resistance does not automatically create rebels, factions, or population.
- Record directed, domain-specific multigroup cooperation, rivalry, and
  observable neutrality as the relational prerequisite to coalition and
  mobilization state.
- Add an evidence-backed mathematical contract separating provenance,
  episode-relative political membership, multiplex signed relations,
  neutrality, mobilization hazards, and conserved faction fission.
- Define State authority as asymmetric but domain-specific and non-total,
  separating ruling office, agenda control, veto power, de-facto influence,
  implementation reach, compliance, and realized effect.
- Document the current `42.86%` managed-output ceiling and define a scientific
  landscape-transformation contract for water, soil, nutrients, salt, erosion,
  infrastructure construction, decay, maintenance, area, and crop-specific yield.
- Establish geophysical availability, conserved material stocks, renewal,
  accessibility, conversion, transport, loss, and waste as hard bounds that
  technology can exploit but never override.
- Add directed relation rows for every living ordered group pair, with physical
  exposure, contextual observations, food stress, and independent persistent
  material/social/political cooperation and resource/political rivalry stocks.
- Feed multigroup cooperation and rivalry into the one-tick physical relation
  bus with a same-seed consumer ablation proving effects on population,
  production, and mortality without changing the initial observed state.
- Expose multigroup relations through snapshot aggregates and C ABI operation
  43, with structural, boundedness, coexistence, replay, and ABI tests.
- Record ADR 0026 and the implemented M9.1 formulas, parameters, limits, and
  geophysical causal ordering.
- Add current-flow food-surplus observation and an exact allocation of
  surplus-supported nonagricultural worker-years across productive,
  preservation, exchange, knowledge, and administration capacity.
- Accumulate depreciating, diminishing-return capacity stocks without treating
  food as undeclared construction material or consuming population twice.
- Feed capacity into existing production, preservation, route, transport,
  knowledge, administration, and influence paths under their physical and
  prerequisite bounds, with a same-seed consumer ablation.
- Expose surplus/capital state through snapshot aggregates and C ABI operation
  44, with allocation-conservation, boundedness, replay, and causal tests.
- Record ADR 0027 for implemented capacity capital and ADR 0028 reserving
  population-conserved tracked persons, impact, recognition, memory, and
  Sentinel interpretation.
- Record ADR 0029 and its research basis for replacing fixed adult labor
  participation with population-specific life-course, task, care, sex, gender,
  health, skill, tool, and seasonal time-budget profiles.
- Specify World-Pack age knots with deterministic interpolation so no hardcoded
  active-age boundary or universal age-productivity curve enters the engine.
- Add schema-7 population labor profiles with independent participation, time,
  and capacity for six tasks, three demographic cohorts, and market context.
- Include child, elder, and care capacity in the causal labor ledger, plus a
  bounded one-year material-adequacy effect on effective capacity.
- Expose life-course profile counts and child/elder capacity in snapshots and
  expand C ABI labor operation 26 to layout v3.
- Add profile completeness, time-budget, arbitrary-ID, non-adult contribution,
  task heterogeneity, and removed-scalar validation under ADR 0030.
- Replace the hidden sub-replacement ASFR constant with a cohort-consistent
  renewal/Leslie replacement equation and an explicit calibratable net
  reproduction target under ADR 0031.
- Add a 600-year food-secure demographic regression and require the 5,650-year
  replay to reject artificial collapse without pinning an exact final population.

### Changed

- Advance the engine to `0.20.0`, protocol to `0.21.0`, regional World Pack to
  `0.3.0`/schema `10.0.0`, and identify the M12.2 formula/profile boundary.
- Make the checked Fluxa runner reject explicit `FAIL` output before accepting
  a pass token, and type legacy assertion conditions as `bool`, preventing
  false-positive assertion runs.
- Repair assertion-exposed test assumptions: load World Packs before reading
  catalogs, use bounded emergence windows instead of seed-pinned knowledge
  years, and update protocol/schema/profile identities.
- Replace scenario-pinned C ABI expectations for non-empty trade and exact
  legitimacy rows with structural, bounded and conservation invariants.
- Raise the warm-function reserve to 1,024 for the enlarged M12.2 surface; the
  per-function/method 256-node hard limit remains unchanged.

- Reused the two cell-level relational mortality multipliers across all three
  demographic cohorts, preserving the regional 10-year population and both
  causal checksums while reducing the controlled run to 4.45 seconds.

- Advance the engine to `0.19.0`, advance protocol to `0.20.0`, accept World Pack
  schema `9.0.0`, and identify the M12 annual-climate formulas.
- Raise the configured resolver scope reserve to 1024 for the enlarged imported
  runtime/dispatcher surface; the 256-node function/method limit is unchanged.
- Raise the AST pool reserve to 32,768 after the forecast fingerprint operation
  pushed the enlarged C ABI dispatcher beyond the previous pooled capacity.
- Split the central Babylonia-inspired fixture population into two synthetic
  provenance rows without changing its 6,400-person initial total.

### Planned

- Execute M11 in two poles: deterministic native/vector performance and a
  continuous settlement/agglomeration model covering abundance, multidomain
  stress, causal migration, parent-colony lineage and multilevel diplomacy;
  audit structural assumptions across both before historical calibration.
- Require every Fluxa test runner to own and terminate its exact process group,
  verify that no child remains after `PASS` or failure, and reject residual
  runtimes as a failed test.
- Add episode-relative stance and coalition alignment, then mobilization,
  organization, and conserved faction membership before rebellion, coercion,
  territorial claims, or polity persistence.
- Add group/institution surplus-control claims and discretionary allocation,
  followed by population-conserved tracked persons and separate impact,
  recognition, and historical-memory state.
- Refine the implemented three-cohort profiles into conserved age knots, then
  add sex/gender/role, season, health, pregnancy, disability, coercion,
  schooling, and skill ledgers with historical uncertainty.
- Add explicit consumption/access distributions before computing Gini or
  letting inequality affect nutrition, health, fertility, time, and task access.
- Add crop-specific mass, water, soil, labor, and land-allocation dynamics.
- Replace the control/debug JSON adapter when the production data plane is defined.

## 0.12.0 - 2026-08-09

### Added

- Persistent local-constituency legitimacy with separate performance,
  procedure, participation, symbolic alignment, burden, autonomy loss,
  political inequality, grievance, compliance, and resistance channels.
- Causal legitimacy feedback over raw coordination and imposition, preserving
  both observability and a same-seed consumer ablation.
- Local legitimacy C ABI buffer, snapshot aggregates, deterministic checksum,
  foundation/property tests, and ADR 0018.

### Changed

- Advanced the engine to `0.12.0`, protocol to `0.13.0`, and formula/profile
  identities to the M8.2 constituency-legitimacy contract.

## 0.11.0 - 2026-08-09

### Added

- Sublinear settlement-area scaling, bounded local interaction intensity,
  pairwise realized contact, and population-dependent social pace.
- Causal contact consumers in trust learning, knowledge adoption, cooperation,
  insecurity, and distributed influence without a direct mortality modifier.
- Settlement interaction C ABI buffer, relation layout v2 contact/pace fields,
  snapshot maxima, property coverage, and a same-seed multidomain ablation.
- ADR 0017 documenting the urban-scaling evidence, formulas, historical limits,
  and the explicit boundary before pathogen-based mortality.

### Changed

- Advanced the engine to `0.11.0`, protocol to `0.12.0`, simulation profile to
  M8.1 interaction-paced relations, and raised only the transient AST reserve
  required by the expanded dispatcher.

## 0.10.0 - 2026-08-09

### Added

- A single relational-family `K_rel` with bounded-logit and positive-power
  transforms for cooperation, insecurity, productivity weights, and mortality
  coefficients, including an exact-identity and monotonicity contract test.
- A documented 3x3 Babylonia-inspired synthetic World Pack with unequal
  alluvial productivity, waterways, knowledge, institutions, and pair context.
- A 600-year deterministic slice test and a 300-year same-seed social ablation
  proving that relations change population, production, and mortality history
  in the less-minimal world.
- Persistent distributed influence built from demographic, productive,
  technological, institutional, and relational evidence.
- Entropy-derived centralization with separate one-tick political coordination
  and imposition-pressure channels affecting productivity and mortality.
- Typed influence and political-input ABI buffers, snapshot observability, a
  causal-closure register, and same-seed political ablation coverage.

### Changed

- Advanced the engine to `0.10.0`, protocol to `0.11.0`, simulation profile to
  M8 causal distributed influence, and the project identity to M8.0.

## 0.9.0 - 2026-08-09

### Added

- One-tick-lag social causal bus publishing cooperation and insecurity from
  settlement relations into physical cell state.
- Cox-form mortality adjustment with independent cooperation and insecurity
  covariates, plus bounded worker-productivity effects from the same signals.
- A 5,650-year active-versus-neutral social counterfactual that rejects equal
  final population, equal production, equal mortality history, and extinction.
- Social causal input C ABI buffer, snapshot maxima, and ADR 0014.

### Changed

- Advanced the engine to `0.9.0`, protocol to `0.10.0`, simulation profile to
  M7 causal social relations, and the project identity to M7.2.
- Hoisted mortality parameters before numerical transforms and kept new
  methods below Fluxa's 256-node boundary.

## 0.8.0 - 2026-08-08

### Added

- M7 pre-political settlement-relation state with separate geographic,
  material, migratory, nutritional, market, knowledge, coordination, trust,
  tension, and agglutination signals.
- Canonical unordered relation pairs, two-edge accessibility, persistent trust
  memory, bounded state, causal checksum, snapshot observability, and a test
  proving that agglutination conditions do not automatically create a polity.
- ADR 0012 reserving explicit future channels for cultural/symbolic affinity,
  ritual ties, common threats, conflict memory, coercion, and extraction rather
  than treating absent domains as hidden constants.
- World Pack schema 6 relation-context rows for kinship, language, custom,
  symbolic affinity, ritual contact, common threat, conflict memory, and
  expected extraction, with arbitrary-ID equivalence and strict validation.
- Settlement-relation C ABI buffer v1 and ADR 0013 superseding the previously
  reserved social channels with explicit data-driven state.

### Changed

- Advanced the engine to `0.8.0`, protocol to `0.9.0`, World Pack to `8.0.0`,
  dataset schema to `6.0.0`, and formula/profile identities to M7 social context.

### Fixed

- Replaced the 150-year population-only capability check with a 5,650-year
  active-versus-disabled replay and direct assertions that cannot be masked by
  expression argument binding.
- Split the counterfactual runner below Fluxa's 256-node function boundary and
  inlined per-cell population access to avoid nested method-return corruption.
- Recorded that the current superabundant synthetic fixture can improve
  production, storage, transport, and knowledge retention while converging to
  the same long-horizon population; M7 must not treat surplus as a demographic
  multiplier.

## 0.7.0 - 2026-08-08

### Added

- Data-driven capability applications connecting contextual knowledge capacity
  to bounded physical mechanisms without named-technology triggers.
- A neutral 16-mechanism, one-tick-lag application bus; the first vertical slice
  affects managed harvest, stock protection, route capacity, transport
  protection, and knowledge retention.
- Paired same-seed ablation tests proving population, production, and normalized
  stock-retention consequences instead of merely reporting capability scores.
- C ABI buffers for application definitions and applied settlement state,
  snapshot counts, focused bus regression coverage, and ADR 0011.

### Changed

- Advanced the engine to `0.7.0`, protocol to `0.8.0`, World Pack to `7.0.0`,
  dataset schema to `5.0.0`, and formula/profile identities to M6 causal closure.
- Split parsing and physical transforms into small helpers to respect Fluxa's
  256-node function boundary, and hoisted namespaced results before calls.
- Raised only the configurable AST pool reserve to avoid fallback allocations;
  this is a performance reserve, not a semantic model limit.
- Clarified the earlier M6 diagnosis: `scope_cap` is configurable in TOML; the
  relevant implementation constraints are function size and safe call shape.

## 0.6.0 - 2026-08-08

### Added

- World Pack schema 4 capability-effect rows mapping locally adopted knowledge
  to generic practical affordances without named-technology triggers.
- Contextual capability calculation combining adoption, specialist sufficiency,
  and local institutional support through bounded complementary contributions.
- Sparse preallocated settlement capability state covering quantification,
  durable records, coordination, information accuracy, and administrative reach.
- Capability definition/state C ABI buffers, snapshot metrics, arbitrary-ID
  equivalence, partial-adoption tests, and multi-source capability tests.
- ADR 0010 defining the mathematical boundary for contextual capabilities and
  the next implementation of agglutination, leadership, legitimacy, and tension.

### Changed

- Advanced the engine to `0.6.0`, protocol to `0.7.0`, World Pack to `6.0.0`,
  dataset schema to `4.0.0`, and formula/profile identities to M6 capabilities.
- Session advance now prevalidates every initialized phase before causal work.
- Compacted World Pack and capability storage to remain inside the official
  Fluxa runtime's bounded resolver and persistent-state limits.

## 0.5.0 - 2026-08-08

### Added

- Dataset-agnostic knowledge and institution definition catalogs in World Pack
  schema 3, separate from acquired world state.
- Sparse settlement knowledge state distinguishing independent discovery,
  diffusion, adoption, institutionalization, and loss.
- Hard knowledge prerequisites, deterministic hazard draws, Bass-style local
  adoption, trade-contact diffusion, specialist protection, and bounded loss.
- Conserved knowledge-specialist and administrative labor allocations.
- Persistent local administrative institutions with required knowledge,
  administrator thresholds, emergence persistence, and observable capacity.
- Knowledge/institution definition and state C ABI buffers, snapshot metrics,
  renamed-ID equivalence, 1,500-year loss tests, and 5,650-year replay.

### Changed

- Advanced the engine to `0.5.0`, protocol to `0.6.0`, World Pack to `5.0.0`,
  dataset schema to `3.0.0`, and formula/profile identities to M5.
- Labor buffer v2 now exposes knowledge and administrative specialists.
- Raised transient resolver and AST reserves for the expanded M5 program.

## 0.4.0 - 2026-08-08

### Added

- Persistent, multi-criterion settlement emergence with explicit population,
  continuous area, stable pool identifiers, and generational handles.
- Conserved labor availability and allocation across agriculture, markets, and
  other activity, with agricultural output constrained by workers.
- Settlement-anchored food markets with bounded tâtonnement prices and explicit
  import dependency.
- Conserved food trade over sparse physical edges, including deterministic
  two-edge transit, route capacity, and exponential transport loss.
- Settlement, active trade-route, labor, and food-trade C ABI buffers plus M4
  conservation and persistence tests.

### Changed

- Advanced the engine to `0.4.0`, protocol to `0.5.0`, World Pack to `4.0.0`,
  and formula/profile/parameter identities to their M4 versions.
- Raised the resolver scope reserve to 384 and AST string reserve to 128 KiB
  for the expanded dispatcher; both allocations are compile-time/transient.
- Full snapshots now report emergent settlement and active trade-route counts.

## 0.3.0 - 2026-08-08

### Added

- Annual M3 food balance with prepared production potential, exponential
  spoilage, cohort energy demand, consumption, stocks, and food adequacy.
- Three age cohorts per cell with hazard-based mortality, ASFR births, ageing,
  and deterministic stochastic rounding.
- Conserved food-pressure migration over the existing sparse mobility graph.
- Versioned baseline/effective parameter boundary with identity KCAL profiles,
  positive multiplicative transforms, and bounded-logit transforms.
- Food, demographic-state, demographic-flow, and changed-cell C ABI buffers.
- Formula, conservation, migration, ten-year, 5,650-year, and cross-process
  deterministic tests.

### Changed

- Advanced the engine to `0.3.0`, protocol to `0.4.0`, World Pack to `3.0.0`,
  and formula/profile/parameter identities to their M3 versions.
- Enabled `std.math`; authoritative food energy is represented in thousands of
  kcal before crossing the i32 wire.
- Expanded the synthetic fixture with a food-pressured highland population.

## 0.2.0 - 2026-08-08

### Added

- CellSchema v2 fields for prepared terrain, water, climate, soil, land-use
  potential, and baseline bioproductivity with explicit fixed-point units.
- Sparse directed mobility-edge buffer with distance, travel time, generalized
  cost, and transport flags.
- C ABI mobility operation and expanded geographic cell buffer.
- M2 invariants for fractions, coordinates, terrain, climate, capacity, edge
  references, self-edges, duplicate edges, and non-negative costs.
- M2 replay, long-run, memory, and protocol-throughput baseline.

### Changed

- Advanced the engine to `0.2.0`, protocol to `0.3.0`, World Pack to `2.0.0`,
  and dataset schema to `2.0.0`.
- Increased the configured Fluxa AST arena to 8,192 nodes to keep the larger
  dispatcher inside pooled parsing allocations.

## 0.1.0 - 2026-08-08

### Added

- M1 synthetic World Pack with a logical 3 by 2 grid, two resources, one
  aggregated population, and no initial settlements or polities.
- Fluxa World Pack loader with manifest/schema checks, structural budgets,
  BLAKE2b-256 content verification, identifier and foreign-key validation, and
  fixed-capacity Structure-of-Arrays buffers.
- Specialized C ABI operations for the world descriptor, cells, resource
  definitions, resource occurrences, population groups, and world deltas.
- Fixtures proving incompatible-schema rejection, hash rejection, and causal
  equivalence after arbitrary identifier changes.
- Persistent-runtime C ABI benchmark for M1 full and delta buffers.

### Changed

- Advanced the engine identity to `0.1.0` and protocol to `0.2.0`.
- Snapshots now identify the loaded World Pack, schema, content hash, grid,
  units profile, and typed-buffer counts.

## 0.0.1 - 2026-08-08

### Added

- Initial Fluxa Kismet repository and headless Fluxa runtime configuration.
- Versioned session lifecycle with create, start, pause, close, and advance operations.
- Ordered command and event queues with deterministic processing rules.
- Full snapshots, revision-based deltas, status reporting, and version metadata.
- Hierarchical deterministic random draws derived from stable simulation coordinates.
- Fluxa tests for lifecycle, queue ordering, snapshots, deltas, determinism, and
  cross-process replay.
- Persistent C ABI entrypoint exposing the M0A protocol through Fluxa wire frames.
- C integration test covering protocol negotiation, lifecycle, queues, state reads,
  invalid requests, recovery, and deterministic replay.
- Official `libfluxa_cabi.so` and `fluxa_cabi.h` artifacts pinned inside the project.

### Changed

- Updated the embedded Fluxa runtime to the version that provides `std.cabi`.
- Made C ABI tests resolve artifacts exclusively from this repository.

### Removed

- External and sibling-directory fallback for C ABI artifacts.
- Preflight from the validation workflow while it remains unavailable.

### Security

- Established the official Fluxa repository as the sole external source of truth:
  <https://github.com/RodBarenco/fluxa-lang>.
