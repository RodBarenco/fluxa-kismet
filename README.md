# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic, dataset-agnostic historical simulation
engine written in Fluxa-lang. The current implementation has entered M13: the versioned
protocol plus a validated synthetic World Pack, prepared geography, annual food
and cohort demography, conserved labor, explicit settlements, market prices,
sparse-route trade, specialist labor, knowledge discovery/diffusion/loss,
local administrative institutions, contextual knowledge capabilities with
causal effects on production, storage, trade, transport, and knowledge loss,
multidomain settlement relations, social/symbolic context, trust and tension,
causal cooperation and insecurity effects on productivity and mortality,
distributed settlement influence, entropy-derived centralization, and separate
political coordination and imposition-pressure effects; interaction-scaled
settlement area, contact intensity, and social pace; heterogeneous local
legitimacy, participation, autonomy loss, political inequality, grievance,
compliance, and resistance; conserved provenance groups through demography and
migration; group-specific settlement legitimacy; snapshots, deltas, and typed
buffers; and directed multigroup exposure with independent persistent
cooperation and rivalry that causally affect later physical history.
Annual climate forcing is now deterministic, persistent, spatially coherent,
and owned by the World Pack. It changes production through a bounded relative
factor while preserving each cell's baseline geophysical constraints. This is
an aggregate first resolution. Five generic extreme-event families now have
separate intensity, duration, footprint and realized productive damage based on
exposure, vulnerability, administrative coping capacity and recovery, including
drought-to-fire and storm-to-flood cascades. A schema-11 annual cellular water
ledger now conserves soil, groundwater and surface stocks against precipitation,
river/flood inputs, evapotranspiration and runoff, and closes FAO water stress
into production. Intercell routing, seasonal crops, irrigation, soil chemistry,
resources, health, infrastructure damage and constructed landscapes remain work.
The engine also distinguishes immediate local food support from support delivered
through the settlement network. ABI operation 50 reports local/network coverage
and externally supported population without treating capacity capital as money;
multicommodity payment, tribute and credit remain planned under ADR 0040.
M13 now begins with a separate spatial projection. ABI operation 51 reports
settlement built area relative to real land-cell area and continuous
core–fringe–dispersed shares. A settlement keeps one identity across cells;
functional overlap does not imply fusion, colony, political rule or cultural
identity.
Its second slice replaces raster distance with bidirectional generalized-cost
accessibility and accumulates persistent center prominence from demographic,
material, network, labor and trade evidence. M13.3 now consumes that unclaimed
prominence through a continuous event-time process.
M13.2 closes absorptive capacity and capacity-conditioned congestion into
next-tick opportunity attraction. Density alone is neither a reward nor a
penalty; food, land, routes, care and coordination determine whether a center
can incorporate additional people.
M13.4 corrects the remaining population proxy in event-time emergence.
Persistent prominence now combines with observed recurring use, annual
intercell turnover, storage and localized work before land, absorption,
congestion and existing-center claims determine formation probability. These
continuous variables do not classify a population as sedentary and do not
stand in for political organization; mobile/nonurban organization remains an
independent M15 entity and membership layer. Formation conserves people, and
within-year competition prevents neighboring proposals from ignoring a center
created in the same tick.
It also observes current-flow food surplus, conserves its supported
nonagricultural worker-year allocation, and accumulates depreciating productive,
preservation, exchange, knowledge, and administrative capacity without
inventing physical materials.
Labor is now derived from World-Pack population profiles by demographic cohort,
task, and market context, with separate participation, time, and productive
capacity. Children, adults, and elders can contribute; care is explicit; and
prior-year material adequacy constrains capacity without a universal active-age
cutoff.
The synthetic demographic baseline now derives fertility from its own cohort
survival and transition schedule, preventing a hidden sub-replacement constant
from collapsing an otherwise food-secure world.

Project history is recorded in [CHANGELOG.md](CHANGELOG.md). Architectural
decisions and their consequences are indexed in [adr/README.md](adr/README.md).
The implemented equations, baseline parameters, World Pack data, evidence
classes, and complete research bibliography are collected in
[MATHEMATICAL_FOUNDATIONS.md](MATHEMATICAL_FOUNDATIONS.md). The broader,
status-labelled research record is maintained in
[BIBLIOGRAPHY.md](BIBLIOGRAPHY.md).
The consolidated implementation gaps are tracked in
[IMPLEMENTATION_GAP_REGISTER.md](IMPLEMENTATION_GAP_REGISTER.md), and the
causally ordered M12+ sessions in
[IMPLEMENTATION_SESSIONS_M12_PLUS.md](IMPLEMENTATION_SESSIONS_M12_PLUS.md).
The read-only map expansion and currently unused ABI layers are inventoried in
[VISUALIZATION_ROADMAP.md](VISUALIZATION_ROADMAP.md).

Run the headless protocol demonstration:

```sh
./fluxa run main.flx -proj .
```

Run the current validation suite:

```sh
tests/run_all.sh
```

Measure the persistent C ABI world, demographic, market, knowledge,
institution, and capability buffers:

```sh
tests/run_bench.sh
```

Recorded measurements are kept in [benchmarks/](benchmarks/), including the
[M12.1 regional baseline](benchmarks/M12_1_BASELINE.md).
The first extreme-event baseline is recorded in
[M12.2](benchmarks/M12_2_BASELINE.md).
The first conservative water-balance baseline is recorded in
[M12.3](benchmarks/M12_3_BASELINE.md).
The first local-versus-network food-support projection is recorded in
[M12.5](benchmarks/M12_5_NETWORK_PROVISIONING_BASELINE.md).
Network-defined fringe, persistent prominence and their measured cost are
recorded in [M13.1](benchmarks/M13_1_NETWORK_PROMINENCE_BASELINE.md).
The first causal absorption/congestion result is recorded in
[M13.2](benchmarks/M13_2_URBAN_CAPACITY_BASELINE.md).
The first continuous settlement-emergence result is recorded in
[M13.3](benchmarks/M13_3_SETTLEMENT_EMERGENCE_BASELINE.md).
The recurring-place-use correction is recorded in
[M13.4](benchmarks/M13_4_PLACE_USE_BASELINE.md).

Run the exact closed-future forecast oracle from a World Pack without mutating
another session:

```sh
tools/run_forecast.sh packs/lower-mesopotamia-engineering 4000 100
```

Add `--tickwise` to produce the slow reference path. The automated equivalence
gate compares the grouped and tickwise paths at 100, 101, and 253 ticks:

```sh
tests/run_forecast_equivalence.sh
```

Several horizons from the same scenario can share one exact causal prefix:

```sh
tools/run_forecast.sh packs/lower-mesopotamia-engineering 4000 100,200,300,400
```

Run the complete preliminary Mesopotamian century trajectory (`4000–2800 BCE`):

```sh
tools/run_mesopotamia_centuries.sh
```

This issues twelve sequential `compute(100)`-equivalent forecast advances in
one disposable runtime. It evaluates 1,200 causal annual transitions once,
instead of the 7,800 transitions required by twelve independent runs from the
origin. A custom horizon list may be passed as the first argument.
Each checkpoint emits an `OBS` CSV row covering population, concentration,
continuous urban hierarchy, food, demography, trade, knowledge, climate,
relations, legitimacy and capital. Redirect the output to retain an auditable
trajectory file:

```sh
tools/run_mesopotamia_centuries.sh > mesopotamia-centuries.csv
```

Render ABI spatial checkpoints while the forecast advances:

```sh
python3 tools/plot_mesopotamia_live.py
```

For a headless PNG sequence:

```sh
python3 tools/plot_mesopotamia_live.py --headless --save-dir /tmp/fk-mesopotamia
```

The Python process is a read-only observer. Population heat, settlement markers
and the simulated-versus-provisional population curve are reconstructed from
C ABI operations 46 and 47 after each checkpoint.
Extreme-event state is independently observable through operation 48; it is not
yet overlaid by the Python map.
Terrain colors come from the World Pack's land fraction, river, rainfall,
fertility, cultivable share and bioproductivity fields. Population colors use
conserved provenance-group rows from operation 42. They must not yet be read as
cultural distance: culture is not an implemented state. Forest cover and water
depth likewise require future World-Pack fields rather than inferred labels.

This oracle starts from the World Pack and assumes no later external inputs. It
does not yet skip causal tick dependencies and is therefore not a temporal
acceleration. Results and limitations are recorded in
[M12 forecast baseline](benchmarks/M12_FORECAST_BASELINE.md); the mathematical
proof boundary and accepted acceleration paths are defined in
[exact fast-forward feasibility](MATHEMATICAL_FAST_FORWARD_FEASIBILITY.md).

The C ABI test uses the canonical Fluxa host artifacts pinned inside this
project: `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h`. The runner never searches
parent or sibling directories, so the test cannot silently link against another
local Fluxa build.

The engine has no graphics dependency. JSON is currently a control/debug
adapter; it is not the future high-throughput data plane.
