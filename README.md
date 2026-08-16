# Fluxa Kismet

Fluxa Kismet (FK) is a deterministic simulation engine for exploring how
geography, energy, population, production, knowledge, institutions and
intergroup relations can generate long historical trajectories. It is intended
for research-oriented modelling, games and creative world design: a host sends
inputs through the C ABI, advances the world by any number of ticks and reads
versioned state buffers, snapshots and deltas.

FK does not contain a scripted theory of “civilization”. Political authority,
settlements, cooperation, rivalry and technological effects must emerge from
continuous interacting conditions. Population and physical quantities are
conserved; technology can transform access and efficiency but cannot erase
geophysical limits; World Packs own scenario data instead of the runtime
hard-coding a particular region or culture.

## Current state

The current engine is `0.39.0`, with protocol `0.40.0`. It already models:

- prepared geography, climate variability and spatial extreme events;
- conserved food, water, salinity, groundwater and topsoil ledgers;
- cohort demography, migration and population-specific labor profiles;
- settlements, markets, trade, knowledge, institutions and capabilities;
- social relations, multigroup cooperation/rivalry, legitimacy, influence and
  non-absolute political centralization;
- surplus-supported capacity capital, active-cell execution and exact
  checkpoint/forecast validation;
- generic commodity inventories, production recipes, plural control and
  producer organizations with conserved output allocation.

The project uses milestone labels to organize causal layers. M12 builds the
physical and economic substrate: climate and disasters, cellular hydrology,
constructed water control, salinity, landscape recovery and multicommodity
production. M13 builds continuous spatial agglomeration: settlement area,
core/fringe/dispersed membership, accessibility, absorptive capacity,
congestion, prominence and non-threshold settlement formation. A milestone is
an implementation boundary, not a claim that the corresponding historical
system is complete.

Several important systems remain intentionally open, including commodity
routes and storage, double-sided barter/payment/tribute/credit settlement,
warfare, forced migration and population capture, mobile political entities,
health and epidemiology, linguistic/cultural evolution and historical
calibration. The implemented equations and missing boundaries are recorded
explicitly so absent mechanisms cannot be mistaken for negative findings.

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

## Runtime and build

FK is written in [Fluxa-lang](https://github.com/RodBarenco/fluxa-lang), but the
Fluxa runtime executable is not distributed in this repository. Obtain the
canonical runtime source from the official repository and build it locally:

```sh
git clone https://github.com/RodBarenco/fluxa-lang.git
cd fluxa-lang
make build
```

Copy the resulting executable to the FK project root (replace the destination
path with your clone):

```sh
install -m 0755 fluxa /path/to/fluxa-kismet/fluxa
```

The local `fluxa` file is intentionally ignored by Git. FK's enabled standard
libraries and runtime capacities are declared in `fluxa.toml`. When updating
the runtime or C ABI host artifacts, use the same official Fluxa source revision
and rerun the complete validation suite before committing generated baselines.

## Running FK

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

Checkpoint batches also emit ABI 52 activity rows from the same persistent
forecast runtime. Layout 2 distinguishes World Pack cells, the prepared static
simulation substrate, population-observer ACTIVE/FRONTIER/DORMANT cells and the
exact population-group execution set. The full-grid group updater remains
available only as an engineering equivalence oracle.

Optional engineering phase timings can be collected without changing causal
state:

```sh
tools/profile_active_cells.sh packs/percolation-minimal 918273 100
```

ABI 54 remains disabled by default. Exact zero-population identities now avoid
labor, demography and migration work where their outputs are already zero.
Connected empty cells are still simulated when physical potential, attraction
or persistent place memory can change; ACTIVE is not a universal dormancy rule.
The measured CPU/compute boundary and rejected global shortcut are recorded in
[ADR 0049](adr/0049-exact-zero-domain-pruning-and-compute-boundary.md) and the
[M14.3 baseline](benchmarks/M14_3_ZERO_DOMAIN_PROFILE_BASELINE.md).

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

Offline calibration may use a separately labelled approximate checkpoint model
to screen experiments without executing every skipped annual transition:

```sh
tools/checkpoint_surrogate.py evaluate exact-batch.csv --strides 10,20,50,100
tools/checkpoint_surrogate.py fit exact-batch.csv --stride 100 --output model.json
tools/checkpoint_surrogate.py predict --model model.json --state initial.json --macro-steps 12
tools/checkpoint_surrogate.py select exact-batch.csv \
  --strides 100,500,1000 --ridges 0.1,1,10 \
  --rollout-start 1000 --rollout-end 5000 \
  --max-rollout-nrmse 0.22 --max-distribution-w1 0.09 \
  --max-population-smape 0.035 --max-all-fields-smape 0.06 \
  --output checkpoint-policy.json --model-output checkpoint-model.json
```

The model emits observations, not importable causal state. Its error is measured
by stride and holdout seeds, and every final calibration candidate must return
to the exact FK oracle. See [ADR 0050](adr/0050-approximate-temporal-checkpoint-surrogate.md)
and the first [temporal-stride curve](benchmarks/M14_4_TEMPORAL_STRIDE_CURVE.png).
Cross-pack sensitivity is plotted in
[map/population sensitivity](benchmarks/M14_4_MAP_POPULATION_SENSITIVITY.png).
The selected `calibration.checkpoint_stride_years` is frozen in the K experiment
manifest together with its error envelopes and policy hash; it is never a
causal K parameter.

The C ABI test uses the canonical Fluxa host artifacts pinned inside this
project: `libfluxa_cabi.so` and `src/cabi/fluxa_cabi.h`. The runner never searches
parent or sibling directories, so the test cannot silently link against another
local Fluxa build.

The engine has no graphics dependency. JSON is currently a control/debug
adapter; it is not the future high-throughput data plane.
