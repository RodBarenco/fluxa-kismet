#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
runtime="$project_dir/fluxa"
test_file="${1:?usage: run_fluxa_checked.sh TEST_FILE PASS_TOKEN [TIMEOUT_SECONDS]}"
pass_token="${2:?usage: run_fluxa_checked.sh TEST_FILE PASS_TOKEN [TIMEOUT_SECONDS]}"
timeout_seconds="${3:-30}"
output_file="$(mktemp /tmp/fk-fluxa-run.XXXXXX)"
child_pid=0
child_pgid=0

cleanup() {
    if [[ "$child_pid" -gt 0 ]] && kill -0 "$child_pid" 2>/dev/null; then
        kill -TERM -- "-$child_pgid" 2>/dev/null || true
        local attempts=0
        while kill -0 "$child_pid" 2>/dev/null && [[ "$attempts" -lt 20 ]]; do
            sleep 0.05
            attempts=$((attempts + 1))
        done
        if kill -0 "$child_pid" 2>/dev/null; then
            kill -KILL -- "-$child_pgid" 2>/dev/null || true
        fi
        wait "$child_pid" 2>/dev/null || true
    fi
}

finish() {
    local status="$1"
    cleanup
    if kill -0 -- "-$child_pgid" 2>/dev/null; then
        printf 'FAIL residual Fluxa process group %s\n' "$child_pgid" >&2
        status=1
    fi
    sed -n '1,240p' "$output_file"
    rm -f "$output_file"
    exit "$status"
}

trap 'cleanup; rm -f "$output_file"' EXIT INT TERM

cd "$project_dir"
setsid "$runtime" run "$test_file" -proj "$project_dir" >"$output_file" 2>&1 &
child_pid=$!
child_pgid=$child_pid
started_at=$SECONDS

while true; do
    if rg -q '^FAIL ' "$output_file"; then
        finish 1
    fi
    if rg -Fq "$pass_token" "$output_file"; then
        finish 0
    fi
    if rg -q '^\[fluxa\] (Runtime|Resolve|Parse) error' "$output_file"; then
        finish 1
    fi
    if ! kill -0 "$child_pid" 2>/dev/null; then
        wait "$child_pid" || status=$?
        status="${status:-0}"
        if [[ "$status" -eq 0 ]] && rg -Fq "$pass_token" "$output_file"; then
            finish 0
        fi
        finish 1
    fi
    if (( SECONDS - started_at >= timeout_seconds )); then
        printf 'FAIL timeout after %ss\n' "$timeout_seconds" >>"$output_file"
        finish 124
    fi
    sleep 0.05
done
