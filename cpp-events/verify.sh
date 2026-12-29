#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="features-are-isolated legacy-only-through-adapter events-are-plain-data"
CASES="events-are-plain-data features-are-isolated legacy-only-through-adapter shared-imports-feature"
marker() { echo "ARCH VIOLATION [$1]"; }
# The plain-data rule is a static_assert, so the compiler catches it. LC_ALL keeps its message in English.
export LC_ALL=C
stage_of() { [[ $1 == events-are-plain-data ]] && echo build || echo check; }
expected_marker() {
  case $1 in
    events-are-plain-data) echo "static assertion failed: $(marker "$1")" ;;
    *) marker "$(expected_rule "$1")" ;;
  esac
}
build() { cmake -S . -B build -G Ninja && cmake --build build; }
check() { ctest --test-dir build -R '^architecture$' --output-on-failure --no-tests=error; }
clean() { build && ctest --test-dir build --output-on-failure --no-tests=error; }
expected_rule() { [[ $1 == shared-imports-feature ]] && echo features-are-isolated || echo "$1"; }

verify cpp-events
