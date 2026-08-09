#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd "$(dirname "$0")/.." && pwd)"
cabi_root="$project_dir"
header_dir="$cabi_root/src/cabi"
library="$cabi_root/libfluxa_cabi.so"
test_binary="/tmp/fluxa-kismet-cabi-m9-2"

test -f "$header_dir/fluxa_cabi.h"
test -f "$library"

cc -std=c11 -O2 -Wall -Wextra -Werror \
    -I"$header_dir" \
    "$project_dir/tests/cabi_m3.c" \
    -L"$cabi_root" -lfluxa_cabi \
    -Wl,-rpath,"$cabi_root" \
    -o "$test_binary"

cd "$project_dir"
first="$($test_binary)"
second="$($test_binary)"
test "$first" = "$second"
printf '%s\n' "$first"
printf '%s\n' "PASS cabi_cross_process_replay"
