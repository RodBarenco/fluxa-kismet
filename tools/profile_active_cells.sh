#!/usr/bin/env bash
set -euo pipefail
# Safe checkpoint profiler. Uses the C ABI runner, which closes its persistent
# runtime on success, failure and timeout. The PROFILE row contains cumulative
# phase clocks; the derived normalized metric still covers the whole engine.
world="${1:-packs/lower-mesopotamia-engineering}"
seed="${2:-4000}"
ticks="${3:-100}"
mode="${4:-}"
project_dir="$(cd "$(dirname "$0")/.." && pwd)"

command=("$project_dir/tools/run_forecast.sh" "$world" "$seed" "$ticks")
if [[ -n "$mode" && "$mode" != "--full-grid" ]]; then
    printf 'mode must be empty or --full-grid\n' >&2
    exit 2
fi
if [[ -n "$mode" ]]; then command+=("$mode"); fi
command+=("--profile")
output="$("${command[@]}")"
forecast="$(printf '%s\n' "$output" | rg '^FORECAST ' | tail -n1)"
activity="$(printf '%s\n' "$output" | rg '^ACTIVITY,' | tail -n1)"
profile="$(printf '%s\n' "$output" | rg '^PROFILE,' | tail -n1)"
printf '%s\n%s\n%s\n' "$forecast" "$activity" "$profile"

interval_ms="$(printf '%s\n' "$forecast" | sed -n 's/.* interval_ms=\([0-9.]*\).*/\1/p')"
group_cells="$(printf '%s\n' "$activity" | cut -d, -f11)"
if [[ -n "$interval_ms" && "$group_cells" -gt 0 && "$ticks" -gt 0 ]]; then
    python3 -c '
import sys
ms = float(sys.argv[1])
cells = int(sys.argv[2])
ticks = int(sys.argv[3])
print("WHOLE_ENGINE_NS_PER_GROUP_EXECUTION_CELL_TICK", int(ms * 1_000_000 / cells / ticks))
print("NOTE metric includes every engine phase; it is not ns/active-cell/phase")
' "$interval_ms" "$group_cells" "$ticks"
fi
