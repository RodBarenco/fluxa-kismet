#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
evaluation="$(mktemp /tmp/fk-surrogate-evaluation.XXXXXX.json)"
model="$(mktemp /tmp/fk-surrogate-model.XXXXXX.json)"
state="$(mktemp /tmp/fk-surrogate-state.XXXXXX.json)"
prediction="$(mktemp /tmp/fk-surrogate-prediction.XXXXXX.json)"
policy="$(mktemp /tmp/fk-surrogate-policy.XXXXXX.json)"
selected_model="$(mktemp /tmp/fk-surrogate-selected-model.XXXXXX.json)"
nonlinear="$(mktemp /tmp/fk-surrogate-nonlinear.XXXXXX.csv)"
rejected="$(mktemp /tmp/fk-surrogate-rejected.XXXXXX.json)"
trap 'rm -f "$evaluation" "$model" "$state" "$prediction" "$policy" "$selected_model" "$nonlinear" "$rejected"' EXIT INT TERM

"$project_dir/tools/checkpoint_surrogate.py" evaluate \
    "$project_dir/tests/fixtures/checkpoint_surrogate_affine.csv" \
    --strides 10,20 > "$evaluation"
"$project_dir/tools/checkpoint_surrogate.py" fit \
    "$project_dir/tests/fixtures/checkpoint_surrogate_affine.csv" \
    --stride 10 --output "$model"
printf '{"tick":0,"population":103,"settlements":1}\n' > "$state"
"$project_dir/tools/checkpoint_surrogate.py" predict \
    --model "$model" --state "$state" --macro-steps 2 > "$prediction"
"$project_dir/tools/checkpoint_surrogate.py" select \
    "$project_dir/tests/fixtures/checkpoint_surrogate_affine.csv" \
    --strides 10,20 --ridges 0.1,1 --rollout-start 0 --rollout-end 40 \
    --max-rollout-nrmse 0 --max-distribution-w1 0 \
    --max-population-smape 0 --max-all-fields-smape 0 \
    --output "$policy" --model-output "$selected_model"
sed 's/OBS,105,50,215,10/OBS,105,50,315,10/' \
    "$project_dir/tests/fixtures/checkpoint_surrogate_affine.csv" > "$nonlinear"
if "$project_dir/tools/checkpoint_surrogate.py" select "$nonlinear" \
    --strides 10,20 --rollout-start 0 --rollout-end 40 \
    --max-rollout-nrmse 0 --max-distribution-w1 0 \
    --max-population-smape 0 --max-all-fields-smape 0 --output "$rejected"; then
    printf 'expected strict envelope rejection\n' >&2
    exit 1
fi

python3 - "$evaluation" "$model" "$prediction" "$policy" "$selected_model" "$rejected" <<'PY'
import json
import sys

evaluation = json.load(open(sys.argv[1], encoding="utf-8"))
model = json.load(open(sys.argv[2], encoding="utf-8"))
prediction = json.load(open(sys.argv[3], encoding="utf-8"))
policy = json.load(open(sys.argv[4], encoding="utf-8"))
selected_model = json.load(open(sys.argv[5], encoding="utf-8"))
rejected = json.load(open(sys.argv[6], encoding="utf-8"))
assert evaluation["approximate"] is True
assert len(evaluation["results"]) == 2
for result in evaluation["results"]:
    assert result["population_rollout_smape"] < 1e-5
    assert result["distribution_w1_normalized"] < 1e-5
assert model["approximate"] is True
assert model["stride"] == 10
assert prediction["approximate"] is True
assert prediction["checkpoints"][-1]["tick"] == 20
assert abs(prediction["checkpoints"][-1]["population"] - 143.0) < 1e-3
assert abs(prediction["checkpoints"][-1]["settlements"] - 3.0) < 1e-3
assert policy["status"] == "selected"
assert policy["selected_stride"] == 20
assert policy["causal_parameter"] is False
assert selected_model["selection_policy_sha256"] == policy["policy_sha256"]
assert rejected["status"] == "no_candidate_within_envelope"
assert rejected["selected_stride"] is None
PY

printf 'PASS checkpoint_surrogate\n'
