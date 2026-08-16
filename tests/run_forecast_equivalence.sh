#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
independent_states=""
independent_observations=""
independent_activity=""
for ticks in 100 101 253; do
    forecast="$("$project_dir/tools/run_forecast.sh" packs/synthetic-minimal 918273 "$ticks")"
    reference="$("$project_dir/tools/run_forecast.sh" packs/synthetic-minimal 918273 "$ticks" --tickwise)"
    forecast_state="$(printf '%s\n' "$forecast" | rg '^STATE ')"
    reference_state="$(printf '%s\n' "$reference" | rg '^STATE ')"
    forecast_observation="$(printf '%s\n' "$forecast" | rg '^OBS,')"
    reference_observation="$(printf '%s\n' "$reference" | rg '^OBS,')"
    forecast_activity="$(printf '%s\n' "$forecast" | rg '^ACTIVITY,')"
    reference_activity="$(printf '%s\n' "$reference" | rg '^ACTIVITY,')"
    test "$forecast_state" = "$reference_state"
    test "$forecast_observation" = "$reference_observation"
    test "$forecast_activity" = "$reference_activity"
    independent_states="${independent_states}${forecast_state}"$'\n'
    independent_observations="${independent_observations}${forecast_observation}"$'\n'
    independent_activity="${independent_activity}${forecast_activity}"$'\n'
    printf '%s\n' "$forecast"
    printf '%s\n' "$reference"
    printf 'VERIFY ticks=%s exact=yes\n' "$ticks"
done
series="$("$project_dir/tools/run_forecast.sh" packs/synthetic-minimal 918273 100,101,253)"
series_states="$(printf '%s\n' "$series" | rg '^STATE ')"
series_observations="$(printf '%s\n' "$series" | rg '^OBS,')"
series_activity="$(printf '%s\n' "$series" | rg '^ACTIVITY,')"
independent_states="$(printf '%s' "$independent_states")"
independent_observations="$(printf '%s' "$independent_observations")"
independent_activity="$(printf '%s' "$independent_activity")"
test "$series_states" = "$independent_states"
test "$series_observations" = "$independent_observations"
test "$series_activity" = "$independent_activity"
printf '%s\n' "$series"
printf '%s\n' 'VERIFY shared-prefix-series exact=yes'
printf '%s\n' 'PASS forecast_equivalence'
