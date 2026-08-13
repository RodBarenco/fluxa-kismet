#!/usr/bin/env bash
set -euo pipefail
# profile_active_cells.sh — Fase 4 checkpoint-first profiling
# Mede ns / active-cell / phase para gate de viabilidade 150k
# Uso: tools/profile_active_cells.sh [WORLD] [SEED] [TICKS]
world="${1:-packs/lower-mesopotamia-engineering}"
seed="${2:-4000}"
ticks="${3:-100}"
project_dir="$(cd "$(dirname "$0")/.." && pwd)"

tmp_flx="/tmp/fk_profile_$$.flx"
cat > "$tmp_flx" <<FLX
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
int t0 = fk_session.Session.now()
int adv = fk_session.Session.advance($ticks)
int t1 = fk_session.Session.now()
int refreshed = fk_simulation.SpatialActivity.refresh(t1)
print("PROFILE", ",", t1 - t0, ",", fk_simulation.SpatialActivity.active(), ",", fk_simulation.SpatialActivity.frontier(), ",", fk_simulation.SpatialActivity.total(), ",", fk_simulation.SpatialActivity.active_edge_count())
FLX
start_us=$(date +%s%6N)
"$project_dir/fluxa" run "$tmp_flx" -proj "$project_dir" > /tmp/fk_profile_out_$$.txt 2>&1
end_us=$(date +%s%6N)
elapsed_us=$((end_us - start_us))
cat /tmp/fk_profile_out_$$.txt | grep "^PROFILE"
# Calcular ns / active-cell
active=$(grep "^PROFILE" /tmp/fk_profile_out_$$.txt | cut -d',' -f3 | tr -d ' ')
total_ticks=$(grep "^PROFILE" /tmp/fk_profile_out_$$.txt | cut -d',' -f2 | tr -d ' ')
if [ -n "$active" ] && [ "$active" -gt 0 ] 2>/dev/null; then
  ns_per_cell=$(python3 -c "print(int($elapsed_us*1000/$active/$total_ticks))")
  echo "ELAPSED_US $elapsed_us TICKS $total_ticks ACTIVE $active NS_PER_ACTIVE_CELL_PER_TICK $ns_per_cell"
  # Extrapolação 150k
  extrap_us=$(python3 -c "print(int($ns_per_cell*150000*$total_ticks/1000))")
  echo "EXTRAP_150K_ACTIVE_CELLS_US $extrap_us ($(python3 -c "print(round($extrap_us/1000000,1))")s for $total_ticks ticks)"
else
  echo "ELAPSED_US $elapsed_us"
fi
rm -f "$tmp_flx" /tmp/fk_profile_out_$$.txt
