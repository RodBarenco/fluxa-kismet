#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
horizons="${1:-100,200,300,400,500,600,700,800,900,1000,1100,1200}"

# One persistent forecast branch advances only the delta between checkpoints.
# The 900-second outer deadline still guarantees process termination on error.
output="$(FK_FORECAST_TIMEOUT_SECONDS=900 \
    "$project_dir/tools/run_forecast.sh" \
    packs/lower-mesopotamia-engineering \
    4000 \
    "$horizons")"

printf '%s\n' "$output" | rg '^(OBS_HEADER|OBS,)'
