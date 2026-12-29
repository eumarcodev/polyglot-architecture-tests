#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="domain-is-pure features-are-isolated legacy-only-through-adapter"
CASES="domain-is-pure features-are-isolated legacy-only-through-adapter shared-imports-feature"
marker() { echo "ARCH VIOLATION [$1]"; }
build() { cargo build --workspace --all-targets; }
check() { cargo test -p architecture-tests --test architecture; }
clean() { build && cargo test --workspace; }

# Violation copies share one target directory so dependencies compile once.
export CARGO_TARGET_DIR="$PWD/target"
expected_rule() { [[ $1 == shared-imports-feature ]] && echo features-are-isolated || echo "$1"; }

verify rust
