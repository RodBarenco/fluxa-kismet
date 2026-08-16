#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
runner="$project_dir/tools/run_fluxa_checked.sh"
cd "$project_dir"

for test_file in relation_k_contract world_pack session_lifecycle queue_order snapshot_delta m3_demography_food m4_settlements_markets m5_knowledge_institutions m6_contextual_capabilities capability_bus_smoke m7_relational_foundation babylonia_inspired_slice babylonia_social_counterfactual m8_influence_foundation m8_political_causal_closure m8_interaction_scaling m8_interaction_causal_closure m8_legitimacy_foundation m8_legitimacy_causal_closure m9_group_conservation m9_group_relations m9_group_relations_causal_closure m9_surplus_capital m9_surplus_capital_causal_closure m9_life_course_labor m9_demographic_replacement m10_regional_capacity m11_libv_smoke m12_climate_variability m12_extreme_events m12_cellular_hydrology m12_constructed_water_control m12_salinity_drainage m12_soil_recovery m12_multicommodity_production m12_regional_100y m13_agglomeration_spatial m13_urban_capacity_causal_closure m13_settlement_emergence m6_causal_closure m7_social_causal_closure; do
    output="$("$runner" "tests/$test_file.flx" "PASS $test_file" 120)"
    printf '%s\n' "$output"
    printf '%s\n' "$output" | rg -q "PASS $test_file"
done

first="$("$runner" tests/determinism.flx "PASS determinism" 180)"
second="$("$runner" tests/determinism.flx "PASS determinism" 180)"
test "$first" = "$second"
printf '%s\n' "$first"
printf '%s\n' "PASS cross_process_replay"

timeout 120 "$project_dir/tests/run_cabi.sh"
timeout 180 "$project_dir/tests/run_forecast_equivalence.sh"
timeout 180 "$project_dir/tests/run_active_set_equivalence.sh"
timeout 180 "$project_dir/tests/run_profile_equivalence.sh"
timeout 30 "$project_dir/tests/run_checkpoint_surrogate.sh"
