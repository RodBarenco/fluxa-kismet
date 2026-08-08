#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
cabi_root="${FLUXA_CABI_ROOT:-}"
if test -z "$cabi_root"; then
    if test -f "$project_dir/libfluxa_cabi.so"; then
        cabi_root="$project_dir"
    else
        cabi_root="$project_dir/../fluxa"
    fi
fi
header_dir="$cabi_root/src/cabi"
library="$cabi_root/libfluxa_cabi.so"
test_binary="/tmp/fluxa-kismet-cabi-m0"

test -f "$header_dir/fluxa_cabi.h"
test -f "$library"

cc -std=c11 -O2 -Wall -Wextra -Werror \
    -I"$header_dir" \
    "$project_dir/tests/cabi_m0.c" \
    -L"$cabi_root" -lfluxa_cabi \
    -Wl,-rpath,"$cabi_root" \
    -o "$test_binary"

cd "$project_dir"
first="$($test_binary)"
second="$($test_binary)"
test "$first" = "$second"
printf '%s\n' "$first"
printf '%s\n' "PASS cabi_cross_process_replay"
