#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="domain-is-pure features-are-isolated legacy-only-through-adapter"
CASES="domain-is-pure features-are-isolated legacy-only-through-adapter shared-imports-feature legacy-baseline-is-stale"
marker() { echo "ARCH VIOLATION [$1]"; }
expected_rule() {
  case $1 in
    legacy-baseline-is-stale) echo legacy-only-through-adapter ;;
    shared-imports-feature) echo features-are-isolated ;;
    *) echo "$1" ;;
  esac
}
expected_marker() {
  case $1 in
    legacy-only-through-adapter) echo "$(marker "$1") new:" ;;
    legacy-baseline-is-stale) echo "$(marker legacy-only-through-adapter) stale baseline:" ;;
    *) marker "$(expected_rule "$1")" ;;
  esac
}
build() { dotnet build tests/Shop.Tests; }
check() { dotnet test --project tests/Shop.Tests --no-build -- --filter-class Shop.Tests.ArchitectureTests; }
clean() { build && dotnet test --project tests/Shop.Tests --no-build; }

verify dotnet
