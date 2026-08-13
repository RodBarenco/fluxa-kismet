#!/usr/bin/env bash
set -euo pipefail
# run_batch.sh — checkpoint-first batch runner (ADR 0046)
# Usage: tools/run_batch.sh [WORLD_PACK] [SEED_LIST] [HORIZONS] [--spatial]
# Defaults: WORLD_PACK=packs/lower-mesopotamia-engineering
#           SEED_LIST=4000
#           HORIZONS=100,200,300,400,500,600,700,800,900,1000,1100,1200
# Seeds may be comma-separated or single. Horizons follow same contract as run_forecast.sh.
# Output: CSV on stdout with header + one OBS row per (seed, horizon) + activity columns.
# Each trajectory is a single shared-prefix forecast (no repeated prefix).
project_dir="$(cd "$(dirname "$0")/.." && pwd)"
world="${1:-packs/lower-mesopotamia-engineering}"
seeds="${2:-4000}"
horizons="${3:-100,200,300,400,500,600,700,800,900,1000,1100,1200}"
extra="${4:-}"

# Normalize seeds: comma -> space
IFS=',' read -r -a seed_array <<< "$seeds"
# Build header once (from first forecast OBS header + activity header)
header_printed=0
for seed in "${seed_array[@]}"; do
    seed="$(printf '%s' "$seed" | tr -d '[:space:]')"
    [[ -z "$seed" ]] && continue
    output="$($project_dir/tools/run_forecast.sh "$world" "$seed" "$horizons" $extra 2>&1)"
    # Extract OBS header and rows
    if [[ $header_printed -eq 0 ]]; then
        echo "$output" | grep '^OBS_HEADER' | head -n1 | sed 's/OBS_HEADER/OBS/' | tr -d '\r'
        # Append activity columns to header for documentation
        printf 'ACTIVITY_HEADER,tick,total_cells,active_cells,frontier_cells,dormant_cells,active_edges,frontier_edges\n'
        header_printed=1
    fi
    echo "$output" | grep '^OBS,' || true
    # Emit activity at final tick via small C helper if available; fallback to FLX direct call
    # Use a temporary Fluxa script to query SpatialActivity at last horizon
    last_horizon="$(printf '%s' "$horizons" | tr ',' '\n' | sort -n | tail -n1)"
    # Query via FLX (portable, no extra C build)
    cat > /tmp/fk_batch_activity_$$.flx <<FLX
import std math
import std json
import std json2
import std strings
import std crypto
import std fs
import static fk_world
import static fk_versions
import static fk_rng
import static fk_parameters
import static fk_math
import static fk_relation_bus
import static fk_capability_bus
import static fk_simulation
import static fk_knowledge
import static fk_capabilities
import static fk_relations
import static fk_commands
import static fk_events
import static fk_session
import static fk_snapshot
import static fk_delta
import static fk_status
import static fk_protocol
int loaded = fk_protocol.Protocol.load_world("$world")
int sid = fk_protocol.Protocol.create_session($seed)
fk_session.Session.start()
int advanced = fk_session.Session.advance($last_horizon)
int refreshed = fk_simulation.SpatialActivity.refresh(fk_session.Session.now())
print(fk_session.Session.now(), ",", fk_simulation.SpatialActivity.total(), ",", fk_simulation.SpatialActivity.active(), ",", fk_simulation.SpatialActivity.frontier(), ",", fk_simulation.SpatialActivity.dormant(), ",", fk_simulation.SpatialActivity.active_edge_count(), ",", fk_simulation.SpatialActivity.frontier_edge_count())
FLX
    activity="$("$project_dir/fluxa" run "/tmp/fk_batch_activity_$$.flx" -proj "$project_dir" 2>&1 | tail -n1)"
    rm -f "/tmp/fk_batch_activity_$$.flx"
    printf 'ACTIVITY,%s\n' "$activity"
done
