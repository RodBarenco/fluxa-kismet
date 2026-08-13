#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
binary="/tmp/fluxa-kismet-cabi-bench"

test -f "$project_dir/src/cabi/fluxa_cabi.h"
test -f "$project_dir/libfluxa_cabi.so"

cc -std=c11 -O2 -Wall -Wextra -Werror \
    -I"$project_dir/src/cabi" \
    "$project_dir/tests/cabi_bench.c" \
    -L"$project_dir" -lfluxa_cabi \
    -Wl,-rpath,"$project_dir" \
    -o "$binary"

cd "$project_dir"
"$binary" "$@"
