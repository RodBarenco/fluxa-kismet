#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
plain="$("$project_dir/tools/run_forecast.sh" packs/percolation-minimal 918273 100,101,253)"
profiled="$("$project_dir/tools/run_forecast.sh" packs/percolation-minimal 918273 100,101,253 --profile)"

test "$(printf '%s\n' "$plain" | rg '^(STATE |OBS,|ACTIVITY,)')" = "$(printf '%s\n' "$profiled" | rg '^(STATE |OBS,|ACTIVITY,)')"
test "$(printf '%s\n' "$profiled" | rg -c '^PROFILE,')" -eq 3
printf 'PASS profile_equivalence\n'
