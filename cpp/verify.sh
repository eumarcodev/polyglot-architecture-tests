#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="domain-is-pure features-are-isolated legacy-only-through-adapter"
CASES="domain-is-pure features-are-isolated legacy-only-through-adapter shared-imports-feature"
marker() { echo "ARCH VIOLATION [$1]"; }
build() { cmake -S . -B build -G Ninja && cmake --build build; }
check() { ctest --test-dir build -R '^architecture$' --output-on-failure --no-tests=error; }
clean() { build && ctest --test-dir build --output-on-failure --no-tests=error; }
expected_rule() { [[ $1 == shared-imports-feature ]] && echo features-are-isolated || echo "$1"; }

verify cpp
