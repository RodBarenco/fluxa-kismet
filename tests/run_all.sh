#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
runtime="$project_dir/fluxa"
cd "$project_dir"

for test_file in relation_k_contract world_pack session_lifecycle queue_order snapshot_delta m3_demography_food m4_settlements_markets m5_knowledge_institutions m6_contextual_capabilities capability_bus_smoke m7_relational_foundation babylonia_inspired_slice babylonia_social_counterfactual m8_influence_foundation m8_political_causal_closure m8_interaction_scaling m8_interaction_causal_closure m8_legitimacy_foundation m8_legitimacy_causal_closure m9_group_conservation m9_group_relations m9_group_relations_causal_closure m9_surplus_capital m9_surplus_capital_causal_closure m6_causal_closure m7_social_causal_closure; do
    output="$($runtime run "$project_dir/tests/$test_file.flx" -proj "$project_dir")"
    printf '%s\n' "$output"
    printf '%s\n' "$output" | rg -q "PASS $test_file"
done

first="$($runtime run "$project_dir/tests/determinism.flx" -proj "$project_dir")"
second="$($runtime run "$project_dir/tests/determinism.flx" -proj "$project_dir")"
test "$first" = "$second"
printf '%s\n' "$first"
printf '%s\n' "PASS cross_process_replay"

"$project_dir/tests/run_cabi.sh"
