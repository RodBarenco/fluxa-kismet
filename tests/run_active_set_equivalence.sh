#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"

compare_world() {
    local world="$1"
    local seed="$2"
    local horizons="$3"
    local active reference
    active="$("$project_dir/tools/run_forecast.sh" "$world" "$seed" "$horizons")"
    reference="$("$project_dir/tools/run_forecast.sh" \
        "$world" "$seed" "$horizons" --full-grid)"

    test "$(printf '%s\n' "$active" | rg '^(STATE |OBS,)')" \
        = "$(printf '%s\n' "$reference" | rg '^(STATE |OBS,)')"
    test "$(printf '%s\n' "$active" | rg '^ACTIVITY,' | cut -d, -f1-10)" \
        = "$(printf '%s\n' "$reference" | rg '^ACTIVITY,' | cut -d, -f1-10)"

    printf '%s\n' "$active" | rg '^ACTIVITY,' | awk -F, '
        $11 > $5 { exit 1 }
        END { if (NR == 0) exit 1 }
    '
    printf '%s\n' "$reference" | rg '^ACTIVITY,' | awk -F, '
        $11 != $5 { exit 1 }
        END { if (NR == 0) exit 1 }
    '
    printf 'VERIFY active-set world=%s horizons=%s exact=yes\n' "$world" "$horizons"
}

compare_world packs/percolation-minimal 918273 100,101,253
compare_world packs/lower-mesopotamia-engineering 4000 10
printf 'PASS active_set_equivalence\n'
