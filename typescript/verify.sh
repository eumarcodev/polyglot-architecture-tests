#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="domain-is-pure features-are-isolated legacy-only-through-adapter"
CASES="domain-is-pure features-are-isolated legacy-only-through-adapter shared-imports-feature file-outside-layers"
marker() { echo "[$1]"; }
check() { npm run lint:arch; }
expected_rule() { [[ $1 == shared-imports-feature ]] && echo features-are-isolated || echo "$1"; }
expected_marker() {
  case $1 in
    file-outside-layers) echo "(boundaries/no-unknown-files)" ;;
    *) marker "$(expected_rule "$1")" ;;
  esac
}
clean() { npm run typecheck && check && npm test; }
stray_failure() {
  grep -q ' UNEXPECTED ' "$2" ||
    { [[ $1 != file-outside-layers ]] && grep -qF '(boundaries/no-unknown-files)' "$2"; }
}

[[ -d node_modules ]] || npm ci || exit 1
# Violation copies reuse the installed packages.
modules="$PWD/node_modules"
build() { ln -s "$modules" node_modules && npm run typecheck; }

verify typescript
