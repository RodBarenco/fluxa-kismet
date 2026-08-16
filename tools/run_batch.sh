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

IFS=',' read -r -a seed_array <<< "$seeds"
header_printed=0
for seed in "${seed_array[@]}"; do
    seed="$(printf '%s' "$seed" | tr -d '[:space:]')"
    [[ -z "$seed" ]] && continue
    command=("$project_dir/tools/run_forecast.sh" "$world" "$seed" "$horizons")
    if [[ -n "$extra" ]]; then command+=("$extra"); fi
    output="$("${command[@]}" 2>&1)"
    if [[ $header_printed -eq 0 ]]; then
        printf '%s\n' "$output" | grep '^OBS_HEADER' | head -n1 \
            | sed 's/^OBS_HEADER,/OBS_HEADER,seed,/' | tr -d '\r'
        printf '%s\n' "$output" | grep '^ACTIVITY_HEADER' | head -n1 | tr -d '\r'
        header_printed=1
    fi
    printf '%s\n' "$output" | sed "s/^OBS,/OBS,$seed,/" \
        | grep -E '^(OBS|ACTIVITY),' || true
done
