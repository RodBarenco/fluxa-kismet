#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
binary="$(mktemp /tmp/fk-forecast.XXXXXX)"
forecast_timeout_seconds="${FK_FORECAST_TIMEOUT_SECONDS:-180}"
trap 'rm -f "$binary"' EXIT INT TERM

if [[ ! "$forecast_timeout_seconds" =~ ^[1-9][0-9]*$ ]]; then
    printf 'invalid FK_FORECAST_TIMEOUT_SECONDS: %s\n' "$forecast_timeout_seconds" >&2
    exit 2
fi

cc -std=c11 -O2 -Wall -Wextra -Werror \
    -I"$project_dir/src/cabi" \
    "$project_dir/tools/fk_forecast.c" \
    -L"$project_dir" -lfluxa_cabi \
    -Wl,-rpath,"$project_dir" \
    -o "$binary"

cd "$project_dir"
if [[ "$#" -eq 0 ]]; then
    set -- packs/lower-mesopotamia-engineering 4000 100
fi
timeout "$forecast_timeout_seconds" "$binary" "$@"
